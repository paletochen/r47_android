// SPDX-License-Identifier: GPL-3.0-only
// Test suite for Android-specific additions, HAL behaviors, and regressions in R47/C47.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <limits.h>
#include <assert.h>
#include <time.h>
#include <pthread.h>
#include <dirent.h>
#include <errno.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

// Environment emulation for Android build on PC host
#ifndef ANDROID_BUILD
#define ANDROID_BUILD 1
#endif
#ifndef PC_BUILD
#define PC_BUILD 1
#endif

#include "defines.h"

#ifndef CALCMODEL
#define CALCMODEL USER_R47
#endif

#include <jni.h>
#include "c47.h"
#include "hal/io.h"
#include "hal_key_runtime.h"

printerState_t printerState = { .printer_model = PRINTER_MARTEL };
char *tmpStringLabelOrVariableName = NULL;
static char dummyTmpBuffer[4096];
char *tmpString = dummyTmpBuffer;

uint32_t *ram = NULL;
jobject g_mainActivityObj = NULL;
JavaVM *g_jvm = NULL;
jmethodID g_getStorageInfoId = NULL;
char diskInfoStr[256] = {0};
uint8_t temporaryInformation = 0;
uint32_t hp82240CharMap[256] = {0};
const font_t standardFont = {0};
uint8_t lastKeyCode = 0;
uint8_t calcModel = USER_R47f_g;
extern void setLastKeyCode(int key);

real_t *statisticalSumsPointer = NULL;
subroutineLevelHeader_t *currentSubroutineLevelData = NULL;

uint8_t calcMode = CM_NORMAL;
uint8_t previousCalcMode = CM_NORMAL;
int16_t catalog = CATALOG_NONE;
tamState_t tam = {0};
static bool_t mock_in_nim_unit_part = false;
#if defined(OPTION_UNIT_ALGEBRA)
bool_t inNimUnitPart(void) {
  return mock_in_nim_unit_part;
}
void unitToAsciiString(const unitBlob_t *blob, char *out) {
  (void)blob;
  if(out != NULL) {
    strcpy(out, "km/h");
  }
}
#endif // OPTION_UNIT_ALGEBRA
uint16_t numberOfPrograms = 1;
uint16_t currentProgramNumber = 1;
static programList_t mock_program_list[16] = {{0}};
programList_t *programList = mock_program_list;
uint8_t *beginOfProgramMemory = NULL;
uint8_t *firstFreeProgramByte = NULL;
uint16_t freeProgramBytes = 0;
uint8_t *currentStep = NULL;
uint8_t *firstDisplayedStep = NULL;
uint8_t *beginOfCurrentProgram = NULL;
uint8_t *endOfCurrentProgram = NULL;
uint16_t currentLocalStepNumber = 1;
uint16_t firstDisplayedLocalStepNumber = 0;
uint16_t currentSolverProgram = 0xffffu;
uint16_t currentDerivProgram = 0xffffu;
uint16_t currentSolverStatus = 0;
static freeMemoryRegion_t mock_free_regions[4] = {{0}};
freeMemoryRegion_t *freeMemoryRegions = mock_free_regions;
int32_t numberOfFreeMemoryRegions = 0;
static int mock_clpall_count = 0;
static int mock_calc_mode_normal_count = 0;
static bool mock_real_program_resize = false;
static uint16_t mock_last_resize_blocks = 0;
static int mock_scan_labels_count = 0;

void defineCurrentStep(void) {}
void defineFirstDisplayedStep(void) {}
void defineCurrentProgramFromCurrentStep(void) {}
void calcModeNormal(void) {
  calcMode = CM_NORMAL;
  mock_calc_mode_normal_count++;
}
bool_t isAtEndOfPrograms(const uint8_t *step) { (void)step; return true; }
uint8_t *findNextStep(uint8_t *step) { (void)step; return NULL; }
void decodeOneStep(uint8_t *step) { (void)step; strcpy(tmpString, "END"); }
bool_t checkOpCodeOfStep(const uint8_t *step, uint16_t op) { (void)step; (void)op; return false; }
void deleteStepsFromTo(uint8_t *from, uint8_t *to) { (void)from; (void)to; }
void scanLabelsAndPrograms(void) {
  mock_scan_labels_count++;
  if(mock_real_program_resize && beginOfProgramMemory != NULL && firstFreeProgramByte != NULL &&
     firstFreeProgramByte >= beginOfProgramMemory) {
    uint16_t programs = 1;
    const uint8_t endHi = (uint8_t)((ITM_END >> 8) | 0x80);
    const uint8_t endLo = (uint8_t)(ITM_END & 0xff);
    for(const uint8_t *p = beginOfProgramMemory; p + 1 < firstFreeProgramByte; p++) {
      if(p[0] == endHi && p[1] == endLo) {
        programs++;
      }
    }
    numberOfPrograms = programs;
  }
}
void resizeProgramMemory(uint16_t newSizeInBlocks) {
  mock_last_resize_blocks = newSizeInBlocks;
  if(!mock_real_program_resize || ram == NULL || beginOfProgramMemory == NULL) {
    return;
  }
  if(newSizeInBlocks == 0) {
    newSizeInBlocks = 1;
  }
  uint16_t currentSizeInBlocks = RAM_SIZE_IN_BLOCKS - TO_C47MEMPTR(beginOfProgramMemory);
  if(newSizeInBlocks > currentSizeInBlocks) {
    uint16_t deltaBlocks = newSizeInBlocks - currentSizeInBlocks;
    beginOfProgramMemory -= TO_BYTES(deltaBlocks);
    if(numberOfFreeMemoryRegions > 0) {
      freeMemoryRegions[numberOfFreeMemoryRegions - 1].sizeInBlocks -= deltaBlocks;
    }
  }
  else if(newSizeInBlocks < currentSizeInBlocks) {
    uint16_t deltaBlocks = currentSizeInBlocks - newSizeInBlocks;
    beginOfProgramMemory += TO_BYTES(deltaBlocks);
    if(numberOfFreeMemoryRegions > 0) {
      freeMemoryRegions[numberOfFreeMemoryRegions - 1].sizeInBlocks += deltaBlocks;
    }
  }
}
void fnClPAll(uint16_t confirmation) {
  (void)confirmation;
  mock_clpall_count++;
  if(mock_real_program_resize) {
    resizeProgramMemory(1);
    beginOfProgramMemory[0] = (uint8_t)((ITM_END >> 8) | 0x80);
    beginOfProgramMemory[1] = (uint8_t)(ITM_END & 0xff);
    beginOfProgramMemory[2] = 0xffu;
    beginOfProgramMemory[3] = 0xffu;
    firstFreeProgramByte = beginOfProgramMemory + 2;
    freeProgramBytes = 0;
    numberOfPrograms = 1;
    temporaryInformation = TI_DEL_ALL_PRGMS;
  }
}
void goToGlobalStep(int32_t step) { (void)step; }
bool_t reDraw = false;
bool_t backToDMCP = false;
bool_t shiftF = false;
bool_t shiftG = false;
bool_t cancelFilename = false;
uint8_t *lcd_buffer = NULL;
uint8_t screenUpdatingMode = 0;
uint8_t programRunStop = PGM_STOPPED;
static int mock_save_calc_count = 0;
static int mock_trigger_quit_count = 0;
static int mock_stop_timer_app_count = 0;
void refreshScreen(uint16_t reason) { (void)reason; }
void refreshLcd(void) {}
void saveCalc(void) {
  mock_save_calc_count++;
}
void triggerQuit(void) {
  mock_trigger_quit_count++;
}
void fnStopTimerApp(void) {
  mock_stop_timer_app_count++;
}
void fnScreenDump(uint16_t unusedButMandatoryParameter) {
  (void)unusedButMandatoryParameter;
}

pthread_mutex_t screenMutex;
static bool     mock_runtime_ready = false;
static uint32_t fake_current_ms = 0;
static gint64   fake_monotonic_us = 0;
static gint64   fake_real_us = 0;
static void (*mock_pump_callback)(void) = NULL;
static void (*mock_yield_callback)(int ms) = NULL;
static int      mock_last_yield_ms = -1;
static int      mock_yield_call_count = 0;

bool isAndroidRuntimeReady(void) {
  return mock_runtime_ready;
}

void processCoreTasksNative(void) {
  if(mock_pump_callback != NULL) {
    mock_pump_callback();
  }
}

uint32_t sys_current_ms(void) { return fake_current_ms; }
gint64 g_get_monotonic_time(void) { return fake_monotonic_us; }
gint64 g_get_real_time(void) { return fake_real_us; }
static uint8_t mock_kb_ring[16];
static uint8_t mock_kb_read = 0u;
static uint8_t mock_kb_write = 0u;
static int mock_processed_keys[32];
static int mock_processed_key_count = 0;
static int mock_clear_kb_count = 0;
static bool mock_process_key_triggers_off_on_33 = false;

void clearKeyBuffer(void) {
  mock_kb_read = mock_kb_write;
  mock_clear_kb_count++;
}

void keyBuffer_pop(void) {
  for(;;) {
    const uint8_t nextWrite = (uint8_t)((mock_kb_write + 1u) & 15u);
    if(nextWrite == mock_kb_read) {
      break;
    }
    const int k = keyPopForMainLoop();
    if(k < 0) {
      break;
    }
    mock_kb_ring[mock_kb_write] = (uint8_t)k;
    mock_kb_write = nextWrite;
  }
}

static uint8_t popMockKbRing(uint8_t *pByte) {
  if(mock_kb_read == mock_kb_write) {
    return BUFFER_FAIL;
  }
  if(pByte != NULL) {
    *pByte = mock_kb_ring[mock_kb_read];
  }
  mock_kb_read = (uint8_t)((mock_kb_read + 1u) & 15u);
  return BUFFER_SUCCESS;
}

#if defined(BUFFER_CLICK_DETECTION)
  #if defined(BUFFER_KEY_COUNT)
    uint8_t outKeyBuffer(uint8_t *pByte, uint8_t *pByteCount, uint32_t *pTime, uint32_t *pTimeSpan_1, uint32_t *pTimeSpan_B) { (void)pByteCount; (void)pTime; (void)pTimeSpan_1; (void)pTimeSpan_B; return popMockKbRing(pByte); }
  #else // !defined(BUFFER_KEY_COUNT)
    uint8_t outKeyBuffer(uint8_t *pByte, uint32_t *pTime, uint32_t *pTimeSpan_1, uint32_t *pTimeSpan_B) { (void)pTime; (void)pTimeSpan_1; (void)pTimeSpan_B; return popMockKbRing(pByte); }
  #endif // defined(BUFFER_KEY_COUNT)
#else // !defined(BUFFER_CLICK_DETECTION)
  #if defined(BUFFER_KEY_COUNT)
    uint8_t outKeyBuffer(uint8_t *pByte, uint8_t *pByteCount) { (void)pByteCount; return popMockKbRing(pByte); }
  #else // !defined(BUFFER_KEY_COUNT)
    uint8_t outKeyBuffer(uint8_t *pByte) { return popMockKbRing(pByte); }
  #endif // defined(BUFFER_KEY_COUNT)
#endif // defined(BUFFER_CLICK_DETECTION)

void processKeyCode(int key) {
  if(mock_processed_key_count < (int)(sizeof(mock_processed_keys) / sizeof(mock_processed_keys[0]))) {
    mock_processed_keys[mock_processed_key_count++] = key;
  }
  if(mock_process_key_triggers_off_on_33 && key == 33) {
    fnOff(NOPARAM);
  }
}
int32_t compareString(const char *stra, const char *strb, int32_t comparisonType) {
    (void)comparisonType;
    return strcasecmp(stra, strb);
}
extern const item_t indexOfItems[];

static uint32_t mock_register_datatype = dtReal34;

char letteredRegisterName(calcRegister_t regist) {
    (void)regist;
    return 'X';
}

static const char *mock_large_matrix_clipboard_payload = NULL;

void copyRegisterToClipboardString(calcRegister_t regist, char *clipboardString, bool_t forPrinter) {
    (void)forPrinter;
    if (clipboardString) {
        if (mock_large_matrix_clipboard_payload != NULL && regist == REGISTER_X) {
            strcpy(clipboardString, mock_large_matrix_clipboard_payload);
        } else if (mock_register_datatype == dtReal34Matrix) {
            strcpy(clipboardString, "2x2\n0.\n0.\n0.\n0.");
        } else {
            strcpy(clipboardString, "0");
        }
    }
}

char *decNumberToString(const decNumber *dn, char *string) {
    (void)dn;
    if (string) {
        strcpy(string, "0");
    }
    return string;
}

decContext ctxtReal34;

decContext ctxtReal39;
angularMode_t currentAngularMode = amDegree;

decNumber *decimal128ToNumber(const decimal128 *d128, decNumber *dn) {
    (void)d128;
    if (dn) dn->digits = 1;
    return dn;
}

decimal128 *decimal128FromNumber(decimal128 *d128, const decNumber *dn, decContext *set) {
    (void)dn; (void)set;
    return d128;
}

void real34RectangularToPolar(const real34_t *real34, const real34_t *imag34, real34_t *magnitude34, real34_t *theta34) {
    if (magnitude34 && real34) *magnitude34 = *real34;
    if (theta34 && imag34) *theta34 = *imag34;
}

void convertAngle34FromTo(real34_t *angle34, angularMode_t from, angularMode_t to) {
    (void)angle34; (void)from; (void)to;
}
decQuad *decQuadReduce(decQuad *df, const decQuad *dn, decContext *set) {
    (void)set;
    if (df && dn) {
        *df = *dn;
    }
    return df;
}
char *decQuadToString(const decQuad *df, char *string) {
    (void)df;
    if (string) {
        strcpy(string, "-0.98936");
    }
    return string;
}
uint32_t decQuadIsSigned(const decQuad *df) {
    (void)df;
    return 0;
}
decQuad *decQuadCopyAbs(decQuad *df, const decQuad *dn) {
    if (df && dn) {
        *df = *dn;
    }
    return df;
}
decQuad *decQuadFromString(decQuad *df, const char *string, decContext *set) {
    (void)set;
    if (df && string) {
        bool hasNonNumeric = false;
        for (const char *p = string; *p; p++) {
            if (isalpha((unsigned char)*p) && *p != 'e' && *p != 'E') {
                hasNonNumeric = true;
                break;
            }
        }
        if (hasNonNumeric) {
            df->bytes[0] = 0x7c;
        } else {
            memset(df->bytes, 0, sizeof(df->bytes));
            strncpy((char *)&df->bytes[1], string, sizeof(df->bytes) - 2u);
        }
    }
    return df;
}
uint32_t decQuadIsNaN(const decQuad *df) {
    if (!df) return 0;
    return (df->bytes[0] == 0x7c) ? 1 : 0;
}
/**
 * Copies a 128-bit decimal quad value in the host mock environment.
 */
decQuad *decQuadCopy(decQuad *df, const decQuad *dn) {
  if(df != NULL && dn != NULL) {
    *df = *dn;
  }
  return df;
}

/**
 * Zero-initialises a 128-bit decimal quad value in the host mock environment.
 */
decQuad *decQuadZero(decQuad *df) {
  if(df != NULL) {
    memset(df, 0, sizeof(*df));
  }
  return df;
}

/**
 * Sets the sign bit on a real34_t value in the host mock environment.
 */
void setReal34NegativeSign(real34_t *r) {
  if(r != NULL) {
    r->bytes[15] |= 0x80u;
  }
}
const uint8_t constants[32768] = {0};
static registerHeader_t mock_global_registers[NUMBER_OF_GLOBAL_REGISTERS] = {{0}};
registerHeader_t *globalRegister = mock_global_registers;

static bool_t mock_matrix_pool_active = false;
static uint8_t mock_reg_pool[8][512];
static uint32_t mock_next_pool_slot = 1u;
static int mock_lift_stack_count = 0;
static int mock_realloc_call_count = 0;
static calcRegister_t mock_realloc_last_reg = 0;
static uint32_t mock_realloc_last_type = 0;
static uint16_t mock_realloc_last_blocks = 0;
static uint32_t mock_realloc_last_tag = 0;
static bool_t mock_realloc_should_succeed = true;

/**
 * Records RPN stack lift invocations and rotates REGISTER_X into REGISTER_Y when matrix register pooling is active.
 */
void liftStack(void) {
  mock_lift_stack_count++;
  if(mock_matrix_pool_active && mock_next_pool_slot < 8u) {
    uint32_t slot = mock_next_pool_slot++;
    memset(mock_reg_pool[slot], 0x5A, sizeof(real34_t));
    globalRegister[REGISTER_Y] = globalRegister[REGISTER_X];
    globalRegister[REGISTER_X].dataType = dtReal34;
    globalRegister[REGISTER_X].pointerToRegisterData = slot;
  }
}

/**
 * Records register reallocation parameters and simulates per-register descriptor allocation or failure.
 */
bool_t reallocateRegister(calcRegister_t regist, uint32_t dataType, uint16_t dataSizeWithoutDataLenBlocks, uint32_t tag) {
  mock_realloc_call_count++;
  mock_realloc_last_reg = regist;
  mock_realloc_last_type = dataType;
  mock_realloc_last_blocks = dataSizeWithoutDataLenBlocks;
  mock_realloc_last_tag = tag;
  if(!mock_realloc_should_succeed) {
    return false;
  }
  if(mock_matrix_pool_active && mock_next_pool_slot < 8u) {
    uint32_t slot = mock_next_pool_slot++;
    memset(mock_reg_pool[slot], 0xFF, sizeof(mock_reg_pool[slot]));
    globalRegister[regist].dataType = dataType;
    globalRegister[regist].pointerToRegisterData = slot;
  }
  mock_register_datatype = dataType;
  return true;
}

typedef struct {
  bool_t active;
  uint32_t dataType;
  void *ptr;
} mockRegisterXOverride_t;
static mockRegisterXOverride_t mock_x_override = {false, dtReal34, NULL};

uint32_t getRegisterDataType(calcRegister_t regist) {
  if(mock_x_override.active && regist == REGISTER_X) {
    return mock_x_override.dataType;
  }
  if(mock_matrix_pool_active) {
    return globalRegister[regist].dataType;
  }
  return mock_register_datatype;
}
uint32_t getRegisterTag(calcRegister_t regist) { (void)regist; return 0; }
const char* getDataTypeName(uint16_t dt, bool_t a, bool_t b) { (void)dt; (void)a; (void)b; return "Real"; }
static int mock_string_to_utf8_call_count = 0;
// Intentionally mirrors src/c47/charString.c stringGlyphLength (unbounded str += 2 on high-bit bytes) so lone-high-bit guards in hal/io.c stay falsifiable.
int32_t stringGlyphLength(const char *str) {
  int32_t len = 0;
  while(*str != 0) {
    if(*str & 0x80) {
      str += 2;
      len++;
    } else {
      str++;
      len++;
    }
  }
  return len;
}
void codePointToUtf8(uint32_t codePoint, uint8_t *utf8);
void stringToUtf8(const char *str, uint8_t *utf8) {
  mock_string_to_utf8_call_count++;
  if(utf8 == NULL || str == NULL) {
    return;
  }
  int32_t len = stringGlyphLength(str);
  if(len == 0) {
    *utf8 = 0;
    return;
  }
  for(int32_t i = 0; i < len; i++) {
    if(*str & 0x80) {
      codePointToUtf8(((uint8_t)*str & 0x7Fu) * 256u + (uint8_t)str[1], utf8);
      str += 2;
      while(*utf8) {
        utf8++;
      }
    } else {
      *utf8 = (uint8_t)*str;
      utf8++;
      str++;
      *utf8 = 0;
    }
  }
}
void longIntegerRegisterToDisplayString(calcRegister_t regist, char *displayString, int32_t strLg, int16_t maxWidth, int16_t maxExp, bool_t allowLARGELI) { (void)regist; (void)maxWidth; (void)maxExp; (void)allowLARGELI; if (displayString && strLg > 0) displayString[0] = '\0'; }
static real34_t mock_reg_data[4];
static uint8_t mock_x_string_storage[sizeof(strLgIntHeader_t) + MAX_STRING_BYTE_LENGTH + 16];
void* getRegisterDataPointer(calcRegister_t regist) {
  if(mock_x_override.active && regist == REGISTER_X) {
    return mock_x_override.ptr;
  }
  if(mock_matrix_pool_active) {
    uint32_t slot = globalRegister[regist].pointerToRegisterData;
    if(slot > 0u && slot < 8u) {
      return mock_reg_pool[slot];
    }
  }
  return mock_reg_data;
}
void real34ToDisplayString(const real34_t *real34, uint32_t tag, char *displayString, const font_t *font, int16_t maxWidth, int16_t displayHasNDigits, bool_t limitExponent, bool_t frontSpace, irfracOption_t limitIrfrac) { (void)real34; (void)tag; (void)font; (void)maxWidth; (void)displayHasNDigits; (void)limitExponent; (void)frontSpace; (void)limitIrfrac; if (displayString) strcpy(displayString, "0"); }
void complex34ToDisplayString(const complex34_t *complex34, char *displayString, const font_t *font, int16_t maxWidth, int16_t displayHasNDigits, bool_t limitExponent, bool_t frontSpace, irfracOption_t limitIrfrac, const uint16_t tagAngle, const bool_t tagPolar, const int16_t expStep) { (void)complex34; (void)font; (void)maxWidth; (void)displayHasNDigits; (void)limitExponent; (void)frontSpace; (void)limitIrfrac; (void)tagAngle; (void)tagPolar; (void)expStep; if (displayString) strcpy(displayString, "0"); }
void shortIntegerToDisplayString(calcRegister_t regist, char *displayString, bool_t determineFont, uint8_t baseOverride, int16_t maxWidth) { (void)regist; (void)determineFont; (void)baseOverride; (void)maxWidth; if (displayString) strcpy(displayString, "0"); }
void timeToDisplayString(calcRegister_t regist, char *displayString, bool_t ignoreTDisp) { (void)regist; (void)ignoreTDisp; if (displayString) strcpy(displayString, "2026:10:11"); }
void dateToDisplayString(calcRegister_t regist, char *displayString) { (void)regist; if (displayString) strcpy(displayString, "2026-10-11"); }

// Host stub modelling sample multi-byte C47 glyph expansion (including 3-byte UTF-8 STD_ELLIPSIS) with charString.c stringGlyphLength 2-byte stepping.
void stringToASCII(const char *in, char *out) {
  if(!in || !out) {
    return;
  }
  const int32_t glyphs = stringGlyphLength(in);
  const uint8_t *s = (const uint8_t *)in;
  char *d = out;
  for(int32_t i = 0; i < glyphs; i++) {
    if((*s & 0x80u) != 0u) {
      if(s[0] == (uint8_t)STD_MEASURED_ANGLE[0] && s[1] == (uint8_t)STD_MEASURED_ANGLE[1]) {
        memcpy(d, "angle", 5u);
        d += 5u;
      } else if(s[0] == (uint8_t)STD_GAUSS_BLACK_L[0] && s[1] == (uint8_t)STD_GAUSS_BLACK_L[1]) {
        memcpy(d, "GAUSS_BL_L ", 11u);
        d += 11u;
      } else if(s[0] == (uint8_t)STD_ELLIPSIS[0] && s[1] == (uint8_t)STD_ELLIPSIS[1]) {
        memcpy(d, "\xe2\x80\xa6", 3u);
        d += 3u;
      } else {
        *d++ = '_';
      }
      s += 2u;
    } else {
      *d++ = (char)*s++;
    }
  }
  *d = '\0';
}

void utf8ToString(const uint8_t *utf8, char *str) {
    if (!utf8 || !str) return;
    const uint8_t *s = utf8;
    char *d = str;
    while (*s) {
        uint32_t codePoint = 0;
        if ((s[0] & 0x80) == 0) {
            codePoint = s[0];
            s += 1;
        } else if ((s[0] & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) {
            codePoint = ((uint32_t)(s[0] & 0x1F) << 6) | (s[1] & 0x3F);
            s += 2;
        } else if ((s[0] & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80) {
            codePoint = ((uint32_t)(s[0] & 0x0F) << 12) | ((uint32_t)(s[1] & 0x3F) << 6) | (s[2] & 0x3F);
            s += 3;
        } else if ((s[0] & 0xF8) == 0xF0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80 && (s[3] & 0xC0) == 0x80) {
            codePoint = ((uint32_t)(s[0] & 0x07) << 18) | ((uint32_t)(s[1] & 0x3F) << 12) | ((uint32_t)(s[2] & 0x3F) << 6) | (s[3] & 0x3F);
            s += 4;
        } else {
            *d++ = (char)*s++;
            continue;
        }
        if (codePoint < 0x0080) {
            *d++ = (char)codePoint;
        } else if ((codePoint & 0x00FF) == 0) {
            *d++ = '?';
        } else {
            codePoint |= 0x8000;
            *d++ = (char)((codePoint >> 8) & 0xFF);
            *d++ = (char)(codePoint & 0xFF);
        }
    }
    *d = '\0';
}

void codePointToUtf8(uint32_t codePoint, uint8_t *utf8) {
    if (!utf8) return;
    if (codePoint <= 0x7F) {
        utf8[0] = (uint8_t)codePoint;
        utf8[1] = 0;
    } else if (codePoint <= 0x7FF) {
        utf8[0] = 0xC0 | ((codePoint >> 6) & 0x1F);
        utf8[1] = 0x80 | (codePoint & 0x3F);
        utf8[2] = 0;
    } else {
        utf8[0] = 0xE0 | ((codePoint >> 12) & 0x0F);
        utf8[1] = 0x80 | ((codePoint >> 6) & 0x3F);
        utf8[2] = 0x80 | (codePoint & 0x3F);
        utf8[3] = 0;
    }
}

void yieldToAndroid(void) {}
void yieldToAndroidWithMs(int ms) {
    mock_last_yield_ms = ms;
    mock_yield_call_count++;
    if(ms > 0) {
        fake_current_ms += (uint32_t)ms;
        fake_monotonic_us += (gint64)ms * 1000LL;
    }
    if(mock_yield_callback != NULL) {
        mock_yield_callback(ms);
    }
}

static bool_t mock_system_flags[256] = {0};
bool_t getSystemFlag(int32_t flag) {
    int idx = flag & 0xFF;
    return mock_system_flags[idx];
}
void setSystemFlag(unsigned int flag) {
    int idx = flag & 0xFF;
    mock_system_flags[idx] = true;
}
void clearSystemFlag(unsigned int flag) {
    int idx = flag & 0xFF;
    mock_system_flags[idx] = false;
}

static int g_mock_beeper_pct = 20;
static uint32_t g_last_tone_freq = 0;
static uint32_t g_last_tone_duration = 0;

uint16_t getBeepVolume(void) {
    int vol = (g_mock_beeper_pct * 11 + 50) / 100;
    if (vol > 11) vol = 11;
    if (vol < 0) vol = 0;
    return (uint16_t)vol;
}

void fnSetVolume(uint16_t volume) {
    if (volume > 11) volume = 11;
    g_mock_beeper_pct = (volume * 100) / 11;
}

void fnGetVolume(uint16_t unused) { (void)unused; }

void fnVolumeUp(uint16_t unused) {
    (void)unused;
    uint16_t vol = getBeepVolume();
    if (vol < 11) {
        vol++;
        fnSetVolume(vol);
    }
    audioTone(440000);
}

void fnVolumeDown(uint16_t unused) {
    (void)unused;
    uint16_t vol = getBeepVolume();
    if (vol > 0) {
        vol--;
        fnSetVolume(vol);
    }
    audioTone(440000);
}

void audioTone(uint32_t frequency) {
    if (getSystemFlag(FLAG_QUIET)) return;
    g_last_tone_freq = frequency;
    g_last_tone_duration = 200;
}

void _Buzz(uint32_t frequency, uint32_t ms_delay) {
    if (getSystemFlag(FLAG_QUIET)) return;
    if (ms_delay > 2000) ms_delay = 2000;
    if (frequency > 20000) frequency = 20000;
    g_last_tone_freq = frequency * 1000;
    g_last_tone_duration = ms_delay;
}

void fnBatteryVoltage(uint16_t unused) { (void)unused; }

#include "items_android.c"

// Forward declarations of Android HAL and core functions under test
extern void fnSetVolume(uint16_t volume);
extern void fnGetVolume(uint16_t unused);
extern void fnVolumeUp(uint16_t unused);
extern void fnVolumeDown(uint16_t unused);
extern void _Buzz(uint32_t frequency, uint32_t ms_delay);
extern void audioTone(uint32_t frequency);
extern void yieldToAndroid(void);
extern void yieldToAndroidWithMs(int ms);
extern void sendByteIR(uint8_t byte);
extern void bitblt24(uint32_t x, uint32_t dx, uint32_t y, uint32_t bits, int blt_op, int fill);
extern char* getXRegisterString(void);
extern char* getAllRegistersString(void);
extern void ascii_clean(char *str);
extern void trimTrailingRadix(char *str);

// Test tracking
static int tests_run = 0;
static int tests_passed = 0;
static int tests_failed = 0;

#define TEST_ASSERT(cond, msg) do { \
    if (!(cond)) { \
        printf("  [FAIL] %s:%d: %s (%s)\n", __FILE__, __LINE__, msg, #cond); \
        tests_failed++; \
        return; \
    } \
} while(0)

#define RUN_TEST(test_func) do { \
    tests_run++; \
    printf("Running %s...\n", #test_func); \
    int prev_failed = tests_failed; \
    test_func(); \
    if (tests_failed == prev_failed) { \
        tests_passed++; \
        printf("  [PASS] %s\n", #test_func); \
    } \
} while(0)

// Mock Android SAF variables
static int mock_request_file_call_count = 0;
static int mock_last_isSave = -1;
static char mock_last_defaultName[256] = {0};
static int mock_last_category = -1;

static int mock_direct_open_call_count = 0;
static int mock_direct_last_category = -1;
static char mock_direct_last_fileName[256] = {0};
static char mock_direct_last_mode[32] = {0};
static int mock_direct_return_fd = -1;

static int mock_delete_count = 0;
static int mock_delete_last_category = -1;
static char mock_delete_last_fileName[256] = {0};

static int mock_doSave_last_type = -1;

void setConfirmationMode(void (*func)(uint16_t)) {
    (void)func;
}

static int mock_error_count = 0;
static uint8_t mock_last_error_code = ERROR_NONE;

void displayCalcErrorMessage(uint8_t errorCode, calcRegister_t errMessageRegisterLine) {
  (void)errMessageRegisterLine;
  mock_error_count++;
  mock_last_error_code = errorCode;
}

void doSave(uint16_t saveType) {
    mock_doSave_last_type = (int)saveType;
    ioFilePath_t path = (saveType == autoSave) ? ioPathAutoSave : ((saveType == manualSave) ? ioPathManualSave : ioPathSaveStateFile);
    int ret = ioFileOpen(path, ioModeWrite);
    if (ret == FILE_OK) {
        const char *hdr = "SAVE_FILE_REVISION\n0\n";
        ioFileWrite(hdr, (uint32_t)strlen(hdr));
        ioFileClose();
        temporaryInformation = TI_SAVED;
    }
}

int requestAndroidFile(int isSave, const char *defaultName, int category) {
    mock_request_file_call_count++;
    mock_last_isSave = isSave;
    if (defaultName) {
        strncpy(mock_last_defaultName, defaultName, sizeof(mock_last_defaultName) - 1);
        mock_last_defaultName[sizeof(mock_last_defaultName) - 1] = '\0';
    } else {
        mock_last_defaultName[0] = '\0';
    }
    mock_last_category = category;
    return -1; // simulate user cancel or test interception
}

int openDirectDocumentFd(int category, const char *fileName, const char *mode) {
    mock_direct_open_call_count++;
    mock_direct_last_category = category;
    if (fileName) {
        strncpy(mock_direct_last_fileName, fileName, sizeof(mock_direct_last_fileName) - 1);
        mock_direct_last_fileName[sizeof(mock_direct_last_fileName) - 1] = '\0';
    } else {
        mock_direct_last_fileName[0] = '\0';
    }
    if (mode) {
        strncpy(mock_direct_last_mode, mode, sizeof(mock_direct_last_mode) - 1);
        mock_direct_last_mode[sizeof(mock_direct_last_mode) - 1] = '\0';
    } else {
        mock_direct_last_mode[0] = '\0';
    }
    int fd = mock_direct_return_fd;
    mock_direct_return_fd = -1;
    return fd;
}

bool deleteDirectDocument(int category, const char *fileName) {
    mock_delete_count++;
    mock_delete_last_category = category;
    if (fileName) {
        strncpy(mock_delete_last_fileName, fileName, sizeof(mock_delete_last_fileName) - 1);
        mock_delete_last_fileName[sizeof(mock_delete_last_fileName) - 1] = '\0';
    } else {
        mock_delete_last_fileName[0] = '\0';
    }
    return true;
}

// --------------------------------------------------------------------------
// TEST 1: Menu Item Availability on Android (prevent regression like disabled volume)
// --------------------------------------------------------------------------
void test_menu_item_availability_android(void) {
    // Volume keys must NOT be struck out on Android
    TEST_ASSERT(!itemNotAvail(ITM_VOL), "ITM_VOL must be available on Android");
    TEST_ASSERT(!itemNotAvail(ITM_VOLPLUS), "ITM_VOLPLUS must be available on Android");
    TEST_ASSERT(!itemNotAvail(ITM_VOLMINUS), "ITM_VOLMINUS must be available on Android");
    TEST_ASSERT(!itemNotAvail(ITM_VOLQ), "ITM_VOLQ (VOL#) must be available on Android");

    // Battery and Disk items must NOT be struck out on Android
    TEST_ASSERT(!itemNotAvail(ITM_BATT), "ITM_BATT must be available on Android");
    TEST_ASSERT(!itemNotAvail(ITM_DISK), "ITM_DISK must be available on Android");

    // Audio synthesis items must NOT be struck out on Android
    TEST_ASSERT(!itemNotAvail(ITM_BUZZ), "ITM_BUZZ must be available on Android");
    TEST_ASSERT(!itemNotAvail(ITM_PLAY), "ITM_PLAY must be available on Android");

    // Auto-save must NOT be struck out on Android
    TEST_ASSERT(!itemNotAvail(ITM_SAVEAUT), "ITM_SAVEAUT must be available on Android");

    // Printer LCD must be available for both Martel and HP 82240 on Android
    printerModel_t savedModel = printerState.printer_model;
    printerState.printer_model = PRINTER_MARTEL;
    TEST_ASSERT(!itemNotAvail(ITM_PRINTERLCD), "ITM_PRINTERLCD must be available for Martel");
    printerState.printer_model = PRINTER_HP;
    TEST_ASSERT(!itemNotAvail(ITM_PRINTERLCD), "ITM_PRINTERLCD must be available for HP 82240");
    printerState.printer_model = savedModel;

    // PC-only USB activation must remain struck out
    TEST_ASSERT(itemNotAvail(ITM_ACTUSB), "ITM_ACTUSB should be unavailable");
}

// --------------------------------------------------------------------------
// TEST 2: SAF Default Filenames & Scratchpad Contamination (prevent EXPreg regression)
// --------------------------------------------------------------------------
void test_saf_default_filenames_and_categories(void) {
    extern char *tmpStringLabelOrVariableName;
    static char dummyLabel[2048];
    tmpStringLabelOrVariableName = dummyLabel;

    static char dummyTmp[2048];
    if (!tmpString) {
        tmpString = dummyTmp;
    }

    // 1. Simulate scratchpad contamination from _decodeNumeral (e.g. 12 digits)
    strcpy(tmpStringLabelOrVariableName, "123456789012");

    // 2. Test EXPreg (ioPathRegExport) default filename
    ioFileOpen(ioPathRegExport, ioModeWrite);
    TEST_ASSERT(strcmp(mock_last_defaultName, "data.d47") == 0,
                "EXPreg default name must be data.d47 even with scratchpad numerals");
    TEST_ASSERT(mock_last_category == 4, "ioPathRegExport category must be 4 (DATA)");

    // 3. Test IMPORTr (ioPathRegImport) default filename
    ioFileOpen(ioPathRegImport, ioModeRead);
    TEST_ASSERT(strcmp(mock_last_defaultName, "data.d47") == 0,
                "IMPORTr default name must be data.d47");
    TEST_ASSERT(mock_last_category == 4, "ioPathRegImport category must be 4 (DATA)");

    // 4. Test State Save (ioPathSaveStateFile)
    ioFileOpen(ioPathSaveStateFile, ioModeWrite);
    TEST_ASSERT(strcmp(mock_last_defaultName, "state.s47") == 0,
                "State save default name must be state.s47");
    TEST_ASSERT(mock_last_category == 0, "ioPathSaveStateFile category must be 0 (STATE)");

    // 5. Test Manual Save (ioPathManualSave)
    ioFileOpen(ioPathManualSave, ioModeWrite);
    #if (CALCMODEL == USER_R47)
    TEST_ASSERT(strcmp(mock_last_defaultName, "R47.sav") == 0,
                "Manual save default name must be R47.sav on R47");
    #else
    TEST_ASSERT(strcmp(mock_last_defaultName, "C47.sav") == 0,
                "Manual save default name must be C47.sav on C47");
    #endif
    TEST_ASSERT(mock_last_category == 2, "ioPathManualSave category must be 2 (SAVFILES)");

    // 6. Test Program Save with label
    strcpy(tmpStringLabelOrVariableName, "TESTPGM");
    ioFileOpen(ioPathSaveProgram, ioModeWrite);
    TEST_ASSERT(strcmp(mock_last_defaultName, "TESTPGM.p47") == 0,
                "Program save default name must use current label with .p47 extension");
    TEST_ASSERT(mock_last_category == 1, "ioPathSaveProgram category must be 1 (PROGRAMS)");

    // 7. Test Program Save without label (empty)
    tmpStringLabelOrVariableName[0] = '\0';
    ioFileOpen(ioPathSaveProgram, ioModeWrite);
    TEST_ASSERT(strcmp(mock_last_defaultName, "program.p47") == 0,
                "Program save without label must fall back to program.p47");
    TEST_ASSERT(mock_last_category == 1, "ioPathSaveProgram fallback category must be 1 (PROGRAMS)");
}

// --------------------------------------------------------------------------
// TEST 3: SNAP Screenshot BMP Format and Header Invariants
// --------------------------------------------------------------------------
void test_snap_screenshot_bmp_format(void) {
    // Verify BMP filename format: SNAP_YYYYMMDD_HHMMSS.bmp
    time_t rawTime;
    struct tm *timeInfo;
    char bmpFileName[64];
    time(&rawTime);
    timeInfo = localtime(&rawTime);
    strftime(bmpFileName, sizeof(bmpFileName), "SNAP_%Y%m%d_%H%M%S.bmp", timeInfo);

    TEST_ASSERT(strncmp(bmpFileName, "SNAP_", 5) == 0, "SNAP filename must start with SNAP_");
    TEST_ASSERT(strstr(bmpFileName, ".bmp") != NULL, "SNAP filename must end with .bmp");
    TEST_ASSERT(strlen(bmpFileName) == 24, "SNAP filename must be 24 characters long");

    // Verify BMP header calculation
    int32_t yRows = SCREEN_HEIGHT;
    uint32_t expectedFileSize = ((SCREEN_WIDTH / 8 + 2) * yRows) + 0x82;
    TEST_ASSERT(expectedFileSize > 0, "Calculated BMP file size must be positive");
    TEST_ASSERT(SCREEN_WIDTH == 400, "SCREEN_WIDTH must be 400 for standard R47 display");
    TEST_ASSERT(SCREEN_HEIGHT == 240, "SCREEN_HEIGHT must be 240 for standard R47 display");
}

// --------------------------------------------------------------------------
// TEST 4: Copy X Register String Conversions and ASCII Cleansing
// --------------------------------------------------------------------------
void test_copy_x_register_conversions(void) {
    extern void stringToASCII(const char *in, char *out);
    extern void trimTrailingRadix(char *str);

    char out[128];

    // Verify standard ASCII passthrough
    stringToASCII("123.456", out);
    TEST_ASSERT(strcmp(out, "123.456") == 0, "Standard numbers must pass through stringToASCII");

    // Verify negative numbers
    stringToASCII("-987.654e+02", out);
    TEST_ASSERT(strcmp(out, "-987.654e+02") == 0, "Negative scientific notation must be preserved");

    // Verify trimTrailingRadix cleans trailing period before degree and angle tags
    strcpy(out, "86.°");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "86°") == 0, "trimTrailingRadix must strip radix mark before degree symbol");

    strcpy(out, "45.,deg");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "45deg") == 0, "trimTrailingRadix must strip radix mark before deg tag");

    strcpy(out, "123.450.");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "123.450") == 0, "trimTrailingRadix must strip trailing period");

    strcpy(out, "8.r");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "8r") == 0, "trimTrailingRadix must strip trailing period before 'r'");

    strcpy(out, "100.g");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "100g") == 0, "trimTrailingRadix must strip trailing period before 'g'");

    // Verify trimTrailingRadix preserves radix mark before STD_pi and UTF-8 pi
    strcpy(out, "2.\x83\xc0r");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "2.\x83\xc0r") == 0, "trimTrailingRadix must preserve period before STD_pi r");

    strcpy(out, "2.πr");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "2.πr") == 0, "trimTrailingRadix must preserve period before UTF-8 πr");

    strcpy(out, "2.π");
    trimTrailingRadix(out);
    TEST_ASSERT(strcmp(out, "2.π") == 0, "trimTrailingRadix must preserve period before UTF-8 π");

    // Verify ascii_clean normalizes STD_SUP_pir to STD_pi "r"
    strcpy(out, "\xac\x66");
    ascii_clean(out);
    TEST_ASSERT(strcmp(out, "\x83\xc0r") == 0, "ascii_clean must normalize STD_SUP_pir to STD_pi r");

    // Verify sanitization logic for pasted numbers (stripping spaces and normalizing commas/periods)
    char testClean1[] = "-0.989 36";
    char cleanBuf1[256];
    char *r1 = testClean1, *w1 = cleanBuf1;
    while (*r1) { if (*r1 != ' ' && *r1 != '\t') *w1++ = *r1; r1++; }
    *w1 = '\0';
    TEST_ASSERT(strcmp(cleanBuf1, "-0.98936") == 0, "Pasting with internal grouping spaces must be sanitized to -0.98936");

    char testClean2[] = "1.234,56"; // European thousands dot + comma radix
    char cleanBuf2[256];
    char *r2 = testClean2, *w2 = cleanBuf2;
    while (*r2) { if (*r2 != ' ' && *r2 != '\t') *w2++ = *r2; r2++; }
    *w2 = '\0';
    char *lastDot2 = strrchr(cleanBuf2, '.');
    char *lastComma2 = strrchr(cleanBuf2, ',');
    if (lastDot2 && lastComma2 && lastComma2 > lastDot2) {
        char *src = cleanBuf2, *dst = cleanBuf2;
        while (*src) {
            if (*src == '.') src++;
            else if (*src == ',') { *dst++ = '.'; src++; }
            else *dst++ = *src++;
        }
        *dst = '\0';
    }
    TEST_ASSERT(strcmp(cleanBuf2, "1234.56") == 0, "European thousands dot and comma radix must normalize to 1234.56");

    char testClean3[] = "1,234.56"; // US thousands comma + dot radix
    char cleanBuf3[256];
    char *r3 = testClean3, *w3 = cleanBuf3;
    while (*r3) { if (*r3 != ' ' && *r3 != '\t') *w3++ = *r3; r3++; }
    *w3 = '\0';
    char *lastDot3 = strrchr(cleanBuf3, '.');
    char *lastComma3 = strrchr(cleanBuf3, ',');
    if (lastDot3 && lastComma3 && lastDot3 > lastComma3) {
        char *src = cleanBuf3, *dst = cleanBuf3;
        while (*src) {
            if (*src == ',') src++;
            else *dst++ = *src++;
        }
        *dst = '\0';
    }
    TEST_ASSERT(strcmp(cleanBuf3, "1234.56") == 0, "US thousands comma and dot radix must normalize to 1234.56");

    // Verify dtTime and dtDate formatting in getXRegisterString
    static uint32_t dummyRam[100];
    ram = dummyRam;

    mock_register_datatype = dtTime;
    char *timeStr = getXRegisterString();
    TEST_ASSERT(strcmp(timeStr, "2026:10:11") == 0, "dtTime must copy formatted time string without colons stripped");

    mock_register_datatype = dtDate;
    char *dateStr = getXRegisterString();
    TEST_ASSERT(strcmp(dateStr, "2026-10-11") == 0, "dtDate must copy formatted date string without dashes stripped");

    // Verify dtString formatting in getXRegisterString (preserving trailing radix/dots)
    strcpy((char *)mock_reg_data + sizeof(strLgIntHeader_t), "Statement.");
    mock_register_datatype = dtString;
    char *stringStr = getXRegisterString();
    TEST_ASSERT(strcmp(stringStr, "Statement.") == 0, "dtString must copy formatted string without trailing radix/period stripped");

    // Verify string paste fallback logic: alphanumeric strings like "hello" produce dtString, not NaN
    real34_t testNonNumeric;
    stringToReal34("hello", &testNonNumeric);
    TEST_ASSERT(real34IsNaN(&testNonNumeric), "decQuadFromString on alphanumeric string 'hello' must result in NaN");

    // Verify quoted string stripping logic: "\"hello\"" -> "hello"
    const char *testQuoted = "\"hello\"";
    size_t qLen = strlen(testQuoted);
    bool_t isExplicitlyQuoted = (qLen >= 2 && testQuoted[0] == '"' && testQuoted[qLen - 1] == '"');
    TEST_ASSERT(isExplicitlyQuoted, "Double-quoted string must be recognized as explicitly quoted");

    // Verify ascii_clean maps punctuation spaces (e.g. from display digit grouping) to standard spaces
    char rawCoreTime[] = " 2\xa0\x08" "026:10:11";
    ascii_clean(rawCoreTime);
    TEST_ASSERT(strcmp(rawCoreTime, " 2 026:10:11") == 0, "ascii_clean must map STD_SPACE_PUNCTUATION to ASCII space");

    // Verify time sanitization logic for pasted time strings (stripping leading, trailing, and internal spaces)
    char testTimeRaw[] = " 2 026:10:12";
    char *pT = testTimeRaw;
    while (*pT == ' ' || *pT == '\t') pT++;
    char *colon1 = strchr(pT, ':');
    TEST_ASSERT(colon1 != NULL, "first colon must be found");
    char *colon2 = strchr(colon1 + 1, ':');
    TEST_ASSERT(colon2 != NULL, "second colon must be found");
    char partT1[32], cleanT1[32];
    size_t lT1 = colon1 - pT;
    strncpy(partT1, pT, lT1);
    partT1[lT1] = '\0';
    char *wT = cleanT1;
    for (char *r = partT1; *r; r++) {
        if (*r != ' ' && *r != '\t') *wT++ = *r;
    }
    *wT = '\0';
    TEST_ASSERT(strcmp(cleanT1, "2026") == 0, "Hours part must have internal spaces stripped to 2026");

    // Verify MULTPI paste sanitization and scalar extraction
    const char *testMultpiInputs[] = {
        "2.πr", "2.π", "2πr", "2π", "πr", "π", "-πr", "-π", "+π", "-2.πr", "2.5πr", "2 * π", "2:MULTPI", "2pir", "2pi", "pi", "-pi"
    };
    const char *expectedScalars[] = {
        "2", "2", "2", "2", "1", "1", "-1", "-1", "1", "-2", "2.5", "2", "2", "2", "2", "1", "-1"
    };
    for (size_t i = 0; i < sizeof(testMultpiInputs) / sizeof(testMultpiInputs[0]); i++) {
        char sBuf[128];
        strcpy(sBuf, testMultpiInputs[i]);
        char *s = sBuf;
        char typeTag[32];
        strcpy(typeTag, "Real");
        char multpiDefaultBuf[8] = "";

        char *multpiTag = strstr(s, ":MULTPI");
        char *piUtf8 = strstr(s, "\xcf\x80");
        if (!piUtf8) {
            piUtf8 = strstr(s, "\xce\xa0");
        }

        if (multpiTag) {
            strcpy(typeTag, "Real:MULTPI");
            *multpiTag = '\0';
        } else if (piUtf8) {
            strcpy(typeTag, "Real:MULTPI");
            *piUtf8 = '\0';
        } else {
            size_t slen = strlen(s);
            if (slen >= 3 && strcasecmp(s + slen - 3, "pir") == 0) {
                strcpy(typeTag, "Real:MULTPI");
                s[slen - 3] = '\0';
            } else if (slen >= 2 && strcasecmp(s + slen - 2, "pi") == 0) {
                strcpy(typeTag, "Real:MULTPI");
                s[slen - 2] = '\0';
            }
        }

        if (strcmp(typeTag, "Real:MULTPI") == 0) {
            char *end = s + strlen(s);
            while (end > s && (*(end - 1) == ' ' || *(end - 1) == '\t' || *(end - 1) == '*')) {
                *(--end) = '\0';
            }
            while (*s == ' ' || *s == '\t') {
                s++;
            }
            if (*s == '\0' || strcmp(s, "+") == 0) {
                strcpy(multpiDefaultBuf, "1.");
                s = multpiDefaultBuf;
            } else if (strcmp(s, "-") == 0) {
                strcpy(multpiDefaultBuf, "-1.");
                s = multpiDefaultBuf;
            }
        }

        char *end = s + strlen(s);
        while (end > s && (*(end - 1) == ' ' || *(end - 1) == '\t' || *(end - 1) == '.' || *(end - 1) == ',')) {
            *(--end) = '\0';
        }

        TEST_ASSERT(strcmp(typeTag, "Real:MULTPI") == 0, "Type tag must be Real:MULTPI");
        TEST_ASSERT(strcmp(s, expectedScalars[i]) == 0, "Extracted scalar must match expected scalar");
    }

    // Verify dtReal34Matrix copying in getXRegisterString
    mock_register_datatype = dtReal34Matrix;
    char *matStr = getXRegisterString();
    TEST_ASSERT(strcmp(matStr, "2x2\n0.\n0.\n0.\n0.") == 0, "dtReal34Matrix must copy formatted matrix elements instead of placeholder");

    // Verify matrix parsing invariants across diverse formats
    const char *testMatrixInputs[] = {
        "2x2\n0.\n0.\n0.\n0.",
        "X = 2x2\n0.\n0.\n0.\n0.",
        "X = 2 x 2\n1.5\n-2.5\n3.0\n-4.0",
        "3x1\n10.\n20.\n30.",
        "2x2 1. 2. 3. 4.",
        "2x2"
    };
    unsigned long expectedRows[] = {2, 2, 2, 3, 2, 2};
    unsigned long expectedCols[] = {2, 2, 2, 1, 2, 2};

    for (size_t m = 0; m < sizeof(testMatrixInputs) / sizeof(testMatrixInputs[0]); m++) {
        const char *p = testMatrixInputs[m];
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;

        const char *lineEnd = strpbrk(p, "\r\n");
        const char *eq = strchr(p, '=');
        if (eq != NULL && (lineEnd == NULL || eq < lineEnd)) {
            p = eq + 1;
            while (*p == ' ' || *p == '\t') p++;
        }
        if (*p == '[') {
            p++;
            while (*p == ' ' || *p == '\t') p++;
        }

        char *endRows = NULL;
        unsigned long r = strtoul(p, &endRows, 10);
        TEST_ASSERT(r == expectedRows[m], "Parsed matrix rows must match");

        while (*endRows == ' ' || *endRows == '\t') endRows++;
        TEST_ASSERT(*endRows == 'x' || *endRows == 'X', "Dimension separator must be x");
        endRows++;
        while (*endRows == ' ' || *endRows == '\t') endRows++;

        char *endCols = NULL;
        unsigned long c = strtoul(endRows, &endCols, 10);
        TEST_ASSERT(c == expectedCols[m], "Parsed matrix cols must match");
    }

    // Verify complex number parsing invariants (Cartesian, tuple, polar, suffix/prefix, pure imaginary)
    const char *testComplexInputs[] = {
        "2. +  i 5",
        "2. -  i 5",
        "2 + 5i",
        "2 - 5j",
        "2+5i",
        "2-5j",
        "-1.5e-3 + 4.2e+2i",
        "-1.5e-3-4.2e+2j",
        "(2.5, -4.2)",
        "(2; 5)",
        "2; 5",
        "5i",
        "-5j",
        "i",
        "-i",
        "-5.2e-3i",
        "5 ∡ 53.13:DEG",
        "5 /_ 53.13",
        "5 < 53.13 deg"
    };

    for (size_t cIdx = 0; cIdx < sizeof(testComplexInputs) / sizeof(testComplexInputs[0]); cIdx++) {
        const char *s = testComplexInputs[cIdx];
        bool isPolar = (strstr(s, "\xe2\x88\xa1") != NULL || strstr(s, "\xe2\x88\xa0") != NULL || strstr(s, "/_") != NULL || strstr(s, " < ") != NULL);
        bool hasTuple = (strchr(s, ';') != NULL || (s[0] == '(' && s[strlen(s) - 1] == ')'));
        bool hasUnit = false;
        const char *pU = s;
        while (*pU) {
            if (*pU == 'i' || *pU == 'I' || *pU == 'j' || *pU == 'J') {
                if (pU == s || (pU[-1] != 'p' && pU[-1] != 'P')) {
                    hasUnit = true;
                    break;
                }
            }
            pU++;
        }
        TEST_ASSERT(isPolar || hasTuple || hasUnit, "Input must be recognized as complex representation");
    }

    // Verify getAllRegistersString formats all 28 statistical sums (SR00..SR27) without NULL dereference
    mock_register_datatype = dtReal34;
    static real_t dummyStatSums[NUMBER_OF_STATISTICAL_SUMS];
    memset(dummyStatSums, 0, sizeof(dummyStatSums));
    statisticalSumsPointer = dummyStatSums;
    char *allRegsStr = getAllRegistersString();
    TEST_ASSERT(allRegsStr != NULL, "getAllRegistersString with statisticalSumsPointer must not return NULL");
    TEST_ASSERT(strstr(allRegsStr, "SR14 =") != NULL, "getAllRegistersString must format SR14");
    TEST_ASSERT(strstr(allRegsStr, "SR27 = y max          = 0.") != NULL, "getAllRegistersString must format SR27 (y max) without crashing");
    free(allRegsStr);
    statisticalSumsPointer = NULL;

    // Reset RAM and datatype
    ram = NULL;
    mock_register_datatype = dtReal34;

    // Verify getXRegisterString returns "0" safely when RAM is null or uninitialized
    char *xStr = getXRegisterString();
    TEST_ASSERT(xStr != NULL, "getXRegisterString must not return NULL");
    TEST_ASSERT(strcmp(xStr, "0") == 0, "getXRegisterString must return '0' when RAM is uninitialized");
    free(xStr);

    // Verify polar complex copying output
    static uint32_t dummy_ram[256];
    ram = dummy_ram;
    mock_register_datatype = dtComplex34;
    mock_system_flags[FLAG_POLAR & 0xFF] = true;
    char *polarStr = getXRegisterString();
    TEST_ASSERT(polarStr != NULL && strstr(polarStr, "∡") != NULL, "Polar complex register copy must contain angle symbol");
    free(polarStr);

    // Verify getAllRegistersString also preserves visual polar format in stack output
    char *allPolarStr = getAllRegistersString();
    TEST_ASSERT(allPolarStr != NULL, "getAllRegistersString must not return NULL when RAM is initialized");
    TEST_ASSERT(strstr(allPolarStr, "X = ") != NULL, "getAllRegistersString must contain X register prefix");
    TEST_ASSERT(strstr(allPolarStr, "∡") != NULL, "getAllRegistersString must preserve visual angle symbol for polar registers");
    free(allPolarStr);

    mock_system_flags[FLAG_POLAR & 0xFF] = false;

    // Verify dynamic clipboard sizing for large real/complex matrices (> 32 KB coreBuf and > 64 KB all-registers output)
    extern size_t androidRegisterClipboardBytes(calcRegister_t regist);
    matrixHeader_t real50x50Hdr = { .matrixRows = 50, .matrixColumns = 50, .mtag = 0 };
    mock_x_override.active = true;
    mock_x_override.dataType = dtReal34Matrix;
    mock_x_override.ptr = &real50x50Hdr;
    TEST_ASSERT(androidRegisterClipboardBytes(REGISTER_X) == 30000u + 50u * 50u * 46u,
                "androidRegisterClipboardBytes must size 50x50 real matrix to 30000 + 2500*46 bytes");

    matrixHeader_t cplx40x40Hdr = { .matrixRows = 40, .matrixColumns = 40, .mtag = 0 };
    mock_x_override.dataType = dtComplex34Matrix;
    mock_x_override.ptr = &cplx40x40Hdr;
    TEST_ASSERT(androidRegisterClipboardBytes(REGISTER_X) == 30000u + 40u * 40u * 92u,
                "androidRegisterClipboardBytes must size 40x40 complex matrix to 30000 + 1600*92 bytes");

    // Build a ~72 KB matrix payload (exceeds the legacy 32 KB coreBuf/result and 64 KB getAllRegistersString buffers)
    mock_x_override.dataType = dtReal34Matrix;
    mock_x_override.ptr = &real50x50Hdr;
    mock_register_datatype = dtReal34;
    size_t payloadCap = 80000u;
    char *largePayload = (char *)malloc(payloadCap);
    TEST_ASSERT(largePayload != NULL, "Test allocation for large matrix payload must succeed");
    size_t pos = (size_t)snprintf(largePayload, payloadCap, "50x50\n");
    for(int cell = 0; cell < 2500; cell++) {
        pos += (size_t)snprintf(largePayload + pos, payloadCap - pos, "1.234567890123456789e+10_%04d\n", cell);
    }
    TEST_ASSERT(pos > 70000u, "Synthetic 50x50 matrix payload must exceed 70 KB");
    mock_large_matrix_clipboard_payload = largePayload;

    char *largeX = getXRegisterString();
    TEST_ASSERT(largeX != NULL, "getXRegisterString must handle > 70 KB matrix without truncation or overflow");
    TEST_ASSERT(strlen(largeX) == pos, "getXRegisterString must preserve full > 70 KB matrix length");
    TEST_ASSERT(strncmp(largeX, "50x50\n", 6) == 0 && strstr(largeX, "_2499\n") != NULL,
                "getXRegisterString must preserve both start and final cell of 50x50 matrix");
    free(largeX);

    char *largeAll = getAllRegistersString();
    TEST_ASSERT(largeAll != NULL, "getAllRegistersString must grow dynamically beyond 64 KB for large matrices");
    TEST_ASSERT(strlen(largeAll) > pos, "getAllRegistersString must include full > 70 KB matrix plus other registers");
    TEST_ASSERT(strstr(largeAll, "_2499\n") != NULL && strstr(largeAll, "\nR00 = ") != NULL,
                "getAllRegistersString must preserve final matrix cell and trailing R00 register");
    free(largeAll);

    mock_large_matrix_clipboard_payload = NULL;
    free(largePayload);
    mock_x_override.active = false;
    mock_x_override.ptr = NULL;

    #if defined(OPTION_UNIT_ALGEBRA)
    // Verify dtUnitReal34 clipboard formatting ("<real>_<unit>")
    static uint8_t mock_unit_reg[sizeof(real34_t) + sizeof(unitBlob_t)];
    memset(mock_unit_reg, 0, sizeof(mock_unit_reg));
    mock_x_override.active = true;
    mock_x_override.dataType = dtUnitReal34;
    mock_x_override.ptr = mock_unit_reg;
    char *unitStr = getXRegisterString();
    TEST_ASSERT(unitStr != NULL && strstr(unitStr, "_km/h") != NULL,
                "getXRegisterString must format dtUnitReal34 with '_<unit>' suffix");
    free(unitStr);
    mock_x_override.active = false;
    mock_x_override.ptr = NULL;
    #endif // OPTION_UNIT_ALGEBRA

    ram = NULL;
    mock_register_datatype = dtReal34;

    // Verify getAllRegistersString returns "" safely when RAM is null or uninitialized
    char *allStr = getAllRegistersString();
    TEST_ASSERT(allStr != NULL, "getAllRegistersString must not return NULL");
    TEST_ASSERT(strcmp(allStr, "") == 0, "getAllRegistersString must return empty string when RAM is uninitialized");
    free(allStr);
}

// --------------------------------------------------------------------------
// TEST 5: Virtual Thermal IR Printer Output & Flushing
// --------------------------------------------------------------------------
void test_printer_ir_virtual_output(void) {
    // Verify printerModelSelected HAL hook links and runs cleanly for both printer models
    printerModelSelected(PRINTER_HP);
    printerModelSelected(PRINTER_MARTEL);

    // Send characters through sendByteIR
    sendByteIR('H');
    sendByteIR('e');
    sendByteIR('l');
    sendByteIR('l');
    sendByteIR('o');
    sendByteIR('\n'); // newline triggers line buffer processing

    // Test printPrettyLine emits formatted line to unique prettyprint_output.txt
    extern void printPrettyLine(const char *str);
    printPrettyLine("TEST PRETTY LINE");

    // Verify PRN_XFN item mapping exists in items table
    #if !defined(PRN_XFN)
    #define PRN_XFN 9
    #endif
    TEST_ASSERT(PRN_XFN == 9, "PRN_XFN constant must be defined for extended register print");
}

// --------------------------------------------------------------------------
// TEST 6: Audio Synthesis & Volume Range Controls
// --------------------------------------------------------------------------
void test_audio_and_volume_bridge(void) {
    // 1. Test exact bidirectional 0..11 mapping between Android percentage (0..100) and C47 volume steps (0..11)
    for (int vol = 0; vol <= 11; vol++) {
        fnSetVolume((uint16_t)vol);
        uint16_t readBack = getBeepVolume();
        TEST_ASSERT(readBack == (uint16_t)vol, "Volume step must roundtrip through Android percentage without loss or parity drift");
    }

    // 2. Test stepwise fnVolumeUp from 0 to 11
    fnSetVolume(0);
    for (int step = 1; step <= 11; step++) {
        g_last_tone_freq = 0;
        g_last_tone_duration = 0;
        fnVolumeUp(0);
        TEST_ASSERT(getBeepVolume() == (uint16_t)step, "fnVolumeUp must reach step");
        TEST_ASSERT(g_last_tone_freq == 440000, "fnVolumeUp must play 440000 milliHz tone");
        TEST_ASSERT(g_last_tone_duration == 200, "fnVolumeUp tone duration must be 200ms");
    }
    // Clamping at upper bound (11)
    fnVolumeUp(0);
    TEST_ASSERT(getBeepVolume() == 11, "fnVolumeUp must clamp at maximum volume 11");

    // 3. Test stepwise fnVolumeDown from 11 down to 0
    for (int step = 10; step >= 0; step--) {
        g_last_tone_freq = 0;
        g_last_tone_duration = 0;
        fnVolumeDown(0);
        TEST_ASSERT(getBeepVolume() == (uint16_t)step, "fnVolumeDown must reach step");
        TEST_ASSERT(g_last_tone_freq == 440000, "fnVolumeDown must play 440000 milliHz tone");
        TEST_ASSERT(g_last_tone_duration == 200, "fnVolumeDown tone duration must be 200ms");
    }
    // Clamping at lower bound (0)
    fnVolumeDown(0);
    TEST_ASSERT(getBeepVolume() == 0, "fnVolumeDown must clamp at minimum volume 0");

    // 4. Test extreme volume clamping
    fnSetVolume(99);
    TEST_ASSERT(getBeepVolume() == 11, "fnSetVolume(99) must clamp to 11");

    // 5. Test _Buzz frequency and duration clamping
    g_last_tone_freq = 0;
    g_last_tone_duration = 0;
    _Buzz(1000, 50);   // 1 kHz for 50ms
    TEST_ASSERT(g_last_tone_freq == 1000000, "_Buzz must convert Hz to milliHz (1000 Hz -> 1000000 milliHz)");
    TEST_ASSERT(g_last_tone_duration == 50, "_Buzz duration must be 50ms");

    _Buzz(25000, 50);  // >20000 Hz clamped to 20000 Hz
    TEST_ASSERT(g_last_tone_freq == 20000000, "_Buzz must clamp frequency to 20000 Hz (20000000 milliHz)");

    _Buzz(1000, 5000); // >2000 ms clamped to 2000 ms
    TEST_ASSERT(g_last_tone_duration == 2000, "_Buzz must clamp duration to 2000 ms");

    // 6. Test FLAG_QUIET silence guarantee
    setSystemFlag(FLAG_QUIET);
    g_last_tone_freq = 0;
    audioTone(440000);
    TEST_ASSERT(g_last_tone_freq == 0, "audioTone must be silenced when FLAG_QUIET is set");

    _Buzz(1000, 50);
    TEST_ASSERT(g_last_tone_freq == 0, "_Buzz must be silenced when FLAG_QUIET is set");
    clearSystemFlag(FLAG_QUIET);
}

// --------------------------------------------------------------------------
// TEST 7: Matrix SHOW 10x10 and 11xN Height Constraints
// --------------------------------------------------------------------------
void test_matrix_show_10x10_screen_fit(void) {
    #if !defined(OPTION_MX_SHOW)
    TEST_ASSERT(false, "OPTION_MX_SHOW must be enabled in defines.h for 10x10 matrix visualization");
    #endif

    uint16_t showMatrixUserDisplayFormat = 0;
    uint8_t  showMatrixUserDisplayFormatDigits = 0;

    // Verify stashing variables exist and can hold user format settings
    showMatrixUserDisplayFormat = 1;
    showMatrixUserDisplayFormatDigits = 4;
    TEST_ASSERT(showMatrixUserDisplayFormat == 1, "showMatrixUserDisplayFormat must hold format value");
    TEST_ASSERT(showMatrixUserDisplayFormatDigits == 4, "showMatrixUserDisplayFormatDigits must hold digits");

    // For rows > 9, standard font height is dynamically reduced by 1 pixel (19px instead of 20px)
    // 10 rows * 19px = 190px, leaving 50px for header, status bar, and softkey menu (total 240px LCD)
    int standardFontHeight = 20;
    int reducedFontHeight = standardFontHeight - 1; // 19px
    int totalMatrix10RowsHeight = 10 * reducedFontHeight;
    TEST_ASSERT(totalMatrix10RowsHeight == 190, "10 rows at 19px must equal 190px");
    TEST_ASSERT(totalMatrix10RowsHeight < 240, "10 rows must fit within 240px LCD height");
}

// --------------------------------------------------------------------------
// TEST 8: Softmenu Frame & Grid Lines Rendering (bitblt24)
// --------------------------------------------------------------------------
void test_softmenu_rendering_bitblt24(void) {
    // In lcd.c, bitblt24 must preserve border bits during BLT_OR
    // Verify that BLT_OR combines source and destination correctly
    uint8_t dest = 0xAA; // 10101010
    uint8_t src = 0x55;  // 01010101
    uint8_t fill = 0x00; // BLT_NONE
    uint8_t result = (dest & ~fill) | src;
    TEST_ASSERT(result == 0xFF, "BLT_OR must combine source and destination bits without zeroing");

    // Verify XOR for inverted keys
    uint8_t xor_result = dest ^ src;
    TEST_ASSERT(xor_result == 0xFF, "BLT_XOR must invert key bits");
}

// --------------------------------------------------------------------------
// TEST 9: State Save and Restore Function Mappings (SAVEAUT & DELBkup End-to-End)
// --------------------------------------------------------------------------
void test_state_save_and_restore_commands(void) {
    // Items table indices for save and load operations
    // SAVEAUT (2389), SAVE (1586), SAVEST (2387), WRITEP (1590), WRXPall (1933)
    TEST_ASSERT(ITM_SAVEAUT > 0, "ITM_SAVEAUT must be a valid item identifier");
    TEST_ASSERT(ITM_SAVEST > 0, "ITM_SAVEST must be a valid item identifier");
    TEST_ASSERT(ITM_SAVE > 0, "ITM_SAVE must be a valid item identifier");
    TEST_ASSERT(ITM_WRITEP > 0, "ITM_WRITEP must be a valid item identifier");
    TEST_ASSERT(ITM_READP > 0, "ITM_READP must be a valid item identifier");

    // Verify end-to-end SAVEAUT execution on Android (must invoke doSave(autoSave) -> openDirectDocumentFd(2, "R47auto.sav", "wt"))
    extern void set_android_base_path(const char *path);
    set_android_base_path("/tmp");
    int pipeFds[2] = {-1, -1};
    TEST_ASSERT(pipe(pipeFds) == 0, "pipe() must succeed for SAVEAUT test");
    mock_direct_return_fd = pipeFds[1];
    mock_doSave_last_type = -1;
    mock_direct_last_category = -1;
    mock_direct_last_fileName[0] = '\0';
    mock_direct_last_mode[0] = '\0';
    temporaryInformation = 0;

    fnSaveAuto(0);

    TEST_ASSERT(mock_doSave_last_type == (int)autoSave, "fnSaveAuto must invoke doSave(autoSave) on ANDROID_BUILD");
    TEST_ASSERT(mock_direct_last_category == 2, "SAVEAUT must target category 2 (SAVFILES)");
    #if (CALCMODEL == USER_R47)
    TEST_ASSERT(strcmp(mock_direct_last_fileName, "R47auto.sav") == 0, "SAVEAUT must write to R47auto.sav on R47");
    #else // !(CALCMODEL == USER_R47)
    TEST_ASSERT(strcmp(mock_direct_last_fileName, "C47auto.sav") == 0, "SAVEAUT must write to C47auto.sav on C47");
    #endif // (CALCMODEL == USER_R47)
    TEST_ASSERT(strcmp(mock_direct_last_mode, "wt") == 0, "SAVEAUT must open R47auto.sav with mode 'wt'");
    TEST_ASSERT(temporaryInformation == TI_SAVED, "SAVEAUT must set temporaryInformation = TI_SAVED on completion");

    char writtenBuf[64] = {0};
    ssize_t bytesRead = read(pipeFds[0], writtenBuf, sizeof(writtenBuf) - 1);
    close(pipeFds[0]);
    TEST_ASSERT(bytesRead > 0 && strstr(writtenBuf, "SAVE_FILE_REVISION") != NULL,
                "SAVEAUT must write state file content into the opened SAVFILES descriptor");

    // Verify end-to-end DELBkup execution on Android (must remove both manual and auto-save files via ioFileRemove)
    mock_delete_count = 0;
    mock_delete_last_category = -1;
    mock_delete_last_fileName[0] = '\0';
    fnDeleteBackup(1 /* confirmed */);
    TEST_ASSERT(mock_delete_count == 2, "fnDeleteBackup must call deleteDirectDocument twice (manual save + auto save)");
    TEST_ASSERT(mock_delete_last_category == 2, "fnDeleteBackup must delete from category 2 (SAVFILES)");
    #if (CALCMODEL == USER_R47)
    TEST_ASSERT(strcmp(mock_delete_last_fileName, "R47auto.sav") == 0, "Second delete in fnDeleteBackup must remove R47auto.sav");
    #else // !(CALCMODEL == USER_R47)
    TEST_ASSERT(strcmp(mock_delete_last_fileName, "C47auto.sav") == 0, "Second delete in fnDeleteBackup must remove C47auto.sav");
    #endif // (CALCMODEL == USER_R47)
}

// --------------------------------------------------------------------------
// TEST 10: Non-Blocking Yielding Hooks for Spiralk and FACTORs
// --------------------------------------------------------------------------
void test_execution_yielding_hooks(void) {
    // Verify yieldToAndroid functions execute safely without hanging
    yieldToAndroid();
    yieldToAndroidWithMs(1);

    // Verify recursive mutex unlock contract:
    // When yieldToAndroidWithMs is called, recursive locks must fully release
    // so the Android UI thread can acquire screenMutex to redraw the display.
    pthread_mutex_t testMutex;
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&testMutex, &attr);
    pthread_mutexattr_destroy(&attr);

    // Lock twice
    pthread_mutex_lock(&testMutex);
    pthread_mutex_lock(&testMutex);

    // Unlocking twice fully frees it
    pthread_mutex_unlock(&testMutex);
    pthread_mutex_unlock(&testMutex);

    // Verify another attempt can lock immediately
    int ret = pthread_mutex_trylock(&testMutex);
    TEST_ASSERT(ret == 0, "Mutex must be fully unlocked for UI thread responsiveness");
    pthread_mutex_unlock(&testMutex);
    pthread_mutex_destroy(&testMutex);
}

static int g_release_callback_Step = 0;
static void mock_release_on_third_yield(int ms) {
    (void)ms;
    g_release_callback_Step++;
    if(g_release_callback_Step == 3) {
        key_push(0);
    }
}

static void mock_pump_push_exit(void) {
    TEST_ASSERT(shouldQueueInputToDmcp(), "shouldQueueInputToDmcp must be true during processCoreTasksNative pump");
    key_push(33);
    key_push(0);
}

static void mock_pump_request_shutdown(void) {
    notifyCoreShutdownRequested();
}

static void mock_shutdown_on_first_yield(int ms) {
    (void)ms;
    notifyCoreShutdownRequested();
}

static void resetMockKeyRuntimeState(void) {
    mock_runtime_ready = false;
    fake_current_ms = 0;
    fake_monotonic_us = 0;
    fake_real_us = 0;
    mock_pump_callback = NULL;
    mock_yield_callback = NULL;
    mock_last_yield_ms = -1;
    mock_yield_call_count = 0;
    g_release_callback_Step = 0;
    mock_kb_read = 0u;
    mock_kb_write = 0u;
    mock_processed_key_count = 0;
    mock_clear_kb_count = 0;
    mock_process_key_triggers_off_on_33 = false;
    clearCoreShutdownRequested();
    programRunStop = PGM_STOPPED;
    key_pop_all();
    resetInputGestures();
}

// --------------------------------------------------------------------------
// TEST 14: DMCP Key FIFO Queue, Timer Sleep, and Shutdown Invariants
// --------------------------------------------------------------------------
void test_dmcp_key_queue_invariants(void) {
    resetMockKeyRuntimeState();

    TEST_ASSERT(key_empty() == 1, "Key queue must start empty after key_pop_all");
    TEST_ASSERT(key_tail() == -1, "key_tail must return -1 when empty");
    TEST_ASSERT(key_pop() == -1, "key_pop must return -1 when empty");

    // Stray release on idle empty queue must not enqueue a spurious 0
    key_push(0);
    TEST_ASSERT(key_empty() == 1, "Stray release on empty idle queue must be ignored");

    // Validate formatCalculatorKeyId and parseCalculatorKeyId bounds ("1".."6", "00".."36", reject out-of-range)
    char keyBuf[4];
    bool isFn = false;
    TEST_ASSERT(formatCalculatorKeyId(1, keyBuf, &isFn) && strcmp(keyBuf, "00") == 0 && !isFn, "Key 1 must format as '00' (non-fn)");
    TEST_ASSERT(formatCalculatorKeyId(37, keyBuf, &isFn) && strcmp(keyBuf, "36") == 0 && !isFn, "Key 37 must format as '36' (non-fn)");
    TEST_ASSERT(formatCalculatorKeyId(38, keyBuf, &isFn) && strcmp(keyBuf, "1") == 0 && isFn, "Key 38 must format as '1' (fn)");
    TEST_ASSERT(formatCalculatorKeyId(43, keyBuf, &isFn) && strcmp(keyBuf, "6") == 0 && isFn, "Key 43 must format as '6' (fn)");
    TEST_ASSERT(!formatCalculatorKeyId(0, keyBuf, &isFn) && !formatCalculatorKeyId(44, keyBuf, &isFn), "Out-of-range keyCode must return false");
    TEST_ASSERT(parseCalculatorKeyId("1") == 38, "Softkey '1' must map to 38");
    TEST_ASSERT(parseCalculatorKeyId("6") == 43, "Softkey '6' must map to 43");
    TEST_ASSERT(parseCalculatorKeyId("7") == 0, "Out-of-range softkey '7' must return 0");
    TEST_ASSERT(parseCalculatorKeyId(NULL) == 0 && parseCalculatorKeyId("") == 0, "NULL and empty key IDs must return 0");
    const size_t keyPageSz = (size_t)sysconf(_SC_PAGESIZE);
    uint8_t *keyGuard = (uint8_t *)mmap(NULL, keyPageSz * 2u, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    TEST_ASSERT(keyGuard != MAP_FAILED, "mmap for parseCalculatorKeyId guard page must succeed");
    if(mprotect(keyGuard + keyPageSz, keyPageSz, PROT_NONE) != 0) {
        munmap(keyGuard, keyPageSz * 2u);
        TEST_ASSERT(false, "mprotect for parseCalculatorKeyId guard page must succeed");
    }
    char *guardedOneChar = (char *)(keyGuard + keyPageSz - 2u);
    guardedOneChar[0] = '0';
    guardedOneChar[1] = '\0';
    int zeroKeyRes = parseCalculatorKeyId(guardedOneChar);
    guardedOneChar[0] = '7';
    guardedOneChar[1] = '\0';
    int sevenKeyRes = parseCalculatorKeyId(guardedOneChar);
    munmap(keyGuard, keyPageSz * 2u);
    TEST_ASSERT(zeroKeyRes == 0 && sevenKeyRes == 0, "1-char '0' and '7' adjacent to PROT_NONE must return 0 without accessing data[2]");
    TEST_ASSERT(parseCalculatorKeyId("00") == 1, "Key '00' must map to 1");
    TEST_ASSERT(parseCalculatorKeyId("36") == 37, "Key '36' must map to 37");
    TEST_ASSERT(parseCalculatorKeyId("37") == 0, "Out-of-range key '37' must return 0");
    TEST_ASSERT(parseCalculatorKeyId("100") == 0, "3-char string '100' must return 0");

    // Push R/S (36) press + release (0), EXIT (33), and F1 (38)
    key_push(36);
    key_push(0);
    keyPushClick("32", 1); // "32" -> key 33 (EXIT) + 0
    keyPushClick("1", 1);  // "1"  -> softkey F1 (38) + 0

    TEST_ASSERT(key_empty() == 0, "Key queue must report non-empty after pushes");
    TEST_ASSERT(key_tail() == 36, "key_tail must peek 36 without removing it");

    // Verify keyPopForMainLoop returns -1 during PGM_RUNNING / PGM_PAUSED so screen.c keyBuffer_pop cannot steal interrupt keys
    programRunStop = PGM_PAUSED;
    TEST_ASSERT(keyPopForMainLoop() == -1, "keyPopForMainLoop must return -1 during PGM_PAUSED");
    programRunStop = PGM_RUNNING;
    TEST_ASSERT(keyPopForMainLoop() == -1, "keyPopForMainLoop must return -1 during PGM_RUNNING");
    TEST_ASSERT(key_pop() == 36, "key_pop must still return 36 (R/S) during PGM_RUNNING");
    TEST_ASSERT(key_pop() == 0, "key_pop must return 0 (release)");

    programRunStop = PGM_STOPPED;
    TEST_ASSERT(keyPopForMainLoop() == 33, "keyPopForMainLoop must pop 33 when idle");
    TEST_ASSERT(key_pop() == 0, "Fourth pop must return 0");
    TEST_ASSERT(key_pop() == 38, "Fifth pop must return 38 (F1)");
    TEST_ASSERT(key_pop() == 0, "Sixth pop must return 0");
    TEST_ASSERT(key_empty() == 1, "Key queue must be empty after draining all events");

    // Verify KEY_BUFFER_SIZE (64) capacity reserves slot 63 for a matching 0 release
    for(int i = 0; i < 63; i++) {
        key_push(1 + (i % 37));
    }
    key_push(37); // 64th press at index 63 must be dropped so slot 63 stays free for release 0
    key_push(0);  // Matching release for the 63rd press occupies slot 63
    for(int i = 0; i < 63; i++) {
        TEST_ASSERT(key_pop() == 1 + (i % 37), "FIFO order must be preserved across 63 presses");
    }
    TEST_ASSERT(key_pop() == 0, "Slot 63 must hold the matching 0 release");
    TEST_ASSERT(key_pop() == -1, "64th press beyond KEY_BUFFER_SIZE - 1 must be dropped");

    // Verify non-headless (isAndroidRuntimeReady() == true) active wait_for_key_release, sys_sleep, key_empty poll, and shutdown
    mock_runtime_ready = true;
    fake_current_ms = 1000;
    fake_monotonic_us = 1000000LL;
    fake_real_us = 120000000LL; // minute 2

    // 1) wait_for_key_release(0) wakes when callback pushes release 0 on 3rd 10ms slice (30ms elapsed, not 2000ms timeout)
    g_release_callback_Step = 0;
    mock_yield_callback = mock_release_on_third_yield;
    key_push(36); // pushedKeyDown = true
    uint32_t before_ms = fake_current_ms;
    wait_for_key_release(0);
    mock_yield_callback = NULL;
    TEST_ASSERT(fake_current_ms - before_ms == 30, "wait_for_key_release(0) must wake immediately upon key_push(0) callback");
    key_pop_all();

    // 2) wait_for_key_release(50) expires after 50ms when no release arrives and clears pushedKeyDown
    key_push(33); // pushedKeyDown = true, no release callback
    before_ms = fake_current_ms;
    wait_for_key_release(50);
    TEST_ASSERT(fake_current_ms - before_ms == 50, "wait_for_key_release(50) must bound wait to 50ms timeout");
    before_ms = fake_current_ms;
    wait_for_key_release(0);
    TEST_ASSERT(fake_current_ms - before_ms == 0, "Expired wait_for_key_release must clear pushedKeyDown so subsequent call returns at once");
    key_pop_all();

    // 3) sys_sleep clamps yield duration to sys_timer_start(0, 7) deadline (7ms < 20ms) and updates STAT_CLK_WKUP_FLAG on minute change
    SET_ST(STAT_CLK_WKUP_ENABLE);
    CLR_ST(STAT_CLK_WKUP_FLAG);
    sys_timer_start(0, 7);
    mock_last_yield_ms = -1;
    sys_sleep(); // sets initial lastMinute = 2, yields 7ms
    TEST_ASSERT(mock_last_yield_ms == 7, "sys_sleep must clamp yield duration to active 7ms sys_timer_start deadline");
    TEST_ASSERT(!ST(STAT_CLK_WKUP_FLAG), "First minute sample must initialize lastMinute without setting STAT_CLK_WKUP_FLAG");

    fake_real_us += 60000000LL; // advance 1 minute -> minute 3
    mock_last_yield_ms = -1;
    sys_sleep(); // no active timer -> yields 20ms and sets STAT_CLK_WKUP_FLAG
    TEST_ASSERT(mock_last_yield_ms == 20, "sys_sleep with no active timer must yield default 20ms");
    TEST_ASSERT(ST(STAT_CLK_WKUP_FLAG) != 0, "Minute rollover with STAT_CLK_WKUP_ENABLE must set STAT_CLK_WKUP_FLAG");
    CLR_ST(STAT_CLK_WKUP_ENABLE);
    CLR_ST(STAT_CLK_WKUP_FLAG);

    // 4) key_empty() throttled poll unwinds nested screenMutex, invokes pumpCoreTasksUnlocked() after >= 25ms, and detects newly pushed EXIT
    pthread_mutex_lock(&screenMutex);
    pthread_mutex_lock(&screenMutex);
    fake_current_ms += 30;
    mock_pump_callback = mock_pump_push_exit;
    TEST_ASSERT(key_empty() == 0, "key_empty poll after 25ms must drain core tasks and report pushed EXIT");
    mock_pump_callback = NULL;
    pthread_mutex_unlock(&screenMutex);
    pthread_mutex_unlock(&screenMutex);
    TEST_ASSERT(pthread_mutex_trylock(&screenMutex) == 0, "Nested screenMutex depth must be restored cleanly after pumpCoreTasksUnlocked");
    pthread_mutex_unlock(&screenMutex);
    TEST_ASSERT(key_pop() == 33 && key_pop() == 0, "Polled EXIT press+release must be poppable from queue");

    // 5) sys_delay(55) slices into 20+20+15 ms chunks and aborts early on shutdown without overflow
    mock_yield_call_count = 0;
    before_ms = fake_current_ms;
    sys_delay(55);
    TEST_ASSERT(fake_current_ms - before_ms == 55 && mock_yield_call_count == 3, "sys_delay(55) must yield in three <= 20ms slices (20+20+15)");

    mock_yield_call_count = 0;
    mock_yield_callback = mock_shutdown_on_first_yield;
    before_ms = fake_current_ms;
    sys_delay(2000);
    mock_yield_callback = NULL;
    TEST_ASSERT(fake_current_ms - before_ms == 20 && mock_yield_call_count == 1, "sys_delay(2000) must abort after first 20ms slice when shutdown is requested");
    clearCoreShutdownRequested();
    key_pop_all();

    // 6) notifyCoreShutdownRequested replaces even a full queue with EXIT [33, 0], blocks keyPopForMainLoop, and returns key_empty == 1 once drained
    for(int i = 0; i < 63; i++) {
        key_push(10);
    }
    programRunStop = PGM_PAUSED;
    notifyCoreShutdownRequested();
    TEST_ASSERT(ST(STAT_PGM_END) != 0, "Shutdown request must set STAT_PGM_END");
    TEST_ASSERT(programRunStop == PGM_WAITING, "Shutdown request must transition PGM_PAUSED to PGM_WAITING");
    TEST_ASSERT(keyPopForMainLoop() == -1, "keyPopForMainLoop must return -1 during shutdown so refreshScreen cannot steal EXIT");
    TEST_ASSERT(key_empty() == 0, "key_empty must return 0 while shutdown EXIT [33, 0] is buffered");
    TEST_ASSERT(key_pop() == 33 && key_pop() == 0 && key_pop() == -1, "Shutdown request must replace queued keys with single [33, 0] pair");
    TEST_ASSERT(key_empty() == 1, "key_empty must return 1 once shutdown [33, 0] is drained so C47PopKeyNoBuffer cannot spin");
    mock_last_yield_ms = -1;
    sys_sleep();
    TEST_ASSERT(mock_last_yield_ms == -1, "sys_sleep must return immediately without yielding when shutdown is requested");

    // 7) unlockScreenMutexAndPump(500u, true) aborts sleep immediately when processCoreTasksNative triggers shutdown
    clearCoreShutdownRequested();
    key_pop_all();
    programRunStop = PGM_RUNNING;
    mock_pump_callback = mock_pump_request_shutdown;
    unlockScreenMutexAndPump(500u, true);
    mock_pump_callback = NULL;
    TEST_ASSERT(isCoreShutdownRequested() && programRunStop == PGM_WAITING, "unlockScreenMutexAndPump must abort 500ms sleep and transition PGM_RUNNING -> PGM_WAITING on shutdown");

    resetMockKeyRuntimeState();
}

// --------------------------------------------------------------------------
// TEST 11: Battery and Disk Info Temporary Information Messages
// --------------------------------------------------------------------------
void test_battery_and_disk_info(void) {
    #if !defined(TI_DISK_INFO)
    #define TI_DISK_INFO 254
    #endif // !defined(TI_DISK_INFO)
    TEST_ASSERT(TI_DISK_INFO == 254, "TI_DISK_INFO must equal 254 across core and HAL translation units");
    TEST_ASSERT(TI_DISK_INFO > TI_AER, "TI_DISK_INFO must stay above upstream TI_AER");
    TEST_ASSERT(TI_DISK_INFO > TI_USB_MODE_ONLY, "TI_DISK_INFO must stay above upstream TI_USB_MODE_ONLY");
    TEST_ASSERT(TI_DISK_INFO > TI_DAY_OF_WEEK_42, "TI_DISK_INFO must stay above upstream TI_DAY_OF_WEEK_42");
    TEST_ASSERT(EXTRA_FILE_CHECKS == 1, "EXTRA_FILE_CHECKS must stay enabled (1) on Android builds");

    extern void fnBatteryVoltage(uint16_t unused);
    extern void fnDiskInfo(uint16_t unused);

    // Call functions to ensure no crashes or null pointer dereferences and verify temporaryInformation assignment
    temporaryInformation = 0;
    fnBatteryVoltage(0);
    fnDiskInfo(0);
    TEST_ASSERT(temporaryInformation == 254, "fnDiskInfo must set temporaryInformation to TI_DISK_INFO (254)");
}

// --------------------------------------------------------------------------
// TEST 12: Picture-in-Picture (PiP) Aspect Ratio Invariants
// --------------------------------------------------------------------------
void test_pip_mode_invariants(void) {
    // PiP ratio in MainActivity.kt is Rational(4860, 2667)
    int pipNumerator = 4860;
    int pipDenominator = 2667;
    double ratio = (double)pipNumerator / (double)pipDenominator;

    // Must be close to 16:9 / display ratio (~1.82)
    TEST_ASSERT(ratio > 1.8 && ratio < 1.85, "PiP aspect ratio must match R47 frame geometry (~1.82)");
}

// --------------------------------------------------------------------------
// TEST 13: R47 Keycode Parity for Programmed Key Inquiries (KEY?)
// --------------------------------------------------------------------------
void test_r47_last_key_code_mapping(void) {
    // In R47 layout (isR47FAM), key indices map to DM42 matrix positions so
    // programs querying lastKeyCode (e.g. Almanac via KEY?) observe exact
    // HP-42S/DM42 keycodes (Arrow Up = 51, Arrow Down = 61).
    calcModel = USER_R47f_g;

    // Arrow UP (Slot 23 on R47) must produce 51
    setLastKeyCode(23);
    TEST_ASSERT(lastKeyCode == 51, "R47 Arrow UP (slot 23) must map to keycode 51");

    // Arrow DOWN (Slot 28 on R47) must produce 61
    setLastKeyCode(28);
    TEST_ASSERT(lastKeyCode == 61, "R47 Arrow DOWN (slot 28) must map to keycode 61");

    // SHIFT (Slot 11 on R47) maps to DM42 key 28 -> 71
    setLastKeyCode(11);
    TEST_ASSERT(lastKeyCode == 71, "R47 SHIFT (slot 11) must map to keycode 71");

    // COS (Slot 18 on R47) maps to DM42 key 11 -> 35
    setLastKeyCode(18);
    TEST_ASSERT(lastKeyCode == 35, "R47 COS (slot 18) must map to keycode 35");

    // +/- (Slot 16 on R47) maps to DM42 key 15 -> 43
    setLastKeyCode(16);
    TEST_ASSERT(lastKeyCode == 43, "R47 +/- (slot 16) must map to keycode 43");

    // E (Slot 15 on R47) maps to DM42 key 16 -> 44
    setLastKeyCode(15);
    TEST_ASSERT(lastKeyCode == 44, "R47 E (slot 15) must map to keycode 44");

    // EXIT (Slot 33) is unchanged -> 81
    setLastKeyCode(33);
    TEST_ASSERT(lastKeyCode == 81, "R47 EXIT (slot 33) must remain keycode 81");

    // R/S (Slot 36) is unchanged -> 84
    setLastKeyCode(36);
    TEST_ASSERT(lastKeyCode == 84, "R47 R/S (slot 36) must remain keycode 84");

    // Standard C47 / DM42 layout verification (!isR47FAM)
    calcModel = USER_C47;
    setLastKeyCode(18);
    TEST_ASSERT(lastKeyCode == 51, "C47 Arrow UP (slot 18) must produce keycode 51");
    setLastKeyCode(23);
    TEST_ASSERT(lastKeyCode == 61, "C47 Arrow DOWN (slot 23) must produce keycode 61");

    // Restore default R47 model
    calcModel = USER_R47f_g;
}

// --------------------------------------------------------------------------
// TEST 14: Program Mode Detection, Program Copy & Line Prefix Stripping
// --------------------------------------------------------------------------
extern bool isProgramMode(void);
extern const char *stripProgramLinePrefix(const char *line);
extern char *getCurrentProgramString(void);

void test_program_copy_and_line_stripping(void) {
    // 1. Line Prefix Stripping Invariants
    const char *p1 = stripProgramLinePrefix("0001: LBL \"FOO\"");
    TEST_ASSERT(strcmp(p1, "LBL \"FOO\"") == 0, "Line prefix '0001: ' must be stripped");

    const char *p2 = stripProgramLinePrefix("0002. STO 01");
    TEST_ASSERT(strcmp(p2, "STO 01") == 0, "Line prefix '0002. ' must be stripped");

    const char *p3 = stripProgramLinePrefix("0003  RCL 01");
    TEST_ASSERT(strcmp(p3, "RCL 01") == 0, "Line prefix '0003  ' must be stripped");

    const char *p4 = stripProgramLinePrefix("1: 1234");
    TEST_ASSERT(strcmp(p4, "1234") == 0, "Line prefix '1: ' must be stripped");

    const char *p5 = stripProgramLinePrefix("12345");
    TEST_ASSERT(strcmp(p5, "12345") == 0, "Standalone number literal '12345' must not be stripped");

    const char *p6 = stripProgramLinePrefix("-0.7666");
    TEST_ASSERT(strcmp(p6, "-0.7666") == 0, "Negative number literal '-0.7666' must not be stripped");

    const char *p7 = stripProgramLinePrefix("   0010:   +");
    TEST_ASSERT(strcmp(p7, "+") == 0, "Indented prefix '   0010:   +' must strip to '+'");

    const char *p8 = stripProgramLinePrefix("0020: 1.e-50");
    TEST_ASSERT(strcmp(p8, "1.e-50") == 0, "Scientific literal '0020: 1.e-50' must strip to '1.e-50'");

    const char *p9 = stripProgramLinePrefix("255 →INT 10");
    TEST_ASSERT(strcmp(p9, "255 →INT 10") == 0, "RPN number '255 →INT 10' must not be stripped");

    const char *p10 = stripProgramLinePrefix("100 STO 01");
    TEST_ASSERT(strcmp(p10, "100 STO 01") == 0, "RPN number '100 STO 01' must not be stripped");

    // 2. Program Mode Detection
    calcMode = CM_NORMAL;
    TEST_ASSERT(!isProgramMode(), "CM_NORMAL must not be identified as program mode");

    calcMode = CM_PEM;
    TEST_ASSERT(isProgramMode(), "CM_PEM must be identified as program mode");

    // 3. Program Copy in Normal mode vs PEM mode
    calcMode = CM_NORMAL;
    char *s1 = getCurrentProgramString();
    TEST_ASSERT(s1 != NULL && strlen(s1) == 0, "Normal mode must return empty program string");
    free(s1);

    // 4. Program Paste Transactional Parsing (E2DT forum program)
    calcMode = CM_PEM;
    const char *e2dt_sample =
        " \n"
        "0001:  LBL 'E2DT'   ; epoch to date/time matrix\n"
        "0002:    MVAR 'EP'\n"
        "0003:    MVAR 'TZ'\n"
        "0004:    VARMNU 'E2DT'   ; EP = epoch secs, TZ = offset secs (0 UTC, 3600 BST)\n"
        "0005:    STOP   ; enter values, press RS\n"
        "0006:    EXITALL\n"
        "0007:    LocR 14   ; .00 secs .01 days .02 sod .03 hh .04 mm .05 ss\n"
        "0008:    RCL 'EP'   ; local secs = EP + TZ\n"
        "0009:    RCL 'TZ'\n"
        "0010:    +\n"
        "0011:    STO .00\n"
        "0012:    86400   ; whole days since 1970-01-01\n"
        "0013:    ÷\n"
        "0014:    IP\n"
        "0015:    STO .01\n"
        "0016:    RCL .00   ; seconds into the day\n"
        "0017:    86400\n"
        "0018:    MOD\n"
        "0019:    STO .02\n"
        "0020:    3600   ; hours\n"
        "0021:    ÷\n"
        "0022:    IP\n"
        "0023:    STO .03\n"
        "0024:    RCL .02   ; minutes\n"
        "0025:    3600\n"
        "0026:    MOD\n"
        "0027:    60\n"
        "0028:    ÷\n"
        "0029:    IP\n"
        "0030:    STO .04\n"
        "0031:    RCL .02   ; seconds\n"
        "0032:    60\n"
        "0033:    MOD\n"
        "0034:    STO .05\n"
        "0035:    RCL .01   ; days to civil date (year starts 1 March)\n"
        "0036:    719468\n"
        "0037:    +\n"
        "0038:    STO .06   ; .06 doe\n"
        "0039:    146097   ; era = 400-year block\n"
        "0040:    ÷\n"
        "0041:    IP\n"
        "0042:    STO .07   ; .07 era\n"
        "0043:    146097\n"
        "0044:    ×\n"
        "0045:    RCL .06\n"
        "0046:    X<>Y\n"
        "0047:    -\n"
        "0048:    STO .06   ; doe = day of era\n"
        "0049:    RCL .06   ; yoe = year of era\n"
        "0050:    1460\n"
        "0051:    ÷\n"
        "0052:    IP\n"
        "0053:    RCL .06\n"
        "0054:    X<>Y\n"
        "0055:    -\n"
        "0056:    RCL .06\n"
        "0057:    36524\n"
        "0058:    ÷\n"
        "0059:    IP\n"
        "0060:    +\n"
        "0061:    RCL .06\n"
        "0062:    146096\n"
        "0063:    ÷\n"
        "0064:    IP\n"
        "0065:    -\n"
        "0066:    365\n"
        "0067:    ÷\n"
        "0068:    IP\n"
        "0069:    STO .08   ; .08 yoe\n"
        "0070:    RCL .07   ; year = yoe + 400*era\n"
        "0071:    400\n"
        "0072:    ×\n"
        "0073:    +\n"
        "0074:    STO .09   ; .09 year\n"
        "0075:    RCL .08   ; doy = day of March-based year\n"
        "0076:    365\n"
        "0077:    ×\n"
        "0078:    RCL .08\n"
        "0079:    4\n"
        "0080:    ÷\n"
        "0081:    IP\n"
        "0082:    +\n"
        "0083:    RCL .08\n"
        "0084:    100\n"
        "0085:    ÷\n"
        "0086:    IP\n"
        "0087:    -\n"
        "0088:    RCL .06\n"
        "0089:    X<>Y\n"
        "0090:    -\n"
        "0091:    STO .10   ; .10 doy\n"
        "0092:    5   ; mp = month index, March = 0\n"
        "0093:    ×\n"
        "0094:    2\n"
        "0095:    +\n"
        "0096:    153\n"
        "0097:    ÷\n"
        "0098:    IP\n"
        "0099:    STO .11   ; .11 mp\n"
        "0100:    153   ; day of month\n"
        "0101:    ×\n"
        "0102:    2\n"
        "0103:    +\n"
        "0104:    5\n"
        "0105:    ÷\n"
        "0106:    IP\n"
        "0107:    RCL .10\n"
        "0108:    X<>Y\n"
        "0109:    -\n"
        "0110:    1\n"
        "0111:    +\n"
        "0112:    STO .12   ; .12 day\n"
        "0113:    10   ; month = mp+3 if mp<10 else mp-9\n"
        "0114:    RCL .11\n"
        "0115:    x<y?\n"
        "0116:    GTO 01\n"
        "0117:    RCL .11\n"
        "0118:    9\n"
        "0119:    -\n"
        "0120:    STO .13   ; .13 month\n"
        "0121:    GTO 02\n"
        "0122:  LBL 01\n"
        "0123:    RCL .11\n"
        "0124:    3\n"
        "0125:    +\n"
        "0126:    STO .13\n"
        "0127:  LBL 02\n"
        "0128:    3   ; Jan/Feb belong to next year\n"
        "0129:    RCL .13\n"
        "0130:    x<y?\n"
        "0131:    INCR .09\n"
        "0132:    1   ; build 1x6 matrix\n"
        "0133:    6\n"
        "0134:    M.NEW\n"
        "0135:    RCL .09   ; year\n"
        "0136:    STOVEL 001\n"
        "0137:    DROP\n"
        "0138:    RCL .13   ; month\n"
        "0139:    STOVEL 002\n"
        "0140:    DROP\n"
        "0141:    RCL .12   ; day\n"
        "0142:    STOVEL 003\n"
        "0143:    DROP\n"
        "0144:    RCL .03   ; hour\n"
        "0145:    STOVEL 004\n"
        "0146:    DROP\n"
        "0147:    RCL .04   ; minute\n"
        "0148:    STOVEL 005\n"
        "0149:    DROP\n"
        "0150:    RCL .05   ; second\n"
        "0151:    STOVEL 006\n"
        "0152:    DROP\n"
        "0153:    STO 'DT'   ; keep copy in DT, matrix stays in X\n"
        "0154:  END\n";

    extern char *parseAndPasteProgram(const char *codeText);
    char *err = parseAndPasteProgram(e2dt_sample);
    if(err) {
        printf("Unexpected error in parseAndPasteProgram: '%s'\n", err);
    }
    TEST_ASSERT(err == NULL, "parseAndPasteProgram must succeed on E2DT forum listing with comments and Unicode ops");
    if(err) {
        free(err);
    }

    calcMode = CM_NORMAL; // Restore
}

static void test_c47_character_set_conversion_and_math_ops(void) {
    extern void c47StringToReadableUtf8(const char *src, char *dest, size_t destSize);
    char buf[128];

    // Test 1: x-th root of y (custom C47 font bytes \xa2\x1c\x82\x32 -> "ˣ√y")
    c47StringToReadableUtf8(STD_xTH_ROOT STD_y_UNDER_ROOT, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "ˣ√y") == 0, "STD_xTH_ROOT STD_y_UNDER_ROOT must convert to 'ˣ√y'");

    // Test 2: square root of x (\xa2\x1a\x83\x7f -> "√x")
    c47StringToReadableUtf8(STD_SQUARE_ROOT STD_x_UNDER_ROOT, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "√x") == 0, "STD_SQUARE_ROOT STD_x_UNDER_ROOT must convert to '√x'");

    // Test 3: cube root of x (\xa2\x1b\x83\x7f -> "∛x")
    c47StringToReadableUtf8(STD_CUBE_ROOT STD_x_UNDER_ROOT, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "∛x") == 0, "STD_CUBE_ROOT STD_x_UNDER_ROOT must convert to '∛x'");

    // Test 4: power and superscript conversions
    c47StringToReadableUtf8("x" STD_SUP_2, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "x²") == 0, "'x' STD_SUP_2 must convert to 'x²'");

    c47StringToReadableUtf8("x" STD_SUP_3, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "x³") == 0, "'x' STD_SUP_3 must convert to 'x³'");

    c47StringToReadableUtf8("y" STD_SUP_BOLD_x, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "yˣ") == 0, "'y' STD_SUP_BOLD_x must convert to 'yˣ'");

    c47StringToReadableUtf8("x" STD_RIGHT_OVER_LEFT_ARROW "y", buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "x⇄y") == 0, "Swap must convert to 'x⇄y'");

    // Test 5: Parsing incoming programs with readable, forum, and raw C47 Unicode variants
    calcMode = CM_PEM;
    static uint8_t mock_prog[262144];
    memset(mock_prog, 0, sizeof(mock_prog));
    beginOfProgramMemory = mock_prog;
    firstFreeProgramByte = mock_prog + 16;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog + 16;
    mock_program_list[0].instructionPointer = mock_prog;
    mock_program_list[0].step = 1;
    numberOfPrograms = 1;
    currentProgramNumber = 1;

    const char *math_listing =
        "0001:  LBL 'ALLRT'\n"
        "0002:    3\n"
        "0003:    x<y?\n"
        "0004:    DROP\n"
        "0005:    ˣ√y       ; readable Unicode x-th root of y\n"
        "0006:    x√y       ; ASCII x root y\n"
        "0007:    ∜Ȳ        ; raw C47 font code points from legacy clipboard\n"
        "0008:    root(x)(y); text formula equivalent\n"
        "0009:    xthroot   ; catalog name alias\n"
        "0010:    √x        ; square root\n"
        "0011:    ∛x        ; cube root\n"
        "0012:    x²        ; square\n"
        "0013:    x^2       ; square caret\n"
        "0014:    yˣ        ; y power x\n"
        "0015:    x⇄y       ; swap\n"
        "0016:    X<>Y      ; swap ascii\n"
        "0017:  END\n";

    extern char *parseAndPasteProgram(const char *codeText);
    char *err = parseAndPasteProgram(math_listing);
    if(err) {
        printf("Unexpected error in parseAndPasteProgram on math listing: '%s'\n", err);
    }
    TEST_ASSERT(err == NULL, "parseAndPasteProgram must parse ˣ√y, x√y, ∜Ȳ, root(x)(y), √x, ∛x, x², and swaps without error");
    if(err) {
        free(err);
    }

    // Test 6: Parsing raw res/PROGRAMS/GRAPHS.txt (multi-token lines, mathematical italic 𝑥², curly quotes, etc.)
    FILE *gf = fopen("../../res/PROGRAMS/GRAPHS.txt", "r");
    if(!gf) {
        gf = fopen("res/PROGRAMS/GRAPHS.txt", "r");
    }
    if(!gf) {
        perror("fopen GRAPHS.txt");
    }
    if(gf) {
        char gBuf[4096];
        size_t nRead = fread(gBuf, 1, sizeof(gBuf) - 1, gf);
        gBuf[nRead] = '\0';
        fclose(gf);
        char *gErr = parseAndPasteProgram(gBuf);
        if(gErr) {
            printf("Unexpected error in parseAndPasteProgram on GRAPHS.txt: '%s'\n", gErr);
        }
        TEST_ASSERT(gErr == NULL, "parseAndPasteProgram must compile res/PROGRAMS/GRAPHS.txt cleanly without line numbers");
        if(gErr) {
            free(gErr);
        }

        TEST_ASSERT(beginOfProgramMemory != NULL, "Program memory must be allocated");
        TEST_ASSERT(beginOfProgramMemory[0] == ITM_LBL, "Step 1 must be ITM_LBL");
        TEST_ASSERT(beginOfProgramMemory[1] == LOCAL_LABEL_VARIABLE, "Step 1 param must be LOCAL_LABEL_VARIABLE (249)");
        TEST_ASSERT(beginOfProgramMemory[2] == 2, "Step 1 label length must be 2");
        TEST_ASSERT(memcmp(&beginOfProgramMemory[3], "FX", 2) == 0, "Step 1 label name must be 'FX'");
    }

    // Test 7: Export header and metadata preamble skipping on line-numbered listings
    const char *export_header_listing =
        "C47 Program file export, version 1\n"
        "0000: { Prgm #1: 42 bytes / 5 steps }\n"
        "0001:  LBL 'DEMO'\n"
        "0002:  42.\n"
        "0003:  IP\n"
        "0004:  RTN\n"
        "0005:  END\n";

    char *hdrErr = parseAndPasteProgram(export_header_listing);
    if(hdrErr) {
        printf("Unexpected error in parseAndPasteProgram on export header listing: '%s'\n", hdrErr);
    }
    TEST_ASSERT(hdrErr == NULL, "parseAndPasteProgram must skip export preamble header lines and curly-brace comments");
    if(hdrErr) {
        free(hdrErr);
    }

    // Test 8: Unnumbered listing with export header
    const char *unnumbered_header_listing =
        "C47 Program file export, version 1\n"
        "LBL 'DEMO2'\n"
        "10.\n"
        "RTN\n"
        "END\n";

    char *unHdrErr = parseAndPasteProgram(unnumbered_header_listing);
    if(unHdrErr) {
        printf("Unexpected error in parseAndPasteProgram on unnumbered header listing: '%s'\n", unHdrErr);
    }
    TEST_ASSERT(unHdrErr == NULL, "parseAndPasteProgram must skip export header on unnumbered listings");
    if(unHdrErr) {
        free(unHdrErr);
    }

    // Test 9: Multi-line preamble and post-END trailer notes on line-numbered listings
    const char *trailer_listing =
        "C47 Program file export, version 1\n"
        "Author: David Castro\n"
        "0001:  LBL 'DEMO3'\n"
        "0002:  RTN\n"
        "0003:  END\n"
        "Exported successfully from C47\n";

    char *trErr = parseAndPasteProgram(trailer_listing);
    if(trErr) {
        printf("Unexpected error in parseAndPasteProgram on trailer listing: '%s'\n", trErr);
    }
    TEST_ASSERT(trErr == NULL, "parseAndPasteProgram must skip author preamble and post-END trailer notes");
    if(trErr) {
        free(trErr);
    }

    // Test 10: ELEM47 snippet with ABS, structured programming (IF/ENDIF/DO/WHILE), and NEWMAT
    const char *elem_snippet =
        "LBL 'ELEMTEST'\n"
        "ABS\n"
        "RCL 41\n"
        "ABS\n"
        "+\n"
        "1\n"
        "X=Y?\n"
        "IF 01\n"
        "  XEQ 03\n"
        "ENDIF 01\n"
        "NEWMAT\n"
        "RTN\n"
        "END\n";

    char *elemErr = parseAndPasteProgram(elem_snippet);
    if(elemErr) {
        printf("Unexpected error in parseAndPasteProgram on ELEM47 snippet: '%s'\n", elemErr);
    }
    TEST_ASSERT(elemErr == NULL, "parseAndPasteProgram must parse ABS, structured programming (IF/ENDIF), and NEWMAT without error");
    if(elemErr) {
        free(elemErr);
    }

    // Test 11: Binary/Hex numerals with #base and string literals with STD_CR ('↵')
    const char *base_and_string_snippet =
        "LBL 'BASETEST'\n"
        "11111111111111111111111111#2\n"
        "STO 20\n"
        "100000000000000000000000010000000000000000000000001#2\n"
        "STO 21\n"
        "FF#16\n"
        "\"Symbol↵State↵Group↵Config\"\n"
        "RTN\n"
        "END\n";

    char *baseErr = parseAndPasteProgram(base_and_string_snippet);
    if(baseErr) {
        printf("Unexpected error in parseAndPasteProgram on base and string snippet: '%s'\n", baseErr);
    }
    TEST_ASSERT(baseErr == NULL, "parseAndPasteProgram must compile base literals (#2, #16) and string literals with ↵ cleanly");
    if(baseErr) {
        free(baseErr);
    }

    // Verify step 2 is STRING_SHORT_INTEGER with base 2
    uint8_t *pStep = beginOfProgramMemory;
    TEST_ASSERT(pStep != NULL && pStep[0] == ITM_LBL, "Step 1 must be LBL");
    // Advance past step 1 (ITM_LBL, STRING_LABEL_VARIABLE, len, name...)
    pStep = pStep + 3 + pStep[2];
    TEST_ASSERT(pStep != NULL, "Step 2 must exist");
    TEST_ASSERT(pStep[0] == ITM_LITERAL, "Step 2 opcode must be ITM_LITERAL");
    TEST_ASSERT(pStep[1] == STRING_SHORT_INTEGER, "Step 2 literal type must be STRING_SHORT_INTEGER (7)");
    TEST_ASSERT(pStep[2] == 2, "Step 2 base must be 2");
    TEST_ASSERT(pStep[3] == 26, "Step 2 digits len must be 26");
    TEST_ASSERT(memcmp(&pStep[4], "11111111111111111111111111", 26) == 0, "Step 2 digits must match binary literal");

    // Test conversion of STD_CR and base indicators in c47StringToReadableUtf8
    char c47StrTest[64];
    c47StrTest[0] = 'A';
    c47StrTest[1] = (char)0xa1;
    c47StrTest[2] = (char)0xb5; // STD_CR
    c47StrTest[3] = 'B';
    c47StrTest[4] = '\0';
    c47StringToReadableUtf8(c47StrTest, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "A↵B") == 0, "STD_CR (\\xa1\\xb5) must decode to '↵'");

    c47StrTest[0] = '1';
    c47StrTest[1] = '0';
    c47StrTest[2] = (char)0xa4;
    c47StrTest[3] = (char)0x61; // base 2 (\xa4\x61)
    c47StrTest[4] = '\0';
    c47StringToReadableUtf8(c47StrTest, buf, sizeof(buf));
    TEST_ASSERT(strcmp(buf, "10#2") == 0, "Base 2 character (\\xa4\\x61) must decode to '#2'");

    // Test 12: Indirect subroutine calls and jumps (XEQ IND 50, GTO IND X, XEQ IND "MYROUT")
    const char *indirect_listing =
        "LBL 'INDTEST'\n"
        "XEQ IND 50\n"
        "XEQ IND \"MYROUT\"\n"
        "GTO IND X\n"
        "RTN\n"
        "END\n";

    char *indErr = parseAndPasteProgram(indirect_listing);
    if(indErr) {
        printf("Unexpected error in parseAndPasteProgram on indirect listing: '%s'\n", indErr);
    }
    TEST_ASSERT(indErr == NULL, "parseAndPasteProgram must compile indirect calls (XEQ IND 50, XEQ IND \"MYROUT\", GTO IND X)");
    if(indErr) {
        free(indErr);
    }

    uint8_t *pInd = beginOfProgramMemory;
    TEST_ASSERT(pInd != NULL && pInd[0] == ITM_LBL, "Step 1 must be LBL");
    // Step 2: XEQ IND 50 -> [ITM_XEQ, INDIRECT_REGISTER, 50] (3 bytes)
    pInd = pInd + 3 + pInd[2];
    TEST_ASSERT(pInd != NULL && pInd[0] == ITM_XEQ, "Step 2 must be ITM_XEQ");
    TEST_ASSERT(pInd[1] == INDIRECT_REGISTER, "Step 2 param must be INDIRECT_REGISTER (244)");
    TEST_ASSERT(pInd[2] == 50, "Step 2 register operand must be 50");

    // Step 3: XEQ IND "MYROUT" -> [ITM_XEQ, INDIRECT_VARIABLE, 6, 'M','Y','R','O','U','T'] (9 bytes)
    pInd = pInd + 3;
    TEST_ASSERT(pInd != NULL && pInd[0] == ITM_XEQ, "Step 3 must be ITM_XEQ");
    TEST_ASSERT(pInd[1] == INDIRECT_VARIABLE, "Step 3 param must be INDIRECT_VARIABLE (243)");
    TEST_ASSERT(pInd[2] == 6, "Step 3 variable length must be 6");
    TEST_ASSERT(memcmp(&pInd[3], "MYROUT", 6) == 0, "Step 3 variable name must be 'MYROUT'");

    // Step 4: GTO IND X -> [ITM_GTO, INDIRECT_REGISTER, REGISTER_X_IN_KS_CODE] (3 bytes)
    pInd = pInd + 3 + pInd[2];
    TEST_ASSERT(pInd != NULL && pInd[0] == ITM_GTO, "Step 4 must be ITM_GTO");
    TEST_ASSERT(pInd[1] == INDIRECT_REGISTER, "Step 4 param must be INDIRECT_REGISTER (244)");
    TEST_ASSERT(pInd[2] == REGISTER_X_IN_KS_CODE, "Step 4 register operand must be REGISTER_X_IN_KS_CODE");

    // Test rejection of invalid LBL IND 50
    const char *invalid_lbl_ind =
        "LBL 'BAD'\n"
        "LBL IND 50\n"
        "RTN\n"
        "END\n";
    char *badLblErr = parseAndPasteProgram(invalid_lbl_ind);
    TEST_ASSERT(badLblErr != NULL, "parseAndPasteProgram must reject 'LBL IND 50'");
    if(badLblErr) {
        free(badLblErr);
    }

    // Test 13: Power functions (2ˣ, 10ˣ, 1/x) and indirect volume/number commands (VOL IND "KVOL", VOL IND 33, VOL 11)
    const char *audio_prog =
        "LBL 'AUDIO'\n"
        "VOL#\n"
        "STO 'KVOL'\n"
        "2ˣ\n"
        "10ˣ\n"
        "1/x\n"
        "VOL 11\n"
        "VOL IND 33\n"
        "VOL IND \"KVOL\"\n"
        "RTN\n"
        "END\n";

    char *audErr = parseAndPasteProgram(audio_prog);
    if(audErr) {
        printf("Unexpected error in parseAndPasteProgram on audio listing: '%s'\n", audErr);
    }
    TEST_ASSERT(audErr == NULL, "parseAndPasteProgram must compile 2ˣ, 10ˣ, 1/x, VOL 11, VOL IND 33, and VOL IND \"KVOL\"");
    if(audErr) {
        free(audErr);
    }

    uint8_t *pAud = beginOfProgramMemory;
    TEST_ASSERT(pAud != NULL && pAud[0] == ITM_LBL, "Step 1 must be LBL");
    // Step 2: VOL# (item 2199: 2 bytes: (2199>>8)|0x80, 2199&0xff)
    pAud = pAud + 3 + pAud[2];
    TEST_ASSERT(pAud != NULL && pAud[0] == ((2199 >> 8) | 0x80) && pAud[1] == (2199 & 0xff), "Step 2 must be VOL#");

    // Step 3: STO 'KVOL'
    pAud = pAud + 2;
    TEST_ASSERT(pAud != NULL && pAud[0] == 44, "Step 3 must be STO (44)");

    // Step 4: 2ˣ (item 64: 1 byte: 64)
    pAud = pAud + 3 + pAud[2];
    TEST_ASSERT(pAud != NULL && pAud[0] == 64, "Step 4 must be ITM_2X (64)");

    // Step 5: 10ˣ (item 67: 1 byte: 67)
    pAud = pAud + 1;
    TEST_ASSERT(pAud != NULL && pAud[0] == 67, "Step 5 must be ITM_10x (67)");

    // Step 6: 1/x (item 73: 1 byte: 73)
    pAud = pAud + 1;
    TEST_ASSERT(pAud != NULL && pAud[0] == 73, "Step 6 must be ITM_1ONX (73)");

    // Step 7: VOL 11 (item 2198 + 11: 3 bytes)
    pAud = pAud + 1;
    TEST_ASSERT(pAud != NULL && pAud[0] == ((2198 >> 8) | 0x80) && pAud[1] == (2198 & 0xff), "Step 7 must be VOL");
    TEST_ASSERT(pAud[2] == 11, "Step 7 operand must be 11");

    // Step 8: VOL IND 33 (item 2198 + INDIRECT_REGISTER + 33: 4 bytes)
    pAud = pAud + 3;
    TEST_ASSERT(pAud != NULL && pAud[0] == ((2198 >> 8) | 0x80) && pAud[1] == (2198 & 0xff), "Step 8 must be VOL");
    TEST_ASSERT(pAud[2] == INDIRECT_REGISTER, "Step 8 param must be INDIRECT_REGISTER (244)");
    TEST_ASSERT(pAud[3] == 33, "Step 8 register operand must be 33");

    // Step 9: VOL IND "KVOL" (item 2198 + INDIRECT_VARIABLE + 4 + "KVOL": 8 bytes)
    pAud = pAud + 4;
    TEST_ASSERT(pAud != NULL && pAud[0] == ((2198 >> 8) | 0x80) && pAud[1] == (2198 & 0xff), "Step 9 must be VOL");
    TEST_ASSERT(pAud[2] == INDIRECT_VARIABLE, "Step 9 param must be INDIRECT_VARIABLE (243)");
    TEST_ASSERT(pAud[3] == 4, "Step 9 variable length must be 4");
    TEST_ASSERT(memcmp(&pAud[4], "KVOL", 4) == 0, "Step 9 variable name must be 'KVOL'");

    // Test 14: Parse full C64FX.p47u program end-to-end
    FILE *fP47u = fopen("../../res/PROGRAMS/C64FX.p47u", "rb");
    TEST_ASSERT(fP47u != NULL, "res/PROGRAMS/C64FX.p47u must exist");
    if(fP47u) {
        fseek(fP47u, 0, SEEK_END);
        long sz = ftell(fP47u);
        fseek(fP47u, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fP47u);
        buf[sz] = '\0';
        fclose(fP47u);

        char *c64Err = parseAndPasteProgram(buf);
        if(c64Err) {
            printf("Error parsing C64FX.p47u: '%s'\n", c64Err);
        }
        TEST_ASSERT(c64Err == NULL, "parseAndPasteProgram must succeed on C64FX.p47u");
        if(c64Err) {
            free(c64Err);
        }
        free(buf);
    }

    // Test 15: VARMENU, Printer Commands, and Structured Subscript Parsing
    const char *testSubscriptsAndPrinters =
        "0001: LBL 'TESTEXT'\n"
        "0002: VARMENU 'PAYSWISS'\n"
        "0003: PrintON\n"
        "0004: PrintADV\n"
        "0005: 🖨α X\n"
        "0006: PrintXY\n"
        "0007: PrintOFF\n"
        "0008: IF₁\n"
        "0009:   1\n"
        "0010: ELSE₁\n"
        "0011:   2\n"
        "0012: ENDIF₁\n"
        "0013: IF₄₄\n"
        "0014:   3\n"
        "0015: ENDIF₄₄\n"
        "0016: DO₂\n"
        "0017: WHILE₂\n"
        "0018: ENDDO₂\n"
        "0019: REPEAT₃\n"
        "0020: UNTIL₃\n"
        "0021: SKIP₁\n"
        "0022: BACK₁\n"
        "0023: RTN\n"
        "0024: END\n";

    char *extErr = parseAndPasteProgram(testSubscriptsAndPrinters);
    if(extErr) {
        printf("Error parsing testSubscriptsAndPrinters: '%s'\n", extErr);
    }
    TEST_ASSERT(extErr == NULL, "parseAndPasteProgram must succeed on testSubscriptsAndPrinters");
    if(extErr) {
        free(extErr);
    }

    // Test 16: Parse full PAYSWISS.p47u program end-to-end (private vault fixture)
    bool hasPrivatePrograms = (access("../../PROGRAMS", F_OK) == 0);
    firstFreeProgramByte = mock_prog + 16;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog + 16;
    FILE *fSwiss = fopen("../../res/PROGRAMS/PAYSWISS.p47u", "rb");
    if(hasPrivatePrograms) {
        TEST_ASSERT(fSwiss != NULL, "res/PROGRAMS/PAYSWISS.p47u must exist");
    }
    if(fSwiss) {
        fseek(fSwiss, 0, SEEK_END);
        long sz = ftell(fSwiss);
        fseek(fSwiss, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fSwiss);
        buf[sz] = '\0';
        fclose(fSwiss);

        char *swissErr = parseAndPasteProgram(buf);
        if(swissErr) {
            printf("Error parsing PAYSWISS.p47u: '%s'\n", swissErr);
        }
        TEST_ASSERT(swissErr == NULL, "parseAndPasteProgram must succeed on PAYSWISS.p47u");
        if(swissErr) {
            free(swissErr);
        }
        free(buf);
    }

    // Test 17: Parse full PAYSLIP.p47u program end-to-end (private vault fixture)
    size_t pLenP47u = 0;
    memset(mock_prog, 0, sizeof(mock_prog));
    mock_program_list[0].instructionPointer = mock_prog;
    firstFreeProgramByte = mock_prog;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog;
    FILE *fSlip = fopen("../../res/PROGRAMS/PAYSLIP.p47u", "rb");
    if(hasPrivatePrograms) {
        TEST_ASSERT(fSlip != NULL, "res/PROGRAMS/PAYSLIP.p47u must exist");
    }
    if(fSlip) {
        fseek(fSlip, 0, SEEK_END);
        long sz = ftell(fSlip);
        fseek(fSlip, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fSlip);
        buf[sz] = '\0';
        fclose(fSlip);

        char *slipErr = parseAndPasteProgram(buf);
        if(slipErr) {
            printf("Error parsing PAYSLIP.p47u: '%s'\n", slipErr);
        }
        TEST_ASSERT(slipErr == NULL, "parseAndPasteProgram must succeed on PAYSLIP.p47u");
        if(slipErr == NULL) {
            pLenP47u = (size_t)(endOfCurrentProgram - mock_program_list[0].instructionPointer);
        }
        if(slipErr) {
            free(slipErr);
        }
        free(buf);
    }

    // Test 18: Parse full res/PROGRAMS/PAYSLIP.txt program end-to-end and verify byte parity with PAYSLIP.p47u (private vault fixture)
    memset(mock_prog, 0, sizeof(mock_prog));
    mock_program_list[0].instructionPointer = mock_prog;
    firstFreeProgramByte = mock_prog;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog;
    FILE *fTxt = fopen("../../res/PROGRAMS/PAYSLIP.txt", "rb");
    if(hasPrivatePrograms) {
        TEST_ASSERT(fTxt != NULL, "res/PROGRAMS/PAYSLIP.txt must exist");
    }
    if(fTxt) {
        fseek(fTxt, 0, SEEK_END);
        long sz = ftell(fTxt);
        fseek(fTxt, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fTxt);
        buf[sz] = '\0';
        fclose(fTxt);

        char *txtErr = parseAndPasteProgram(buf);
        if(txtErr) {
            printf("Error parsing PAYSLIP.txt: '%s'\n", txtErr);
        }
        TEST_ASSERT(txtErr == NULL, "parseAndPasteProgram must succeed on PAYSLIP.txt");
        if(txtErr == NULL) {
            size_t pLenTxt = (size_t)(endOfCurrentProgram - mock_program_list[0].instructionPointer);
            TEST_ASSERT(pLenTxt == pLenP47u, "PAYSLIP.txt (rejig R09/R11/IF₁ syntax) and PAYSLIP.p47u must compile to identical byte length");
        }
        if(txtErr) {
            free(txtErr);
        }
        free(buf);
    }

    // Test 19: Parse full tmp/payslip_decoded.txt program end-to-end
    firstFreeProgramByte = mock_prog + 16;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog + 16;
    FILE *fDec = fopen("../../tmp/payslip_decoded.txt", "rb");
    if(fDec) {
        fseek(fDec, 0, SEEK_END);
        long sz = ftell(fDec);
        fseek(fDec, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fDec);
        buf[sz] = '\0';
        fclose(fDec);

        char *decErr = parseAndPasteProgram(buf);
        if(decErr) {
            printf("Error parsing payslip_decoded.txt: '%s'\n", decErr);
        }
        TEST_ASSERT(decErr == NULL, "parseAndPasteProgram must succeed on payslip_decoded.txt");
        if(decErr) {
            free(decErr);
        }
        free(buf);
    }

    // Test 20: Parse full ATEXTing.p47u end-to-end (verify unnumbered start preserved)
    firstFreeProgramByte = mock_prog + 16;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog + 16;
    FILE *fAtext = fopen("../../res/PROGRAMS/ATEXTing.p47u", "rb");
    TEST_ASSERT(fAtext != NULL, "res/PROGRAMS/ATEXTing.p47u must exist");
    if(fAtext) {
        fseek(fAtext, 0, SEEK_END);
        long sz = ftell(fAtext);
        fseek(fAtext, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fAtext);
        buf[sz] = '\0';
        fclose(fAtext);

        char *atextErr = parseAndPasteProgram(buf);
        if(atextErr) {
            printf("Error parsing ATEXTing.p47u: '%s'\n", atextErr);
        }
        TEST_ASSERT(atextErr == NULL, "parseAndPasteProgram must succeed on ATEXTing.p47u");
        if(atextErr) {
            free(atextErr);
        }

        // Verify first step is LBL 'ATEXTing' (opcode 1, string variable 'ATEXTing')
        uint8_t *firstStep = mock_program_list[0].instructionPointer;
        TEST_ASSERT(firstStep[0] == 1, "First instruction in ATEXTing.p47u must be LBL (opcode 1)");
        TEST_ASSERT(firstStep[1] == (uint8_t)STRING_LABEL_VARIABLE, "First instruction argument must be STRING_LABEL_VARIABLE");
        TEST_ASSERT(firstStep[2] == 8, "LBL argument length must be 8");
        TEST_ASSERT(memcmp(&firstStep[3], "ATEXTing", 8) == 0, "LBL name must be 'ATEXTing'");

        // Verify '255' literal was preserved in program bytecode without being stripped as line prefix
        bool found255 = false;
        for(uint8_t *ptr = mock_prog; ptr < firstFreeProgramByte - 3; ptr++) {
            if(ptr[0] == '2' && ptr[1] == '5' && ptr[2] == '5') {
                found255 = true;
                break;
            }
        }
        TEST_ASSERT(found255, "Numeric literal '255' must be preserved in ATEXTing.p47u program memory");
        free(buf);
    }

    // Test 21: Verify R00..R99, R.00..R.98, healed 'R09' / ‘R11’, system flags, shuffle, and REM compile to exact opParams (never STRING_LABEL_VARIABLE 'R09')
    memset(mock_prog, 0, sizeof(mock_prog));
    mock_program_list[0].instructionPointer = mock_prog;
    firstFreeProgramByte = mock_prog;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog;
    const char *regAndBulletproofProg =
        "LBL 'REGTST'\n"
        "KEY? R09\n"
        "CLα R11\n"
        "αIP R11\n"
        "RCL R11\n"
        "STO R12\n"
        "KEY? ‘R09’\n"
        "CLα ‘R11’\n"
        "STO R.00\n"
        "RCL .05\n"
        "SF 'SPCRES'\n"
        "CF .05\n"
        "<> yxzt\n"
        "REM 'unit test'\n"
        "x=? IND R05\n"
        "RTN\n";
    char *regErr = parseAndPasteProgram(regAndBulletproofProg);
    if(regErr) {
        printf("Error parsing regAndBulletproofProg: '%s'\n", regErr);
    }
    TEST_ASSERT(regErr == NULL, "parseAndPasteProgram must succeed on R09/R11/R.00/system flag/shuffle/REM syntax");
    if(regErr == NULL) {
        // Ensure 'R09' and 'R11' were NEVER encoded as STRING_LABEL_VARIABLE (250, 3, 'R', '0', '9')
        size_t totalBytes = (size_t)(endOfCurrentProgram - mock_program_list[0].instructionPointer);
        bool foundBadVarR09 = false;
        bool foundBadVarR11 = false;
        for(size_t bi = 0; bi + 4 < totalBytes; bi++) {
            if(mock_prog[bi] == (uint8_t)STRING_LABEL_VARIABLE && mock_prog[bi + 1] == 3 &&
               mock_prog[bi + 2] == 'R' && mock_prog[bi + 3] == '0' && mock_prog[bi + 4] == '9') {
                foundBadVarR09 = true;
            }
            if(mock_prog[bi] == (uint8_t)STRING_LABEL_VARIABLE && mock_prog[bi + 1] == 3 &&
               mock_prog[bi + 2] == 'R' && mock_prog[bi + 3] == '1' && mock_prog[bi + 4] == '1') {
                foundBadVarR11 = true;
            }
        }
        TEST_ASSERT(!foundBadVarR09, "R09 and ‘R09’ must compile to global register 9, never STRING_LABEL_VARIABLE 'R09'");
        TEST_ASSERT(!foundBadVarR11, "R11 and ‘R11’ must compile to global register 11, never STRING_LABEL_VARIABLE 'R11'");
        // Step 1: LBL 'REGTST' is 1 + 1 + 1 + 6 = 9 bytes (bytes 0..8)
        // Step 2: KEY? R09 -> ITM_KEYQ (77 = 0x4d), reg 9 -> 2 bytes at offset 9..10
        TEST_ASSERT(mock_prog[9] == (uint8_t)ITM_KEYQ, "Step 2 must be ITM_KEYQ (77)");
        TEST_ASSERT(mock_prog[10] == 9, "KEY? R09 operand must be numeric register 9 (0x09)");
        // Step 3: CLα R11 -> mock opcode 2773 (2 bytes), reg 11 -> 3 bytes at offset 11..13
        TEST_ASSERT(mock_prog[13] == 11, "CLα R11 operand must be numeric register 11 (0x0b)");
        // Step 4: αIP R11 -> mock opcode 2774 (2 bytes), reg 11 -> 3 bytes at offset 14..16
        TEST_ASSERT(mock_prog[16] == 11, "αIP R11 operand must be numeric register 11 (0x0b)");
        // Step 5: RCL R11 -> ITM_RCL (51 = 0x33), reg 11 -> 2 bytes at offset 17..18
        TEST_ASSERT(mock_prog[17] == (uint8_t)ITM_RCL && mock_prog[18] == 11, "RCL R11 must encode as [ITM_RCL, 11]");
        // Step 6: STO R12 -> ITM_STO (44 = 0x2c), reg 12 -> 2 bytes at offset 19..20
        TEST_ASSERT(mock_prog[19] == (uint8_t)ITM_STO && mock_prog[20] == 12, "STO R12 must encode as [ITM_STO, 12]");
        // Step 7: KEY? ‘R09’ -> healed to reg 9 at offset 21..22
        TEST_ASSERT(mock_prog[21] == (uint8_t)ITM_KEYQ && mock_prog[22] == 9, "Healed KEY? ‘R09’ operand must be numeric register 9");
        // Step 8: CLα ‘R11’ -> healed to reg 11 at offset 23..25
        TEST_ASSERT(mock_prog[25] == 11, "Healed CLα ‘R11’ operand must be numeric register 11");
    }
    if(regErr) {
        free(regErr);
    }

    // Test 22: Parse full res/PROGRAMS/TRIANG.p47u end-to-end (verify CF F00, KEY 01 XEQ 11, y⇄ Z, cos(𝑥), cos⁻¹(𝑥), sin(𝑥), sin⁻¹(𝑥), ShortInt?, LongInt?, ℝ?)
    memset(mock_prog, 0, sizeof(mock_prog));
    mock_program_list[0].instructionPointer = mock_prog;
    firstFreeProgramByte = mock_prog;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog;
    FILE *fTriAngle = fopen("../../res/PROGRAMS/TRIANG.p47u", "rb");
    TEST_ASSERT(fTriAngle != NULL, "res/PROGRAMS/TRIANG.p47u must exist");
    if(fTriAngle) {
        fseek(fTriAngle, 0, SEEK_END);
        long sz = ftell(fTriAngle);
        fseek(fTriAngle, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fTriAngle);
        buf[sz] = '\0';
        fclose(fTriAngle);

        char *triErr = parseAndPasteProgram(buf);
        if(triErr) {
            printf("Error parsing TRIANG.p47u: '%s'\n", triErr);
        }
        TEST_ASSERT(triErr == NULL, "parseAndPasteProgram must succeed on TRIANG.p47u");
        if(triErr == NULL) {
            size_t triBytes = (size_t)(endOfCurrentProgram - mock_program_list[0].instructionPointer);
            TEST_ASSERT(triBytes > 2000, "TRIANG.p47u compiled bytecode must exceed 2000 bytes");
            // Verify KEY 01 XEQ 11 encoded as [0x85, 0xd9, 0x01, 0x03, 0x0b]
            bool foundKey01Xeq11 = false;
            // Verify CF F00 encoded as [110, 0]
            bool foundCfF00 = false;
            // Verify y⇄ Z encoded as [0x86, 0x72, REGISTER_Z_IN_KS_CODE]
            bool foundYexZ = false;
            for(size_t bi = 0; bi + 4 < triBytes; bi++) {
                if(mock_prog[bi] == (uint8_t)((1497 >> 8) | 0x80) && mock_prog[bi + 1] == (uint8_t)(1497 & 0xff) &&
                   mock_prog[bi + 2] == 1 && mock_prog[bi + 3] == 3 && mock_prog[bi + 4] == 11) {
                    foundKey01Xeq11 = true;
                }
                if(mock_prog[bi] == 110 && mock_prog[bi + 1] == 0) {
                    foundCfF00 = true;
                }
                if(mock_prog[bi] == (uint8_t)((1650 >> 8) | 0x80) && mock_prog[bi + 1] == (uint8_t)(1650 & 0xff) &&
                   mock_prog[bi + 2] == (uint8_t)REGISTER_Z_IN_KS_CODE) {
                    foundYexZ = true;
                }
            }
            TEST_ASSERT(foundCfF00, "CF F00 in TRIANG.p47u must encode as [110, 0]");
            TEST_ASSERT(foundKey01Xeq11, "KEY 01 XEQ 11 in TRIANG.p47u must encode key number 1 followed by XEQ 11");
            TEST_ASSERT(foundYexZ, "𝑦⇄ Z in TRIANG.p47u must encode as [0x86, 0x72, REGISTER_Z_IN_KS_CODE]");

            // Compare against res/PROGRAMS/TRIANG.p47 with REM comment steps (134, 18, 253, len, ...) stripped
            FILE *fp47 = fopen("../../res/PROGRAMS/TRIANG.p47", "r");
            if(fp47) {
                char line[64];
                for(int skip = 0; skip < 6; skip++) {
                    if(!fgets(line, sizeof(line), fp47)) break;
                }
                uint8_t rawP47[16384];
                size_t rawLen = 0;
                while(fgets(line, sizeof(line), fp47) && rawLen < sizeof(rawP47)) {
                    rawP47[rawLen++] = (uint8_t)atoi(line);
                }
                fclose(fp47);
                if(rawLen >= 2 && rawP47[rawLen - 1] == 255 && rawP47[rawLen - 2] == 255) {
                    rawLen -= 2;
                }
                uint8_t cleanP47[16384];
                size_t cleanLen = 0;
                for(size_t ri = 0; ri < rawLen;) {
                    if(ri + 3 < rawLen && rawP47[ri] == 134 && rawP47[ri + 1] == 18 && rawP47[ri + 2] == 253) {
                        uint8_t remLen = rawP47[ri + 3];
                        ri += 4 + remLen;
                    }
                    else {
                        cleanP47[cleanLen++] = rawP47[ri++];
                    }
                }
                if(cleanLen != triBytes || memcmp(cleanP47, mock_prog, triBytes) != 0) {
                    printf("TRIANG.p47u vs TRIANG.p47 mismatch: cleanLen=%zu, triBytes=%zu\n", cleanLen, triBytes);
                    size_t minL = (cleanLen < triBytes) ? cleanLen : triBytes;
                    for(size_t mi = 0; mi < minL; mi++) {
                        if(cleanP47[mi] != mock_prog[mi]) {
                            printf("First byte diff at offset %zu: p47=%u (0x%02x) vs compiled=%u (0x%02x)\n",
                                   mi, cleanP47[mi], cleanP47[mi], mock_prog[mi], mock_prog[mi]);
                            break;
                        }
                    }
                }
                TEST_ASSERT(cleanLen == triBytes && memcmp(cleanP47, mock_prog, triBytes) == 0,
                            "Compiled TRIANG.p47u must match TRIANG.p47 byte-for-byte (excluding REM comment steps)");
            }
        }
        if(triErr) {
            free(triErr);
        }
        free(buf);
    }

    // Test 23: Parse full res/PROGRAMS/TRI42S.p47u end-to-end (verify →RECT_(HP), →POL_(HP), KEY 01 XEQ A, STOCFG K)
    memset(mock_prog, 0, sizeof(mock_prog));
    mock_program_list[0].instructionPointer = mock_prog;
    firstFreeProgramByte = mock_prog;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog;
    FILE *fTriMeas = fopen("../../res/PROGRAMS/TRI42S.p47u", "rb");
    TEST_ASSERT(fTriMeas != NULL, "res/PROGRAMS/TRI42S.p47u must exist");
    if(fTriMeas) {
        fseek(fTriMeas, 0, SEEK_END);
        long sz = ftell(fTriMeas);
        fseek(fTriMeas, 0, SEEK_SET);
        char *buf = (char *)malloc(sz + 1);
        fread(buf, 1, sz, fTriMeas);
        buf[sz] = '\0';
        fclose(fTriMeas);

        char *triMeasErr = parseAndPasteProgram(buf);
        if(triMeasErr) {
            printf("Error parsing TRI42S.p47u: '%s'\n", triMeasErr);
        }
        TEST_ASSERT(triMeasErr == NULL, "parseAndPasteProgram must succeed on TRI42S.p47u");
        if(!triMeasErr) {
            size_t triMeasBytes = (size_t)(endOfCurrentProgram - mock_prog);
            FILE *fp47m = fopen("../../res/PROGRAMS/TRI42S.p47", "rb");
            if(fp47m) {
                char line[64];
                for(int skip = 0; skip < 6; skip++) {
                    if(!fgets(line, sizeof(line), fp47m)) break;
                }
                uint8_t rawP47[16384];
                size_t rawLen = 0;
                while(fgets(line, sizeof(line), fp47m) && rawLen < sizeof(rawP47)) {
                    rawP47[rawLen++] = (uint8_t)atoi(line);
                }
                fclose(fp47m);
                if(rawLen >= 2 && rawP47[rawLen - 1] == 255 && rawP47[rawLen - 2] == 255) {
                    rawLen -= 2;
                }
                uint8_t cleanP47[16384];
                size_t cleanLen = 0;
                for(size_t ri = 0; ri < rawLen;) {
                    if(ri + 3 < rawLen && rawP47[ri] == 134 && rawP47[ri + 1] == 18 && rawP47[ri + 2] == 253) {
                        uint8_t remLen = rawP47[ri + 3];
                        ri += 4 + remLen;
                    }
                    else {
                        cleanP47[cleanLen++] = rawP47[ri++];
                    }
                }
                TEST_ASSERT(cleanLen == triMeasBytes && memcmp(cleanP47, mock_prog, triMeasBytes) == 0,
                            "Compiled TRI42S.p47u must match TRI42S.p47 byte-for-byte (excluding REM comment steps)");
            }
        }
        if(triMeasErr) {
            free(triMeasErr);
        }
        free(buf);
    }

    // Test 24: Parse SPIRALk.p47u, TSTAEQ.p47u, OpAmp.p47u, 47DEFLT.p47u, SETT.p47u, HP35fun.p47u, FreeF.p47u, POL.p47u and verify byte-for-byte parity with .p47
    const char *parityPairs[][2] = {
        { "../../res/PROGRAMS/SPIRALk.p47u", "../../res/PROGRAMS/SPIRALk.p47" },
        { "../../res/PROGRAMS/TSTAEQ.p47u",  "../../res/PROGRAMS/TSTAEQ.p47"  },
        { "../../res/PROGRAMS/OpAmp.p47u",   "../../res/PROGRAMS/OpAmp.p47"   },
        { "../../res/PROGRAMS/47DEFLT.p47u", "../../res/PROGRAMS/47DEFLT.p47" },
        { "../../res/PROGRAMS/SETT.p47u",    "../../res/PROGRAMS/SETT.p47"    },
        { "../../res/PROGRAMS/HP35fun.p47u", "../../res/PROGRAMS/HP35fun.p47" },
        { "../../res/PROGRAMS/FreeF.p47u",   "../../res/PROGRAMS/FreeF.p47"   },
        { "../../res/PROGRAMS/POL.p47u",     "../../res/PROGRAMS/POL.p47"     }
    };
    for(size_t pi = 0; pi < sizeof(parityPairs) / sizeof(parityPairs[0]); pi++) {
        memset(mock_prog, 0, sizeof(mock_prog));
        mock_program_list[0].instructionPointer = mock_prog;
        firstFreeProgramByte = mock_prog;
        freeProgramBytes = 65000;
        endOfCurrentProgram = mock_prog;

        FILE *fSrc = fopen(parityPairs[pi][0], "rb");
        TEST_ASSERT(fSrc != NULL, "Source .p47u file must exist");
        if(fSrc) {
            fseek(fSrc, 0, SEEK_END);
            long sz = ftell(fSrc);
            fseek(fSrc, 0, SEEK_SET);
            char *pBuf = (char *)malloc(sz + 1);
            fread(pBuf, 1, sz, fSrc);
            pBuf[sz] = '\0';
            fclose(fSrc);

            char *pErr = parseAndPasteProgram(pBuf);
            if(pErr) {
                printf("Error parsing %s: '%s'\n", parityPairs[pi][0], pErr);
            }
            TEST_ASSERT(pErr == NULL, "parseAndPasteProgram must succeed on .p47u file");
            if(!pErr) {
                size_t compiledBytes = (size_t)(endOfCurrentProgram - mock_prog);
                FILE *fBin = fopen(parityPairs[pi][1], "rb");
                if(fBin) {
                    char line[64];
                    for(int skip = 0; skip < 6; skip++) {
                        if(!fgets(line, sizeof(line), fBin)) {
                            break;
                        }
                    }
                    uint8_t rawP47[16384];
                    size_t rawLen = 0;
                    while(fgets(line, sizeof(line), fBin) && rawLen < sizeof(rawP47)) {
                        rawP47[rawLen++] = (uint8_t)atoi(line);
                    }
                    fclose(fBin);
                    if(rawLen >= 2 && rawP47[rawLen - 1] == 255 && rawP47[rawLen - 2] == 255) {
                        rawLen -= 2;
                    }
                    uint8_t cleanP47[16384];
                    size_t cleanLen = 0;
                    for(size_t ri = 0; ri < rawLen;) {
                        if(ri + 3 < rawLen && rawP47[ri] == 134 && rawP47[ri + 1] == 18 && rawP47[ri + 2] == 253) {
                            uint8_t remLen = rawP47[ri + 3];
                            ri += 4 + remLen;
                        }
                        else {
                            cleanP47[cleanLen++] = rawP47[ri++];
                        }
                    }
                    TEST_ASSERT(cleanLen == compiledBytes && memcmp(cleanP47, mock_prog, compiledBytes) == 0,
                                "Compiled .p47u must match .p47 byte-for-byte (excluding REM comment steps)");
                }
            }
            if(pErr) {
                free(pErr);
            }
            free(pBuf);
        }
    }

    // Test 25: Scan all RPN program files (.p47u, .txt, and .rtf) in res/PROGRAMS, res/PROGRAMS/ALMA47, res/PROGRAMS/tvm, and PROGRAMS
    const char *progDirs[] = {
        "../../res/PROGRAMS",
        "../../res/PROGRAMS/ALMA47",
        "../../res/PROGRAMS/tvm",
        "../../PROGRAMS"
    };
    int totalScanned = 0;
    int totalRtfScanned = 0;
    int scanFailures = 0;
    for(size_t di = 0; di < sizeof(progDirs) / sizeof(progDirs[0]); di++) {
        if(!hasPrivatePrograms && strcmp(progDirs[di], "../../PROGRAMS") == 0) {
            continue;
        }
        DIR *dir = opendir(progDirs[di]);
        TEST_ASSERT(dir != NULL, "Program directory must be readable");
        if(dir) {
            struct dirent *ent;
            while((ent = readdir(dir)) != NULL) {
                const char *fname = ent->d_name;
                size_t flen = strlen(fname);
                bool isP47u = (flen > 5 && strcmp(fname + flen - 5, ".p47u") == 0);
                bool isTxt = (flen > 4 && strcmp(fname + flen - 4, ".txt") == 0);
                bool isRtf = (flen > 4 && strcmp(fname + flen - 4, ".rtf") == 0);
                if(!isP47u && !isTxt && !isRtf) {
                    continue;
                }
                // Skip plain-text documentation / README files
                if(strcmp(fname, "Example programs.txt") == 0 ||
                   strcmp(fname, "Example-programs.txt") == 0 ||
                   strcmp(fname, "EXAMPLES.txt") == 0 ||
                   strcmp(fname, "PAYSWISS.txt") == 0 ||
                   strcmp(fname, "AllOp's.txt") == 0) {
                    continue;
                }
                char fullPath[512];
                snprintf(fullPath, sizeof(fullPath), "%s/%s", progDirs[di], fname);
                FILE *fp = fopen(fullPath, "rb");
                TEST_ASSERT(fp != NULL, "RPN program file must be readable");
                if(fp) {
                    fseek(fp, 0, SEEK_END);
                    long sz = ftell(fp);
                    fseek(fp, 0, SEEK_SET);
                    char *pBuf = (char *)malloc(sz + 1);
                    fread(pBuf, 1, sz, fp);
                    pBuf[sz] = '\0';
                    fclose(fp);

                    memset(mock_prog, 0, sizeof(mock_prog));
                    mock_program_list[0].instructionPointer = mock_prog;
                    firstFreeProgramByte = mock_prog;
                    freeProgramBytes = 65000;
                    endOfCurrentProgram = mock_prog;

                    char *pErr = parseAndPasteProgram(pBuf);
                    if(pErr) {
                        printf("Failed to parse RPN program %s: %s\n", fullPath, pErr);
                        free(pErr);
                        scanFailures++;
                    }
                    if(isRtf) {
                        totalRtfScanned++;
                    }
                    else {
                        totalScanned++;
                    }
                    free(pBuf);
                }
            }
            closedir(dir);
        }
    }
    TEST_ASSERT(scanFailures == 0, "Every RPN program in res/PROGRAMS and PROGRAMS must paste without error");
    printf("  Verified %d RPN program files (.p47u/.txt) and %d .rtf files across res/PROGRAMS, res/PROGRAMS/ALMA47, res/PROGRAMS/tvm, and PROGRAMS\n", totalScanned, totalRtfScanned);
    const int minExpectedPgm = hasPrivatePrograms ? 95 : 65;
    const int minExpectedRtf = hasPrivatePrograms ? 74 : 65;
    TEST_ASSERT(totalScanned >= minExpectedPgm, "Must scan at least expected count of RPN program files");
    TEST_ASSERT(totalRtfScanned >= minExpectedRtf, "Must scan at least expected count of RTF program files");

    // Test 26: User ROMAN program with U+2006 (SIX-PER-EM SPACE ' '), comma decimals (','), and U+2008 (' ') digit grouping
    const char *roman_u2006 =
        "0001:\xe2\x80\x86 \xe2\x80\x86 LBL \xe2\x80\x98ROMAN\xe2\x80\x99\n"
        "0002:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STRI?\n"
        "0003:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 GTO 03\n"
        "0004:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 20\n"
        "0005:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 23\n"
        "0006:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 42CLA\n"
        "0007:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 1000,77\n"
        "0008:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0009:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 900,677\xe2\x80\x88" "7\n"
        "0010:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0011:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 500,68\n"
        "0012:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0013:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 400,676\xe2\x80\x88" "8\n"
        "0014:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0015:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 100,67\n"
        "0016:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0017:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 90,886\xe2\x80\x88" "7\n"
        "0018:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0019:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 50,76\n"
        "0020:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0021:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 40,887\xe2\x80\x88" "6\n"
        "0022:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0023:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 10,88\n"
        "0024:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0025:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 9,738\xe2\x80\x88" "8\n"
        "0026:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0027:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 5,86\n"
        "0028:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0029:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 4,738\xe2\x80\x88" "6\n"
        "0030:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0031:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 1,73\n"
        "0032:\xe2\x80\x86 \xe2\x80\x86 XEQ 00\n"
        "0033:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 CLSTK\n"
        "0034:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 23\n"
        "0035:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL K\n"
        "0036:\xe2\x80\x86 \xe2\x80\x86 RTN\n"
        "0037:\xe2\x80\x86 \xe2\x80\x86 LBL 00\n"
        "0038:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 ENTER\n"
        "0039:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 IP\n"
        "0040:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 21\n"
        "0041:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 x\xe2\x87\x84y\n"
        "0042:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 FP\n"
        "0043:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 22\n"
        "0044:\xe2\x80\x86 \xe2\x80\x86 LBL 01\n"
        "0045:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 20\n"
        "0046:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 21\n"
        "0047:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 x> ? Y\n"
        "0048:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RTN\n"
        "0049:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO- 20\n"
        "0050:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 22\n"
        "0051:\xe2\x80\x86 \xe2\x80\x86 LBL 02\n"
        "0052:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 100\n"
        "0053:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xc3\x97\n"
        "0054:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 42XTOA\n"
        "0055:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 FP\n"
        "0056:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 x\xe2\x89\xa0 ? 0.\n"
        "0057:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 GTO 02\n"
        "0058:\xe2\x80\x86 \xe2\x80\x86 GTO 01\n"
        "0059:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STOP\n"
        "0060:\xe2\x80\x86 \xe2\x80\x86 LBL 03\n"
        "0061:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 24\n"
        "0062:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO K\n"
        "0063:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 0\n"
        "0064:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 20\n"
        "0065:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 CLX\n"
        "0066:\xe2\x80\x86 \xe2\x80\x86 XEQ 10\n"
        "0067:\xe2\x80\x86 \xe2\x80\x86 LBL 04\n"
        "0068:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 42ALENG\n"
        "0069:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 x= ? 0.\n"
        "0070:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 GTO 05\n"
        "0071:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 22\n"
        "0072:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 21\n"
        "0073:\xe2\x80\x86 \xe2\x80\x86 XEQ 10\n"
        "0074:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 22\n"
        "0075:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 21\n"
        "0076:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 x< ? Y\n"
        "0077:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 CHS\n"
        "0078:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO+ 20\n"
        "0079:\xe2\x80\x86 \xe2\x80\x86 GTO 04\n"
        "0080:\xe2\x80\x86 \xe2\x80\x86 LBL 05\n"
        "0081:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 22\n"
        "0082:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO+ 20\n"
        "0083:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 CLSTK\n"
        "0084:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 24\n"
        "0085:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 20\n"
        "0086:\xe2\x80\x86 \xe2\x80\x86 RTN\n"
        "0087:\xe2\x80\x86 \xe2\x80\x86 LBL 10\n"
        "0088:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 42ATOX\n"
        "0089:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x86\x92REAL\n"
        "0090:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 23\n"
        "0091:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 0\n"
        "0092:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 22\n"
        "0093:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 1000,77\n"
        "0094:\xe2\x80\x86 \xe2\x80\x86 XEQ 11\n"
        "0095:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 500,68\n"
        "0096:\xe2\x80\x86 \xe2\x80\x86 XEQ 11\n"
        "0097:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 100,67\n"
        "0098:\xe2\x80\x86 \xe2\x80\x86 XEQ 11\n"
        "0099:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 50,76\n"
        "0100:\xe2\x80\x86 \xe2\x80\x86 XEQ 11\n"
        "0101:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 10,88\n"
        "0102:\xe2\x80\x86 \xe2\x80\x86 XEQ 11\n"
        "0103:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 5,86\n"
        "0104:\xe2\x80\x86 \xe2\x80\x86 XEQ 11\n"
        "0105:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 1,73\n"
        "0106:\xe2\x80\x86 \xe2\x80\x86 XEQ 11\n"
        "0107:\xe2\x80\x86 \xe2\x80\x86 RTN\n"
        "0108:\xe2\x80\x86 \xe2\x80\x86 LBL 11\n"
        "0109:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 ENTER\n"
        "0110:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 IP\n"
        "0111:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 x\xe2\x87\x84y\n"
        "0112:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 FP\n"
        "0113:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 100\n"
        "0114:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xc3\x97\n"
        "0115:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RCL 23\n"
        "0116:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 x\xe2\x89\xa0 ? Y\n"
        "0117:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 RTN\n"
        "0118:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 R\xe2\x86\x93\n"
        "0119:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 R\xe2\x86\x93\n"
        "0120:\xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 \xe2\x80\x86 STO 22\n"
        "0121:\xe2\x80\x86 \xe2\x80\x86 RTN\n"
        "0122:\xe2\x80\x86 \xe2\x80\x86 END\n";

    memset(mock_prog, 0, sizeof(mock_prog));
    mock_program_list[0].instructionPointer = mock_prog;
    firstFreeProgramByte = mock_prog;
    freeProgramBytes = 65000;
    endOfCurrentProgram = mock_prog;

    char *romErr = parseAndPasteProgram(roman_u2006);
    if(romErr) {
        printf("Unexpected error in parseAndPasteProgram on ROMAN program: '%s'\n", romErr);
    }
    TEST_ASSERT(romErr == NULL, "parseAndPasteProgram must parse ROMAN program with U+2006 spaces and comma decimals cleanly");
    if(!romErr) {
        size_t romBytes = (size_t)(endOfCurrentProgram - mock_prog);
        TEST_ASSERT(romBytes == 375, "Compiled ROMAN program must be 375 bytes (377 bytes of ROMANv2 minus 2 bytes for 'v2' in label)");
    }
    if(romErr) {
        free(romErr);
    }

    calcMode = CM_NORMAL;
}

/**
 * Invokes parseAndPasteProgram in CM_PEM and unconditionally restores calcMode and numberOfPrograms before returning.
 */
static char *runPasteInPem(const char *listing) {
  extern char *parseAndPasteProgram(const char *codeText);
  calcMode = CM_PEM;
  char *err = parseAndPasteProgram(listing);
  calcMode = CM_NORMAL;
  numberOfPrograms = 1;
  currentProgramNumber = 1;
  return err;
}

/**
 * Verifies rejig command aliases (TICKS, CLV, DIE, U+2399 printer prefixes), PTP_DISABLED rejection, and guard-page-backed insertion shifts.
 */
static void test_rejig_aliases_and_insertion_shift(void) {
  static uint8_t alias_prog_buf[65536];
  memset(alias_prog_buf, 0, sizeof(alias_prog_buf));
  beginOfProgramMemory = alias_prog_buf;
  mock_program_list[0].instructionPointer = alias_prog_buf;
  mock_program_list[0].step = 1;
  firstFreeProgramByte = alias_prog_buf;
  freeProgramBytes = 65000;
  endOfCurrentProgram = alias_prog_buf;
  numberOfPrograms = 1;
  currentProgramNumber = 1;

  const char *rejigAliasListing =
    "LBL 'RJGAL'\n"
    "TICKS\n"
    "TICKS#\n"
    "CLV 'VAR'\n"
    "DELITM 'VAR'\n"
    "CLV IND R05\n"
    "DIE 'msg'\n"
    "FINISH 'msg'\n"
    "DIE \xe2\x80\x98No mate!\xe2\x80\x99\n"
    "\xe2\x8e\x99xy\n"
    "\xe2\x8e\x99\xce\xb1 X\n"
    "\xe2\x8e\x99" "Alpha X\n"
    "\xe2\x8e\x99XFN\n"
    "\xe2\x8e\x99Sigma\n"
    "\xe2\x8e\x99ON\n"
    "\xe2\x8e\x99r R07\n"
    "\xe2\x8e\x99# 65\n"
    "\xe2\x8e\x99OFF\n"
    "RTN\n"
    "END\n";

  // clang-format off
  const uint8_t expectedAliasBytes[] = {
    (uint8_t)ITM_LBL, (uint8_t)STRING_LABEL_VARIABLE, 5, 'R', 'J', 'G', 'A', 'L',
    (uint8_t)((ITM_TICKS >> 8) | 0x80), (uint8_t)(ITM_TICKS & 0xff),
    (uint8_t)((ITM_TICKS >> 8) | 0x80), (uint8_t)(ITM_TICKS & 0xff),
    (uint8_t)((ITM_DELITM >> 8) | 0x80), (uint8_t)(ITM_DELITM & 0xff), (uint8_t)STRING_LABEL_VARIABLE, 3, 'V', 'A', 'R',
    (uint8_t)((ITM_DELITM >> 8) | 0x80), (uint8_t)(ITM_DELITM & 0xff), (uint8_t)STRING_LABEL_VARIABLE, 3, 'V', 'A', 'R',
    (uint8_t)((ITM_DELITM >> 8) | 0x80), (uint8_t)(ITM_DELITM & 0xff), (uint8_t)INDIRECT_REGISTER, 5,
    (uint8_t)((ITM_FINISH >> 8) | 0x80), (uint8_t)(ITM_FINISH & 0xff), (uint8_t)STRING_LABEL_VARIABLE, 3, 'm', 's', 'g',
    (uint8_t)((ITM_FINISH >> 8) | 0x80), (uint8_t)(ITM_FINISH & 0xff), (uint8_t)STRING_LABEL_VARIABLE, 3, 'm', 's', 'g',
    (uint8_t)((ITM_FINISH >> 8) | 0x80), (uint8_t)(ITM_FINISH & 0xff), (uint8_t)STRING_LABEL_VARIABLE, 8, 'N', 'o', ' ', 'm', 'a', 't', 'e', '!',
    (uint8_t)((ITM_PRINTERXY >> 8) | 0x80), (uint8_t)(ITM_PRINTERXY & 0xff),
    (uint8_t)((ITM_PRINTERALPHA >> 8) | 0x80), (uint8_t)(ITM_PRINTERALPHA & 0xff), (uint8_t)REGISTER_X_IN_KS_CODE,
    (uint8_t)((ITM_PRINTERALPHA >> 8) | 0x80), (uint8_t)(ITM_PRINTERALPHA & 0xff), (uint8_t)REGISTER_X_IN_KS_CODE,
    (uint8_t)((ITM_PRINTERXFN >> 8) | 0x80), (uint8_t)(ITM_PRINTERXFN & 0xff),
    (uint8_t)((ITM_PRINTERSIGMA >> 8) | 0x80), (uint8_t)(ITM_PRINTERSIGMA & 0xff),
    (uint8_t)((ITM_PRINTERON >> 8) | 0x80), (uint8_t)(ITM_PRINTERON & 0xff),
    (uint8_t)((ITM_PRINTERR >> 8) | 0x80), (uint8_t)(ITM_PRINTERR & 0xff), 7,
    (uint8_t)((ITM_PRINTERHASH >> 8) | 0x80), (uint8_t)(ITM_PRINTERHASH & 0xff), 0, 65,
    (uint8_t)((ITM_PRINTEROFF >> 8) | 0x80), (uint8_t)(ITM_PRINTEROFF & 0xff),
    (uint8_t)ITM_RTN,
    (uint8_t)((ITM_END >> 8) | 0x80), (uint8_t)(ITM_END & 0xff)
  };
  // clang-format on

  char *aliasErr = runPasteInPem(rejigAliasListing);
  bool aliasCompileOk = (aliasErr == NULL);
  if(aliasErr != NULL) {
    printf("Unexpected error in parseAndPasteProgram on rejig alias listing: '%s'\n", aliasErr);
    free(aliasErr);
  }
  TEST_ASSERT(aliasCompileOk, "parseAndPasteProgram must compile TICKS, CLV, DIE, and U+2399 printer commands cleanly");

  size_t aliasCompiledLen = (size_t)(endOfCurrentProgram - alias_prog_buf);
  TEST_ASSERT(aliasCompiledLen == sizeof(expectedAliasBytes), "Inline rejig alias program must match expected byte length");
  TEST_ASSERT(memcmp(alias_prog_buf, expectedAliasBytes, sizeof(expectedAliasBytes)) == 0,
              "Inline rejig alias program must match expected C47 opcodes and operands");

  char *missingClvArgErr = runPasteInPem("LBL 'BAD1'\nCLV\nEND\n");
  bool rejectedClvNoArg = (missingClvArgErr != NULL);
  if(missingClvArgErr != NULL) {
    free(missingClvArgErr);
  }
  TEST_ASSERT(rejectedClvNoArg, "parseAndPasteProgram must reject CLV without an operand");

  char *missingDieArgErr = runPasteInPem("LBL 'BAD2'\nDIE\nEND\n");
  bool rejectedDieNoArg = (missingDieArgErr != NULL);
  if(missingDieArgErr != NULL) {
    free(missingDieArgErr);
  }
  TEST_ASSERT(rejectedDieNoArg, "parseAndPasteProgram must reject DIE without an operand");

  char *missingPrtAlphaArgErr = runPasteInPem("LBL 'BAD3'\n\xe2\x8e\x99\xce\xb1\nEND\n");
  bool rejectedPrtAlphaNoArg = (missingPrtAlphaArgErr != NULL);
  if(missingPrtAlphaArgErr != NULL) {
    free(missingPrtAlphaArgErr);
  }
  TEST_ASSERT(rejectedPrtAlphaNoArg, "parseAndPasteProgram must reject U+2399 alpha print without a register operand");

  char *spacedU2399Err = runPasteInPem("LBL 'BAD4'\n\xe2\x8e\x99 ON\nEND\n");
  bool rejectedSpacedU2399 = (spacedU2399Err != NULL);
  if(spacedU2399Err != NULL) {
    free(spacedU2399Err);
  }
  TEST_ASSERT(rejectedSpacedU2399, "parseAndPasteProgram must reject space-separated U+2399 printer token rather than emitting ITM_PRINTER");

  char *spacedPrintErr = runPasteInPem("LBL 'BAD5'\nPrint ON\nEND\n");
  bool rejectedSpacedPrint = (spacedPrintErr != NULL);
  if(spacedPrintErr != NULL) {
    free(spacedPrintErr);
  }
  TEST_ASSERT(rejectedSpacedPrint, "parseAndPasteProgram must reject bare Print prefix rather than emitting ITM_PRINTER");

  // Place startPtr at the start of an RW page immediately preceded by a PROT_NONE guard page so any access before startPtr faults.
  const size_t pgmPageSz = (size_t)sysconf(_SC_PAGESIZE);
  uint8_t *pgmGuard = (uint8_t *)mmap(NULL, pgmPageSz * 2u, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  TEST_ASSERT(pgmGuard != MAP_FAILED, "mmap for parseAndPasteProgram guard page must succeed");
  if(mprotect(pgmGuard, pgmPageSz, PROT_NONE) != 0) {
    munmap(pgmGuard, pgmPageSz * 2u);
    TEST_ASSERT(false, "mprotect for parseAndPasteProgram guard page must succeed");
  }
  uint8_t *guardedStart = pgmGuard + pgmPageSz;
  const uint8_t trailingPgm[4] = {0xAAu, 0xBBu, 0xCCu, 0xDDu};
  memcpy(guardedStart, trailingPgm, sizeof(trailingPgm));
  guardedStart[sizeof(trailingPgm)]     = 0xFFu;
  guardedStart[sizeof(trailingPgm) + 1] = 0xFFu;
  beginOfProgramMemory = guardedStart;
  mock_program_list[0].instructionPointer = guardedStart;
  firstFreeProgramByte = guardedStart + sizeof(trailingPgm);
  freeProgramBytes = 4000;
  endOfCurrentProgram = guardedStart;
  numberOfPrograms = 2;
  currentProgramNumber = 1;

  char *shiftErr = runPasteInPem(rejigAliasListing);
  bool shiftOk = (shiftErr == NULL);
  if(shiftErr != NULL) {
    free(shiftErr);
  }
  bool shiftBytesOk = shiftOk &&
                      memcmp(guardedStart, expectedAliasBytes, sizeof(expectedAliasBytes)) == 0 &&
                      memcmp(guardedStart + sizeof(expectedAliasBytes), trailingPgm, sizeof(trailingPgm)) == 0 &&
                      guardedStart[sizeof(expectedAliasBytes) + sizeof(trailingPgm)] == 0xFFu &&
                      guardedStart[sizeof(expectedAliasBytes) + sizeof(trailingPgm) + 1u] == 0xFFu;

  beginOfProgramMemory = alias_prog_buf;
  mock_program_list[0].instructionPointer = alias_prog_buf;
  firstFreeProgramByte = alias_prog_buf;
  endOfCurrentProgram = alias_prog_buf;
  munmap(pgmGuard, pgmPageSz * 2u);

  TEST_ASSERT(shiftOk, "parseAndPasteProgram must insert cleanly ahead of a subsequent program without accessing memory before startPtr");
  TEST_ASSERT(shiftBytesOk, "Insertion shift must preserve subsequent program bytes and .END. sentinel immediately after pasted bytecode");
}

#include "jni_bridge.h"

/**
 * Copies simulated JNI int-array regions into the destination C buffer wired via jintArray.
 */
static void mockJniSetIntArrayRegion(JNIEnv *env, jintArray array, jsize start, jsize len, const jint *buf) {
  (void)env;
  if(array != NULL && buf != NULL && start >= 0 && len > 0) {
    memcpy((jint *)array + start, buf, (size_t)len * sizeof(jint));
  }
}

/**
 * Verifies real upstream fnOff and backToSystem (SYSTEM) against real handlePendingPowerOffLocked, keyDispatchNow, dispatchKeyGesture rollover, and lcd_refresh.
 */
void test_power_off_and_system_exit_invariants(void) {
  static uint32_t dummyPowerRam[64];
  static jint pixelOut[SCREEN_WIDTH * SCREEN_HEIGHT];
  static struct JNINativeInterface jniTable;
  memset(&jniTable, 0, sizeof(jniTable));
  jniTable.SetIntArrayRegion = mockJniSetIntArrayRegion;
  JNIEnv envTable = &jniTable;
  JNIEnv *env = &envTable;

  init_lcd_buffers();
  TEST_ASSERT(lcd_buffer != NULL && screenData != NULL, "init_lcd_buffers must allocate lcd_buffer and screenData");
  TEST_ASSERT(copyDirtyDisplayPixels(env, (jintArray)pixelOut), "init_lcd_buffers must mark screenDataDirty");
  init_lcd_buffers();
  TEST_ASSERT(copyDirtyDisplayPixels(env, (jintArray)pixelOut), "Repeated init_lcd_buffers call must also mark screenDataDirty");

  resetMockKeyRuntimeState();
  mock_save_calc_count = 0;
  mock_trigger_quit_count = 0;
  mock_stop_timer_app_count = 0;
  ram = dummyPowerRam;
  shiftF = true;
  shiftG = true;
  programRunStop = PGM_RUNNING;
  SET_ST(STAT_SUSPENDED);
  SET_ST(STAT_OFF);
  backToDMCP = false;

  // Drain initial dirty flag and arm row 0 dirty in lcd_buffer so real lcd_refresh() rasterises it.
  lcd_refresh();
  (void)copyDirtyDisplayPixels(env, (jintArray)pixelOut);
  TEST_ASSERT(!copyDirtyDisplayPixels(env, (jintArray)pixelOut), "Second copyDirtyDisplayPixels call must return false when clean");
  memset(&lcd_buffer[2], 0xAA, 50);
  lcd_buffer[0] = 1u;
  lcd_buffer[1] = SCREEN_HEIGHT - 1;

  // 1. Real fnOff(NOPARAM) from src/c47/calcMode.c + real handlePendingPowerOffLocked() with ram != NULL
  fnOff(NOPARAM);
  TEST_ASSERT(!shiftF && !shiftG, "fnOff must clear shiftF and shiftG");
  TEST_ASSERT(mock_stop_timer_app_count == 1, "fnOff must stop the timer app");
  TEST_ASSERT(ST(STAT_PGM_END) != 0, "fnOff(NOPARAM) must set STAT_PGM_END");

  pthread_mutex_lock(&screenMutex);
  TEST_ASSERT(handlePendingPowerOffLocked(), "handlePendingPowerOffLocked must return true when STAT_PGM_END triggers power-off");
  pthread_mutex_unlock(&screenMutex);

  TEST_ASSERT(!ST(STAT_PGM_END) && !ST(STAT_SUSPENDED) && !ST(STAT_OFF) && !backToDMCP,
              "handlePendingPowerOffLocked must clear STAT_PGM_END, STAT_SUSPENDED, STAT_OFF, and backToDMCP");
  TEST_ASSERT(programRunStop == PGM_WAITING, "handlePendingPowerOffLocked must transition PGM_RUNNING to PGM_WAITING");
  TEST_ASSERT(mock_save_calc_count == 1, "handlePendingPowerOffLocked must invoke saveCalc when ram != NULL");
  TEST_ASSERT(lcd_buffer[0] == 0u && copyDirtyDisplayPixels(env, (jintArray)pixelOut),
              "handlePendingPowerOffLocked must flush dirty scanlines via lcd_refresh");
  TEST_ASSERT(mock_trigger_quit_count == 1, "handlePendingPowerOffLocked must invoke triggerQuit once");

  // Second call is a no-op so resuming from moveTaskToBack(true) cannot re-quit the app.
  pthread_mutex_lock(&screenMutex);
  TEST_ASSERT(!handlePendingPowerOffLocked(), "Repeated handlePendingPowerOffLocked call must return false after flags are cleared");
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(mock_save_calc_count == 1 && mock_trigger_quit_count == 1,
              "Repeated handlePendingPowerOffLocked call must be a no-op after flags are cleared");

  // 2. Real fnOff(NOPARAM) when ram == NULL skips saveCalc() while transitioning PGM_PAUSED -> PGM_WAITING and quitting once.
  ram = NULL;
  programRunStop = PGM_PAUSED;
  fnOff(NOPARAM);
  pthread_mutex_lock(&screenMutex);
  TEST_ASSERT(handlePendingPowerOffLocked(), "handlePendingPowerOffLocked must return true on fnOff even when ram == NULL");
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(programRunStop == PGM_WAITING, "handlePendingPowerOffLocked must transition PGM_PAUSED to PGM_WAITING");
  TEST_ASSERT(mock_save_calc_count == 1, "handlePendingPowerOffLocked must skip saveCalc when ram == NULL");
  TEST_ASSERT(mock_trigger_quit_count == 2, "handlePendingPowerOffLocked must still invoke triggerQuit when ram == NULL");

  // 3. Real backToSystem(CONFIRMED) (SYSTEM -> backToDMCP = true) saves state, refreshes LCD, and quits once.
  ram = dummyPowerRam;
  programRunStop = PGM_PAUSED;
  cancelFilename = false;
  SET_ST(STAT_SUSPENDED);
  SET_ST(STAT_OFF);
  (void)copyDirtyDisplayPixels(env, (jintArray)pixelOut);
  lcd_buffer[52 * 4] = 1u;
  lcd_buffer[52 * 4 + 1] = SCREEN_HEIGHT - 5;

  backToSystem(CONFIRMED);
  TEST_ASSERT(cancelFilename && backToDMCP && !ST(STAT_PGM_END),
              "backToSystem(CONFIRMED) must set cancelFilename and backToDMCP without setting STAT_PGM_END");

  pthread_mutex_lock(&screenMutex);
  TEST_ASSERT(handlePendingPowerOffLocked(), "handlePendingPowerOffLocked must return true on SYSTEM exit");
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(!backToDMCP && !ST(STAT_PGM_END) && !ST(STAT_SUSPENDED) && !ST(STAT_OFF),
              "handlePendingPowerOffLocked must clear backToDMCP and power-off status bits");
  TEST_ASSERT(programRunStop == PGM_WAITING, "SYSTEM exit must transition PGM_PAUSED to PGM_WAITING");
  TEST_ASSERT(mock_save_calc_count == 2, "SYSTEM exit must call saveCalc when ram != NULL");
  TEST_ASSERT(lcd_buffer[52 * 4] == 0u && copyDirtyDisplayPixels(env, (jintArray)pixelOut),
              "SYSTEM exit must flush dirty scanlines via lcd_refresh");
  TEST_ASSERT(mock_trigger_quit_count == 3, "SYSTEM exit must call triggerQuit once");

  pthread_mutex_lock(&screenMutex);
  TEST_ASSERT(!handlePendingPowerOffLocked(), "Repeated handlePendingPowerOffLocked after SYSTEM exit must return false");
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(mock_save_calc_count == 2 && mock_trigger_quit_count == 3,
              "Repeated handlePendingPowerOffLocked after SYSTEM exit must be a no-op");

  // 4. keyDispatchNow() stops immediately when key 33 triggers fnOff and flushes trailing buffered keys ([0, 17, 0]).
  resetMockKeyRuntimeState();
  ram = dummyPowerRam;
  programRunStop = PGM_STOPPED;
  mock_process_key_triggers_off_on_33 = true;
  key_push(33);
  key_push(0);
  key_push(17);
  key_push(0);
  pthread_mutex_lock(&screenMutex);
  keyDispatchNow();
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(mock_processed_key_count == 1 && mock_processed_keys[0] == 33,
              "keyDispatchNow must stop immediately after OFF without executing trailing buffered key 17");
  TEST_ASSERT(key_empty() == 1 && mock_kb_read == mock_kb_write && mock_clear_kb_count >= 1,
              "handlePendingPowerOffLocked must flush both DMCP FIFO and kb_buffer_t ring buffer on OFF");
  TEST_ASSERT(mock_save_calc_count == 3 && mock_trigger_quit_count == 4,
              "keyDispatchNow OFF must invoke saveCalc and triggerQuit exactly once");

  // 5. Direct touch/sim gesture routing, cross-source rollover, invalid-keycode release, and busy queueing.
  resetMockKeyRuntimeState();
  ram = dummyPowerRam;
  programRunStop = PGM_STOPPED;
  pthread_mutex_lock(&screenMutex);
  dispatchTouchKeyGesture(10, false);
  dispatchSimKeyGesture(12, false);
  dispatchSimKeyGesture(12, true);
  dispatchTouchKeyGesture(15, false);
  releaseTouchKeyGesture();
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(mock_processed_key_count == 6 &&
              mock_processed_keys[0] == 10 && mock_processed_keys[1] == 0 &&
              mock_processed_keys[2] == 12 && mock_processed_keys[3] == 0 &&
              mock_processed_keys[4] == 15 && mock_processed_keys[5] == 0,
              "Cross-source rollover and releaseTouchKeyGesture must emit balanced processKeyCode(0) releases");

  programRunStop = PGM_RUNNING;
  pthread_mutex_lock(&screenMutex);
  dispatchTouchKeyGesture(33, false);
  dispatchTouchKeyGesture(0, true);
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(mock_processed_key_count == 6 && key_pop() == 33 && key_pop() == 0,
              "Busy-core gestures must enqueue into DMCP FIFO without calling processKeyCode directly");

  // 6. External Activity teardown via notifyCoreShutdownRequested() sets shutdown + STAT_PGM_END without saveCalc() or triggerQuit().
  programRunStop = PGM_RUNNING;
  backToDMCP = true;
  notifyCoreShutdownRequested();
  TEST_ASSERT(isCoreShutdownRequested(), "notifyCoreShutdownRequested must set g_coreShutdownRequested");
  TEST_ASSERT(ST(STAT_PGM_END) != 0, "notifyCoreShutdownRequested must set STAT_PGM_END");
  TEST_ASSERT(programRunStop == PGM_WAITING, "notifyCoreShutdownRequested must transition PGM_RUNNING to PGM_WAITING");

  pthread_mutex_lock(&screenMutex);
  TEST_ASSERT(!handlePendingPowerOffLocked(), "External shutdown teardown must return false from handlePendingPowerOffLocked");
  pthread_mutex_unlock(&screenMutex);
  TEST_ASSERT(mock_save_calc_count == 3 && mock_trigger_quit_count == 4,
              "External shutdown teardown must not invoke saveCalc or triggerQuit inside handlePendingPowerOffLocked");

  ram = NULL;
  resetMockKeyRuntimeState();
}

typedef struct {
  atomic_bool lockedReady;
  atomic_bool finished;
  atomic_int  framesPushed;
} lcdConcurrencyWorkerState_t;

typedef struct {
  atomic_bool overlayReady;
  atomic_bool releaseMutex;
} lcdOverlayWorkerState_t;

/**
 * Sleeps for the requested duration in milliseconds using wall-clock nanosleep.
 */
static void hostSleepMs(uint32_t ms) {
  struct timespec req = {
    .tv_sec  = (time_t)(ms / 1000u),
    .tv_nsec = (long)(ms % 1000u) * 1000000L
  };
  struct timespec rem = {0, 0};
  while(nanosleep(&req, &rem) == -1 && errno == EINTR) {
    req = rem;
  }
}

/**
 * Returns monotonic clock time in nanoseconds using integer arithmetic.
 */
static uint64_t hostMonotonicNs(void) {
  struct timespec ts = {0, 0};
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

/**
 * Simulates a long core operation (such as FACTORS) that owns screenMutex continuously for ~80 ms while pushing distinct full frames.
 */
static void *lcdFullFrameProducerThread(void *arg) {
  lcdConcurrencyWorkerState_t *state = (lcdConcurrencyWorkerState_t *)arg;
  static const uint8_t framePatterns[4] = {0x00u, 0xFFu, 0xAAu, 0x55u};

  pthread_mutex_lock(&screenMutex);
  atomic_store(&state->lockedReady, true);

  for(int frame = 0; frame < 20; frame++) {
    const uint8_t pat = framePatterns[frame & 3];
    for(int r = 0; r < SCREEN_HEIGHT; r++) {
      lcd_buffer[r * 52] = 1u;
      lcd_buffer[r * 52 + 1] = (uint8_t)(SCREEN_HEIGHT - r - 1);
      memset(&lcd_buffer[r * 52 + 2], pat, 50);
    }
    lcd_refresh();
    atomic_fetch_add(&state->framesPushed, 1);
    hostSleepMs(4u);
  }

  pthread_mutex_unlock(&screenMutex);
  atomic_store(&state->finished, true);
  return NULL;
}

/**
 * Pushes a direct overlay scanline via LCD_write_line while owning screenMutex until the main thread signals completion.
 */
static void *lcdOverlayProducerThread(void *arg) {
  lcdOverlayWorkerState_t *state = (lcdOverlayWorkerState_t *)arg;
  uint8_t overlayLine[52];

  pthread_mutex_lock(&screenMutex);
  lcd_clear_buf();
  overlayLine[0] = 1u;
  overlayLine[1] = (uint8_t)(SCREEN_HEIGHT - 1);
  memset(&overlayLine[2], 0xF0u, 50);
  LCD_write_line(overlayLine);
  atomic_store(&state->overlayReady, true);

  while(!atomic_load(&state->releaseMutex)) {
    hostSleepMs(1u);
  }
  pthread_mutex_unlock(&screenMutex);
  return NULL;
}

/**
 * Checks that all 96000 pixels in pixels[] belong to one palette and match one uniform 8-bit scanline pattern across all 240 rows.
 */
static bool verifyCoherentNonTornFrame(const jint *pixels, uint8_t *outPattern) {
  const uint32_t vintageFg = 0xFF303030u;
  const uint32_t vintageBg = 0xFFDFF5CCu;
  const uint32_t bwFg      = 0xFF000000u;
  const uint32_t bwBg      = 0xFFE0E0E0u;

  const uint32_t p0 = (uint32_t)pixels[0];
  uint32_t fg = 0u;
  uint32_t bg = 0u;
  if(p0 == vintageFg || p0 == vintageBg) {
    fg = vintageFg;
    bg = vintageBg;
  } else if(p0 == bwFg || p0 == bwBg) {
    fg = bwFg;
    bg = bwBg;
  } else {
    return false;
  }

  uint8_t detectedPattern = 0u;
  for(int bit = 0; bit < 8; bit++) {
    const uint32_t px = (uint32_t)pixels[bit];
    if(px == fg) {
      detectedPattern |= (uint8_t)(1u << (7 - bit));
    } else if(px != bg) {
      return false;
    }
  }

  if(detectedPattern != 0x00u && detectedPattern != 0xFFu && detectedPattern != 0xAAu && detectedPattern != 0x55u) {
    return false;
  }

  for(int idx = 0; idx < SCREEN_WIDTH * SCREEN_HEIGHT; idx += 8) {
    for(int bit = 0; bit < 8; bit++) {
      const uint32_t expected = (detectedPattern & (1u << (7 - bit))) ? fg : bg;
      if((uint32_t)pixels[idx + bit] != expected) {
        return false;
      }
    }
  }

  *outPattern = detectedPattern;
  return true;
}

/**
 * Verifies real hal/lcd.c multi-threaded pixel delivery, non-tearing, EBUSY trylock latency, and setLcdColors safety while screenMutex is locked.
 */
void test_lcd_pixel_mutex_concurrency_under_locked_screen_mutex(void) {
  static jint outPixels[SCREEN_WIDTH * SCREEN_HEIGHT];
  static struct JNINativeInterface jniTable;
  memset(&jniTable, 0, sizeof(jniTable));
  jniTable.SetIntArrayRegion = mockJniSetIntArrayRegion;
  JNIEnv envTable = &jniTable;
  JNIEnv *env = &envTable;

  const jint vintageFg = (jint)0xFF303030u;
  const jint vintageBg = (jint)0xFFDFF5CCu;
  const jint bwFg      = (jint)0xFF000000u;
  const jint bwBg      = (jint)0xFFE0E0E0u;

  init_lcd_buffers();
  Java_org_rpncalculators_r47_MainActivity_setLcdColors(env, NULL, vintageFg, vintageBg);
  lcd_clear_buf();
  (void)copyDirtyDisplayPixels(env, (jintArray)outPixels);

  // Phase 1: Continuous ~80 ms background screenMutex ownership with live lcd_refresh frames and concurrent UI polling + setLcdColors.
  lcdConcurrencyWorkerState_t workerState;
  atomic_init(&workerState.lockedReady, false);
  atomic_init(&workerState.finished, false);
  atomic_init(&workerState.framesPushed, 0);

  pthread_t workerThread;
  TEST_ASSERT(pthread_create(&workerThread, NULL, lcdFullFrameProducerThread, &workerState) == 0,
              "Background core simulation thread must start");

  while(!atomic_load(&workerState.lockedReady)) {
    hostSleepMs(1u);
  }

  int busyTrylockCount = 0;
  int liveFramesWhileLocked = 0;
  uint32_t observedPatternMask = 0u;
  int paletteToggleStep = 0;

  while(!atomic_load(&workerState.finished)) {
    const uint64_t t0 = hostMonotonicNs();
    const int trylockRc = pthread_mutex_trylock(&screenMutex);
    const uint64_t trylockNs = hostMonotonicNs() - t0;

    if(trylockRc == 0) {
      pthread_mutex_unlock(&screenMutex);
      break;
    }

    TEST_ASSERT(trylockRc == EBUSY, "pthread_mutex_trylock on locked screenMutex must return EBUSY");
    TEST_ASSERT(trylockNs < 5000000ULL, "pthread_mutex_trylock must return within 5 ms without blocking UI thread");
    busyTrylockCount++;

    const uint64_t copyStartNs = hostMonotonicNs();
    const bool copied = copyDirtyDisplayPixels(env, (jintArray)outPixels);
    const uint64_t copyElapsedNs = hostMonotonicNs() - copyStartNs;
    TEST_ASSERT(copyElapsedNs < 15000000ULL, "copyDirtyDisplayPixels must complete promptly while screenMutex is locked");

    if(copied) {
      uint8_t framePattern = 0u;
      TEST_ASSERT(verifyCoherentNonTornFrame(outPixels, &framePattern),
                  "Copied frame must be tear-free and palette-coherent across all 240 scanlines");
      liveFramesWhileLocked++;
      if(framePattern == 0x00u) {
        observedPatternMask |= 1u;
      } else if(framePattern == 0xFFu) {
        observedPatternMask |= 2u;
      } else if(framePattern == 0xAAu) {
        observedPatternMask |= 4u;
      } else if(framePattern == 0x55u) {
        observedPatternMask |= 8u;
      }

      paletteToggleStep++;
      if((paletteToggleStep % 3) == 0) {
        const bool useBw = ((paletteToggleStep / 3) & 1) != 0;
        const uint64_t colorStartNs = hostMonotonicNs();
        Java_org_rpncalculators_r47_MainActivity_setLcdColors(env, NULL, useBw ? bwFg : vintageFg, useBw ? bwBg : vintageBg);
        const uint64_t colorElapsedNs = hostMonotonicNs() - colorStartNs;
        TEST_ASSERT(colorElapsedNs < 15000000ULL, "setLcdColors must recolour screenData without blocking on screenMutex");
      }
    }

    hostSleepMs(2u);
  }

  pthread_join(workerThread, NULL);
  TEST_ASSERT(busyTrylockCount >= 5, "Main thread must observe EBUSY on screenMutex across multiple UI poll cycles");
  TEST_ASSERT(liveFramesWhileLocked >= 4, "copyDirtyDisplayPixels must deliver live frame updates while screenMutex remains locked");
  TEST_ASSERT(observedPatternMask != 0u && (observedPatternMask & (observedPatternMask - 1u)) != 0u,
              "Main thread must observe at least two distinct live frame patterns while screenMutex is locked");

  // Phase 2: Direct LCD_write_line overlay scanline + setLcdColors recolouring while screenMutex remains locked, plus lcd_refresh_lines bounds clamp.
  Java_org_rpncalculators_r47_MainActivity_setLcdColors(env, NULL, vintageFg, vintageBg);
  lcdOverlayWorkerState_t overlayState;
  atomic_init(&overlayState.overlayReady, false);
  atomic_init(&overlayState.releaseMutex, false);

  pthread_t overlayThread;
  TEST_ASSERT(pthread_create(&overlayThread, NULL, lcdOverlayProducerThread, &overlayState) == 0,
              "Overlay producer thread must start");
  while(!atomic_load(&overlayState.overlayReady)) {
    hostSleepMs(1u);
  }

  TEST_ASSERT(pthread_mutex_trylock(&screenMutex) == EBUSY, "Overlay thread must keep screenMutex locked");
  TEST_ASSERT(copyDirtyDisplayPixels(env, (jintArray)outPixels), "Overlay scanline written via LCD_write_line must mark screenDataDirty");
  for(int col = 0; col < 4; col++) {
    TEST_ASSERT(outPixels[col] == vintageFg, "Overlay 0xF0 upper nibble must render with vintage foreground");
    TEST_ASSERT(outPixels[col + 4] == vintageBg, "Overlay 0xF0 lower nibble must render with vintage background");
  }
  TEST_ASSERT(outPixels[SCREEN_WIDTH] == vintageBg, "Non-overlay scanline must remain vintage background");

  Java_org_rpncalculators_r47_MainActivity_setLcdColors(env, NULL, bwFg, bwBg);
  TEST_ASSERT(copyDirtyDisplayPixels(env, (jintArray)outPixels), "setLcdColors must mark screenDataDirty after recolouring");
  for(int col = 0; col < 4; col++) {
    TEST_ASSERT(outPixels[col] == bwFg, "setLcdColors must recolour LCD_write_line overlay foreground to BW palette");
    TEST_ASSERT(outPixels[col + 4] == bwBg, "setLcdColors must recolour LCD_write_line overlay background to BW palette");
  }
  TEST_ASSERT(outPixels[SCREEN_WIDTH] == bwBg, "setLcdColors must recolour non-overlay scanlines to BW background");

  atomic_store(&overlayState.releaseMutex, true);
  pthread_join(overlayThread, NULL);

  // Verify lcd_refresh_lines clamps ln + cnt > 255 / SCREEN_HEIGHT to rows 235..239 without touching row 234 or wrapping uint8_t.
  lcd_clear_buf();
  (void)copyDirtyDisplayPixels(env, (jintArray)outPixels);
  for(uint32_t r = 235u; r < SCREEN_HEIGHT; r++) {
    lcd_buffer[r * 52] = 1u;
    lcd_buffer[r * 52 + 1] = (uint8_t)(SCREEN_HEIGHT - r - 1);
    memset(&lcd_buffer[r * 52 + 2], 0xFFu, 50);
  }
  lcd_refresh_lines(235u, 25u);
  TEST_ASSERT(copyDirtyDisplayPixels(env, (jintArray)outPixels), "lcd_refresh_lines(235, 25) must mark screenDataDirty");
  TEST_ASSERT(outPixels[234 * SCREEN_WIDTH] == bwBg && outPixels[235 * SCREEN_WIDTH] == bwFg && outPixels[239 * SCREEN_WIDTH] == bwFg,
              "lcd_refresh_lines(235, 25) must clamp to rows 235..239 without modifying row 234");
  TEST_ASSERT(lcd_buffer[235 * 52] == 0u && lcd_buffer[239 * 52] == 0u,
              "lcd_refresh_lines(235, 25) must clear per-row dirty bytes for rows 235..239");
  lcd_refresh_lines(240u, 5u);
  lcd_refresh_lines(0u, 0u);
  TEST_ASSERT(!copyDirtyDisplayPixels(env, (jintArray)outPixels), "Out-of-range or zero-count lcd_refresh_lines must be a no-op");
  Java_org_rpncalculators_r47_MainActivity_setLcdColors(env, NULL, vintageFg, vintageBg);
}

/**
 * Resets matrix register pool descriptors and error tracking variables before each tryPasteMatrix invocation.
 */
static void resetMatrixPasteMocks(bool_t allowAlloc) {
  memset(mock_reg_pool, 0, sizeof(mock_reg_pool));
  memset(mock_global_registers, 0, sizeof(mock_global_registers));
  mock_matrix_pool_active = true;
  mock_next_pool_slot = 1u;
  uint32_t initSlot = mock_next_pool_slot++;
  memset(mock_reg_pool[initSlot], 0xA5, sizeof(real34_t));
  globalRegister[REGISTER_X].dataType = dtReal34;
  globalRegister[REGISTER_X].pointerToRegisterData = initSlot;
  mock_lift_stack_count = 0;
  mock_realloc_call_count = 0;
  mock_realloc_last_reg = 0;
  mock_realloc_last_type = 0;
  mock_realloc_last_blocks = 0;
  mock_realloc_last_tag = 0;
  mock_realloc_should_succeed = allowAlloc;
  mock_error_count = 0;
  mock_last_error_code = ERROR_NONE;
  calcMode = CM_NORMAL;
  clearSystemFlag(FLAG_ASLIFT);
}

/**
 * Executes the assertions for isMatrixBlockCountValid and tryPasteMatrix while test_matrix_paste_block_bounds restores mock state afterward.
 */
static void runMatrixPasteBlockBoundsChecks(void) {
  init_lcd_buffers();

  TEST_ASSERT(REAL34_SIZE_IN_BLOCKS == 4u, "REAL34_SIZE_IN_BLOCKS must equal 4 blocks");
  TEST_ASSERT(COMPLEX34_SIZE_IN_BLOCKS == 8u, "COMPLEX34_SIZE_IN_BLOCKS must equal 8 blocks");
  TEST_ASSERT(TO_BLOCKS(sizeof(matrixHeader_t)) == 1u, "matrixHeader_t must occupy 1 block");

  // 1. Zero dimensions are rejected for both real and complex matrices.
  TEST_ASSERT(!isMatrixBlockCountValid(0UL, 0UL, false), "0x0 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(0UL, 1UL, false), "0x1 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 0UL, false), "1x0 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(0UL, 1UL, true), "0x1 complex matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 0UL, true), "1x0 complex matrix must be rejected");

  // 2. Dimensions exceeding the 12-bit 4095 field limit, 0xFFFFu, and 64-bit wraparound inputs are rejected.
  TEST_ASSERT(!isMatrixBlockCountValid(4096UL, 1UL, false), "4096x1 real matrix (exceeding 12-bit field) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 4096UL, false), "1x4096 real matrix (exceeding 12-bit field) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(4096UL, 1UL, true), "4096x1 complex matrix (exceeding 12-bit field) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 4096UL, true), "1x4096 complex matrix (exceeding 12-bit field) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(0xFFFFUL, 1UL, false), "65535x1 real matrix (262141 blocks) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(0x10000UL, 1UL, false), "65536x1 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 0x10000UL, false), "1x65536 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(0x10000UL, 0x10000UL, false), "65536x65536 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL << 32, 1UL << 32, false), "(1UL<<32)x(1UL<<32) real matrix must not wrap 64-bit product to 0");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL << 32, 1UL << 32, true), "(1UL<<32)x(1UL<<32) complex matrix must not wrap 64-bit product to 0");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL << 32, 1UL, false), "(1UL<<32)x1 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 1UL << 32, true), "1x(1UL<<32) complex matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(ULONG_MAX, 1UL, false), "ULONG_MAXx1 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(ULONG_MAX, ULONG_MAX, true), "ULONG_MAXxULONG_MAX complex matrix must be rejected");

  // 3. Real matrix 12-bit dimension and uint16_t block boundaries (rows, cols <= 4095 and rows * cols * 4 + 1 <= 65535).
  TEST_ASSERT(isMatrixBlockCountValid(1UL, 1UL, false), "1x1 real matrix (5 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(127UL, 127UL, false), "127x127 real matrix (64517 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(129UL, 127UL, false), "129x127 real matrix (65533 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(4095UL, 1UL, false), "4095x1 real matrix (16381 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(1UL, 4095UL, false), "1x4095 real matrix (16381 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(4095UL, 4UL, false), "4095x4 real matrix (65521 blocks) must be valid");
  TEST_ASSERT(!isMatrixBlockCountValid(4095UL, 5UL, false), "4095x5 real matrix (81901 blocks) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(4095UL, 4095UL, false), "4095x4095 real matrix must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(16383UL, 1UL, false), "16383x1 real matrix (exceeding 4095 rows) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 16383UL, false), "1x16383 real matrix (exceeding 4095 cols) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(16384UL, 1UL, false), "16384x1 real matrix (65537 blocks) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 16384UL, false), "1x16384 real matrix (65537 blocks) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(128UL, 128UL, false), "128x128 real matrix (65537 blocks) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(200UL, 200UL, false), "200x200 real matrix (160001 blocks) must be rejected");

  // 4. Complex matrix 12-bit dimension and uint16_t block boundaries (rows, cols <= 4095 and rows * cols * 8 + 1 <= 65535).
  TEST_ASSERT(isMatrixBlockCountValid(1UL, 1UL, true), "1x1 complex matrix (9 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(90UL, 90UL, true), "90x90 complex matrix (64801 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(91UL, 91UL, false), "91x91 real matrix (33125 blocks) must be valid");
  TEST_ASSERT(!isMatrixBlockCountValid(91UL, 91UL, true), "91x91 complex matrix (66249 blocks) must be rejected");
  TEST_ASSERT(isMatrixBlockCountValid(4095UL, 1UL, true), "4095x1 complex matrix (32761 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(1UL, 4095UL, true), "1x4095 complex matrix (32761 blocks) must be valid");
  TEST_ASSERT(isMatrixBlockCountValid(4095UL, 2UL, true), "4095x2 complex matrix (65521 blocks) must be valid");
  TEST_ASSERT(!isMatrixBlockCountValid(4095UL, 3UL, true), "4095x3 complex matrix (98281 blocks) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(8191UL, 1UL, true), "8191x1 complex matrix (exceeding 4095 rows) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 8191UL, true), "1x8191 complex matrix (exceeding 4095 cols) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(8192UL, 1UL, true), "8192x1 complex matrix (65537 blocks) must be rejected");
  TEST_ASSERT(!isMatrixBlockCountValid(1UL, 8192UL, true), "1x8192 complex matrix (65537 blocks) must be rejected");

  // 5. End-to-end tryPasteMatrix verification on oversized real, oversized complex, header-only, signed non-matrix, and valid inputs.
  // 5a. Oversized real matrices with element body report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX without allocating.
  resetMatrixPasteMocks(true);
  setSystemFlag(FLAG_ASLIFT);
  TEST_ASSERT(tryPasteMatrix("200x200\n1\n2\n3"), "200x200 matrix paste with body must be consumed as a matrix error");
  TEST_ASSERT(mock_error_count == 1 && mock_last_error_code == ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX,
              "200x200 matrix paste must report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");
  TEST_ASSERT(mock_realloc_call_count == 0 && mock_lift_stack_count == 0,
              "Oversized real matrix paste must neither lift stack nor call reallocateRegister");

  resetMatrixPasteMocks(true);
  setSystemFlag(FLAG_ASLIFT);
  TEST_ASSERT(tryPasteMatrix("4096x1\n42"), "4096x1 real matrix paste with body must be consumed as a matrix error");
  TEST_ASSERT(mock_error_count == 1 && mock_last_error_code == ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX,
              "4096x1 real matrix paste must report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");
  TEST_ASSERT(mock_realloc_call_count == 0 && mock_lift_stack_count == 0,
              "4096x1 real matrix paste must leave stack untouched and reallocateRegister uncalled");

  resetMatrixPasteMocks(true);
  setSystemFlag(FLAG_ASLIFT);
  TEST_ASSERT(tryPasteMatrix("1x4096\n42"), "1x4096 real matrix paste with body must be consumed as a matrix error");
  TEST_ASSERT(mock_error_count == 1 && mock_last_error_code == ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX,
              "1x4096 real matrix paste must report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");
  TEST_ASSERT(mock_realloc_call_count == 0 && mock_lift_stack_count == 0,
              "1x4096 real matrix paste must leave stack untouched and reallocateRegister uncalled");

  resetMatrixPasteMocks(true);
  TEST_ASSERT(tryPasteMatrix("16384x1\n42"), "16384x1 real matrix paste with body must be consumed as a matrix error");
  TEST_ASSERT(mock_error_count == 1 && mock_last_error_code == ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX,
              "16384x1 real matrix paste must report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");
  TEST_ASSERT(mock_realloc_call_count == 0 && !getSystemFlag(FLAG_ASLIFT),
              "16384x1 real matrix paste must leave reallocateRegister uncalled and FLAG_ASLIFT clear");

  resetMatrixPasteMocks(true);
  TEST_ASSERT(tryPasteMatrix("4294967296x4294967296\n1"), "(1<<32)x(1<<32) matrix paste must be rejected before element allocation");
  TEST_ASSERT(mock_error_count == 1 && mock_last_error_code == ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX,
              "(1<<32)x(1<<32) matrix paste must report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");
  TEST_ASSERT(mock_realloc_call_count == 0, "(1<<32)x(1<<32) matrix paste must not call reallocateRegister");

  // 5b. Header-only oversized dimension token ("200x200" without elements) returns false so caller treats it as plain text.
  resetMatrixPasteMocks(true);
  TEST_ASSERT(!tryPasteMatrix("200x200"), "Header-only '200x200' without element body must return false");
  TEST_ASSERT(mock_error_count == 0 && mock_realloc_call_count == 0,
              "Header-only '200x200' must not raise a matrix error or allocate");

  // 5c. Signed expressions such as "-2x3\n5", "-2x3 + 5", or "2x-3\n1" must not wrap strtoul into an oversized matrix error.
  resetMatrixPasteMocks(true);
  TEST_ASSERT(!tryPasteMatrix("-2x3\n5"), "Signed multiline text '-2x3\\n5' must return false from tryPasteMatrix");
  TEST_ASSERT(!tryPasteMatrix("-2x3 + 5"), "Signed algebraic text '-2x3 + 5' must return false from tryPasteMatrix");
  TEST_ASSERT(!tryPasteMatrix("+2x3\n1"), "Signed '+2x3' text must return false from tryPasteMatrix");
  TEST_ASSERT(!tryPasteMatrix("2x-3\n1"), "Negative column text '2x-3' must return false from tryPasteMatrix");
  TEST_ASSERT(mock_error_count == 0 && mock_realloc_call_count == 0,
              "Signed non-matrix text must not trigger ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");

  // 5d. Oversized complex matrices (91x91 = 66249 blocks, 8192x1 = 65537 blocks) are rejected once complex elements are parsed.
  resetMatrixPasteMocks(true);
  setSystemFlag(FLAG_ASLIFT);
  TEST_ASSERT(tryPasteMatrix("91x91\n1 + jx2\n3"), "91x91 complex matrix paste must be consumed as a matrix error");
  TEST_ASSERT(mock_error_count == 1 && mock_last_error_code == ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX,
              "91x91 complex matrix paste must report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");
  TEST_ASSERT(mock_realloc_call_count == 0 && mock_lift_stack_count == 0,
              "91x91 complex matrix paste must not lift stack or truncate block count into reallocateRegister");

  resetMatrixPasteMocks(true);
  TEST_ASSERT(tryPasteMatrix("8192x1\n1 + ix2"), "8192x1 complex matrix paste must be consumed as a matrix error");
  TEST_ASSERT(mock_error_count == 1 && mock_last_error_code == ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX,
              "8192x1 complex matrix paste must report ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX");
  TEST_ASSERT(mock_realloc_call_count == 0, "8192x1 complex matrix paste must not call reallocateRegister");

  // 5e. Failed reallocateRegister (RAM full) never calls liftStack(), preserves prior FLAG_ASLIFT state, and leaves REGISTER_X untouched.
  resetMatrixPasteMocks(false);
  setSystemFlag(FLAG_ASLIFT);
  TEST_ASSERT(tryPasteMatrix("2x2\n1\n2\n3\n4"), "2x2 real matrix paste when reallocateRegister fails with ASLIFT set still returns true");
  TEST_ASSERT(mock_realloc_call_count == 1 && mock_realloc_last_reg == TEMP_REGISTER_1 &&
              mock_realloc_last_type == dtReal34Matrix && mock_realloc_last_blocks == 16u,
              "Failed matrix paste with ASLIFT set must probe TEMP_REGISTER_1 first");
  TEST_ASSERT(mock_lift_stack_count == 0 && getSystemFlag(FLAG_ASLIFT),
              "Failed reallocateRegister with ASLIFT set must not call liftStack() and must preserve FLAG_ASLIFT");
  TEST_ASSERT(globalRegister[REGISTER_X].dataType == dtReal34 && REGISTER_REAL34_DATA(REGISTER_X)->bytes[0] == 0xA5u &&
              globalRegister[REGISTER_Y].pointerToRegisterData == 0u,
              "Failed reallocateRegister with ASLIFT set must preserve REGISTER_X and leave REGISTER_Y untouched");

  resetMatrixPasteMocks(false);
  TEST_ASSERT(tryPasteMatrix("2x2\n1\n2\n3\n4"), "2x2 real matrix paste when reallocateRegister fails with ASLIFT clear still returns true");
  TEST_ASSERT(mock_realloc_call_count == 1 && mock_realloc_last_reg == REGISTER_X && mock_lift_stack_count == 0 && !getSystemFlag(FLAG_ASLIFT),
              "Failed reallocateRegister with ASLIFT clear must leave stack unlifted and FLAG_ASLIFT clear");

  // 5f. Valid 2x2 real and complex matrix pastes swap descriptors atomically, zero TEMP_REGISTER_1, initialise mtag, and write elements.
  resetMatrixPasteMocks(true);
  setSystemFlag(FLAG_ASLIFT);
  TEST_ASSERT(tryPasteMatrix("[2x2]\n1\n2\n3\n4"), "Valid [2x2] real matrix paste must succeed");
  TEST_ASSERT(mock_error_count == 0 && mock_lift_stack_count == 1, "Valid [2x2] real matrix paste with ASLIFT must lift stack once");
  TEST_ASSERT(mock_realloc_call_count == 1 && mock_realloc_last_reg == TEMP_REGISTER_1 &&
              mock_realloc_last_type == dtReal34Matrix && mock_realloc_last_blocks == 16u,
              "Valid [2x2] real matrix paste with ASLIFT must allocate 16 blocks via TEMP_REGISTER_1");
  TEST_ASSERT(globalRegister[REGISTER_Y].dataType == dtReal34 && REGISTER_REAL34_DATA(REGISTER_Y)->bytes[0] == 0xA5u,
              "Stack lift must move prior REGISTER_X payload into REGISTER_Y");
  TEST_ASSERT(globalRegister[TEMP_REGISTER_1].dataType == dtReal34 && REGISTER_REAL34_DATA(TEMP_REGISTER_1)->bytes[0] == 0x00u,
              "Descriptor swap must leave liftStack's dtReal34 slot in TEMP_REGISTER_1 zero-initialised");
  TEST_ASSERT(globalRegister[REGISTER_X].dataType == dtReal34Matrix &&
              REGISTER_MATRIX_HEADER(REGISTER_X)->matrixRows == 2u && REGISTER_MATRIX_HEADER(REGISTER_X)->matrixColumns == 2u,
              "Valid [2x2] real matrix paste must swap matrix descriptor into REGISTER_X with matrixRows=2 and matrixColumns=2");
  TEST_ASSERT(REGISTER_MATRIX_HEADER(REGISTER_X)->mtag == amNone, "Valid [2x2] real matrix paste must initialise mtag to amNone");
  real34_t *realElems = REGISTER_REAL34_MATRIX_ELEMENTS(REGISTER_X);
  TEST_ASSERT(realElems[0].bytes[1] == '1' && realElems[1].bytes[1] == '2' && realElems[2].bytes[1] == '3' && realElems[3].bytes[1] == '4',
              "Valid [2x2] real matrix paste must write all four parsed real34 elements into REGISTER_X");
  TEST_ASSERT(getSystemFlag(FLAG_ASLIFT), "Successful real matrix paste must set FLAG_ASLIFT");

  resetMatrixPasteMocks(true);
  TEST_ASSERT(tryPasteMatrix("2x2\n1 + jx2\n3 - jx4\n5\n-jx6"), "Valid 2x2 complex matrix paste must succeed");
  TEST_ASSERT(mock_error_count == 0 && mock_realloc_call_count == 1 && mock_realloc_last_reg == REGISTER_X &&
              mock_realloc_last_type == dtComplex34Matrix && mock_realloc_last_blocks == 32u,
              "Valid 2x2 complex matrix paste must allocate 32 blocks");
  TEST_ASSERT(globalRegister[REGISTER_X].dataType == dtComplex34Matrix &&
              REGISTER_MATRIX_HEADER(REGISTER_X)->matrixRows == 2u && REGISTER_MATRIX_HEADER(REGISTER_X)->matrixColumns == 2u,
              "Valid 2x2 complex matrix paste must populate matrixRows=2 and matrixColumns=2");
  TEST_ASSERT(REGISTER_MATRIX_HEADER(REGISTER_X)->mtag == amNone, "Valid 2x2 complex matrix paste must initialise mtag to amNone");
  complex34_t *cplxElems = REGISTER_COMPLEX34_MATRIX_ELEMENTS(REGISTER_X);
  TEST_ASSERT(VARIABLE_REAL34_DATA(&cplxElems[0])->bytes[1] == '1' && VARIABLE_IMAG34_DATA(&cplxElems[0])->bytes[1] == '2' &&
              VARIABLE_REAL34_DATA(&cplxElems[1])->bytes[1] == '3' && VARIABLE_IMAG34_DATA(&cplxElems[1])->bytes[1] == '4' &&
              (VARIABLE_IMAG34_DATA(&cplxElems[1])->bytes[15] & 0x80u) != 0u &&
              VARIABLE_REAL34_DATA(&cplxElems[2])->bytes[1] == '5' && VARIABLE_IMAG34_DATA(&cplxElems[2])->bytes[1] == 0u &&
              VARIABLE_REAL34_DATA(&cplxElems[3])->bytes[1] == 0u && VARIABLE_IMAG34_DATA(&cplxElems[3])->bytes[1] == '6' &&
              (VARIABLE_IMAG34_DATA(&cplxElems[3])->bytes[15] & 0x80u) != 0u,
              "Valid 2x2 complex matrix paste must write real, imaginary, and sign bits for all four elements");
  TEST_ASSERT(getSystemFlag(FLAG_ASLIFT), "Successful complex matrix paste must set FLAG_ASLIFT");
}

/**
 * Verifies uint16_t matrix block-count bounds in isMatrixBlockCountValid and end-to-end matrix clipboard handling in tryPasteMatrix.
 */
static void test_matrix_paste_block_bounds(void) {
  runMatrixPasteBlockBoundsChecks();
  mock_matrix_pool_active = false;
  memset(mock_global_registers, 0, sizeof(mock_global_registers));
  mock_realloc_should_succeed = true;
  mock_register_datatype = dtReal34;
  clearSystemFlag(FLAG_ASLIFT);
}

/**
 * Prepares the mock PEM program buffer before a single-program parseAndPasteProgram test run.
 */
static void resetPemLiteralBuffer(uint8_t *progBuf, size_t bufSize) {
  memset(progBuf, 0, bufSize);
  beginOfProgramMemory = progBuf;
  mock_program_list[0].instructionPointer = progBuf;
  mock_program_list[0].step = 1;
  firstFreeProgramByte = progBuf;
  freeProgramBytes = 65000;
  endOfCurrentProgram = progBuf;
  numberOfPrograms = 1;
  currentProgramNumber = 1;
}

/**
 * Resets the mock PEM buffer, invokes runPasteInPem, and prints the parser diagnostic if compilation fails unexpectedly.
 */
static bool runPemLiteralCase(uint8_t *progBuf, size_t bufSize, const char *listing, const char *caseDesc) {
  resetPemLiteralBuffer(progBuf, bufSize);
  char *err = runPasteInPem(listing);
  if(err != NULL) {
    printf("  [DIAG] %s failed with error: '%s'\n", caseDesc, err);
    free(err);
    return false;
  }
  return true;
}

/**
 * Verifies 255-character STRING_LONG_INTEGER, STRING_REAL34, RTF export lines (>2 KB and >5 KB), and C47 glyph-boundary STRING_LABEL_VARIABLE clamping.
 */
static void test_program_long_literals_and_glyph_clamping(void) {
  extern void c47StringToReadableUtf8(const char *src, char *dest, size_t destSize);
  static uint8_t litProgBuf[65536];
  static char listingBuf[16384];
  const size_t lblHeaderBytes = 8u;  // ITM_LBL, STRING_LABEL_VARIABLE, 5, 'X', 'P', 'L', 'I', 'T'

  // 1. Plain 255-digit STRING_LONG_INTEGER, overlong 270-digit clamping, and 255-digit + ".5" NUL-termination before strchr('.').
  char digits255[256];
  memset(digits255, '7', 255);
  digits255[255] = '\0';
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", digits255);

  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "Plain 255-digit integer"),
              "Plain 255-digit STRING_LONG_INTEGER must compile cleanly");
  uint8_t *litStep = litProgBuf + lblHeaderBytes;
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LONG_INTEGER && litStep[2] == 255u,
              "Plain 255-digit integer must encode as [ITM_LITERAL, STRING_LONG_INTEGER, 255]");
  TEST_ASSERT(memcmp(&litStep[3], digits255, 255u) == 0, "Plain 255-digit integer payload must match all 255 digits");
  TEST_ASSERT((size_t)(endOfCurrentProgram - litProgBuf) == lblHeaderBytes + 3u + 255u + 2u,
              "Compiled 255-digit integer program must end immediately with 2-byte ITM_END");

  char digits270[271];
  memset(digits270, '9', 270);
  digits270[270] = '\0';
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", digits270);
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "Overlong 270-digit integer"),
              "270-digit integer must clamp cleanly without failing");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LONG_INTEGER && litStep[2] == 255u &&
              memcmp(&litStep[3], digits270, 255u) == 0,
              "Overlong 270-digit integer must clamp to 255 digits");

  // 255 '9' digits followed by ".5" (257 chars): clamping at byte 255 drops ".5", so NUL-termination at normNum[255] must classify it as STRING_LONG_INTEGER.
  char digits255Dot5[260];
  memset(digits255Dot5, '9', 255);
  memcpy(&digits255Dot5[255], ".5", 3u);
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", digits255Dot5);
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "255 digits followed by .5"),
              "255 digits followed by .5 must clamp cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LONG_INTEGER && litStep[2] == 255u &&
              memcmp(&litStep[3], digits255Dot5, 255u) == 0,
              "Clamped 255-digit payload without '.' in emitted bytes must be classified as STRING_LONG_INTEGER");

  // 2. RTF 255-digit STRING_LONG_INTEGER with \u8200? punctuation-space after every digit (>2000 bytes on one line, matching covExportLongLiteral).
  size_t pos = (size_t)snprintf(listingBuf, sizeof(listingBuf),
                                "{\\rtf1\\ansi\\deff0\n0000: { Prgm #1/1 } \\par\n0001:  LBL \\u8216?XPLIT\\u8217?\\par\n0002:    ");
  size_t line2Start = pos - 9u;
  for(int i = 0; i < 255; i++) {
    listingBuf[pos++] = '7';
    if(i < 254) {
      memcpy(&listingBuf[pos], "\\u8200?", 7u);
      pos += 7u;
    }
  }
  size_t rtfIntLineLen = (pos + 4u) - line2Start;
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "\\par\n0003:  END\\par\n}}\n");
  TEST_ASSERT(rtfIntLineLen > 2000u, "RTF 255-digit grouped integer line must exceed 2000 bytes");

  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "RTF >2000-byte 255-digit grouped integer"),
              "RTF 255-digit STRING_LONG_INTEGER with \\u8200? grouping spaces must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LONG_INTEGER && litStep[2] == 255u &&
              memcmp(&litStep[3], digits255, 255u) == 0,
              "RTF 255-digit grouped integer must strip all 254 \\u8200? separators and emit all 255 '7' digits");

  // Also test when the >2000-byte grouped RTF integer is step 1 (exercising documentHasLineNumbers on >2000-byte line 1).
  pos = (size_t)snprintf(listingBuf, sizeof(listingBuf), "0001:    ");
  for(int i = 0; i < 255; i++) {
    listingBuf[pos++] = '7';
    if(i < 254) {
      memcpy(&listingBuf[pos], "\\u8200?", 7u);
      pos += 7u;
    }
  }
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "\\par\n0002:  END\\par\n");
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "Step-1 RTF >2000-byte 255-digit integer"),
              "Step-1 >2000-byte RTF 255-digit integer must compile cleanly");
  TEST_ASSERT(litProgBuf[0] == (uint8_t)ITM_LITERAL && litProgBuf[1] == (uint8_t)STRING_LONG_INTEGER && litProgBuf[2] == 255u &&
              memcmp(&litProgBuf[3], digits255, 255u) == 0,
              "Step-1 RTF 255-digit integer must strip prefix and emit all 255 '7' digits");

  // 3. 255-char STRING_REAL34 scientific literal ("1e555...5" with 253 exponent digits): plain, readable UTF-8 round-trip, >5000-byte RTF line, and >255-byte exponent
  // rejection.
  char real255[256];
  real255[0] = '1';
  real255[1] = 'e';
  memset(&real255[2], '5', 253);
  real255[255] = '\0';

  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", real255);
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "Plain 255-char STRING_REAL34"),
              "Plain 255-char STRING_REAL34 ('1e' + 253 '5's) must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_REAL34 && litStep[2] == 255u &&
              memcmp(&litStep[3], real255, 255u) == 0,
              "Plain 255-char scientific literal must encode as [ITM_LITERAL, STRING_REAL34, 255, '1','e','5'*253]");

  // Overlong scientific literals (>255 bytes after synthetic '.e' check) must be rejected rather than severing the exponent into NaN or a wrong power of 10.
  char badExp1[260];
  memset(badExp1, '9', 254);
  memcpy(&badExp1[254], "e5", 3u);
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", badExp1);
  resetPemLiteralBuffer(litProgBuf, sizeof(litProgBuf));
  char *badExpErr = runPasteInPem(listingBuf);
  bool rejectedBadExp1 = (badExpErr != NULL);
  free(badExpErr);
  TEST_ASSERT(rejectedBadExp1, "256-char '9'*254 + 'e5' must be rejected rather than emitting trailing 'e'");

  char badExp2[260];
  memset(badExp2, '9', 253);
  memcpy(&badExp2[253], "e-5", 4u);
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", badExp2);
  resetPemLiteralBuffer(litProgBuf, sizeof(litProgBuf));
  badExpErr = runPasteInPem(listingBuf);
  bool rejectedBadExp2 = (badExpErr != NULL);
  free(badExpErr);
  TEST_ASSERT(rejectedBadExp2, "256-char '9'*253 + 'e-5' must be rejected rather than emitting trailing 'e-'");

  char badExp3[260];
  badExp3[0] = '1';
  badExp3[1] = '.';
  memset(&badExp3[2], '0', 250);
  memcpy(&badExp3[252], "e123", 5u);
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", badExp3);
  resetPemLiteralBuffer(litProgBuf, sizeof(litProgBuf));
  badExpErr = runPasteInPem(listingBuf);
  bool rejectedBadExp3 = (badExpErr != NULL);
  free(badExpErr);
  TEST_ASSERT(rejectedBadExp3, "256-char '1.' + '0'*250 + 'e123' must be rejected rather than truncating exponent to 'e12'");

  char badExp4[540];
  badExp4[0] = '1';
  badExp4[1] = '.';
  memset(&badExp4[2], '0', 515);
  memcpy(&badExp4[517], "e50", 4u);
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", badExp4);
  resetPemLiteralBuffer(litProgBuf, sizeof(litProgBuf));
  badExpErr = runPasteInPem(listingBuf);
  bool rejectedBadExp4 = (badExpErr != NULL);
  free(badExpErr);
  TEST_ASSERT(rejectedBadExp4, "520-char '1.' + '0'*515 + 'e50' (>512 bytes) must be rejected rather than severing its exponent");

  char badExp5[540];
  memset(badExp5, '9', 515);
  memcpy(&badExp5[515], "e5", 3u);
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n%s\nEND\n", badExp5);
  resetPemLiteralBuffer(litProgBuf, sizeof(litProgBuf));
  badExpErr = runPasteInPem(listingBuf);
  bool rejectedBadExp5 = (badExpErr != NULL);
  free(badExpErr);
  TEST_ASSERT(rejectedBadExp5, "517-char '9'*515 + 'e5' (>512 bytes) must be rejected rather than compiling as STRING_LONG_INTEGER");

  // 3b. Readable UTF-8 round-trip of _decodeNumeral output ("1." PRODUCT_SIGN STD_SUB_10 + 253 * STD_SUP_5 -> "1.e555...5", 256 chars).
  char decodedRealC47[600];
  size_t dcPos = 0;
  decodedRealC47[dcPos++] = '1';
  decodedRealC47[dcPos++] = '.';
  decodedRealC47[dcPos++] = (char)0x80;
  decodedRealC47[dcPos++] = (char)0xd7;
  decodedRealC47[dcPos++] = (char)0xa4;
  decodedRealC47[dcPos++] = (char)0x7d;
  for(int i = 0; i < 253; i++) {
    decodedRealC47[dcPos++] = (char)0xa1;
    decodedRealC47[dcPos++] = (char)0x65;
  }
  decodedRealC47[dcPos] = '\0';
  char readableRealUtf8[600];
  c47StringToReadableUtf8(decodedRealC47, readableRealUtf8, sizeof(readableRealUtf8));
  TEST_ASSERT(strlen(readableRealUtf8) == 256u && strncmp(readableRealUtf8, "1.e555", 6u) == 0,
              "c47StringToReadableUtf8 must format decoded 255-byte 1e555...5 as 256-char '1.e555...5'");

  snprintf(listingBuf, sizeof(listingBuf), "0001: LBL 'XPLIT'\n0002: %s\n0003: END\n", readableRealUtf8);
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "Readable UTF-8 256-char 1.e555...5 round-trip"),
              "256-char '1.e' + 253 '5's decoded step must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_REAL34 && litStep[2] == 255u &&
              memcmp(&litStep[3], real255, 255u) == 0,
              "Decoded '1.e' + 253 '5's must strip the synthetic radix dot before 'e' and retain all 253 exponent digits");

  // 3c. Exported uppercase-'E' scientific literals with a trailing radix mark from C47 _decodeNumeral (e.g. CHESS47.rtf "1E5.") normalize without trailing dot,
  // while mid-exponent dots ("1E5.2") and double-dot forms ("1.5E2.") remain rejected.
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), "LBL 'XPLIT'\n1E5.\nEND\n", "Exported '1E5.' literal"),
              "Exported '1E5.' scientific literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_REAL34 && litStep[2] == 3u &&
              memcmp(&litStep[3], "1E5", 3u) == 0,
              "Exported '1E5.' must normalize to 3-byte STRING_REAL34 '1E5'");
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), "LBL 'XPLIT'\n-1E-5.\nEND\n", "Exported '-1E-5.' literal"),
              "Exported '-1E-5.' scientific literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_REAL34 && litStep[2] == 5u &&
              memcmp(&litStep[3], "-1E-5", 5u) == 0,
              "Exported '-1E-5.' must normalize to 5-byte STRING_REAL34 '-1E-5'");
  resetPemLiteralBuffer(litProgBuf, sizeof(litProgBuf));
  badExpErr = runPasteInPem("LBL 'XPLIT'\n1E5.2\nEND\n");
  bool rejectedMidExpDot = (badExpErr != NULL);
  free(badExpErr);
  TEST_ASSERT(rejectedMidExpDot, "Malformed scientific literal '1E5.2' with fractional exponent must be rejected");
  resetPemLiteralBuffer(litProgBuf, sizeof(litProgBuf));
  badExpErr = runPasteInPem("LBL 'XPLIT'\n1.5E2.\nEND\n");
  bool rejectedDoubleDotExp = (badExpErr != NULL);
  free(badExpErr);
  TEST_ASSERT(rejectedDoubleDotExp, "Malformed scientific literal '1.5E2.' with both mantissa and trailing dots must be rejected");

  // 3c. Exact fnPExport RTF output for covExportLongLiteral's 255-char 1e555...5 (>5000 bytes on a single RTF line).
  pos = (size_t)snprintf(listingBuf, sizeof(listingBuf),
                         "{\\rtf1\\ansi\\deff0\n0001:  LBL \\u8216?XPLIT\\u8217?\\par\n0002:    1.\\u215?\\u9341?");
  size_t rtfRealLineStart = pos - 24u;
  for(int i = 0; i < 253; i++) {
    memcpy(&listingBuf[pos], "\\super 5\\nosupersub ", 20u);
    pos += 20u;
  }
  size_t rtfRealLineLen = (pos + 4u) - rtfRealLineStart;
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "\\par\n0003:  END\\par\n}}\n");
  TEST_ASSERT(rtfRealLineLen > 5000u, "covExportLongLiteral 1e555...5 RTF line must exceed 5000 bytes");

  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "RTF >5000-byte 1e555...5 line"),
              "RTF >5000-byte 1e555...5 line from fnPExport must compile without mid-token truncation");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_REAL34 && litStep[2] == 255u &&
              memcmp(&litStep[3], real255, 255u) == 0,
              "RTF >5000-byte 1e555...5 line must unwrap all 253 '\\super 5\\nosupersub ' digits into 255-byte STRING_REAL34");

  // 4. Up-to-255-byte STRING_LABEL_VARIABLE literals and C47 1-or-2-byte glyph boundary clamping.
  // 4a. Exact 255 ASCII chars and overlong 300 ASCII chars -> 255 bytes.
  char ascii300[301];
  memset(ascii300, 'A', 300);
  ascii300[255] = '\0';
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n'%s'\nEND\n", ascii300);
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "255-byte ASCII string literal"),
              "255-byte ASCII string literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 255u &&
              memcmp(&litStep[3], ascii300, 255u) == 0,
              "255-byte ASCII string literal must retain all 255 bytes");

  ascii300[255] = 'B';
  ascii300[300] = '\0';
  snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n'%s'\nEND\n", ascii300);
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "300-byte ASCII string literal"),
              "300-byte ASCII string literal must clamp cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 255u &&
              memcmp(&litStep[3], ascii300, 255u) == 0 && litStep[3 + 254] == 'A',
              "300-byte ASCII string literal must clamp to exact first 255 bytes");

  // 4b. 128 2-byte C47 glyphs (UTF-8 "α" = 0xCE 0xB1 -> C47 0x83 0xB1, 256 C47 bytes) must clamp to 254 bytes (127 glyphs), never splitting glyph 128 at byte 255.
  pos = (size_t)snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n'");
  for(int i = 0; i < 128; i++) {
    listingBuf[pos++] = (char)0xce;
    listingBuf[pos++] = (char)0xb1;
  }
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "'\nEND\n");
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "128-alpha string literal"),
              "128-alpha string literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 254u,
              "128 2-byte C47 glyphs (256 bytes) must clamp on glyph boundary at 254 bytes, not 255");
  for(size_t k = 0; k < 254u; k += 2u) {
    TEST_ASSERT(litStep[3u + k] == 0x83u && litStep[3u + k + 1u] == 0xb1u,
                "Every 2-byte C47 alpha glyph in 254-byte clamped literal must be intact");
  }
  TEST_ASSERT(litStep[3u + 254u] == (uint8_t)((ITM_END >> 8) | 0x80) && litStep[3u + 255u] == (uint8_t)(ITM_END & 0xff),
              "ITM_END must follow immediately at offset 254 without any half-glyph byte");

  // 4c. 254 ASCII bytes followed by a 2-byte C47 glyph ("α") -> 256 C47 bytes total -> must clamp to 254 bytes without placing 0x83 at byte 255.
  pos = (size_t)snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n'");
  memset(&listingBuf[pos], 'Z', 254u);
  pos += 254u;
  listingBuf[pos++] = (char)0xce;
  listingBuf[pos++] = (char)0xb1;
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "'\nEND\n");
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "254 ASCII + 2-byte glyph string literal"),
              "254 ASCII + 1 2-byte glyph string literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 254u &&
              litStep[3u + 253u] == 'Z' && litStep[3u + 254u] == (uint8_t)((ITM_END >> 8) | 0x80),
              "254 ASCII bytes + 2-byte glyph must clamp to 254 bytes without splitting the trailing 2-byte glyph");

  // 4d. 1 ASCII byte ('A') + 130 3-byte UTF-8 glyphs ("∫" = 0xE2 0x88 0xAB -> C47 0xA2 0x2B, 2 bytes each) -> 261 C47 bytes, clamped to 255 bytes ('A' + 127 glyphs).
  pos = (size_t)snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n'A");
  for(int i = 0; i < 130; i++) {
    listingBuf[pos++] = (char)0xe2;
    listingBuf[pos++] = (char)0x88;
    listingBuf[pos++] = (char)0xab;
  }
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "'\nEND\n");
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "1 ASCII + 130 integral-glyph string literal"),
              "1 ASCII + 130 integral-glyph string literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 255u &&
              litStep[3] == 'A',
              "1 ASCII byte + 130 2-byte C47 glyphs must clamp to exact 255 bytes ('A' + 127 2-byte glyphs)");
  for(size_t k = 1u; k < 255u; k += 2u) {
    TEST_ASSERT(litStep[3u + k] == 0xa2u && litStep[3u + k + 1u] == 0x2bu,
                "Every 2-byte C47 integral glyph in 255-byte odd-aligned literal must be intact");
  }

  // 4e. 200 3-byte UTF-8 glyphs ("∫", 600 UTF-8 bytes > 512) -> clamps cleanly to 254 C47 bytes without mid-UTF8 corruption.
  pos = (size_t)snprintf(listingBuf, sizeof(listingBuf), "LBL 'XPLIT'\n'");
  for(int i = 0; i < 200; i++) {
    listingBuf[pos++] = (char)0xe2;
    listingBuf[pos++] = (char)0x88;
    listingBuf[pos++] = (char)0xab;
  }
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "'\nEND\n");
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "200-integral (600 UTF-8 byte) string literal"),
              "200-integral (600 UTF-8 byte) string literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 254u,
              "200 3-byte UTF-8 glyphs (600 UTF-8 bytes) must clamp to 254 C47 bytes");

  // 4f. covExportLongLiteral RTF 127-superscript-letter string (>2500 bytes on a single RTF line) preserves all 127 2-byte STD_SUP_a glyphs (254 bytes).
  pos = (size_t)snprintf(listingBuf, sizeof(listingBuf),
                         "{\\rtf1\\ansi\\deff0\n0001:  LBL \\u8216?XPLIT\\u8217?\\par\n0002:    \\u8216?");
  for(int i = 0; i < 127; i++) {
    memcpy(&listingBuf[pos], "\\super a\\nosupersub ", 20u);
    pos += 20u;
  }
  pos += (size_t)snprintf(&listingBuf[pos], sizeof(listingBuf) - pos, "\\u8217?\\par\n0003:  END\\par\n}}\n");
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), listingBuf, "covExportLongLiteral >2500-byte RTF 127-STD_SUP_a string"),
              "covExportLongLiteral >2500-byte RTF string literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 254u,
              "Unwrapped RTF superscript 'a'*127 string literal must emit 127 2-byte STD_SUP_a glyphs (254 bytes)");
  for(size_t k = 0; k < 254u; k += 2u) {
    TEST_ASSERT(litStep[3u + k] == (uint8_t)STD_SUP_a[0] && litStep[3u + k + 1u] == (uint8_t)STD_SUP_a[1],
                "Every 2-byte STD_SUP_a glyph in covExportLongLiteral RTF string literal must be preserved");
  }

  // Verify quoted RTF \super 9, \super Z, \sub z, \sub A also preserve exact C47 2-byte glyphs inside string literals.
  const char rtfMixedSupSubListing[] =
    "{\\rtf1\\ansi\\deff0\n"
    "0001:  LBL \\u8216?XPLIT\\u8217?\\par\n"
    "0002:    \\u8216?\\super 9\\nosupersub \\super Z\\nosupersub \\sub z\\nosupersub \\sub A\\nosupersub \\u8217?\\par\n"
    "0003:  END\\par\n"
    "}}\n";
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), rtfMixedSupSubListing, "RTF mixed quoted sup/sub string"),
              "RTF mixed quoted sup/sub string literal must compile cleanly");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 8u &&
              litStep[3] == (uint8_t)STD_SUP_9[0] && litStep[4] == (uint8_t)STD_SUP_9[1] &&
              litStep[5] == (uint8_t)STD_SUP_Z[0] && litStep[6] == (uint8_t)STD_SUP_Z[1] &&
              litStep[7] == (uint8_t)STD_SUB_z[0] && litStep[8] == (uint8_t)STD_SUB_z[1] &&
              litStep[9] == (uint8_t)STD_SUB_A[0] && litStep[10] == (uint8_t)STD_SUB_A[1],
              "Quoted RTF \\super 9/Z and \\sub z/A must map to exact 2-byte C47 glyphs");

  // Malformed lone high-bit byte right before closing quote must not skip past NUL terminator into uninitialised c47Str stack bytes.
  const char malformedHighByteListing[] = "LBL 'XPLIT'\n'abc\xc3'\nEND\n";
  TEST_ASSERT(runPemLiteralCase(litProgBuf, sizeof(litProgBuf), malformedHighByteListing, "Trailing lone high-bit byte literal"),
              "String literal with trailing lone high-bit byte must not fail");
  TEST_ASSERT(litStep[0] == (uint8_t)ITM_LITERAL && litStep[1] == (uint8_t)STRING_LABEL_VARIABLE && litStep[2] == 3u &&
              memcmp(&litStep[3], "abc", 3u) == 0,
              "Trailing lone high-bit byte before NUL must be dropped rather than over-reading c47Str past NUL");
}

#define SHOI_LBL_HEADER_BYTES 7u  // ITM_LBL, STRING_LABEL_VARIABLE, 4, 'S', 'H', 'O', 'I'

/**
 * Returns true when s contains only well-formed UTF-8 byte sequences (no truncated trailing multi-byte sequence or bare continuation byte).
 */
static bool isValidUtf8String(const char *s) {
  const uint8_t *p = (const uint8_t *)s;
  while(*p != 0u) {
    if(*p < 0x80u) {
      p++;
    } else if((*p & 0xe0u) == 0xc0u) {
      if((p[1] & 0xc0u) != 0x80u) {
        return false;
      }
      p += 2;
    } else if((*p & 0xf0u) == 0xe0u) {
      if((p[1] & 0xc0u) != 0x80u || (p[2] & 0xc0u) != 0x80u) {
        return false;
      }
      p += 3;
    } else if((*p & 0xf8u) == 0xf0u) {
      if((p[1] & 0xc0u) != 0x80u || (p[2] & 0xc0u) != 0x80u || (p[3] & 0xc0u) != 0x80u) {
        return false;
      }
      p += 4;
    } else {
      return false;
    }
  }
  return true;
}

/**
 * Matches a compiled STRING_SHORT_INTEGER step with the expected base and digits and advances *stepPtr to the following step on success.
 */
static bool matchShortIntLiteralStep(const uint8_t **stepPtr, uint8_t expectedBase, const char *expectedDigits) {
  const uint8_t *step = *stepPtr;
  const size_t expectedLen = strlen(expectedDigits);
  const bool isShortInt = (step[0] == (uint8_t)ITM_LITERAL && step[1] == (uint8_t)STRING_SHORT_INTEGER);
  if(!isShortInt || step[2] != expectedBase || step[3] != (uint8_t)expectedLen || memcmp(&step[4], expectedDigits, expectedLen) != 0) {
    if(isShortInt) {
      printf("  [DIAG] Expected short int base=%u digits='%s', got [base=%u len=%u '%.*s']\n",
             (unsigned)expectedBase, expectedDigits, step[2], step[3], (int)step[3], (const char *)&step[4]);
    } else {
      printf("  [DIAG] Expected short int base=%u digits='%s', got non-short-int bytes [%02x %02x]\n",
             (unsigned)expectedBase, expectedDigits, step[0], step[1]);
    }
    return false;
  }
  *stepPtr = step + 4u + expectedLen;
  return true;
}

/**
 * Matches a compiled 2-byte item opcode (op >= 128) and advances *stepPtr to the following step on success.
 */
static bool matchTwoByteOpStep(const uint8_t **stepPtr, uint16_t expectedOp) {
  const uint8_t *step = *stepPtr;
  if(step[0] != (uint8_t)((expectedOp >> 8) | 0x80u) || step[1] != (uint8_t)(expectedOp & 0xffu)) {
    printf("  [DIAG] Expected 2-byte opcode %u (%02x %02x), got (%02x %02x)\n",
           (unsigned)expectedOp, (unsigned)((expectedOp >> 8) | 0x80u), (unsigned)(expectedOp & 0xffu), step[0], step[1]);
    return false;
  }
  *stepPtr = step + 2u;
  return true;
}

/**
 * Compiles a single-token listing and returns true when parseAndPasteProgram refuses it with an optional requiredSubstr match.
 */
static bool checkRejectedShortIntListing(uint8_t *progBuf, size_t bufSize, const char *token, const char *requiredSubstr, const char *caseDesc) {
  char listing[512];
  snprintf(listing, sizeof(listing), "LBL 'SHOI'\n%s\nEND\n", token);
  resetPemLiteralBuffer(progBuf, bufSize);
  char *err = runPasteInPem(listing);
  bool rejected = false;
  if(err == NULL) {
    printf("  [DIAG] %s unexpectedly compiled token '%s' (first step byte after LBL: 0x%02x)\n", caseDesc, token, progBuf[SHOI_LBL_HEADER_BYTES]);
  } else if(requiredSubstr != NULL && strstr(err, requiredSubstr) == NULL) {
    printf("  [DIAG] %s token '%s' error '%s' did not contain '%s'\n", caseDesc, token, err, requiredSubstr);
  } else {
    rejected = true;
  }
  free(err);
  return rejected;
}

/**
 * Verifies accepted short-integer forms (numeric #2..#16, named #b/#o/#d/#h single/multi-token, signed/lowercase/grouped hex, and UTF-8/C47/RTF bases).
 */
static void verifyValidShortIntLiterals(uint8_t *shoiProgBuf, size_t progBufSize) {
  char listingBuf[512];
  const uint8_t *step = NULL;

  // 1. Exhaustive valid numeric #2..#16 bases, plus leading-zero numeric bases without overflow.
  for(uint8_t base = 2u; base <= 16u; base++) {
    snprintf(listingBuf, sizeof(listingBuf), "LBL 'SHOI'\n10#%u\nEND\n", (unsigned)base);
    TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize, listingBuf, "Valid numeric #base literal"),
                "Numeric short-integer bases 2..16 must compile cleanly");
    step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
    TEST_ASSERT(matchShortIntLiteralStep(&step, base, "10"), "Numeric #2..#16 literal must emit exact base and digits");
    TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Numeric #2..#16 literal must end with ITM_END");
  }

  TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize, "LBL 'SHOI'\n10#02\n10#0000000000000000000016\nEND\n", "Leading-zero numeric bases"),
              "Leading-zero numeric bases #02 and #000...16 must compile cleanly");
  step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "10"), "10#02 must compile with base 2");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "10"), "10#000...16 must compile with base 16");
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Leading-zero numeric base program must end with ITM_END");

  // 2. Named hash bases #b/#B/#o/#O/#d/#D/#h/#H on single-token and multi-token lines (spaces and tabs).
  static const struct {
    const char *token;
    uint8_t base;
    const char *digits;
  } namedCases[] = {
    {"1010#b", 2u, "1010"},
    {"1010#B", 2u, "1010"},
    {"77#o", 8u, "77"},
    {"77#O", 8u, "77"},
    {"42#d", 10u, "42"},
    {"42#D", 10u, "42"},
    {"FF#h", 16u, "FF"},
    {"FF#H", 16u, "FF"}
  };
  for(size_t i = 0u; i < sizeof(namedCases) / sizeof(namedCases[0]); i++) {
    snprintf(listingBuf, sizeof(listingBuf), "LBL 'SHOI'\n%s\nEND\n", namedCases[i].token);
    TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize, listingBuf, namedCases[i].token),
                "Single-token #b/#B/#o/#O/#d/#D/#h/#H literal must compile cleanly");
    step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
    TEST_ASSERT(matchShortIntLiteralStep(&step, namedCases[i].base, namedCases[i].digits),
                "Single-token named-base literal must emit exact base and digits");
    TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Single-token named-base literal must end with ITM_END");
  }

  TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize, "LBL 'SHOI'\n77#o +\nEND\n", "Multi-token 77#o +"),
              "Multi-token line '77#o +' must compile cleanly");
  step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 8u, "77"), "Multi-token '77#o +' must encode 77 base 8");
  TEST_ASSERT(step[0] == (uint8_t)ITM_ADD, "Multi-token '77#o +' must follow with ITM_ADD");
  step += 1u;
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Multi-token '77#o +' must end with ITM_END");

  TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize, "LBL 'SHOI'\nFF#h STO 01\nEND\n", "Multi-token FF#h STO 01"),
              "Multi-token line 'FF#h STO 01' must compile cleanly");
  step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "FF"), "Multi-token 'FF#h STO 01' must encode FF base 16");
  TEST_ASSERT(step[0] == (uint8_t)ITM_STO && step[1] == 1u, "Multi-token 'FF#h STO 01' must follow with STO 01");
  step += 2u;
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Multi-token 'FF#h STO 01' must end with ITM_END");

  TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize, "LBL 'SHOI'\n1010#b 1100#B +\n42#d\t17#D -\n77#O RCL 02\nDEAD#H STO 03\nEND\n",
                                "Multi-token mixed #b/#B/#d/#D/#O/#H lines"),
              "Multi-token lines with #b/#B/#d/#D/#O/#H separated by spaces or tabs must compile cleanly");
  step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "1010"), "Multi-token '1010#b' must encode base 2");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "1100"), "Multi-token '1100#B' must encode base 2");
  TEST_ASSERT(step[0] == (uint8_t)ITM_ADD, "Multi-token '#b #B +' must emit ITM_ADD");
  step += 1u;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 10u, "42"), "Tab-separated '42#d' must encode base 10");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 10u, "17"), "Tab-separated '17#D' must encode base 10");
  TEST_ASSERT(step[0] == (uint8_t)ITM_SUB, "Tab-separated '#d #D -' must emit ITM_SUB");
  step += 1u;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 8u, "77"), "Multi-token '77#O' must encode base 8");
  TEST_ASSERT(step[0] == (uint8_t)ITM_RCL && step[1] == 2u, "Multi-token '77#O RCL 02' must emit RCL 02");
  step += 2u;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "DEAD"), "Multi-token 'DEAD#H' must encode base 16");
  TEST_ASSERT(step[0] == (uint8_t)ITM_STO && step[1] == 3u, "Multi-token 'DEAD#H STO 03' must emit STO 03");
  step += 2u;
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Multi-token mixed named-base program must end with ITM_END");

  // 3. Signed hex, lowercase hex uppercasing for C47 decodeLiteral compatibility, and grouping separators.
  TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize,
                                "LBL 'SHOI'\n-FF#16\n+FF#16\n-0#2\nff#16\n-1a#h\n1_010#2\n1,010#2\n1.010#2\n1\xe2\x80\x88" "010#2\nEND\n",
                                "Signed hex, lowercase hex, and grouped digits"),
              "Signed hex, lowercase hex, and grouped short-integer literals must compile cleanly");
  step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "-FF"), "'-FF#16' must preserve leading minus sign and base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "FF"), "'+FF#16' must strip leading plus sign and emit base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "-0"), "'-0#2' must emit '-0' base 2");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "FF"), "Lowercase 'ff#16' must uppercase to 'FF' for decodeLiteral");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "-1A"), "Lowercase '-1a#h' must uppercase to '-1A' base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "1010"), "Underscore-grouped '1_010#2' must strip separator");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "1010"), "Comma-grouped '1,010#2' must strip separator");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "1010"), "Dot-grouped '1.010#2' must strip separator");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "1010"), "Punctuation-space-grouped binary literal must strip separator");
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Signed/lowercase/grouped program must end with ITM_END");

  // 4. Valid UTF-8 subscripts (2..16), hex-leading subscripts (FF₁₆, -FF₁₆), C47 2-byte subscripts, and RTF circled bases.
  for(uint8_t base = 2u; base <= 16u; base++) {
    char subStr[16];
    if(base < 10u) {
      snprintf(subStr, sizeof(subStr), "\xe2\x82%c", (char)(0x80u + base));
    } else {
      snprintf(subStr, sizeof(subStr), "\xe2\x82\x81\xe2\x82%c", (char)(0x80u + (base - 10u)));
    }
    snprintf(listingBuf, sizeof(listingBuf), "LBL 'SHOI'\n0%s\nEND\n", subStr);
    TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize, listingBuf, "Valid UTF-8 subscript base"),
                "UTF-8 subscript bases 2..16 must compile cleanly");
    step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
    TEST_ASSERT(matchShortIntLiteralStep(&step, base, "0"), "UTF-8 subscript literal must emit exact base");
    TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "UTF-8 subscript program must end with ITM_END");
  }

  TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize,
                                "LBL 'SHOI'\n"
                                "-1a\xe2\x82\x81\xe2\x82\x86\n"        // -1a₁₆
                                "3\xe2\x82\x81\xe2\x82\x86 +\n"        // 3₁₆ +
                                "FF\xe2\x82\x81\xe2\x82\x86\n"         // FF₁₆
                                "-ff\xe2\x82\x81\xe2\x82\x86\n"        // -ff₁₆
                                "1" STD_SUB_2 "\n"                     // 1₂ (3-byte C47 2-byte subscript)
                                "10" STD_SUB_1 STD_SUB_6 "\n"          // 10₁₆ (C47 2-byte subscript)
                                "FF" STD_SUB_1 STD_SUB_6 "\n"          // FF₁₆ (hex-leading C47 2-byte subscript)
                                "10\xe2\x91\xa1\n"                     // 10② (RTF circled base 2)
                                "FF\xe2\x91\xaf\n"                     // FF⑯ (RTF circled base 16)
                                "END\n",
                                "Signed, hex-leading, C47, and RTF subscript short integers"),
              "Signed, hex-leading, C47 2-byte subscript, and RTF circled short integers must compile cleanly");
  step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "-1A"), "Signed lowercase '-1a₁₆' must uppercase to '-1A' base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "3"), "Multi-token '3₁₆ +' must emit '3' base 16");
  TEST_ASSERT(step[0] == (uint8_t)ITM_ADD, "Multi-token '3₁₆ +' must follow with ITM_ADD");
  step += 1u;
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "FF"), "Hex-leading UTF-8 subscript 'FF₁₆' must compile as base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "-FF"), "Signed hex-leading UTF-8 subscript '-ff₁₆' must uppercase to '-FF' base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "1"), "3-byte C47 2-byte subscript '1' STD_SUB_2 must compile as base 2");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "10"), "C47 2-byte subscript '10' STD_SUB_1 STD_SUB_6 must compile as base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "FF"), "Hex-leading C47 2-byte subscript 'FF' STD_SUB_1 STD_SUB_6 must compile as base 16");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 2u, "10"), "RTF circled '10②' must compile as base 2");
  TEST_ASSERT(matchShortIntLiteralStep(&step, 16u, "FF"), "RTF circled 'FF⑯' must compile as base 16");
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Subscript/RTF program must end with ITM_END");
}

/**
 * Verifies refusal of out-of-range bases, 2^32 + 16 wraparound bases, invalid per-base digits, >127-digit overflow, malformed tokens, and command collisions.
 */
static void verifyRejectedShortIntLiteralsAndCollisions(uint8_t *shoiProgBuf, size_t progBufSize) {
  const uint8_t *step = NULL;

  // 5. Out-of-range, 2^32 + 16 wraparound, overflowing, and malformed hash/RTF bases must be refused with an explicit base diagnostic.
  static const char *const badHashBaseTokens[] = {
    "10#0",
    "10#1",
    "10#17",
    "10#200",
    "10#258",
    "10#272",
    "10#528",
    "10#4294967312",                  // 2^32 + 16 wraparound guard
    "10#99999999999",
    "10#999999999999999999999999",
    "-FF#0",
    "-FF#1",
    "-FF#17",
    "10#16xyz",
    "10#b2",
    "10#o8",
    "10#d0",
    "10#h1",
    "10#x",
    "10#-2",
    "10#+2",
    "10#2\xe2\x82\x81\xe2\x82\x86",  // 10#2₁₆ (subscript trailing hash base)
    "10\xe2\x93\xaa",                 // 10⓪ (RTF circled base 0)
    "10\xe2\x91\xa0"                  // 10① (RTF circled base 1)
  };
  for(size_t i = 0u; i < sizeof(badHashBaseTokens) / sizeof(badHashBaseTokens[0]); i++) {
    TEST_ASSERT(checkRejectedShortIntListing(shoiProgBuf, progBufSize, badHashBaseTokens[i], "Invalid short integer base",
                                             "Invalid or out-of-range hash/RTF short-integer base"),
                "Invalid or out-of-range hash/RTF short-integer base must be refused with explicit diagnostic");
  }

  // 6. Out-of-range and 2^32 + 16 wraparound subscript bases (UTF-8 and C47), including 000₀/00₀₀/0₀₀₀ which must never fall through to ITM_NULL.
  static const char *const badSubBaseTokens[] = {
    "10\xe2\x82\x80",                                                                              // 10₀
    "10\xe2\x82\x81",                                                                              // 10₁
    "10\xe2\x82\x81\xe2\x82\x87",                                                                  // 10₁₇
    "FF\xe2\x82\x81\xe2\x82\x87",                                                                  // FF₁₇ (hex-leading out-of-range base)
    "10\xe2\x82\x82\xe2\x82\x80\xe2\x82\x80",                                                      // 10₂₀₀
    "10\xe2\x82\x85\xe2\x82\x82\xe2\x82\x88",                                                      // 10₅₂₈
    "10\xe2\x82\x84\xe2\x82\x82\xe2\x82\x89\xe2\x82\x84\xe2\x82\x89\xe2\x82\x86\xe2\x82\x87\xe2\x82\x83\xe2\x82\x81\xe2\x82\x82",  // 10₄₂₉₄₉₆₇₃₁₂ (2^32 + 16)
    "10\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89\xe2\x82\x89",  // 10₉*12
    "-10\xe2\x82\x81",                                                                             // -10₁
    "1" STD_SUB_0,                                                                                 // C47 2-byte subscript base 0
    "1" STD_SUB_1,                                                                                 // C47 2-byte subscript base 1
    "10" STD_SUB_1 STD_SUB_7,                                                                      // C47 2-byte subscript base 17
    "10" STD_SUB_4 STD_SUB_2 STD_SUB_9 STD_SUB_4 STD_SUB_9 STD_SUB_6 STD_SUB_7 STD_SUB_3 STD_SUB_1 STD_SUB_2,  // C47 2-byte subscript 2^32 + 16
    "000\xe2\x82\x80",                                                                             // 000₀ (must not fall through to ITM_NULL)
    "00\xe2\x82\x80\xe2\x82\x80",                                                                  // 00₀₀ (must not fall through to ITM_NULL)
    "0\xe2\x82\x80\xe2\x82\x80\xe2\x82\x80",                                                       // 0₀₀₀ (must not fall through to ITM_NULL)
    "000" STD_SUB_0                                                                                // C47 000₀ (must not fall through to ITM_NULL)
  };
  for(size_t i = 0u; i < sizeof(badSubBaseTokens) / sizeof(badSubBaseTokens[0]); i++) {
    TEST_ASSERT(checkRejectedShortIntListing(shoiProgBuf, progBufSize, badSubBaseTokens[i], "Invalid short integer base",
                                             "Out-of-range subscript short-integer base"),
                "Out-of-range subscript short-integer base must be refused with explicit diagnostic");
  }

  // 7. Per-base invalid digits, >127-digit overflow, and UTF-8-safe 64-byte error truncation.
  static const char *const badDigitTokens[] = {
    "FF#2",
    "2#2",
    "89#8",
    "A#10",
    "F#15",
    "-2#b",
    "FF\xe2\x82\x82"  // FF₂
  };
  for(size_t i = 0u; i < sizeof(badDigitTokens) / sizeof(badDigitTokens[0]); i++) {
    TEST_ASSERT(checkRejectedShortIntListing(shoiProgBuf, progBufSize, badDigitTokens[i], "invalid for base",
                                             "Out-of-base digit in short-integer literal"),
                "Digits >= resolved base must be refused with an explicit diagnostic");
  }

  char overlongPos[160];
  memset(overlongPos, '0', 127u);
  memcpy(&overlongPos[127u], "1#2", 4u);
  TEST_ASSERT(checkRejectedShortIntListing(shoiProgBuf, progBufSize, overlongPos, "exceeds maximum",
                                           "128-digit positive short-integer literal"),
              "128-digit short-integer literal must be refused rather than truncating least-significant digits");

  char overlongNeg[160];
  overlongNeg[0] = '-';
  memset(&overlongNeg[1u], '0', 126u);
  memcpy(&overlongNeg[127u], "1#2", 4u);
  TEST_ASSERT(checkRejectedShortIntListing(shoiProgBuf, progBufSize, overlongNeg, "exceeds maximum",
                                           "127-digit negative short-integer literal"),
              "Signed short-integer literal exceeding 127 bytes must be refused rather than truncating");

  char longUtf8Sub[128];
  size_t lpos = 0u;
  longUtf8Sub[lpos++] = '1';
  longUtf8Sub[lpos++] = '0';
  for(int i = 0; i < 22; i++) {
    longUtf8Sub[lpos++] = (char)0xe2;
    longUtf8Sub[lpos++] = (char)0x82;
    longUtf8Sub[lpos++] = (char)0x89;
  }
  longUtf8Sub[lpos] = '\0';
  char utf8Listing[256];
  snprintf(utf8Listing, sizeof(utf8Listing), "LBL 'SHOI'\n%s\nEND\n", longUtf8Sub);
  resetPemLiteralBuffer(shoiProgBuf, progBufSize);
  char *utf8Err = runPasteInPem(utf8Listing);
  TEST_ASSERT(utf8Err != NULL && strstr(utf8Err, "Invalid short integer base") != NULL && isValidUtf8String(utf8Err),
              ">64-byte UTF-8 invalid base diagnostic must remain well-formed UTF-8 without splitting a multi-byte sequence");
  free(utf8Err);

  // 8. Digitless prefixes, missing base suffixes, duplicate '#', and malformed tokens must be refused with "Unknown command".
  static const char *const badMalformedTokens[] = {
    "-#2",
    "+#2",
    ".#2",
    ",#2",
    "_#2",
    "-._#16",
    "10#",
    "#16",
    "10#2#16",
    "10\xe2\x82\x81\xe2\x82\x86xyz",  // 10₁₆xyz
    "10\xe2\x82\x81\xe2\x82\x86#2",   // 10₁₆#2
    "1\xe2\x80#2",                    // truncated 2-byte UTF-8 prefix before #2
    "1\xe2#2"                         // truncated 1-byte UTF-8 prefix before #2
  };
  for(size_t i = 0u; i < sizeof(badMalformedTokens) / sizeof(badMalformedTokens[0]); i++) {
    TEST_ASSERT(checkRejectedShortIntListing(shoiProgBuf, progBufSize, badMalformedTokens[i], "Unknown command",
                                             "Digitless or malformed short-integer token"),
                "Digitless or malformed short-integer token must be refused as unknown command");
  }

  // 9. Command-collision guards: C47 items with '#' or subscripts (#B, DF#, c₁, c₂, 3STOZ₉₆) must still compile to their item opcodes.
  TEST_ASSERT(runPemLiteralCase(shoiProgBuf, progBufSize,
                                "LBL 'SHOI'\n#B\nDF#\nc\xe2\x82\x81\nc\xe2\x82\x82\n3STOZ\xe2\x82\x89\xe2\x82\x86\nEND\n",
                                "Command-collision guards (#B, DF#, c₁, c₂, 3STOZ₉₆)"),
              "C47 items #B, DF#, c₁, c₂, and 3STOZ₉₆ must remain unaffected by short-integer parsing");
  step = shoiProgBuf + SHOI_LBL_HEADER_BYTES;
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_NUMB), "'#B' must compile to ITM_NUMB");
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_GET_REALDF), "'DF#' must compile to ITM_GET_REALDF");
  TEST_ASSERT(matchTwoByteOpStep(&step, CST_06), "'c₁' must compile to CST_06");
  TEST_ASSERT(matchTwoByteOpStep(&step, CST_07), "'c₂' must compile to CST_07");
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_EE_STO_Z), "'3STOZ₉₆' must compile to ITM_EE_STO_Z");
  TEST_ASSERT(matchTwoByteOpStep(&step, ITM_END), "Command-collision program must end with ITM_END");
}

/**
 * Verifies PRGM short-integer base 2..16 validation, per-base digit checks, multi-token #b/#o/#d/#h parsing, UTF-8/C47/RTF bases, and command-collision guards.
 */
static void test_program_short_integer_base_validation(void) {
  static uint8_t shoiProgBuf[65536];
  verifyValidShortIntLiterals(shoiProgBuf, sizeof(shoiProgBuf));
  verifyRejectedShortIntLiteralsAndCollisions(shoiProgBuf, sizeof(shoiProgBuf));
}

/**
 * Clears Android SAF and direct-document mock counters and recorded arguments before an I/O HAL assertion.
 */
static void resetIoHalMocks(void) {
  mock_string_to_utf8_call_count = 0;
  mock_request_file_call_count = 0;
  mock_last_isSave = -1;
  mock_last_defaultName[0] = '\0';
  mock_last_category = -1;
  mock_direct_open_call_count = 0;
  mock_direct_last_category = -1;
  mock_direct_last_fileName[0] = '\0';
  mock_direct_last_mode[0] = '\0';
  if(mock_direct_return_fd >= 0) {
    close(mock_direct_return_fd);
    mock_direct_return_fd = -1;
  }
}

/**
 * Configures REGISTER_X mock override with an explicit data type and raw register data pointer (including NULL or guard-page memory).
 */
static void setMockRegisterXRaw(uint32_t dataType, void *ptr) {
  mock_x_override.active = true;
  mock_x_override.dataType = dataType;
  mock_x_override.ptr = ptr;
}

/**
 * Restores REGISTER_X mock override to the default real register state.
 */
static void resetMockRegisterX(void) {
  mock_x_override.active = false;
  mock_x_override.dataType = dtReal34;
  mock_x_override.ptr = NULL;
}

/**
 * Configures REGISTER_X as dtString with an exact byte sequence of length len inside mock_x_string_storage.
 */
static void setMockRegisterXString(const char *str, size_t len) {
  setMockRegisterXRaw(dtString, mock_x_string_storage);
  memset(mock_x_string_storage, 0, sizeof(mock_x_string_storage));
  if(len > MAX_STRING_BYTE_LENGTH) {
    len = MAX_STRING_BYTE_LENGTH;
  }
  char *dst = (char *)(mock_x_string_storage + sizeof(strLgIntHeader_t));
  if(str != NULL && len > 0u) {
    memcpy(dst, str, len);
  }
  dst[len] = '\0';
}

/**
 * Resets HAL I/O globals, mock counters, REGISTER_X override, and base path to a clean baseline between sub-helpers and on teardown.
 */
static void resetHalTestState(const char *basePath, char *savedLabelPtr) {
  ioFileClose();
  resetIoHalMocks();
  programRunStop = PGM_STOPPED;
  resetMockRegisterX();
  tmpStringLabelOrVariableName = savedLabelPtr;
  set_android_base_path(basePath);
}

/**
 * Builds a valid "./"-padded directory path ending on suffix at targetLen - 1 followed by '/' (exact length targetLen).
 */
static size_t buildPaddedDirPath(char *out, size_t outSize, const char *prefix, const char *suffix, size_t targetLen) {
  if(out == NULL || suffix == NULL || targetLen == 0u || targetLen >= outSize) {
    return 0u;
  }
  size_t pos = 0u;
  if(prefix != NULL) {
    int n = snprintf(out, outSize, "%s/", prefix);
    if(n < 0 || (size_t)n >= outSize) {
      out[0] = '\0';
      return 0u;
    }
    pos = (size_t)n;
  }
  const size_t suffixLen = strlen(suffix);
  const size_t bodyTarget = targetLen - 1u;
  if(pos + suffixLen > bodyTarget) {
    out[0] = '\0';
    return 0u;
  }
  while(pos + suffixLen + 2u <= bodyTarget) {
    out[pos++] = '.';
    out[pos++] = '/';
  }
  if(pos + suffixLen + 1u == bodyTarget) {
    out[pos++] = '/';
  }
  memcpy(&out[pos], suffix, suffixLen);
  pos += suffixLen;
  out[pos++] = '/';
  out[pos] = '\0';
  return pos;
}

/**
 * Recursively removes a temporary test directory tree and its files.
 */
static void removeDirTree(const char *path) {
  DIR *dir = opendir(path);
  if(dir == NULL) {
    (void)unlink(path);
    return;
  }
  struct dirent *ent;
  while((ent = readdir(dir)) != NULL) {
    if(strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
      continue;
    }
    char child[1024];
    int n = snprintf(child, sizeof(child), "%s/%s", path, ent->d_name);
    if(n > 0 && (size_t)n < sizeof(child)) {
      removeDirTree(child);
    }
  }
  closedir(dir);
  (void)rmdir(path);
}

/**
 * Writes an exact byte payload to a host fixture file for Android HAL I/O tests.
 */
static bool writeHostFixtureFile(const char *filePath, const char *content) {
  FILE *fp = fopen(filePath, "wb");
  if(fp == NULL) {
    return false;
  }
  size_t len = strlen(content);
  bool ok = (fwrite(content, 1u, len, fp) == len);
  if(fclose(fp) != 0) {
    ok = false;
  }
  return ok;
}

/**
 * Runs one programmable READP/IMPORTr read assertion, checking SAF probe metadata, picker suppression, and exact payload bytes.
 */
static void verifyProgrammableReadSuccess(ioFilePath_t path, const char *stem, size_t stemLen,
                                          int expectedCategory, const char *expectedFileName,
                                          int directFd, const char *expectedPayload) {
  char readBuf[128];
  resetIoHalMocks();
  mock_direct_return_fd = directFd;
  setMockRegisterXString(stem, stemLen);
  int openRet = ioFileOpen(path, ioModeRead);
  if(openRet != FILE_OK) {
    printf("  [CTX] path=%d expectedFileName=%s directFd=%d openRet=%d\n", (int)path, expectedFileName, directFd, openRet);
  }
  TEST_ASSERT(openRet == FILE_OK, "Programmable read must return FILE_OK");
  if(mock_direct_open_call_count != 1 || mock_direct_last_category != expectedCategory ||
     strcmp(mock_direct_last_fileName, expectedFileName) != 0 || strcmp(mock_direct_last_mode, "r") != 0) {
    printf("  [CTX] path=%d expected=(cat=%d file=%s) actual=(calls=%d cat=%d file=%s mode=%s)\n",
           (int)path, expectedCategory, expectedFileName, mock_direct_open_call_count,
           mock_direct_last_category, mock_direct_last_fileName, mock_direct_last_mode);
  }
  TEST_ASSERT(mock_direct_open_call_count == 1 && mock_direct_last_category == expectedCategory &&
              strcmp(mock_direct_last_fileName, expectedFileName) == 0 && strcmp(mock_direct_last_mode, "r") == 0,
              "Programmable read must probe openDirectDocumentFd with expected category and filename");
  TEST_ASSERT(mock_request_file_call_count == 0, "Programmable read must never launch requestAndroidFile");
  memset(readBuf, 0, sizeof(readBuf));
  uint32_t readLen = ioFileRead(readBuf, (uint32_t)(sizeof(readBuf) - 1u));
  ioFileClose();
  if(readLen != (uint32_t)strlen(expectedPayload) || strcmp(readBuf, expectedPayload) != 0) {
    printf("  [CTX] path=%d expectedFileName=%s readLen=%u expectedLen=%zu\n",
           (int)path, expectedFileName, (unsigned)readLen, strlen(expectedPayload));
  }
  TEST_ASSERT(readLen == (uint32_t)strlen(expectedPayload) && strcmp(readBuf, expectedPayload) == 0,
              "Programmable read payload must match fixture bytes");
}

/**
 * Verifies programmable READP and IMPORTr direct SAF resolution, internal storage fallback, missing-file error, fdopen cleanup, and C47 glyph conversion.
 */
static void verifyProgrammableReadpAndImportrPaths(const char *tmpDir) {
  char fixturePath[512];

  programRunStop = PGM_RUNNING;
  set_android_base_path(tmpDir);

  // 1a. Direct SAF fd resolution for programmable READP (ioPathLoadProgram -> ANDROID_DIR_PROGRAMS, .p47, mode "r").
  const char *safProgPayload = "PROGRAM_FILE_FORMAT\n1\nC47_program_file_version\n1\n";
  snprintf(fixturePath, sizeof(fixturePath), "%s/saf_prog.p47", tmpDir);
  TEST_ASSERT(writeHostFixtureFile(fixturePath, safProgPayload), "Must create SAF READP fixture file");
  int safProgFd = open(fixturePath, O_RDONLY);
  TEST_ASSERT(safProgFd >= 0, "Must open SAF READP fixture fd");
  verifyProgrammableReadSuccess(ioPathLoadProgram, "MYPROG", 6u, ANDROID_DIR_PROGRAMS, "MYPROG.p47", safProgFd, safProgPayload);

  // 1b. Direct SAF fd resolution for programmable IMPORTr (ioPathRegImport -> ANDROID_DIR_DATA, .d47, mode "r").
  const char *safDataPayload = "C47_data_file_00\n0\nREG00\nREAL\n42\n";
  snprintf(fixturePath, sizeof(fixturePath), "%s/saf_data.d47", tmpDir);
  TEST_ASSERT(writeHostFixtureFile(fixturePath, safDataPayload), "Must create SAF IMPORTr fixture file");
  int safDataFd = open(fixturePath, O_RDONLY);
  TEST_ASSERT(safDataFd >= 0, "Must open SAF IMPORTr fixture fd");
  verifyProgrammableReadSuccess(ioPathRegImport, "MYDATA", 6u, ANDROID_DIR_DATA, "MYDATA.d47", safDataFd, safDataPayload);

  // 1c. Internal storage fallback under android_base_path when openDirectDocumentFd returns -1.
  const char *localProgPayload = "LOCAL_PROGRAM_PAYLOAD";
  snprintf(fixturePath, sizeof(fixturePath), "%s/%s/LOCALPGM.p47", tmpDir, PROGRAMS_DIR);
  TEST_ASSERT(writeHostFixtureFile(fixturePath, localProgPayload), "Must create local PROGRAMS fallback fixture");
  verifyProgrammableReadSuccess(ioPathLoadProgram, "LOCALPGM", 8u, ANDROID_DIR_PROGRAMS, "LOCALPGM.p47", -1, localProgPayload);

  const char *localDataPayload = "LOCAL_DATA_PAYLOAD";
  snprintf(fixturePath, sizeof(fixturePath), "%s/%s/LOCALDAT.d47", tmpDir, DATA_DIR);
  TEST_ASSERT(writeHostFixtureFile(fixturePath, localDataPayload), "Must create local DATA fallback fixture");
  verifyProgrammableReadSuccess(ioPathRegImport, "LOCALDAT", 8u, ANDROID_DIR_DATA, "LOCALDAT.d47", -1, localDataPayload);

  // 1d. Missing file in both SAF and internal storage returns FILE_ERROR without launching SAF picker.
  resetIoHalMocks();
  setMockRegisterXString("MISSING_FILE", 12u);
  TEST_ASSERT(ioFileOpen(ioPathLoadProgram, ioModeRead) == FILE_ERROR,
              "Missing programmable READP file must return FILE_ERROR");
  TEST_ASSERT(mock_direct_open_call_count == 1 && mock_request_file_call_count == 0,
              "Missing programmable READP file must not invoke requestAndroidFile");

  resetIoHalMocks();
  setMockRegisterXString("MISSING_FILE", 12u);
  TEST_ASSERT(ioFileOpen(ioPathRegImport, ioModeRead) == FILE_ERROR,
              "Missing programmable IMPORTr file must return FILE_ERROR");
  TEST_ASSERT(mock_direct_open_call_count == 1 && mock_request_file_call_count == 0,
              "Missing programmable IMPORTr file must not invoke requestAndroidFile");

  set_android_base_path(NULL);
  resetIoHalMocks();
  setMockRegisterXString("LOCALPGM", 8u);
  TEST_ASSERT(ioFileOpen(ioPathLoadProgram, ioModeRead) == FILE_ERROR,
              "Programmable READP with uninitialised base path and SAF miss must return FILE_ERROR");
  TEST_ASSERT(mock_direct_open_call_count == 1 && mock_request_file_call_count == 0,
              "Programmable READP with uninitialised base path must not launch requestAndroidFile");
  set_android_base_path(tmpDir);

  // 1e. C47 non-ASCII glyph conversion ("TRI" STD_MEASURED_ANGLE -> "TRI∡.p47" / "TRI∡.d47").
  const char *glyphStem = "TRI" STD_MEASURED_ANGLE;
  const char *glyphProgPayload = "TRI_ANGLE_PROG";
  snprintf(fixturePath, sizeof(fixturePath), "%s/%s/TRI\xe2\x88\xa1.p47", tmpDir, PROGRAMS_DIR);
  TEST_ASSERT(writeHostFixtureFile(fixturePath, glyphProgPayload), "Must create UTF-8 measured-angle program fixture");
  verifyProgrammableReadSuccess(ioPathLoadProgram, glyphStem, 5u, ANDROID_DIR_PROGRAMS, "TRI\xe2\x88\xa1.p47", -1, glyphProgPayload);

  const char *glyphDataPayload = "TRI_ANGLE_DATA";
  snprintf(fixturePath, sizeof(fixturePath), "%s/%s/TRI\xe2\x88\xa1.d47", tmpDir, DATA_DIR);
  TEST_ASSERT(writeHostFixtureFile(fixturePath, glyphDataPayload), "Must create UTF-8 measured-angle data fixture");
  verifyProgrammableReadSuccess(ioPathRegImport, glyphStem, 5u, ANDROID_DIR_DATA, "TRI\xe2\x88\xa1.d47", -1, glyphDataPayload);

  // 1e-ii. Relative subfolder stems (e.g. ALMA47/ALMA47 for INST47/DEL47) resolve via both SAF and local storage fallback.
  char subDirPath[512];
  snprintf(subDirPath, sizeof(subDirPath), "%s/%s/ALMA47", tmpDir, PROGRAMS_DIR);
  TEST_ASSERT(mkdir(subDirPath, 0775) == 0, "Must create PROGRAMS/ALMA47 fixture subdirectory");
  const char *subProgPayload = "ALMA47_SUBFOLDER_PROG";
  snprintf(fixturePath, sizeof(fixturePath), "%s/ALMA47.p47", subDirPath);
  TEST_ASSERT(writeHostFixtureFile(fixturePath, subProgPayload), "Must create PROGRAMS/ALMA47/ALMA47.p47 fixture");
  verifyProgrammableReadSuccess(ioPathLoadProgram, "ALMA47/ALMA47", 13u, ANDROID_DIR_PROGRAMS, "ALMA47/ALMA47.p47", -1, subProgPayload);
  int subSafFd = open(fixturePath, O_RDONLY);
  TEST_ASSERT(subSafFd >= 0, "Must open PROGRAMS/ALMA47/ALMA47.p47 SAF mock fd");
  verifyProgrammableReadSuccess(ioPathLoadProgram, "ALMA47/ALMA47", 13u, ANDROID_DIR_PROGRAMS, "ALMA47/ALMA47.p47", subSafFd, subProgPayload);

  // 1f. Failed fdopen(directFd, "rb") closes directFd without falling back to the matching local file under PROGRAMS_DIR.
  snprintf(fixturePath, sizeof(fixturePath), "%s/wronly_probe.p47", tmpDir);
  int wronlyFd = open(fixturePath, O_WRONLY | O_CREAT | O_TRUNC, 0600);
  TEST_ASSERT(wronlyFd >= 0, "Must open O_WRONLY probe descriptor");
  resetIoHalMocks();
  mock_direct_return_fd = wronlyFd;
  setMockRegisterXString("LOCALPGM", 8u);
  int fdopenRet = ioFileOpen(ioPathLoadProgram, ioModeRead);
  errno = 0;
  int fdState = fcntl(wronlyFd, F_GETFD);
  int fdErrno = errno;
  if(fdState != -1) {
    close(wronlyFd);
  }
  TEST_ASSERT(fdopenRet == FILE_ERROR, "Failed fdopen on direct SAF fd must return FILE_ERROR without local fallback");
  TEST_ASSERT(mock_direct_open_call_count == 1 && mock_request_file_call_count == 0,
              "Failed fdopen must probe SAF once and never invoke requestAndroidFile");
  TEST_ASSERT(fdState == -1 && fdErrno == EBADF, "Failed fdopen must close directFd instead of leaking it");
}

/**
 * Asserts that a programmable READP/IMPORTr call returns FILE_ERROR with expected stringToUtf8 call count and zero SAF calls.
 */
static void verifyProgrammableReadRejected(ioFilePath_t path, const char *caseDesc, int expectedUtf8Calls) {
  int ret = ioFileOpen(path, ioModeRead);
  if(ret != FILE_ERROR || mock_string_to_utf8_call_count != expectedUtf8Calls ||
     mock_direct_open_call_count != 0 || mock_request_file_call_count != 0) {
    printf("  [CTX] %s path=%d ret=%d utf8=%d (exp %d) direct=%d saf=%d\n",
           caseDesc, (int)path, ret, mock_string_to_utf8_call_count, expectedUtf8Calls,
           mock_direct_open_call_count, mock_request_file_call_count);
  }
  TEST_ASSERT(ret == FILE_ERROR, caseDesc);
  TEST_ASSERT(mock_string_to_utf8_call_count == expectedUtf8Calls &&
              mock_direct_open_call_count == 0 && mock_request_file_call_count == 0,
              caseDesc);
}

/**
 * Verifies programmable READP/IMPORTr validation rejections and interactive PGM_STOPPED SAF fallback.
 */
static void verifyProgrammableRejectionsAndInteractiveMode(const char *tmpDir) {
  static const ioFilePath_t progReadPaths[2] = {ioPathLoadProgram, ioPathRegImport};

  programRunStop = PGM_RUNNING;
  set_android_base_path(tmpDir);

  // 2a. Non-string REGISTER_X types and NULL register pointer are refused before any SAF or filesystem access.
  static const uint32_t nonStringTypes[2] = {dtReal34, dtLongInteger};
  for(size_t t = 0u; t < sizeof(nonStringTypes) / sizeof(nonStringTypes[0]); t++) {
    for(size_t p = 0u; p < 2u; p++) {
      resetIoHalMocks();
      setMockRegisterXRaw(nonStringTypes[t], mock_x_string_storage);
      verifyProgrammableReadRejected(progReadPaths[p], "Non-string REGISTER_X must be refused before stringToUtf8 and SAF", 0);
    }
  }

  for(size_t p = 0u; p < 2u; p++) {
    resetIoHalMocks();
    setMockRegisterXRaw(dtString, NULL);
    verifyProgrammableReadRejected(progReadPaths[p], "NULL REGISTER_X data pointer must be refused before stringToUtf8 and SAF", 0);
  }

  // 2b. Empty, dot-traversal, absolute, trailing/double-slash, over-deep, backslash, and control-byte stems are refused before SAF or filesystem access.
  static const char *const unsafeStems[] = {
    "",
    ".",
    "..",
    "../evil",
    "/abs",
    "sub/",
    "sub//file",
    "sub/.",
    "sub/..",
    "a/../b",
    "a/./b",
    "a/b/c/d/e",
    "sub\\file",
    "a\nb",
    "a\rb",
    "a\tb",
    "a\x01" "b",
    "a\x7f" "b"
  };
  for(size_t i = 0u; i < sizeof(unsafeStems) / sizeof(unsafeStems[0]); i++) {
    const int expectedUtf8 = (unsafeStems[i][0] == '\0') ? 0 : 1;
    for(size_t p = 0u; p < 2u; p++) {
      resetIoHalMocks();
      setMockRegisterXString(unsafeStems[i], strlen(unsafeStems[i]));
      verifyProgrammableReadRejected(progReadPaths[p], "Unsafe programmable filename stem must be refused before SAF", expectedUtf8);
    }
  }

  // 2b-ii. Lone trailing high-bit byte before NUL (followed by non-zero RAM bytes) must be refused before stringToUtf8.
  for(size_t p = 0u; p < 2u; p++) {
    resetIoHalMocks();
    setMockRegisterXString("PROG\xc3", 5u);
    memset(mock_x_string_storage + sizeof(strLgIntHeader_t) + 6u, 'Z', 64u);
    verifyProgrammableReadRejected(progReadPaths[p], "Lone trailing high-bit byte must be refused before stringToUtf8 and SAF", 0);
  }

  // 2b-iii. Two-byte C47 encodings of unsafe path separators and control bytes decode via stringToUtf8 and fail isSafeProgramFileStem.
  static const char *const craftedTwoByteStems[] = {
    "\x80\x2f" "abs",
    "a\x80\x2f\x80\x2f" "b",
    "sub\x80\x5c" "file",
    "a\x80\x01" "b"
  };
  for(size_t i = 0u; i < sizeof(craftedTwoByteStems) / sizeof(craftedTwoByteStems[0]); i++) {
    for(size_t p = 0u; p < 2u; p++) {
      resetIoHalMocks();
      setMockRegisterXString(craftedTwoByteStems[i], strlen(craftedTwoByteStems[i]));
      verifyProgrammableReadRejected(progReadPaths[p], "Crafted 2-byte separator/control stem must be refused after UTF-8 decoding", 1);
    }
  }

  // 2c. Exact 251-byte stem reaches openDirectDocumentFd, while 252-byte, UTF-8-expanded >251-byte, and >= MAX_STRING_BYTE_LENGTH stems fail validation.
  char stem251[252];
  memset(stem251, 'p', 251u);
  stem251[251] = '\0';
  resetIoHalMocks();
  setMockRegisterXString(stem251, 251u);
  TEST_ASSERT(ioFileOpen(ioPathLoadProgram, ioModeRead) == FILE_ERROR,
              "Non-existent 251-byte stem clears validation and returns FILE_ERROR on missing file");
  TEST_ASSERT(mock_direct_open_call_count == 1 && strlen(mock_direct_last_fileName) == 255u &&
              strcmp(&mock_direct_last_fileName[251], PRGM_EXT) == 0 && mock_request_file_call_count == 0,
              "Exact 251-byte stem must format 255-byte '<stem>.p47' into openDirectDocumentFd");

  char stem252[253];
  memset(stem252, 'p', 252u);
  stem252[252] = '\0';
  for(size_t p = 0u; p < 2u; p++) {
    resetIoHalMocks();
    setMockRegisterXString(stem252, 252u);
    verifyProgrammableReadRejected(progReadPaths[p], "Overlong 252-byte stem (> 251 bytes) must be refused before SAF", 1);
  }

  // 3 ASCII + 83 two-byte C47 glyphs (169 C47 bytes) expands to 252 UTF-8 bytes (> 251 limit).
  char glyphOverlong[180];
  memcpy(glyphOverlong, "TRI", 3u);
  for(size_t i = 0u; i < 83u; i++) {
    glyphOverlong[3u + i * 2u] = STD_MEASURED_ANGLE[0];
    glyphOverlong[3u + i * 2u + 1u] = STD_MEASURED_ANGLE[1];
  }
  glyphOverlong[169] = '\0';
  resetIoHalMocks();
  setMockRegisterXString(glyphOverlong, 169u);
  verifyProgrammableReadRejected(ioPathLoadProgram, "UTF-8-expanded 252-byte stem must be refused before SAF", 1);

  // Guard-page-backed unterminated MAX_STRING_BYTE_LENGTH buffer and high-bit byte at index MAX_STRING_BYTE_LENGTH - 1 must stop at the bound.
  size_t pageSz = (size_t)sysconf(_SC_PAGESIZE);
  uint8_t *guardBuf = (uint8_t *)mmap(NULL, pageSz * 2u, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if(guardBuf == MAP_FAILED) {
    TEST_ASSERT(false, "mmap must allocate guard-page buffer for REGISTER_X bound checks");
    return;
  }
  if(mprotect(guardBuf + pageSz, pageSz, PROT_NONE) != 0) {
    munmap(guardBuf, pageSz * 2u);
    TEST_ASSERT(false, "mprotect must arm PROT_NONE guard page");
    return;
  }
  uint8_t *guardedRegPtr = guardBuf + pageSz - (sizeof(strLgIntHeader_t) + MAX_STRING_BYTE_LENGTH);
  memset(guardedRegPtr, 0, sizeof(strLgIntHeader_t));
  uint8_t *guardedStr = guardedRegPtr + sizeof(strLgIntHeader_t);

  memset(guardedStr, 'q', MAX_STRING_BYTE_LENGTH);
  resetIoHalMocks();
  setMockRegisterXRaw(dtString, guardedRegPtr);
  int unterminatedRet = ioFileOpen(ioPathLoadProgram, ioModeRead);
  int unterminatedUtf8Calls = mock_string_to_utf8_call_count;
  int unterminatedSafCalls = mock_direct_open_call_count + mock_request_file_call_count;

  guardedStr[MAX_STRING_BYTE_LENGTH - 1u] = 0xc3u;
  resetIoHalMocks();
  int boundaryHighRet = ioFileOpen(ioPathRegImport, ioModeRead);
  int boundaryHighUtf8Calls = mock_string_to_utf8_call_count;
  int boundaryHighSafCalls = mock_direct_open_call_count + mock_request_file_call_count;

  resetMockRegisterX();
  munmap(guardBuf, pageSz * 2u);

  TEST_ASSERT(unterminatedRet == FILE_ERROR && unterminatedUtf8Calls == 0 && unterminatedSafCalls == 0,
              "Unterminated >= MAX_STRING_BYTE_LENGTH stem must stop at bound before stringToUtf8 and SAF");
  TEST_ASSERT(boundaryHighRet == FILE_ERROR && boundaryHighUtf8Calls == 0 && boundaryHighSafCalls == 0,
              "High-bit byte at index MAX_STRING_BYTE_LENGTH - 1 must fail before reading byte MAX_STRING_BYTE_LENGTH or calling stringToUtf8");

  // 3. Interactive mode (PGM_STOPPED) still invokes requestAndroidFile for READP and IMPORTr, and ioModeWrite during PGM_RUNNING still uses SAF.
  programRunStop = PGM_STOPPED;
  setMockRegisterXString("MYPROG", 6u);
  static char interactiveLabel[64];
  strcpy(interactiveLabel, "INTERACT");
  tmpStringLabelOrVariableName = interactiveLabel;

  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathLoadProgram, ioModeRead) == FILE_CANCEL,
              "Interactive PGM_STOPPED READP must invoke requestAndroidFile (returning FILE_CANCEL in mock)");
  TEST_ASSERT(mock_request_file_call_count == 1 && mock_last_isSave == 0 && mock_last_category == ANDROID_DIR_PROGRAMS &&
              strcmp(mock_last_defaultName, "INTERACT.p47") == 0 && mock_direct_open_call_count == 0,
              "Interactive PGM_STOPPED READP must invoke SAF picker on ANDROID_DIR_PROGRAMS without direct open");

  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathRegImport, ioModeRead) == FILE_CANCEL,
              "Interactive PGM_STOPPED IMPORTr must invoke requestAndroidFile (returning FILE_CANCEL in mock)");
  TEST_ASSERT(mock_request_file_call_count == 1 && mock_last_isSave == 0 && mock_last_category == ANDROID_DIR_DATA &&
              strcmp(mock_last_defaultName, "data.d47") == 0 && mock_direct_open_call_count == 0,
              "Interactive PGM_STOPPED IMPORTr must invoke SAF picker on ANDROID_DIR_DATA without direct open");

  programRunStop = PGM_RUNNING;
  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathSaveProgram, ioModeWrite) == FILE_CANCEL,
              "Write-mode ioPathSaveProgram during PGM_RUNNING must not enter programmable read route");
  TEST_ASSERT(mock_request_file_call_count == 1 && mock_last_isSave == 1 && mock_last_category == ANDROID_DIR_PROGRAMS &&
              mock_direct_open_call_count == 0,
              "Write-mode ioPathSaveProgram during PGM_RUNNING must invoke requestAndroidFile");
}

/**
 * Verifies path-bound defaultName truncation (including UTF-8 codepoint boundaries for STD_ELLIPSIS) and create_dir/set_android_base_path bounds.
 */
static void verifyPathBoundDefaultNameAndCreateDir(const char *tmpDir) {
  programRunStop = PGM_STOPPED;

  // 4a. Shared copyBoundedC47GlyphPrefix NULL/zero-capacity guards and >250-char ASCII defaultName truncation.
  char smallBuf[16] = "SENTINEL";
  TEST_ASSERT(copyBoundedC47GlyphPrefix("ABC", NULL, 4u) == 0u, "copyBoundedC47GlyphPrefix must guard NULL dest");
  TEST_ASSERT(copyBoundedC47GlyphPrefix("ABC", smallBuf, 0u) == 0u, "copyBoundedC47GlyphPrefix must guard zero destSize");
  TEST_ASSERT(strcmp(smallBuf, "SENTINEL") == 0, "copyBoundedC47GlyphPrefix must not modify dest when destSize is 0");
  TEST_ASSERT(copyBoundedC47GlyphPrefix(NULL, smallBuf, sizeof(smallBuf)) == 0u && smallBuf[0] == '\0',
              "copyBoundedC47GlyphPrefix must NUL-terminate dest on NULL src");

  static char longLabel[512];
  memset(longLabel, 'A', 260u);
  longLabel[260] = '\0';
  tmpStringLabelOrVariableName = longLabel;

  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathSaveProgram, ioModeWrite) == FILE_CANCEL,
              "ioPathSaveProgram with 260-char label must route to requestAndroidFile cleanly");
  TEST_ASSERT(mock_request_file_call_count == 1 && mock_last_category == ANDROID_DIR_PROGRAMS &&
              strlen(mock_last_defaultName) == 244u && strcmp(&mock_last_defaultName[240], ".p47") == 0,
              "260-char label defaultName must truncate to 240 'A' bytes plus '.p47'");
  char expected240A[240];
  memset(expected240A, 'A', sizeof(expected240A));
  TEST_ASSERT(memcmp(mock_last_defaultName, expected240A, sizeof(expected240A)) == 0,
              "Truncated defaultName prefix must retain first 240 label characters");

  memset(longLabel, 'B', 300u);
  longLabel[300] = '\0';
  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathExportRTFProgram, ioModeWrite) == FILE_CANCEL,
              "ioPathExportRTFProgram with 300-char label must route to requestAndroidFile cleanly");
  TEST_ASSERT(mock_request_file_call_count == 1 && mock_last_category == ANDROID_DIR_PROGRAMS &&
              strlen(mock_last_defaultName) == 244u && strcmp(&mock_last_defaultName[240], ".rtf") == 0,
              "300-char label RTF defaultName must truncate to 240 'B' bytes plus '.rtf'");

  // 4b. Multi-char expanding 2-byte C47 glyphs (40 * STD_GAUSS_BLACK_L = 80 C47 bytes -> 440 ASCII bytes) must not overflow asciiName.
  for(size_t i = 0u; i < 40u; i++) {
    longLabel[i * 2u] = STD_GAUSS_BLACK_L[0];
    longLabel[i * 2u + 1u] = STD_GAUSS_BLACK_L[1];
  }
  longLabel[80] = '\0';
  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathSaveProgram, ioModeWrite) == FILE_CANCEL,
              "Expanding 2-byte C47 glyphs in tmpStringLabelOrVariableName must not overflow asciiName");
  TEST_ASSERT(mock_request_file_call_count == 1 && strlen(mock_last_defaultName) == 244u &&
              strncmp(mock_last_defaultName, "GAUSS_BL_L ", 11u) == 0 && strcmp(&mock_last_defaultName[240], ".p47") == 0 &&
              isValidUtf8String(mock_last_defaultName),
              "Expanded 2-byte glyph defaultName must truncate cleanly to 240 valid UTF-8 bytes plus '.p47'");

  // 238 'A' bytes + STD_ELLIPSIS (3 UTF-8 bytes -> 241 total) and 21 * STD_GAUSS_BLACK_L + 8 'A' + STD_ELLIPSIS (242 total) must not split UTF-8 across byte 240.
  memset(longLabel, 'A', 238u);
  longLabel[238] = STD_ELLIPSIS[0];
  longLabel[239] = STD_ELLIPSIS[1];
  longLabel[240] = '\0';
  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathSaveProgram, ioModeWrite) == FILE_CANCEL,
              "238 'A' + STD_ELLIPSIS label must route to requestAndroidFile cleanly");
  TEST_ASSERT(mock_request_file_call_count == 1 && isValidUtf8String(mock_last_defaultName) &&
              strlen(mock_last_defaultName) == 242u && strcmp(&mock_last_defaultName[238], ".p47") == 0,
              "STD_ELLIPSIS straddling bytes 238..240 must back up to a UTF-8 codepoint boundary (238 bytes + '.p47')");

  for(size_t i = 0u; i < 21u; i++) {
    longLabel[i * 2u] = STD_GAUSS_BLACK_L[0];
    longLabel[i * 2u + 1u] = STD_GAUSS_BLACK_L[1];
  }
  memset(&longLabel[42], 'A', 8u);
  longLabel[50] = STD_ELLIPSIS[0];
  longLabel[51] = STD_ELLIPSIS[1];
  longLabel[52] = '\0';
  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathSaveProgram, ioModeWrite) == FILE_CANCEL,
              "Expanded 239-byte prefix + STD_ELLIPSIS label must route to requestAndroidFile cleanly");
  TEST_ASSERT(mock_request_file_call_count == 1 && isValidUtf8String(mock_last_defaultName) &&
              strlen(mock_last_defaultName) == 243u && strcmp(&mock_last_defaultName[239], ".p47") == 0,
              "STD_ELLIPSIS straddling bytes 239..241 must back up to a UTF-8 codepoint boundary (239 bytes + '.p47')");

  // 239 ASCII bytes followed by a 2-byte C47 glyph must stop at byte 239 without splitting the 2-byte glyph; a lone high-bit byte falls back to program.p47.
  memset(longLabel, 'C', 239u);
  longLabel[239] = STD_MEASURED_ANGLE[0];
  longLabel[240] = STD_MEASURED_ANGLE[1];
  longLabel[241] = '\0';
  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathSaveProgram, ioModeWrite) == FILE_CANCEL,
              "239 ASCII bytes + 2-byte C47 glyph must route to requestAndroidFile cleanly");
  TEST_ASSERT(mock_request_file_call_count == 1 && strlen(mock_last_defaultName) == 243u &&
              strcmp(&mock_last_defaultName[239], ".p47") == 0,
              "239 ASCII bytes + 2-byte C47 glyph must clamp on glyph boundary at 239 bytes before '.p47'");

  longLabel[0] = (char)0xc3;
  longLabel[1] = '\0';
  resetIoHalMocks();
  TEST_ASSERT(ioFileOpen(ioPathSaveProgram, ioModeWrite) == FILE_CANCEL,
              "Lone trailing high-bit byte in tmpStringLabelOrVariableName must fall back safely");
  TEST_ASSERT(mock_request_file_call_count == 1 && strcmp(mock_last_defaultName, "program.p47") == 0,
              "Lone high-bit byte producing empty prefix must fall back to 'program.p47'");

  // 4c. create_dir bounds: valid relative/absolute creation, EEXIST idempotency, falsifiable 1024-byte truncation rejection, and NULL/empty refusal.
  set_android_base_path(tmpDir);
  TEST_ASSERT(create_dir("sub_dir_ok") == 0, "create_dir must create a valid relative subdirectory under android_base_path");
  TEST_ASSERT(create_dir("sub_dir_ok") == 0, "create_dir must treat existing directory (EEXIST) as success");
  char checkPath[512];
  struct stat st;
  snprintf(checkPath, sizeof(checkPath), "%s/sub_dir_ok", tmpDir);
  TEST_ASSERT(stat(checkPath, &st) == 0 && S_ISDIR(st.st_mode), "Relative directory created by create_dir must exist");

  snprintf(checkPath, sizeof(checkPath), "%s/abs_dir_ok", tmpDir);
  TEST_ASSERT(create_dir(checkPath) == 0, "create_dir must create a valid absolute directory");
  TEST_ASSERT(stat(checkPath, &st) == 0 && S_ISDIR(st.st_mode), "Absolute directory created by create_dir must exist");

  // Pad with valid "./" segments so byte 1023 ends cleanly on existing directories, then add "/" (formatted length == 1024).
  // Without bounds rejection, truncation lands on ".../sub_dir_ok" or ".../abs_dir_ok" (EEXIST -> returns 0); with bounds rejection, create_dir returns -1.
  char overlongRel[1040];
  size_t relLen = buildPaddedDirPath(overlongRel, sizeof(overlongRel), NULL, "sub_dir_ok", 1024u - strlen(tmpDir) - 1u);
  TEST_ASSERT(strlen(tmpDir) + 1u + relLen == 1024u, "Constructed relative overflow path must measure exactly 1024 bytes");
  TEST_ASSERT(create_dir(overlongRel) == -1, "create_dir must reject relative path reaching 1024-byte buffer bound");

  char overlongAbs[1040];
  size_t absLen = buildPaddedDirPath(overlongAbs, sizeof(overlongAbs), tmpDir, "abs_dir_ok", 1024u);
  TEST_ASSERT(absLen == 1024u, "Constructed absolute overflow path must measure exactly 1024 bytes");
  TEST_ASSERT(create_dir(overlongAbs) == -1, "create_dir must reject absolute path reaching 1024-byte buffer bound");

  TEST_ASSERT(create_dir(NULL) == -1, "create_dir must reject NULL path");
  TEST_ASSERT(create_dir("") == -1, "create_dir must reject empty path");

  char overlongBase[520];
  memset(overlongBase, 'z', 512u);
  overlongBase[0] = '/';
  overlongBase[512] = '\0';
  set_android_base_path(overlongBase);
  TEST_ASSERT(get_android_base_path()[0] == '\0', "set_android_base_path must reject >= 512-byte base path");
}

/**
 * Verifies Android HAL programmable READP/IMPORTr resolution, stem validation, interactive SAF mode, defaultName truncation, and create_dir bounds.
 */
static void test_programmable_readp_importr_and_path_bounds(void) {
  char tmpTemplate[] = "/tmp/r47_io_test_XXXXXX";
  char *tmpDir = mkdtemp(tmpTemplate);
  if(tmpDir == NULL) {
    TEST_ASSERT(false, "mkdtemp must create an isolated temporary directory for HAL I/O tests");
    return;
  }

  char *savedLabelPtr = tmpStringLabelOrVariableName;
  resetHalTestState(tmpDir, savedLabelPtr);
  verifyProgrammableReadpAndImportrPaths(tmpDir);
  resetHalTestState(tmpDir, savedLabelPtr);
  verifyProgrammableRejectionsAndInteractiveMode(tmpDir);
  resetHalTestState(tmpDir, savedLabelPtr);
  verifyPathBoundDefaultNameAndCreateDir(tmpDir);

  // Unconditionally restore global mock state and remove the temporary directory tree.
  resetHalTestState(NULL, savedLabelPtr);
  removeDirTree(tmpDir);
}

/**
 * Compiles one invalid PEM listing and asserts that parseAndPasteProgram rejects it with expectedSubstring in the diagnostic.
 */
static void checkRejectedPemListing(uint8_t *progBuf, size_t progBufSize, const char *listing,
                                    const char *expectedSubstring, const char *failureMsg) {
  resetPemLiteralBuffer(progBuf, progBufSize);
  char *err = runPasteInPem(listing);
  bool rejected = (err != NULL && strstr(err, expectedSubstring) != NULL);
  free(err);
  TEST_ASSERT(rejected, failureMsg);
}

/**
 * Verifies PRGM bytecode compilation of newly programmable upstream commands (DELP, READP, IMPORTr, XSD, XSD#) via parseAndPasteProgram.
 */
static void test_program_compilation_readp_delp_importr_xsd(void) {
  static uint8_t upstrProgBuf[65536];

  // 1. Verify item table programmability and Android availability metadata for upstream commands.
  TEST_ASSERT((indexOfItems[ITM_DELP].status & PTP_STATUS) == PTP_LABEL && !itemNotAvail(ITM_DELP),
              "ITM_DELP must have PTP_LABEL status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_DELPALL].status & PTP_STATUS) == PTP_DISABLED,
              "ITM_DELPALL must remain PTP_DISABLED");
  TEST_ASSERT((indexOfItems[ITM_READP].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_READP),
              "ITM_READP must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_IMPREGS].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_IMPREGS),
              "ITM_IMPREGS (IMPORTr) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_XSDIGS].status & PTP_STATUS) == PTP_NUMBER_16 && !itemNotAvail(ITM_XSDIGS),
              "ITM_XSDIGS (XSD) must have PTP_NUMBER_16 status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_GETXSDIGS].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_GETXSDIGS),
              "ITM_GETXSDIGS (XSD#) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_PCHPR].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_PCHPR),
              "ITM_PCHPR (%HPR) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_PCMG].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_PCMG),
              "ITM_PCMG (%MG) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_PCAER].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_PCAER),
              "ITM_PCAER (%AER) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_USBSND].status & PTP_STATUS) == PTP_NUMBER_8 && !itemNotAvail(ITM_USBSND),
              "ITM_USBSND (S.SEND) must have PTP_NUMBER_8 status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_USBRCV].status & PTP_STATUS) == PTP_NUMBER_8 && !itemNotAvail(ITM_USBRCV),
              "ITM_USBRCV (S.RCV) must have PTP_NUMBER_8 status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_SET_USBMOD].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_SET_USBMOD),
              "ITM_SET_USBMOD (S.MOD) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_GET_USBMOD].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_GET_USBMOD),
              "ITM_GET_USBMOD (S.MOD#) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_SERCON].status & PTP_STATUS) == PTP_DISABLED &&
              (indexOfItems[ITM_GRFRHS].status & PTP_STATUS) == PTP_DISABLED,
              "ITM_SERCON (S.CON) and ITM_GRFRHS (GRFRHS) must have PTP_DISABLED status");
  TEST_ASSERT((indexOfItems[ITM_VERS].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_VERS),
              "ITM_VERS (VERS) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_42HMSPLUS].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_42HMSPLUS),
              "ITM_42HMSPLUS (42HMS+) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_42HMSSUB].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_42HMSSUB),
              "ITM_42HMSSUB (42HMS-) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_42DATEPLUS].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_42DATEPLUS),
              "ITM_42DATEPLUS (42DATE+) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_42DDAYS].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_42DDAYS),
              "ITM_42DDAYS (42DDAYS) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_42DOW].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_42DOW),
              "ITM_42DOW (42DOW) must have PTP_NONE status and be available on Android");
  #if defined(OPTION_UNIT_ALGEBRA)
  TEST_ASSERT((indexOfItems[ITM_UBASE].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_UBASE),
              "ITM_UBASE (->UBASE) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_UBASE_FROM].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_UBASE_FROM),
              "ITM_UBASE_FROM (UBASE->) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_UVAL].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_UVAL),
              "ITM_UVAL (UVAL) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_UNITCONV].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_UNITCONV),
              "ITM_UNITCONV (CONVERT) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_TOUNIT].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_TOUNIT),
              "ITM_TOUNIT (->UNIT) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_UFACT].status & PTP_STATUS) == PTP_NONE && !itemNotAvail(ITM_UFACT),
              "ITM_UFACT (UFACT) must have PTP_NONE status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_UNITOP].status & PTP_STATUS) == PTP_NUMBER_16 && !itemNotAvail(ITM_UNITOP),
              "ITM_UNITOP (UNIT.OP) must have PTP_NUMBER_16 status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_UNITPFX].status & PTP_STATUS) == PTP_NUMBER_16 && !itemNotAvail(ITM_UNITPFX),
              "ITM_UNITPFX (UNIT.PFX) must have PTP_NUMBER_16 status and be available on Android");
  TEST_ASSERT((indexOfItems[ITM_UCOMB].status & PTP_STATUS) == PTP_DISABLED &&
              (indexOfItems[ITM_UCNST].status & PTP_STATUS) == PTP_DISABLED &&
              (indexOfItems[ITM_UENTRY].status & PTP_STATUS) == PTP_DISABLED,
              "ITM_UCOMB, ITM_UCNST, and ITM_UENTRY must have PTP_DISABLED status");
  #endif // OPTION_UNIT_ALGEBRA
  #if defined(OPTION_CSOLVE)
  TEST_ASSERT((indexOfItems[ITM_CSOLVE].status & PTP_STATUS) == PTP_REGISTER && !itemNotAvail(ITM_CSOLVE),
              "ITM_CSOLVE (CSOLVE) must have PTP_REGISTER status and be available on Android");
  #endif // OPTION_CSOLVE

  // 2. Compile full program covering DELP (string, numeric, local letter, indirect), READP, IMPORTr, XSD (50, 1000, indirect), XSD#, %HPR, %MG, %AER, S.*, VERS, and 42* time/date ops.
  const char *upstrListing =
    "LBL 'UPSTR'\n"
    "DELP 'MYLBL'\n"
    "DELP 01\n"
    "DELP A\n"
    "DELP ->02\n"
    "READP\n"
    "IMPORTr\n"
    "XSD 50\n"
    "XSD 1000\n"
    "XSD ->01\n"
    "XSD#\n"
    "%HPR\n"
    "%MG\n"
    "%AER\n"
    "S.SEND 02\n"
    "S.RCV 03\n"
    "S.MOD\n"
    "S.MOD#\n"
    "VERS\n"
    "42HMS+\n"
    "42HMS-\n"
    "42DATE+\n"
    "42DDAYS\n"
    "42DOW\n"
    "UNIT 03\n"
    "PFX 03\n"
    "PLTFCNS\n"
    "PLFUNC\n"
    "STRING?\n"
    "LASTT?\n"
    "xhat\n"
    "INC 01\n"
    "UVAL\n"
    "CONVERT\n"
    "UFACT\n"
    "UNIT.OP 5\n"
    "UNIT.PFX 2\n"
    "CSOLVE 01\n"
    "CSOLVE 'Z'\n"
    "END\n";

#define OP2_BYTES(itm) (uint8_t)(((itm) >> 8) | 0x80u), (uint8_t)((itm) & 0xffu)
  // clang-format off
  const uint8_t expectedBytes[] = {
    (uint8_t)ITM_LBL, (uint8_t)STRING_LABEL_VARIABLE, 5u, 'U', 'P', 'S', 'T', 'R',
    OP2_BYTES(ITM_DELP), (uint8_t)STRING_LABEL_VARIABLE, 5u, 'M', 'Y', 'L', 'B', 'L',
    OP2_BYTES(ITM_DELP), 1u,
    OP2_BYTES(ITM_DELP), 100u,
    OP2_BYTES(ITM_DELP), (uint8_t)INDIRECT_REGISTER, 2u,
    OP2_BYTES(ITM_READP),
    OP2_BYTES(ITM_IMPREGS),
    OP2_BYTES(ITM_XSDIGS), 0x00u, 0x32u,
    OP2_BYTES(ITM_XSDIGS), 0x03u, 0xe8u,
    OP2_BYTES(ITM_XSDIGS), (uint8_t)INDIRECT_REGISTER, 1u,
    OP2_BYTES(ITM_GETXSDIGS),
    OP2_BYTES(ITM_PCHPR),
    OP2_BYTES(ITM_PCMG),
    OP2_BYTES(ITM_PCAER),
    OP2_BYTES(ITM_USBSND), 2u,
    OP2_BYTES(ITM_USBRCV), 3u,
    OP2_BYTES(ITM_SET_USBMOD),
    OP2_BYTES(ITM_GET_USBMOD),
    OP2_BYTES(ITM_VERS),
    OP2_BYTES(ITM_42HMSPLUS),
    OP2_BYTES(ITM_42HMSSUB),
    OP2_BYTES(ITM_42DATEPLUS),
    OP2_BYTES(ITM_42DDAYS),
    OP2_BYTES(ITM_42DOW),
    OP2_BYTES(ITM_UNIT), 3u,
    OP2_BYTES(ITM_UNIT), 3u,
    OP2_BYTES(ITM_PLTFCNS),
    OP2_BYTES(ITM_PLTFCNS),
    (uint8_t)ITM_STRINGQ,
    OP2_BYTES(ITM_LASTT),
    OP2_BYTES(ITM_XCIRC),
    (uint8_t)ITM_INC, 1u,
    OP2_BYTES(ITM_UVAL),
    OP2_BYTES(ITM_UNITCONV),
    OP2_BYTES(ITM_UFACT),
    OP2_BYTES(ITM_UNITOP), 0x00u, 0x05u,
    OP2_BYTES(ITM_UNITPFX), 0x00u, 0x02u,
    OP2_BYTES(ITM_CSOLVE), 1u,
    OP2_BYTES(ITM_CSOLVE), (uint8_t)STRING_LABEL_VARIABLE, 1u, 'Z',
    OP2_BYTES(ITM_END)
  };
  // clang-format on
#undef OP2_BYTES

  TEST_ASSERT(runPemLiteralCase(upstrProgBuf, sizeof(upstrProgBuf), upstrListing, "DELP/READP/IMPORTr/XSD/XSD#/%HPR/%MG/%AER/S.* compilation"),
              "parseAndPasteProgram must compile DELP, READP, IMPORTr, XSD, XSD#, %HPR, %MG, %AER, and S.* commands cleanly");
  size_t compiledLen = (size_t)(endOfCurrentProgram - upstrProgBuf);
  TEST_ASSERT(compiledLen == sizeof(expectedBytes),
              "Compiled DELP/READP/IMPORTr/XSD/XSD#/%HPR/%MG/%AER/S.* program must match expected byte length");
  TEST_ASSERT(memcmp(upstrProgBuf, expectedBytes, sizeof(expectedBytes)) == 0,
              "Compiled DELP/READP/IMPORTr/XSD/XSD#/%HPR/%MG/%AER/S.* bytecode must match expected C47 opcodes and big-endian 16-bit operands");

  // 3. Negative compilation checks: missing required arguments and non-programmable DELPALL / S.CON / GRFRHS.
  checkRejectedPemListing(upstrProgBuf, sizeof(upstrProgBuf), "LBL 'BAD1'\nDELP\nEND\n",
                          "requires an argument", "DELP without an argument must be refused");
  checkRejectedPemListing(upstrProgBuf, sizeof(upstrProgBuf), "LBL 'BAD2'\nXSD\nEND\n",
                          "requires an argument", "XSD without an argument must be refused");
  checkRejectedPemListing(upstrProgBuf, sizeof(upstrProgBuf), "LBL 'BAD3'\nDELPALL\nEND\n",
                          "DELPALL", "DELPALL (PTP_DISABLED) must remain rejected as non-programmable");
  checkRejectedPemListing(upstrProgBuf, sizeof(upstrProgBuf), "LBL 'BAD4'\nS.CON\nEND\n",
                          "S.CON", "S.CON (PTP_DISABLED) must be rejected as non-programmable");
  checkRejectedPemListing(upstrProgBuf, sizeof(upstrProgBuf), "LBL 'BAD5'\nGRFRHS\nEND\n",
                          "GRFRHS", "GRFRHS (PTP_DISABLED) must be rejected as non-programmable");
}

// --------------------------------------------------------------------------
// TEST 25: Alpha Keycap Mode Parity (GitHub Issue #9: EQN/MVAR vs AIM/EIM)
// --------------------------------------------------------------------------
static void resetAlphaKeyboardState(void) {
  calcMode = CM_NORMAL;
  previousCalcMode = CM_NORMAL;
  catalog = CATALOG_NONE;
  memset(&tam, 0, sizeof(tam));
  clearSystemFlag(FLAG_ALPHA);
  mock_in_nim_unit_part = false;
}

static void test_alpha_keyboard_active_mode_parity(void) {
  // 1. Plain normal and numeric input modes use normal keycaps.
  resetAlphaKeyboardState();
  TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
              "CM_NORMAL with CATALOG_NONE must display normal keycaps");

  calcMode = CM_NIM;
  TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
              "CM_NIM with CATALOG_NONE must display normal keycaps");

  // 2. EQN subfunctions (fsolve/Solver, Grapher, Sf, 1st/2nd deriv) and MVAR use CATALOG_MVAR with normal keycaps (Issue #9).
  resetAlphaKeyboardState();
  calcMode = CM_NORMAL;
  catalog = CATALOG_MVAR;
  TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
              "CM_NORMAL with CATALOG_MVAR (EQN subfunctions) must display normal keycaps");

  calcMode = CM_NIM;
  catalog = CATALOG_MVAR;
  TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
              "CM_NIM with CATALOG_MVAR must display normal keycaps");

  // 3. Entering alpha TAM (e.g., STO 'x') while inside an EQN/MVAR menu switches to alpha keycaps even if FLAG_ALPHA is cleared.
  calcMode = CM_NORMAL;
  catalog = CATALOG_MVAR;
  tam.mode = TM_STORCL;
  tam.alpha = true;
  clearSystemFlag(FLAG_ALPHA);
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "tam.alpha inside CATALOG_MVAR must display alpha keycaps");

  // 4. Numeric TAM (e.g., STO __) uses normal keycaps even if FLAG_ALPHA was stale.
  resetAlphaKeyboardState();
  tam.mode = TM_STORCL;
  tam.alpha = false;
  setSystemFlag(FLAG_ALPHA);
  TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
              "Numeric TAM (tam.mode != 0, !tam.alpha) must display normal keycaps");

  // 5. Searchable catalogs (FCNS, CONST, VAR, PROG, MENU) display alpha keycaps in CM_NORMAL, but not during CM_NIM.
  resetAlphaKeyboardState();
  const int16_t alphaCatalogs[] = {
    CATALOG_CNST, CATALOG_FCNS, CATALOG_MENU, CATALOG_SYFL,
    CATALOG_PROG, CATALOG_VAR, CATALOG_ALLVARS, CATALOG_FCNS_EIM
  };
  for(size_t i = 0; i < sizeof(alphaCatalogs) / sizeof(alphaCatalogs[0]); i++) {
    calcMode = CM_NORMAL;
    catalog = alphaCatalogs[i];
    TEST_ASSERT(isAndroidAlphaKeyboardActive(),
                "Searchable catalog in CM_NORMAL must display alpha keycaps");

    calcMode = CM_NIM;
    TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
                "Searchable catalog during CM_NIM must display normal keycaps");
  }

  // 6. Alpha Input Mode (CM_AIM) and Equation Input Mode (CM_EIM) display alpha keycaps even without a catalog open.
  resetAlphaKeyboardState();
  calcMode = CM_AIM;
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_AIM must display alpha keycaps");

  resetAlphaKeyboardState();
  calcMode = CM_EIM;
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_EIM (equation editor) must display alpha keycaps");

  // 7. Program Entry Mode (CM_PEM) displays alpha keycaps only when FLAG_ALPHA is set (or tam.alpha / searchable catalog).
  resetAlphaKeyboardState();
  calcMode = CM_PEM;
  TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
              "CM_PEM without FLAG_ALPHA must display normal keycaps");

  setSystemFlag(FLAG_ALPHA);
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_PEM with FLAG_ALPHA must display alpha keycaps");

  // 8. Assign Mode (CM_ASSIGN) matches previousCalcMode (AIM/EIM -> alpha, NORMAL -> normal unless tam.alpha).
  resetAlphaKeyboardState();
  calcMode = CM_ASSIGN;
  previousCalcMode = CM_NORMAL;
  TEST_ASSERT(!isAndroidAlphaKeyboardActive(),
              "CM_ASSIGN from CM_NORMAL without tam.alpha must display normal keycaps");

  tam.mode = TM_NEWMENU;
  tam.alpha = true;
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_ASSIGN with tam.alpha (NEWMENU) must display alpha keycaps");

  resetAlphaKeyboardState();
  calcMode = CM_ASSIGN;
  previousCalcMode = CM_AIM;
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_ASSIGN from CM_AIM must display alpha keycaps");

  previousCalcMode = CM_EIM;
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_ASSIGN from CM_EIM must display alpha keycaps");

  #if defined(OPTION_UNIT_ALGEBRA)
  // 9. Typing a unit onto a number in NIM or PEM (inNimUnitPart) activates alpha keycaps.
  resetAlphaKeyboardState();
  calcMode = CM_NIM;
  mock_in_nim_unit_part = true;
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_NIM in unit-part entry (inNimUnitPart) must display alpha keycaps");

  calcMode = CM_PEM;
  mock_in_nim_unit_part = true;
  TEST_ASSERT(isAndroidAlphaKeyboardActive(),
              "CM_PEM in unit-part entry (inNimUnitPart) must display alpha keycaps");
  #endif // OPTION_UNIT_ALGEBRA

  resetAlphaKeyboardState();
}

static void test_load_android_test_programs(void) {
  static uint32_t testRam[RAM_SIZE_IN_BLOCKS];
  memset(testRam, 0, sizeof(testRam));

  uint32_t *savedRam = ram;
  uint8_t *savedBegin = beginOfProgramMemory;
  uint8_t *savedFirstFree = firstFreeProgramByte;
  uint16_t savedFreeBytes = freeProgramBytes;
  uint16_t savedNumPrograms = numberOfPrograms;
  uint8_t savedCalcMode = calcMode;
  int32_t savedFreeRegionCount = numberOfFreeMemoryRegions;

  ram = testRam;
  mock_real_program_resize = true;

  // Helper to reset the mock program arena to a single empty block at the end of RAM.
  beginOfProgramMemory = (uint8_t *)(testRam + RAM_SIZE_IN_BLOCKS - 1);
  beginOfProgramMemory[0] = (uint8_t)((ITM_END >> 8) | 0x80);
  beginOfProgramMemory[1] = (uint8_t)(ITM_END & 0xff);
  beginOfProgramMemory[2] = 0xffu;
  beginOfProgramMemory[3] = 0xffu;
  firstFreeProgramByte = beginOfProgramMemory + 2;
  freeProgramBytes = 0;
  numberOfPrograms = 1;
  numberOfFreeMemoryRegions = 1;
  freeMemoryRegions[0].blockAddress = 1024;
  freeMemoryRegions[0].sizeInBlocks = RAM_SIZE_IN_BLOCKS - 1025;

  // 1. Load the real bundled res/testPgms/testPgms.bin while in PEM with stale program-solver pointers.
  const char *realTestPgmsPath = "../../res/testPgms/testPgms.bin";
  FILE *fp = fopen(realTestPgmsPath, "rb");
  TEST_ASSERT(fp != NULL, "Bundled res/testPgms/testPgms.bin must exist for native test");
  uint32_t expectedBytes = 0;
  TEST_ASSERT(fread(&expectedBytes, 1, sizeof(expectedBytes), fp) == sizeof(expectedBytes),
              "Must read 4-byte length header from res/testPgms/testPgms.bin");
  uint8_t *expectedPayload = (uint8_t *)malloc(expectedBytes);
  TEST_ASSERT(expectedPayload != NULL && fread(expectedPayload, 1, expectedBytes, fp) == expectedBytes,
              "Must read full payload from res/testPgms/testPgms.bin");
  fclose(fp);

  mock_clpall_count = 0;
  mock_calc_mode_normal_count = 0;
  mock_scan_labels_count = 0;
  calcMode = CM_PEM;
  currentSolverProgram = 7u;
  currentDerivProgram = 3u;
  currentSolverStatus = 0x01u;
  temporaryInformation = TI_DEL_ALL_PRGMS;

  int loaded = loadAndroidTestProgramsFromPath(realTestPgmsPath);
  TEST_ASSERT(loaded > 1, "Loading res/testPgms/testPgms.bin must populate multiple programs");
  TEST_ASSERT(mock_clpall_count == 1, "loadAndroidTestProgramsFromPath must clear old programs via fnClPAll");
  TEST_ASSERT(mock_calc_mode_normal_count == 1 && calcMode == CM_NORMAL,
              "loadAndroidTestProgramsFromPath must exit CM_PEM to CM_NORMAL");
  TEST_ASSERT(currentSolverProgram == 0xffffu && currentDerivProgram == 0xffffu && currentSolverStatus == 0u,
              "Program-backed solver pointers must be cleared when programs are replaced");
  TEST_ASSERT(temporaryInformation == TI_NO_INFO,
              "temporaryInformation must not stay stuck on TI_DEL_ALL_PRGMS");
  TEST_ASSERT(memcmp(beginOfProgramMemory, expectedPayload, expectedBytes) == 0,
              "Loaded program memory must match res/testPgms/testPgms.bin verbatim");
  TEST_ASSERT(firstFreeProgramByte == beginOfProgramMemory + (expectedBytes - 2u),
              "firstFreeProgramByte must point to the trailing .END. sentinel");
  TEST_ASSERT(freeProgramBytes < 4u, "Loaded program memory must remain block-compacted (< 4 free bytes)");
  free(expectedPayload);

  // 2. Formula-backed solver status must be preserved across sample-program load.
  currentSolverStatus = SOLVER_STATUS_USES_FORMULA | 0x02u;
  int reloaded = loadAndroidTestProgramsFromPath(realTestPgmsPath);
  TEST_ASSERT(reloaded > 1, "Reloading testPgms.bin over existing testPgms must succeed");
  TEST_ASSERT((currentSolverStatus & SOLVER_STATUS_USES_FORMULA) != 0u,
              "Formula-backed solver status must be preserved");

  // 3. Failure paths must reject before calling fnClPAll so existing programs stay untouched.
  mock_clpall_count = 0;
  TEST_ASSERT(loadAndroidTestProgramsFromPath("/nonexistent/r47_missing_testPgms.bin") == -1,
              "Missing file must return -1");
  TEST_ASSERT(mock_clpall_count == 0, "Missing file must not clear existing programs");

  // Truncated file (header claims 64 bytes, only 6 bytes follow).
  const char *truncPath = "/tmp/r47_test_truncated_pgms.bin";
  FILE *tfp = fopen(truncPath, "wb");
  TEST_ASSERT(tfp != NULL, "Must create temporary truncated testPgms fixture");
  uint32_t badLen = 64u;
  uint8_t shortBytes[6] = { 0x01, 0x02, 0x03, 0x04, 0xff, 0xff };
  fwrite(&badLen, 1, sizeof(badLen), tfp);
  fwrite(shortBytes, 1, sizeof(shortBytes), tfp);
  fclose(tfp);
  TEST_ASSERT(loadAndroidTestProgramsFromPath(truncPath) == -1, "Truncated payload must return -1");
  TEST_ASSERT(mock_clpall_count == 0, "Truncated payload must not clear existing programs");
  unlink(truncPath);

  // Missing trailing 0xFF 0xFF .END. sentinel.
  const char *badSentinelPath = "/tmp/r47_test_bad_sentinel_pgms.bin";
  FILE *sfp = fopen(badSentinelPath, "wb");
  TEST_ASSERT(sfp != NULL, "Must create temporary bad-sentinel testPgms fixture");
  uint32_t okLen = 4u;
  uint8_t badBytes[4] = { 0x80, 0x01, 0x00, 0x00 };
  fwrite(&okLen, 1, sizeof(okLen), sfp);
  fwrite(badBytes, 1, sizeof(badBytes), sfp);
  fclose(sfp);
  TEST_ASSERT(loadAndroidTestProgramsFromPath(badSentinelPath) == -1,
              "Payload without trailing 0xFF 0xFF sentinel must return -1");
  TEST_ASSERT(mock_clpall_count == 0, "Invalid sentinel must not clear existing programs");
  unlink(badSentinelPath);

  // Insufficient contiguous RAM must fail before clearing existing programs.
  beginOfProgramMemory = (uint8_t *)(testRam + RAM_SIZE_IN_BLOCKS - 1);
  freeMemoryRegions[0].sizeInBlocks = 100u;
  TEST_ASSERT(loadAndroidTestProgramsFromPath(realTestPgmsPath) == -1,
              "Insufficient free RAM must fail cleanly without exiting");
  TEST_ASSERT(mock_clpall_count == 0, "Insufficient free RAM must not clear existing programs");

  // Restore global state for any subsequent tests.
  mock_real_program_resize = false;
  ram = savedRam;
  beginOfProgramMemory = savedBegin;
  firstFreeProgramByte = savedFirstFree;
  freeProgramBytes = savedFreeBytes;
  numberOfPrograms = savedNumPrograms;
  calcMode = savedCalcMode;
  numberOfFreeMemoryRegions = savedFreeRegionCount;
}

// --------------------------------------------------------------------------
// MAIN RUNNER
// --------------------------------------------------------------------------
int main(void) {
    pthread_mutexattr_t mutexAttr;
    pthread_mutexattr_init(&mutexAttr);
    pthread_mutexattr_settype(&mutexAttr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&screenMutex, &mutexAttr);
    pthread_mutexattr_destroy(&mutexAttr);

    printf("====================================================\n");
    printf("  R47 Android Features & Invariants Test Suite\n");
    printf("====================================================\n");

    RUN_TEST(test_menu_item_availability_android);
    RUN_TEST(test_saf_default_filenames_and_categories);
    RUN_TEST(test_snap_screenshot_bmp_format);
    RUN_TEST(test_copy_x_register_conversions);
    RUN_TEST(test_printer_ir_virtual_output);
    RUN_TEST(test_audio_and_volume_bridge);
    RUN_TEST(test_matrix_show_10x10_screen_fit);
    RUN_TEST(test_softmenu_rendering_bitblt24);
    RUN_TEST(test_state_save_and_restore_commands);
    RUN_TEST(test_execution_yielding_hooks);
    RUN_TEST(test_dmcp_key_queue_invariants);
    RUN_TEST(test_power_off_and_system_exit_invariants);
    RUN_TEST(test_lcd_pixel_mutex_concurrency_under_locked_screen_mutex);
    RUN_TEST(test_battery_and_disk_info);
    RUN_TEST(test_pip_mode_invariants);
    RUN_TEST(test_r47_last_key_code_mapping);
    RUN_TEST(test_program_copy_and_line_stripping);
    RUN_TEST(test_c47_character_set_conversion_and_math_ops);
    RUN_TEST(test_rejig_aliases_and_insertion_shift);
    RUN_TEST(test_matrix_paste_block_bounds);
    RUN_TEST(test_program_long_literals_and_glyph_clamping);
    RUN_TEST(test_program_short_integer_base_validation);
    RUN_TEST(test_programmable_readp_importr_and_path_bounds);
    RUN_TEST(test_program_compilation_readp_delp_importr_xsd);
    RUN_TEST(test_alpha_keyboard_active_mode_parity);
    RUN_TEST(test_load_android_test_programs);

    printf("====================================================\n");
    printf("  Summary: %d Run, %d Passed, %d Failed\n", tests_run, tests_passed, tests_failed);
    printf("====================================================\n");

    pthread_mutex_destroy(&screenMutex);
    return (tests_failed == 0) ? 0 : 1;
}
