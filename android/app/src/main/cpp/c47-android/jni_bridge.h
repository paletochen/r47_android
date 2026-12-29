#if !defined(JNI_BRIDGE_H)
#define JNI_BRIDGE_H

#include "c47.h"
#include "hal_key_runtime.h"
#include <android/log.h>
#include <jni.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#if !defined(LOG_TAG)
#define LOG_TAG "R47Native"
#endif // !defined(LOG_TAG)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)

#define MAIN_ACTIVITY_CLASS "org/rpncalculators/r47/MainActivity"

typedef enum {
  ANDROID_DIR_STATE = 0,
  ANDROID_DIR_PROGRAMS = 1,
  ANDROID_DIR_SAVFILES = 2,
  ANDROID_DIR_SCREENS = 3,
  ANDROID_DIR_DATA = 4,
  ANDROID_DIR_PRINT = 5
} androidWorkDirCategory_t;

extern JavaVM *g_jvm;
extern jobject g_mainActivityObj;
extern jmethodID g_requestFileId;
extern jmethodID g_playToneId;
extern jmethodID g_stopToneId;
extern jmethodID g_processCoreTasksId;
extern jmethodID g_setBeeperVolumeId;
extern jmethodID g_getBeeperVolumeId;
extern jmethodID g_getBatteryVoltageId;
extern jmethodID g_getStorageInfoId;
extern jmethodID g_openDirectDocumentFdId;
extern jmethodID g_deleteDirectDocumentId;

extern pthread_mutex_t fileMutex;
extern pthread_cond_t fileCond;
extern pthread_mutex_t screenMutex;
extern int fileDescriptor;
extern bool fileReady;
extern bool fileCancelled;
extern bool isCoreBlockingForIo;

extern gboolean ui_is_active;
extern uint32_t nextScreenRefresh;

extern void set_android_base_path(const char *path);
extern const char *get_android_base_path(void);
/**
 * Copies at most destSize - 1 bytes from non-overlapping C47 internal string src on whole 1-or-2-byte glyph boundaries, NUL-terminates dest, and returns the copied
 * byte count. Returns 0 without writing when dest is NULL or destSize is 0; writes "" when src is NULL; omits any lone trailing high-bit byte.
 */
extern size_t copyBoundedC47GlyphPrefix(const char *src, char *dest, size_t destSize);
extern void init_lcd_buffers(void);
extern void setupUI(void);
extern void lcd_clear_buf(void);
extern void lcd_refresh(void);
extern bool copyDirtyDisplayPixels(JNIEnv *env, jintArray pixels);

extern void JNICALL Java_org_rpncalculators_r47_MainActivity_setLcdColors(
    JNIEnv *env, jobject thiz, jint text, jint bg);

void onUIActivity(void);
gint64 g_get_monotonic_time(void);
gint64 g_get_real_time(void);
uint32_t sys_current_ms(void);
void processCoreTasksNative(void);
void yieldToAndroidWithMs(int ms);
void yieldToAndroid(void);
int requestAndroidFile(int isSave, const char *defaultName, int fileType);
int openDirectDocumentFd(int fileType, const char *fileName, const char *mode);
bool deleteDirectDocument(int fileType, const char *fileName);
void triggerQuit(void);
int register_main_activity_natives(JNIEnv *env);

JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_updateNativeActivityRef(JNIEnv *env,
                                                                 jobject thiz);
JNIEXPORT void JNICALL Java_org_rpncalculators_r47_MainActivity_nativePreInit(
    JNIEnv *env, jobject thiz, jstring path_obj);
JNIEXPORT void JNICALL Java_org_rpncalculators_r47_MainActivity_initNative(
    JNIEnv *env, jobject thiz, jstring pathObj, jint slotId);
JNIEXPORT void JNICALL Java_org_rpncalculators_r47_MainActivity_tick(
    JNIEnv *env, jobject thiz);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_requestNativeShutdown(JNIEnv *env,
                                                               jobject thiz);
JNIEXPORT void JNICALL Java_org_rpncalculators_r47_MainActivity_sendKey(
    JNIEnv *env, jobject thiz, jint keyCode);
JNIEXPORT void JNICALL Java_org_rpncalculators_r47_MainActivity_sendSimKeyNative(
    JNIEnv *env, jobject thiz, jstring keyId, jboolean isFn,
    jboolean isRelease);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_sendSimMenuNative(JNIEnv *env,
                                                           jobject thiz,
                                                           jint menuId);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_sendSimFuncNative(JNIEnv *env,
                                                           jobject thiz,
                                                           jint funcId);
JNIEXPORT jboolean JNICALL
Java_org_rpncalculators_r47_MainActivity_executeCommandByNameNative(
    JNIEnv *env, jobject thiz, jstring commandNameObj);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_saveStateNative(JNIEnv *env,
                                                         jobject thiz);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_loadStateNative(JNIEnv *env,
                                                         jobject thiz);
JNIEXPORT jboolean JNICALL
Java_org_rpncalculators_r47_MainActivity_loadAutoSaveNative(JNIEnv *env,
                                                            jobject thiz);
JNIEXPORT jint JNICALL
Java_org_rpncalculators_r47_MainActivity_loadTestProgramsNative(JNIEnv *env,
                                                                jobject thiz);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_forceRefreshNative(JNIEnv *env,
                                                            jobject thiz);
JNIEXPORT void JNICALL Java_org_rpncalculators_r47_MainActivity_setSlotNative(
    JNIEnv *env, jobject thiz, jint slot);
JNIEXPORT jstring JNICALL
Java_org_rpncalculators_r47_MainActivity_getXRegisterNative(JNIEnv *env,
                                                            jobject thiz);
JNIEXPORT jstring JNICALL
Java_org_rpncalculators_r47_MainActivity_getAllRegistersNative(JNIEnv *env,
                                                               jobject thiz);
JNIEXPORT jboolean JNICALL
Java_org_rpncalculators_r47_MainActivity_isProgramModeNative(JNIEnv *env,
                                                            jobject thiz);
JNIEXPORT jstring JNICALL
Java_org_rpncalculators_r47_MainActivity_copyProgramNative(JNIEnv *env,
                                                          jobject thiz);
JNIEXPORT jstring JNICALL
Java_org_rpncalculators_r47_MainActivity_pasteProgramNative(JNIEnv *env,
                                                           jobject thiz,
                                                           jstring codeTextObj);
bool isProgramMode(void);
/**
 * Returns the byte capacity required for copyRegisterToClipboardString(regist, ...), sizing real and complex matrices from their dimensions.
 */
size_t androidRegisterClipboardBytes(calcRegister_t regist);
/**
 * Formats REGISTER_X into a newly heap-allocated readable UTF-8 string; caller must free() the returned buffer.
 */
char *getXRegisterString(void);
/**
 * Formats stack, global, local, and statistical registers into a newly heap-allocated readable UTF-8 string; caller must free() the returned buffer.
 */
char *getAllRegistersString(void);
/**
 * Returns true when the Android keypad should display the alpha (AIM) keycaps, matching core key dispatch in keyboard.c and simulator GUI transitions in calcMode.c.
 */
bool_t isAndroidAlphaKeyboardActive(void);
/**
 * Returns true when rows and cols are in 1..0xFFFFu and the matrix header plus element storage fits in 0xFFFFu C47 blocks.
 */
bool isMatrixBlockCountValid(unsigned long rows, unsigned long cols, bool isComplex);
/**
 * Parses clipboard matrix text (<rows>x<cols> header plus real or complex elements) into REGISTER_X with screenMutex unlocked on entry. Returns true when input
 * is consumed as a matrix (stored in REGISTER_X or refused with ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX), or false when str is not a matrix.
 */
bool_t tryPasteMatrix(const char *str);
char *getCurrentProgramString(void);
char *parseAndPasteProgram(const char *codeText);
const char *stripProgramLinePrefix(const char *line);
/**
 * Replaces program memory with the binary payload in filePath (4-byte byte count followed by raw program bytes ending in 0xFF 0xFF).
 * Validates the file and contiguous free RAM before clearing existing programs so a failed load leaves current programs intact.
 * Returns numberOfPrograms on success, or -1 on error. Caller must lock screenMutex.
 */
int loadAndroidTestProgramsFromPath(const char *filePath);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_getDisplayPixels(JNIEnv *env,
                                                          jobject thiz,
                                                          jintArray pixels);
JNIEXPORT jstring JNICALL
Java_org_rpncalculators_r47_MainActivity_getButtonLabelNative(JNIEnv *env,
                                                              jobject thiz,
                                                              jint keyCode,
                                                              jint type,
                                                              jboolean isDynamic);
JNIEXPORT jstring JNICALL
Java_org_rpncalculators_r47_MainActivity_getSoftkeyLabelNative(JNIEnv *env,
                                                               jobject thiz,
                                                               jint fnKeyIndex);
JNIEXPORT jintArray JNICALL
Java_org_rpncalculators_r47_MainActivity_getKeyboardStateNative(JNIEnv *env,
                                                                jobject thiz);
JNIEXPORT jintArray JNICALL
Java_org_rpncalculators_r47_MainActivity_getKeypadMetaNative(JNIEnv *env,
                                                             jobject thiz,
                                                             jboolean isDynamicShift,
                                                             jboolean isDynamicUser);
JNIEXPORT jobjectArray JNICALL
Java_org_rpncalculators_r47_MainActivity_getKeypadLabelsNative(JNIEnv *env,
                                                               jobject thiz,
                                                               jboolean isDynamicShift,
                                                               jboolean isDynamicUser);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_onFileSelectedNative(JNIEnv *env,
                                                              jobject thiz,
                                                              jint fd);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_onFileCancelledNative(JNIEnv *env,
                                                               jobject thiz);
JNIEXPORT void JNICALL
Java_org_rpncalculators_r47_MainActivity_pasteTextNative(JNIEnv *env,
                                                         jobject thiz,
                                                         jstring text);

extern bool_t restoreRegister(calcRegister_t regist, char *type, char *value);
extern bool_t reallocateRegister(calcRegister_t regist, uint32_t dataType, uint16_t dataSizeWithoutDataLenBlocks, uint32_t tag);

#endif // !defined(JNI_BRIDGE_H)
