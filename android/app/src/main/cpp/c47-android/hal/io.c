#include "c47.h"
#include "jni_bridge.h"
#include "screen.h"

extern char diskInfoStr[256];

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <android/log.h>

#ifndef LOG_TAG
#define LOG_TAG "R47Io"
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

static char android_base_path[512] = "";
static int android_base_path_ready = 0;
int current_slot_id = 0; // Linked via JNI

static FILE *openedFile = NULL;
extern int requestAndroidFile(int isSave, const char* defaultName, int fileType);
extern void onFileSelectedNative(int fd);
extern void onFileCancelledNative();

static void ensure_android_subdir(const char *subdir) {
    char buf[1024];

    if (!android_base_path_ready) {
        return;
    }

    int written = snprintf(buf, sizeof(buf), "%s/%s", android_base_path, subdir);
    if (written < 0 || (size_t)written >= sizeof(buf)) {
        return;
    }
    mkdir(buf, 0777);
}

static int has_android_base_path(void) {
    if (android_base_path_ready) {
        return 1;
    }

    LOGI("Android base path is not initialized.");
    return 0;
}

void set_android_base_path(const char* path) {
    int written;

    if (path == NULL || path[0] == '\0') {
        android_base_path[0] = '\0';
        android_base_path_ready = 0;
        return;
    }

    written = snprintf(android_base_path, sizeof(android_base_path), "%s", path);
    if (written < 0 || written >= (int)sizeof(android_base_path)) {
        android_base_path[0] = '\0';
        android_base_path_ready = 0;
        LOGI("Android base path is too long.");
        return;
    }

    android_base_path_ready = 1;
    ensure_android_subdir(STATE_DIR);
    ensure_android_subdir(PROGRAMS_DIR);
    ensure_android_subdir(SAVE_DIR);
    ensure_android_subdir(DATA_DIR);
}

const char *get_android_base_path(void) {
    return android_base_path;
}

int create_dir(char * dir) {
  if(dir == NULL || dir[0] == '\0') {
    return -1;
  }
  char fullpath[1024];
  int written;
  if(dir[0] != '/' && android_base_path_ready) {
    written = snprintf(fullpath, sizeof(fullpath), "%s/%s", android_base_path, dir);
  } else {
    written = snprintf(fullpath, sizeof(fullpath), "%s", dir);
  }
  if(written < 0 || (size_t)written >= sizeof(fullpath)) {
    return -1;
  }

  int ret = mkdir(fullpath, 0775);

  if(ret != 0 && errno != EEXIST) {
    return -1;
  }
  else {
    return 0;
  }
}

/**
 * Returns true when stem is a non-empty relative path of 1 to 4 slash-separated components free of empty segments, dot-traversal, backslashes, and control bytes.
 */
static bool_t isSafeProgramFileStem(const char *stem) {
  if(stem == NULL || stem[0] == '\0' || stem[0] == '/') {
    return false;
  }
  enum { MAX_STEM_SEGMENTS = 4 };
  size_t segments = 0u;
  const uint8_t *p = (const uint8_t *)stem;
  while(*p != 0u) {
    const uint8_t *segStart = p;
    while(*p != 0u && *p != '/') {
      if(*p == '\\' || *p < 0x20u || *p == 0x7fu) {
        return false;
      }
      p++;
    }
    const size_t segLen = (size_t)(p - segStart);
    if(segLen == 0u) {
      return false;
    }
    if((segLen == 1u && segStart[0] == '.') || (segLen == 2u && segStart[0] == '.' && segStart[1] == '.')) {
      return false;
    }
    segments++;
    if(segments > MAX_STEM_SEGMENTS) {
      return false;
    }
    if(*p == '/') {
      p++;
      if(*p == 0u) {
        return false;
      }
    }
  }
  return (segments > 0u);
}

/**
 * Opens a program (.p47) or register data (.d47) file named in REGISTER_X during PGM_RUNNING without launching an interactive SAF picker.
 */
static int openProgramDrivenReadFile(ioFilePath_t path) {
  if(getRegisterDataType(REGISTER_X) != dtString) {
    return FILE_ERROR;
  }
  // Guard NULL before REGISTER_STRING_DATA adds sizeof(strLgIntHeader_t).
  if(getRegisterDataPointer(REGISTER_X) == NULL) {
    return FILE_ERROR;
  }
  const char *regStr = REGISTER_STRING_DATA(REGISTER_X);
  // Validate whole 1-or-2-byte glyphs before stringToUtf8 because upstream stringGlyphLength advances by 2 on any high-bit byte without checking NUL or length bounds.
  size_t regLen = 0u;
  while(regLen < MAX_STRING_BYTE_LENGTH && regStr[regLen] != '\0') {
    if(((uint8_t)regStr[regLen] & 0x80u) != 0u) {
      if(regLen + 1u >= MAX_STRING_BYTE_LENGTH || regStr[regLen + 1u] == '\0') {
        return FILE_ERROR;
      }
      regLen += 2u;
    } else {
      regLen += 1u;
    }
  }
  if(regLen == 0u || regLen >= MAX_STRING_BYTE_LENGTH) {
    return FILE_ERROR;
  }

  uint8_t utf8Name[UTF8_STRING_LENGTH];
  stringToUtf8(regStr, utf8Name);
  if(!isSafeProgramFileStem((const char *)utf8Name)) {
    return FILE_ERROR;
  }

  androidWorkDirCategory_t category;
  const char *ext;
  const char *subdir;
  switch(path) {
    case ioPathLoadProgram:
      category = ANDROID_DIR_PROGRAMS;
      ext = PRGM_EXT;
      subdir = PROGRAMS_DIR;
      break;
    case ioPathRegImport:
      category = ANDROID_DIR_DATA;
      ext = DATA_EXT;
      subdir = DATA_DIR;
      break;
    default:
      return FILE_ERROR;
  }

  enum { TARGET_FILENAME_BUF_SIZE = 256 };
  char targetFileName[TARGET_FILENAME_BUF_SIZE];
  int nameWritten = snprintf(targetFileName, sizeof(targetFileName), "%s%s", (const char *)utf8Name, ext);
  if(nameWritten < 0 || (size_t)nameWritten >= sizeof(targetFileName)) {
    return FILE_ERROR;
  }

  int directFd = openDirectDocumentFd((int)category, targetFileName, "r");
  LOGI("ioFileOpen programmable read: path=%d, file=%s, directFd=%d", path, targetFileName, directFd);
  // Do not fall back to internal storage once SAF resolved a descriptor; failing over would silently open a stale local copy.
  if(directFd >= 0) {
    openedFile = fdopen(directFd, "rb");
    if(openedFile != NULL) {
      return FILE_OK;
    }
    close(directFd);
    return FILE_ERROR;
  }

  if(!has_android_base_path()) {
    return FILE_ERROR;
  }
  char fullpath[1024];
  int pathWritten = snprintf(fullpath, sizeof(fullpath), "%s/%s/%s", android_base_path, subdir, targetFileName);
  if(pathWritten < 0 || (size_t)pathWritten >= sizeof(fullpath)) {
    return FILE_ERROR;
  }
  openedFile = fopen(fullpath, "rb");
  return (openedFile != NULL) ? FILE_OK : FILE_ERROR;
}

/**
 * Formats a bounded UTF-8-valid SAF default filename from a C47 program label (or "program") plus ext into defaultName.
 */
static void formatProgramDefaultName(const char *label, const char *ext, char *defaultName, size_t defaultNameSize) {
  if(defaultName == NULL || defaultNameSize == 0u) {
    return;
  }
  const char *safeExt = (ext != NULL) ? ext : "";
  const size_t extLen = strlen(safeExt);
  enum { DEFAULT_NAME_PREFIX_MAX = 240, GLYPH_ASCII_BUF_SIZE = 64 };
  size_t maxPrefix = (defaultNameSize > extLen + 1u) ? (defaultNameSize - extLen - 1u) : 0u;
  if(maxPrefix > DEFAULT_NAME_PREFIX_MAX) {
    maxPrefix = DEFAULT_NAME_PREFIX_MAX;
  }

  char labelPrefix[DEFAULT_NAME_PREFIX_MAX + 1];
  const size_t labelLen = copyBoundedC47GlyphPrefix(label, labelPrefix, sizeof(labelPrefix));
  if(labelLen > 0u && maxPrefix > 0u) {
    char outPrefix[DEFAULT_NAME_PREFIX_MAX + 1];
    size_t outLen = 0u;
    size_t pos = 0u;
    while(pos < labelLen && outLen < maxPrefix) {
      const size_t glyphBytes = (((uint8_t)labelPrefix[pos] & 0x80u) != 0u) ? 2u : 1u;
      char glyphIn[3] = {labelPrefix[pos], (glyphBytes == 2u) ? labelPrefix[pos + 1u] : '\0', '\0'};
      char glyphAscii[GLYPH_ASCII_BUF_SIZE];
      stringToASCII(glyphIn, glyphAscii);
      const size_t chunkLen = strlen(glyphAscii);
      size_t copyLen = (chunkLen > maxPrefix - outLen) ? (maxPrefix - outLen) : chunkLen;
      if(copyLen < chunkLen) {
        // Step back over UTF-8 continuation bytes so multi-byte output (such as STD_ELLIPSIS) is never split before JNI NewStringUTF.
        while(copyLen > 0u && (((uint8_t)glyphAscii[copyLen] & 0xC0u) == 0x80u)) {
          copyLen--;
        }
      }
      memcpy(&outPrefix[outLen], glyphAscii, copyLen);
      outLen += copyLen;
      if(copyLen < chunkLen) {
        break;
      }
      pos += glyphBytes;
    }
    if(outLen > 0u) {
      snprintf(defaultName, defaultNameSize, "%.*s%s", (int)outLen, outPrefix, safeExt);
      return;
    }
  }
  snprintf(defaultName, defaultNameSize, "program%s", safeExt);
}

int ioFileOpen(ioFilePath_t path, ioFileMode_t mode) {
    if (openedFile) {
        ioFileClose();
    }

    // Programmable READP and IMPORTr take their filename stem from REGISTER_X without opening a SAF dialog
    if (programRunStop == PGM_RUNNING && mode == ioModeRead &&
        (path == ioPathLoadProgram || path == ioPathRegImport)) {
        return openProgramDrivenReadFile(path);
    }

    // Intercept State, Program, Manual Save and Data (Register) File operations for Android SAF
    if (path == ioPathSaveStateFile || path == ioPathLoadStateFile ||
        path == ioPathSaveProgram || path == ioPathLoadProgram ||
        path == ioPathExportRTFProgram || path == ioPathSaveAllPrograms ||
        path == ioPathExportRTFAllPrograms || path == ioPathManualSave ||
        path == ioPathPgmFile || path == ioPathRegExport || path == ioPathRegImport) {
        
        int isSave = (mode == ioModeWrite);
        char defaultName[256];
        const char* ext = ".s47";
        
        if (path == ioPathSaveProgram || path == ioPathLoadProgram || path == ioPathSaveAllPrograms || path == ioPathPgmFile) {
            ext = ".p47";
        } else if (path == ioPathExportRTFProgram || path == ioPathExportRTFAllPrograms) {
            ext = ".rtf";
        } else if (path == ioPathManualSave) {
            ext = ".sav";
        } else if (path == ioPathRegExport || path == ioPathRegImport) {
            ext = ".d47";
        }

        extern char *tmpStringLabelOrVariableName;
        
        if (path == ioPathSaveStateFile || path == ioPathLoadStateFile) {
            strcpy(defaultName, "state.s47");
        } else if (path == ioPathManualSave) {
            #if (CALCMODEL == USER_R47)
                strcpy(defaultName, "R47.sav");
            #else
                strcpy(defaultName, "C47.sav");
            #endif
        } else if (path == ioPathRegExport || path == ioPathRegImport) {
            snprintf(defaultName, sizeof(defaultName), "data%s", ext);
        } else {
            // For programs, try to use the current label name
            formatProgramDefaultName(tmpStringLabelOrVariableName, ext, defaultName, sizeof(defaultName));
        }
        
        LOGI("ioFileOpen SAF: path=%d, isSave=%d, defaultName=%s", path, isSave, defaultName);
        
        androidWorkDirCategory_t category = ANDROID_DIR_PROGRAMS;
        if (path == ioPathSaveStateFile || path == ioPathLoadStateFile) {
            category = ANDROID_DIR_STATE;
        } else if (path == ioPathManualSave) {
            category = ANDROID_DIR_SAVFILES;
        } else if (path == ioPathRegExport || path == ioPathRegImport) {
            category = ANDROID_DIR_DATA;
        }

        int fd = requestAndroidFile(isSave, defaultName, (int)category);
        if (fd < 0) return FILE_CANCEL;
        
        openedFile = fdopen(fd, isSave ? "wb" : "rb");
        if (!openedFile) {
            close(fd);
            return FILE_ERROR;
        }
        return FILE_OK;
    }

    if (!has_android_base_path()) {
        return FILE_ERROR;
    }

    char fullpath[1024];
    const char* modeStr = (mode == ioModeRead) ? "rb" : ((mode == ioModeWrite) ? "wb" : "r+b");
    
    switch(path) {
        case ioPathManualSave:
            #if (CALCMODEL == USER_R47)
                snprintf(fullpath, 1024, "%s/%s/R47_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
            #else
                snprintf(fullpath, 1024, "%s/%s/C47_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
            #endif
            break;
        case ioPathAutoSave:
            {
                #if (CALCMODEL == USER_R47)
                    const char *autoFileName = "R47auto.sav";
                #else
                    const char *autoFileName = "C47auto.sav";
                #endif
                int directFd = openDirectDocumentFd(2 /* SAVFILES */, autoFileName, (mode == ioModeWrite) ? "wt" : "r");
                LOGI("ioFileOpen ioPathAutoSave: mode=%d, file=%s, directFd=%d", mode, autoFileName, directFd);
                if (directFd < 0 && mode == ioModeRead) {
                    #if (CALCMODEL == USER_R47)
                        directFd = openDirectDocumentFd(2 /* SAVFILES */, "C47auto.sav", "r");
                    #else
                        directFd = openDirectDocumentFd(2 /* SAVFILES */, "R47auto.sav", "r");
                    #endif
                }
                if (directFd >= 0) {
                    openedFile = fdopen(directFd, (mode == ioModeWrite) ? "wb" : "rb");
                    if (openedFile) {
                        return FILE_OK;
                    }
                    close(directFd);
                }
                if (mode == ioModeWrite && g_mainActivityObj != NULL) {
                    int safFd = requestAndroidFile(1, autoFileName, 2 /* SAVFILES */);
                    if (safFd < 0) {
                        return FILE_CANCEL;
                    }
                    openedFile = fdopen(safFd, "wb");
                    if (!openedFile) {
                        close(safFd);
                        return FILE_ERROR;
                    }
                    return FILE_OK;
                }
                #if (CALCMODEL == USER_R47)
                    snprintf(fullpath, 1024, "%s/%s/R47auto_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
                #else
                    snprintf(fullpath, 1024, "%s/%s/C47auto_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
                #endif
            }
            break;
        case ioPathBackup:
            #if (CALCMODEL == USER_R47)
                snprintf(fullpath, 1024, "%s/backupR47_%d.cfg", android_base_path, current_slot_id);
            #else
                snprintf(fullpath, 1024, "%s/backup_%d.cfg", android_base_path, current_slot_id);
            #endif
            break;
        case ioPathPgmFile:
        case ioPathSaveProgram:
        case ioPathLoadProgram:
            snprintf(fullpath, 1024, "%s/%s/program.p47", android_base_path, PROGRAMS_DIR);
            break;
        case ioPathRegExport:
        case ioPathRegImport:
            snprintf(fullpath, 1024, "%s/%s/data.d47", android_base_path, DATA_DIR);
            break;
        default:
             snprintf(fullpath, 1024, "%s/default.dat", android_base_path);
             break;
    }
    
    if (mode != ioModeRead) {
        char dir[1024];
        if (path == ioPathManualSave || path == ioPathAutoSave) {
            snprintf(dir, 1024, "%s/%s", android_base_path, SAVE_DIR);
            mkdir(dir, 0777);
        } else if (path == ioPathPgmFile || path == ioPathSaveProgram || path == ioPathLoadProgram) {
            snprintf(dir, 1024, "%s/%s", android_base_path, PROGRAMS_DIR);
            mkdir(dir, 0777);
        } else if (path == ioPathRegExport || path == ioPathRegImport) {
            snprintf(dir, 1024, "%s/%s", android_base_path, DATA_DIR);
            mkdir(dir, 0777);
        }
    }

    openedFile = fopen(fullpath, modeStr);
    return openedFile ? FILE_OK : FILE_ERROR;
}

void ioFileWrite(const void *buffer, uint32_t size) {
    if (openedFile) fwrite(buffer, 1, size, openedFile);
}

uint32_t ioFileRead(void *buffer, uint32_t size) {
    if (openedFile) return fread(buffer, 1, size, openedFile);
    return 0;
}

void ioFileSeek(uint32_t position) {
    if (openedFile) fseek(openedFile, position, SEEK_SET);
}

void ioFileClose(void) {
    if (openedFile) {
        fflush(openedFile);
        // On Android, fsync ensures the SAF file is actually written
        fsync(fileno(openedFile));
        fclose(openedFile);
        openedFile = NULL;
    }
}

int ioEof(void) {
    return openedFile ? feof(openedFile) : 1;
}

int ioFileRemove(ioFilePath_t path, uint32_t *errorNumber) {
    bool removedFromWorkDir = false;
    #if (CALCMODEL == USER_R47)
        const char *manualName = "R47.sav";
        const char *autoName = "R47auto.sav";
    #else
        const char *manualName = "C47.sav";
        const char *autoName = "C47auto.sav";
    #endif

    if (path == ioPathManualSave) {
        removedFromWorkDir = deleteDirectDocument(2 /* SAVFILES */, manualName);
    } else if (path == ioPathAutoSave) {
        removedFromWorkDir = deleteDirectDocument(2 /* SAVFILES */, autoName);
    }

    if (!has_android_base_path()) {
        if (removedFromWorkDir) return FILE_OK;
        if (errorNumber) *errorNumber = ENOENT;
        return FILE_ERROR;
    }

    char fullpath[1024];
    switch(path) {
        case ioPathManualSave:
            #if (CALCMODEL == USER_R47)
                snprintf(fullpath, sizeof(fullpath), "%s/%s/R47_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
            #else
                snprintf(fullpath, sizeof(fullpath), "%s/%s/C47_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
            #endif
            break;
        case ioPathAutoSave:
            #if (CALCMODEL == USER_R47)
                snprintf(fullpath, sizeof(fullpath), "%s/%s/R47auto_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
            #else
                snprintf(fullpath, sizeof(fullpath), "%s/%s/C47auto_%d.sav", android_base_path, SAVE_DIR, current_slot_id);
            #endif
            break;
        case ioPathBackup:
            #if (CALCMODEL == USER_R47)
                snprintf(fullpath, sizeof(fullpath), "%s/backupR47_%d.cfg", android_base_path, current_slot_id);
            #else
                snprintf(fullpath, sizeof(fullpath), "%s/backup_%d.cfg", android_base_path, current_slot_id);
            #endif
            break;
        default:
            return removedFromWorkDir ? FILE_OK : FILE_ERROR;
    }

    int result = remove(fullpath);
    if (result == -1) {
        if (removedFromWorkDir) return FILE_OK;
        if (errorNumber) *errorNumber = errno;
        return (errno == ENOENT) ? FILE_OK : FILE_ERROR;
    }
    return FILE_OK;
}

int save_statefile(const char * fpath, const char * fname, void * data) { return MRET_SAVESTATE; }
int load_statefile(const char * fpath, const char * fname, void * data) { return MRET_LOADSTATE; }
int save_programfile(const char * fpath, const char * fname, void * data) { return MRET_SAVESTATE; }
int load_programfile(const char * fpath, const char * fname, void * data) { return MRET_LOADSTATE; }
void show_warning(char *string) {}

#if !defined(TI_DISK_INFO)  // Fallback for host/CI builds where defines.h stays upstream
#define TI_DISK_INFO 254
#endif // !defined(TI_DISK_INFO)

void fnDiskInfo(uint16_t unused) {
  (void)unused;
  if (g_mainActivityObj && g_jvm && g_getStorageInfoId) {
    JNIEnv *env;
    if ((*g_jvm)->GetEnv(g_jvm, (void **)&env, JNI_VERSION_1_6) == JNI_EDETACHED) {
      if ((*g_jvm)->AttachCurrentThread(g_jvm, &env, NULL) != JNI_OK) {
        snprintf(diskInfoStr, sizeof(diskInfoStr), "Disk Info\n\nInternal Flash:\nUnavailable");
        temporaryInformation = TI_DISK_INFO;
        return;
      }
    }
    jstring jstr = (jstring)(*env)->CallObjectMethod(env, g_mainActivityObj, g_getStorageInfoId);
    if (jstr != NULL) {
      const char *chars = (*env)->GetStringUTFChars(env, jstr, 0);
      if (chars != NULL) {
        snprintf(diskInfoStr, sizeof(diskInfoStr), "%s", chars);
        (*env)->ReleaseStringUTFChars(env, jstr, chars);
      }
      (*env)->DeleteLocalRef(env, jstr);
    } else {
      snprintf(diskInfoStr, sizeof(diskInfoStr), "Disk Info\n\nInternal Flash:\nUnavailable");
    }
  } else {
    snprintf(diskInfoStr, sizeof(diskInfoStr), "Disk Info\n\nInternal Flash:\nUnavailable");
  }
  temporaryInformation = TI_DISK_INFO;
}