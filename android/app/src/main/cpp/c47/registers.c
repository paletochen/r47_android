// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#include "c47.h"

#if defined(ANDROID_BUILD)
  #include <android/log.h>
  #define LOG_TAG "R47Native"
  #define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#endif // defined(ANDROID_BUILD)

#include "reservedRegisterLookup.h"

TO_QSPI const reservedVariableDescStr_t varDescr[] = {
/*  VAR_NO_X        0 */ { ""},
/*  VAR_NO_Y        1 */ { ""},
/*  VAR_NO_Z        2 */ { ""},
/*  VAR_NO_T        3 */ { ""},
/*  VAR_NO_A        4 */ { ""},
/*  VAR_NO_B        5 */ { ""},
/*  VAR_NO_C        6 */ { ""},
/*  VAR_NO_D        7 */ { ""},
/*  VAR_NO_L        8 */ { ""},
/*  VAR_NO_I        9 */ { ""},
/*  VAR_NO_J       10 */ { ""},
/*  VAR_NO_K       11 */ { ""},
/*  VAR_NO_M       12 */ { ""},
/*  VAR_NO_N       13 */ { ""},
/*  VAR_NO_P       14 */ { ""},
/*  VAR_NO_Q       15 */ { ""},
/*  VAR_NO_R       16 */ { ""},
/*  VAR_NO_S       17 */ { ""},
/*  VAR_NO_E       18 */ { ""},
/*  VAR_NO_F       19 */ { ""},
/*  VAR_NO_G       20 */ { ""},
/*  VAR_NO_H       21 */ { ""},
/*  VAR_NO_O       22 */ { ""},
/*  VAR_NO_U       23 */ { ""},
/*  VAR_NO_V       24 */ { ""},
/*  VAR_NO_W       25 */ { ""},
/*  VAR_NO_SPARE1  26 */ { ""},
/*  VAR_NO_SPARE2  27 */ { ""},
/*  VAR_NO_SPARE3  28 */ { ""},
/*  VAR_NO_SPARE4  29 */ { ""},
/*  VAR_NO_SPARE5  30 */ { ""},
/*  VAR_NO_ACC     31 */ { ""},
/*  VAR_NO_ULIM    32 */ { ""},
/*  VAR_NO_LLIM    33 */ { ""},
/*  VAR_NO_FV      34 */ { " Future Value ="  },
/*  VAR_NO_IPONA   35 */ { " I%YR = APR ="    },
/*  VAR_NO_NPPER   36 */ { " n pay periods =" },
/*  VAR_NO_PPERONA 37 */ { " Pay periods YR ="},
/*  VAR_NO_PMT     38 */ { " Payment ="       },
/*  VAR_NO_PV      39 */ { " Present Value =" },
/*  VAR_NO_IP      40 */ { " Interest per period ="},
/*  VAR_NO_UX      41 */ { ""},
/*  VAR_NO_LX      42 */ { ""},
/*  VAR_NO_CPERONA 43 */ { " Compounding periods YR ="},
/*  VAR_NO_UEST    44 */ { ""},
/*  VAR_NO_LEST    45v*/ { ""},
/*  VAR_NO_UY      46 */ { ""},
/*  VAR_NO_LY      47 */ { ""}
};



TO_QSPI const reservedVariableHeader_t allReservedVariables[] = { // MUST be in the same order as the reserved variables in item.c item 1165 and upwards
/*  VAR_NO_X        0 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'X',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_Y        1 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'Y',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_Z        2 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'Z',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_T        3 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'T',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_A        4 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'A',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_B        5 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'B',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_C        6 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'C',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_D        7 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'D',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_L        8 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'L',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_I        9 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'I',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_J       10 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'J',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_K       11 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'K',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_M       12 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'M',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_N       13 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'N',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_P       14 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'P',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_Q       15 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'Q',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_R       16 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'R',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_S       17 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'S',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_E       18 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'E',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_F       19 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'F',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_G       20 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'G',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_H       21 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'H',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_O       22 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'O',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_U       23 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'U',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_V       24 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'V',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_W       25 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 0}, .reservedVariableName = {1, 'W',  0,   0,   0,   0,   0,   0} },
/*  VAR_NO_SPARE1  26 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 1}, .reservedVariableName = {0,   0,  0,   0,   0,   0,   0,   0} },   // Removed, spare
/*  VAR_NO_SPARE2  27 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 1}, .reservedVariableName = {0,   0,  0,   0,   0,   0,   0,   0} },   // Removed, spare
/*  VAR_NO_SPARE3  28 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 1}, .reservedVariableName = {0,   0,  0,   0,   0,   0,   0,   0} },   // Removed, spare
/*  VAR_NO_SPARE4  29 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 1}, .reservedVariableName = {0,   0,  0,   0,   0,   0,   0,   0} },   // Removed, spare
/*  VAR_NO_SPARE5  30 */  { .header = {.pointerToRegisterData = C47_NULL,   .dataType = 0,             .tag = 0,           .readOnly = 0, .notUsed = 1}, .reservedVariableName = {0,   0,  0,   0,   0,   0,   0,   0} },   // Removed, spare
/*  VAR_NO_ACC     31 */  { .header = {.pointerToRegisterData = 0,          .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {3, 'A', 'C', 'C',  0,   0,   0,   0} },
/*  VAR_NO_ULIM    32 */  { .header = {.pointerToRegisterData = 4,          .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {5, 161, 145, 'L', 'i', 'm',  0,   0} },
/*  VAR_NO_LLIM    33 */  { .header = {.pointerToRegisterData = 8,          .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {5, 161, 147, 'L', 'i', 'm',  0,   0} },
/*  VAR_NO_FV      34 */  { .header = {.pointerToRegisterData = 12,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {2, 'F', 'V',  0,   0,   0,   0,   0} },
/*  VAR_NO_IPONA   35 */  { .header = {.pointerToRegisterData = 16,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {4, 'I', '%', '/', 'a',  0,   0,   0} },
/*  VAR_NO_NPPER   36 */  { .header = {.pointerToRegisterData = 20,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {5, 'N', 'P', 'P', 'E', 'R',  0,   0} },
/*  VAR_NO_PPERONA 37 */  { .header = {.pointerToRegisterData = 24,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {6, 'P', 'P', 'E', 'R', '/',  'a', 0} },
/*  VAR_NO_PMT     38 */  { .header = {.pointerToRegisterData = 28,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {3, 'P', 'M', 'T',  0,   0,   0,   0} },
/*  VAR_NO_PV      39 */  { .header = {.pointerToRegisterData = 32,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {2, 'P', 'V',  0,   0,   0,   0,   0} },
/*  VAR_NO_IP      40 */  { .header = {.pointerToRegisterData = 36,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {2, 'i', '%',  0,   0,   0,   0,   0} },
/*  VAR_NO_UX      41 */  { .header = {.pointerToRegisterData = 40,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {3, 161, 145, 'X',  0,   0,   0,   0} },
/*  VAR_NO_LX      42 */  { .header = {.pointerToRegisterData = 44,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {3, 161, 147, 'X',  0,   0,   0,   0} },
/*  VAR_NO_CPERONA 43 */  { .header = {.pointerToRegisterData = 48,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {6, 'C', 'P', 'E', 'R', '/', 'a',  0} },
/*  VAR_NO_UEST    44 */  { .header = {.pointerToRegisterData = 52,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {5, 161, 145, 'E', 'S', 'T',  0,   0} },
/*  VAR_NO_LEST    45 */  { .header = {.pointerToRegisterData = 56,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {5, 161, 147, 'E', 'S', 'T',  0,   0} },
/*  VAR_NO_UY      46 */  { .header = {.pointerToRegisterData = 60,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {3, 161, 145, 'Y',  0,   0,   0,   0} },
/*  VAR_NO_LY      47 */  { .header = {.pointerToRegisterData = 64,         .dataType = dtReal34,      .tag = amNone,      .readOnly = 0, .notUsed = 0}, .reservedVariableName = {3, 161, 147, 'Y',  0,   0,   0,   0} },
};

// REMEMBER: SET LAST_RESERVED_VARIABLE in defines.h

TO_QSPI const registerLetter_t registerLetter[] = {
/*  REGISTER_X  */  { STD_X },
/*  REGISTER_Y  */  { STD_Y },
/*  REGISTER_Z  */  { STD_Z },
/*  REGISTER_T  */  { STD_T },
/*  REGISTER_A  */  { STD_A },
/*  REGISTER_B  */  { STD_B },
/*  REGISTER_C  */  { STD_C },
/*  REGISTER_D  */  { STD_D },
/*  REGISTER_L  */  { STD_L },
/*  REGISTER_I  */  { STD_I },
/*  REGISTER_J  */  { STD_J },
/*  REGISTER_K  */  { STD_K },
/*  REGISTER_M  */  { STD_M },
/*  REGISTER_N  */  { STD_N },
/*  REGISTER_P  */  { STD_P },
/*  REGISTER_Q  */  { STD_Q },
/*  REGISTER_R  */  { STD_R },
/*  REGISTER_S  */  { STD_S },
/*  REGISTER_E  */  { STD_E },
/*  REGISTER_F  */  { STD_F },
/*  REGISTER_G  */  { STD_G },
/*  REGISTER_H  */  { STD_H },
/*  REGISTER_O  */  { STD_O },
/*  REGISTER_U  */  { STD_U },
/*  REGISTER_V  */  { STD_V },
/*  REGISTER_W  */  { STD_W }
};


static inline registerHeader_t *POINTER_TO_LOCAL_REGISTER(const calcRegister_t a) {
  return (registerHeader_t *)(currentLocalRegisters + a);
}



uint32_t getRegisterDataType(calcRegister_t regist) {
  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
    return globalRegister[regist].dataType;
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables > 0) {
      regist -= FIRST_NAMED_VARIABLE;
      if(regist < numberOfNamedVariables) {
        return allNamedVariables[regist].header.dataType;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "named variable %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu16, (uint16_t)(numberOfNamedVariables - 1));
          moreInfoOnError("In function getRegisterDataType:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    else {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgNoNamedVariables], "getRegisterDataType");
      displayBugScreen(errorMessage);
    }
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
    regist -= FIRST_RESERVED_VARIABLE;
    if(regist < NUMBER_OF_LETTERED_VARIABLES) { // Lettered register
      return globalRegister[regist + REGISTER_X].dataType;
    }
    else {
      return allReservedVariables[regist].header.dataType;
    }
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      regist -= FIRST_LOCAL_REGISTER;
      if(regist < currentNumberOfLocalRegisters) {
        return POINTER_TO_LOCAL_REGISTER(regist)->dataType;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "local register %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu8, (uint8_t)(currentNumberOfLocalRegisters - 1));
          moreInfoOnError("In function getRegisterDataType:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function getRegisterDataType:", "no local registers defined!", "", "");
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "getRegisterDataType", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }

  return 31u; // non-existent data type
}



static void clampShortIntegerRegister(calcRegister_t regist) {
  if(getRegisterDataType(regist) == dtShortInteger) {
    *(REGISTER_SHORT_INTEGER_DATA(regist)) &= shortIntegerMask;
    #if defined(PC_BUILD) // backup.cfg
      if(!isShortIntegerBase(getRegisterShortIntegerBase(regist))) {
        displayCalcErrorMessage(ERROR_INVALID_INTEGER_INPUT, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          sprintf(errorMessage, "base %" PRIu32 " refused for register %d, the base of the integer must be from 2 to 16!", getRegisterShortIntegerBase(regist), (int)regist);
          moreInfoOnError("In function clampShortIntegerRegister:", errorMessage, NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        clearRegister(regist);
      }
    #endif // PC_BUILD
  }
}


void clampShortIntegerRegistersToWordSize(void) {
  // Mask every short-integer register down to the current word size. Used after a restore so short integers written by an older build -
  // one that let a bit escape the word - or raw bytes reloaded without checking cannot keep out-of-range bits. Covers all register classes that can hold a
  // short integer: the whole global block (numbered, stack, stat, spare, saved-stack, temp) plus the allocated named variables and local registers.
  // A register of a base outside 2 to 16 is cleared with the error: backup.cfg restores the raw header, restoreRegister() refuses the base before it is stored.
  for(calcRegister_t regist = FIRST_GLOBAL_REGISTER; regist <= LAST_GLOBAL_REGISTER; regist++) {
    clampShortIntegerRegister(regist);
  }
  for(uint16_t i = 0; i < numberOfNamedVariables; i++) {
    clampShortIntegerRegister(FIRST_NAMED_VARIABLE + i);
  }
  for(uint8_t i = 0; i < currentNumberOfLocalRegisters; i++) {
    clampShortIntegerRegister(FIRST_LOCAL_REGISTER + i);
  }
}




void *getRegisterDataPointer(calcRegister_t regist) {
  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
    return TO_PCMEMPTR(globalRegister[regist].pointerToRegisterData);
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables > 0) {
      regist -= FIRST_NAMED_VARIABLE;
      if(regist < numberOfNamedVariables) {
        return TO_PCMEMPTR(allNamedVariables[regist].header.pointerToRegisterData);
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "named variable %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu16, (uint16_t)(numberOfNamedVariables - 1));
          moreInfoOnError("In function getRegisterDataPointer:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    else {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgNoNamedVariables], "getRegisterDataPointer");
      displayBugScreen(errorMessage);
    }
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
    regist -= FIRST_RESERVED_VARIABLE;
    return TO_PCMEMPTR(allReservedVariables[regist].header.pointerToRegisterData);
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      regist -= FIRST_LOCAL_REGISTER;
      if(regist < currentNumberOfLocalRegisters) {
        return TO_PCMEMPTR(POINTER_TO_LOCAL_REGISTER(regist)->pointerToRegisterData);
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "local register %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu8, (uint8_t)(currentNumberOfLocalRegisters - 1));
          moreInfoOnError("In function getRegisterDataPointer:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function getRegisterDataPointer:", "no local registers defined!", "", NULL);
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "getRegisterDataPointer", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }

  return NULL;
}



void copyRegisterStringTo(char *dest, calcRegister_t regist) {
  void *regData = getRegisterDataPointer(regist);
  if(regData != NULL) {
    char *regStr = (char *)regData + sizeof(strLgIntHeader_t);
    xcopy(dest, regStr, stringByteLength(regStr) + 1);
  }
}



uint32_t getRegisterTag(calcRegister_t regist) {
  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
    return globalRegister[regist].tag;
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables > 0) {
      regist -= FIRST_NAMED_VARIABLE;
      if(regist < numberOfNamedVariables) {
        return allNamedVariables[regist].header.tag;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "named variable %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu16, (uint16_t)(numberOfNamedVariables - 1));
          moreInfoOnError("In function getRegisterTag:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    else {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgNoNamedVariables], "getRegisterTag");
      displayBugScreen(errorMessage);
    }
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
    regist -= FIRST_RESERVED_VARIABLE;
    return allReservedVariables[regist].header.tag;
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      regist -= FIRST_LOCAL_REGISTER;
      if(regist < currentNumberOfLocalRegisters) {
        return POINTER_TO_LOCAL_REGISTER(regist)->tag;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "local register %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu8, (uint8_t)(currentNumberOfLocalRegisters - 1));
          moreInfoOnError("In function getRegisterTag:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
       moreInfoOnError("In function getRegisterTag:", "no local registers defined!", "", "");
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "getRegisterTag", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }

  return 0;
}



void setRegisterDataType(calcRegister_t regist, uint16_t dataType, const uint32_t tag) {
  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
    globalRegister[regist].dataType = dataType;
    globalRegister[regist].tag = tag;
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables > 0) {
      regist -= FIRST_NAMED_VARIABLE;
      if(regist < numberOfNamedVariables) {
        allNamedVariables[regist].header.dataType = dataType;
        allNamedVariables[regist].header.tag = tag;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "named variable %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu16, (uint16_t)(numberOfNamedVariables - 1));
          moreInfoOnError("In function setRegisterDataType:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    else {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgNoNamedVariables], "setRegisterDataType");
      displayBugScreen(errorMessage);
    }
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
    // Nothing to do, as in setRegisterDataPointer(): allReservedVariables[] is const, so a reserved variable's type and tag are fixed.
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      regist -= FIRST_LOCAL_REGISTER;
      if(regist < currentNumberOfLocalRegisters) {
        POINTER_TO_LOCAL_REGISTER(regist)->dataType = dataType;
        POINTER_TO_LOCAL_REGISTER(regist)->tag = tag;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "local register %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu8, (uint8_t)(currentNumberOfLocalRegisters - 1));
          moreInfoOnError("In function setRegisterDataType:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
       moreInfoOnError("In function setRegisterDataType:", "no local registers defined!", "", "");
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "setRegisterDataType", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }
}



void setRegisterDataPointer(calcRegister_t regist, const void *memPtr) {
  uint32_t dataPointer = TO_C47MEMPTR(memPtr);

  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
    globalRegister[regist].pointerToRegisterData = dataPointer;
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables > 0) {
      regist -= FIRST_NAMED_VARIABLE;
      if(regist < numberOfNamedVariables) {
        allNamedVariables[regist].header.pointerToRegisterData = dataPointer;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "named variable %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu16, (uint16_t)(numberOfNamedVariables - 1));
          moreInfoOnError("In function setRegisterDataPointer:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function setRegisterDataPointer:", "no local registers defined!", NULL, NULL);
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      regist -= FIRST_LOCAL_REGISTER;
      if(regist < currentNumberOfLocalRegisters) {
        POINTER_TO_LOCAL_REGISTER(regist)->pointerToRegisterData = dataPointer;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "local register %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu8, (uint8_t)(currentNumberOfLocalRegisters - 1));
          moreInfoOnError("In function setRegisterDataPointer:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function setRegisterDataPointer:", "no local registers defined!", "", "");
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "setRegisterDataPointer", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }
}



void setRegisterTag(calcRegister_t regist, const uint32_t tag) {
  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
    globalRegister[regist].tag = tag;
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables > 0) {
      regist -= FIRST_NAMED_VARIABLE;
      if(regist < numberOfNamedVariables) {
        allNamedVariables[regist].header.tag = tag;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "named variable %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu16, (uint16_t)(numberOfNamedVariables - 1));
          moreInfoOnError("In function setRegisterTag:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    else {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgNoNamedVariables], "setRegisterTag");
      displayBugScreen(errorMessage);
    }
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      regist -= FIRST_LOCAL_REGISTER;
      if(regist < currentNumberOfLocalRegisters) {
        POINTER_TO_LOCAL_REGISTER(regist)->tag = tag;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "local register %" PRId16, regist);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu8, (uint8_t)(currentNumberOfLocalRegisters - 1));
          moreInfoOnError("In function setRegisterTag:", errorMessage, "is not defined!", errorMessage + ERROR_MESSAGE_LENGTH/2);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function setRegisterTag:", "no local registers defined!", "", "");
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "setRegisterTag", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }
}



static const matrixHeader_t *realMatrixHeader(calcRegister_t regist) {  // NULL for a register that is not a real matrix
  if(getRegisterDataType(regist) != dtReal34Matrix) {
    return NULL;
  }
  return REGISTER_MATRIX_HEADER(regist);
}



bool_t isRegisterMatrix3dVector(calcRegister_t regist) {
  const matrixHeader_t *header = realMatrixHeader(regist);
  return header != NULL && isMatrix3dVector(header->matrixRows, header->matrixColumns);
}



bool_t isRegisterMatrix2dVector(calcRegister_t regist) {
  const matrixHeader_t *header = realMatrixHeader(regist);
  return header != NULL && isMatrix2dVector(header->matrixRows, header->matrixColumns);
}



bool_t isRegisterMatrixVector(calcRegister_t regist) {
  const matrixHeader_t *header = realMatrixHeader(regist);
  return header != NULL && (isMatrix3dVector(header->matrixRows, header->matrixColumns) || isMatrix2dVector(header->matrixRows, header->matrixColumns));
}



uint32_t getVectorRegisterPolarMode(calcRegister_t regist) {
  const matrixHeader_t *header = realMatrixHeader(regist);
  if(header == NULL) {
    return 0;
  }

  uint32_t tag = getRegisterTag(regist);
  if((tag & amAngleMask) == amNone) {
    return 0;
  }
  if(isMatrix3dVector(header->matrixRows, header->matrixColumns)) {
    return (tag & amPolar) != 0 ? amPolarSPH : amPolarCYL;
  }
  if(isMatrix2dVector(header->matrixRows, header->matrixColumns)) {
    return tag & amPolar;
  }
  return 0;
}



void setVectorRegisterPolarMode(calcRegister_t regist, uint32_t polarMode) {
  uint32_t tag = getRegisterTag(regist);
  if(polarMode == 0) {
    tag = (tag & ~(amAngleMask | amPolar)) + amNone;  /*if Polar is cleared, also clear angle */
  }
  else {
    tag &= amAngleMask | amPolar;
    if(polarMode == amPolarSPH || polarMode == amPolar) {
      tag |= amPolar;                                 /*existing status, with polar bit ORred for 2DPolar or SPH*/
    }
    else if(polarMode == amPolarCYL) {
      tag &= ~amPolar;                                /*   ANDed to force Polar 0 for CYL */
    }
  }
  setRegisterTag(regist, tag);
}



bool_t registerIsNoAngle(calcRegister_t regist) {
  uint32_t dataType = getRegisterDataType(regist);
  return (dataType == dtReal34 && getRegisterAngularMode(regist) == amNone) || dataType == dtLongInteger;
}



bool_t isXFNregisterValid3r(calcRegister_t regist) {  // inputAngleError3r is true for any other type in the two registers above
  uint32_t dataType = getRegisterDataType(regist);
  return (dataType == dtReal34 || dataType == dtLongInteger) && !inputAngleError3r(regist);
}



static bool_t initLocalRegisters(calcRegister_t r) {
  bool_t isMemIssue = false;

  if(!isMemoryBlockAvailable(RAM_RESERVE_IN_BLOCKS, 1, 0.0f)) {
    return true;
  }

  if(lastIntegerBase == 0 && (Input_Default == ID_43S || Input_Default == ID_DP)) {
    void *newMem = allocC47Blocks(REAL34_SIZE_IN_BLOCKS);
    if(newMem) {
      setRegisterDataType(r, dtReal34, amNone);
      setRegisterDataPointer(r, newMem);
      real34SetZero(REGISTER_REAL34_DATA(r));
    }
    else {
      isMemIssue = true;
    }
  }
  else if(lastIntegerBase == 0 && Input_Default == ID_CPXDP) {
    void *newMem = allocC47Blocks(COMPLEX34_SIZE_IN_BLOCKS);
    if(newMem) {
      setRegisterDataType(r, dtComplex34, amNone);
      if(getSystemFlag(FLAG_POLAR)) {
        setRegisterTag(r, currentAngularMode | amPolar);
      }
      setRegisterDataPointer(r, newMem);
      real34SetZero(REGISTER_REAL34_DATA(r));
      real34SetZero(REGISTER_IMAG34_DATA(r));
    }
    else {
      isMemIssue = true;
    }
  }
  else if(lastIntegerBase == 0 && Input_Default == ID_LI) {
    longInteger_t lgInt;
    void *newMem = allocC47Blocks(REAL34_SIZE_IN_BLOCKS);
    if(newMem) {
      setRegisterDataType(r, dtReal34, amNone);
      setRegisterDataPointer(r, newMem);
      longIntegerInit(lgInt);
      uInt32ToLongInteger(0u, lgInt);
      convertLongIntegerToLongIntegerRegister(lgInt, r);
      longIntegerFree(lgInt);
    }
    else {
      isMemIssue = true;
    }
  }
  else {
    longInteger_t lgInt;
    void *newMem = allocC47Blocks(REAL34_SIZE_IN_BLOCKS);
    if(newMem) {
      setRegisterDataType(r, dtReal34, amNone);
      setRegisterDataPointer(r, newMem);
      longIntegerInit(lgInt);
      uInt32ToLongInteger(0u, lgInt);
      convertLongIntegerToShortIntegerRegister(lgInt, lastIntegerBase == 0 ? 10 : lastIntegerBase, r);
      longIntegerFree(lgInt);
    }
    else {
      isMemIssue = true;
    }
  }

  return isMemIssue;
}



void allocateLocalRegisters(uint16_t numberOfRegistersToAllocate) {
  subroutineLevelHeader_t *oldSubroutineLevelData = currentSubroutineLevelData;

  if(numberOfRegistersToAllocate > 99) {
    displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "You can allocate up to 99 registers, you requested %" PRIu16, numberOfRegistersToAllocate);
      moreInfoOnError("In function allocateLocalRegisters:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
  }

  uint16_t r;
  if(currentLocalFlags == NULL) {
    // 1st allocation of local registers in this level of subroutine

    if((currentSubroutineLevelData = reallocC47Blocks(currentSubroutineLevelData,
                                                      TO_BLOCKS(sizeof(subroutineLevelHeader_t)),
                                                      TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + numberOfRegistersToAllocate*sizeof(registerHeader_t))))) {
      currentLocalFlags = LOCAL_FLAGS_AFTER_SUBROUTINE_LEVEL_HEADER(currentSubroutineLevelData);
      currentNumberOfLocalFlags = NUMBER_OF_LOCAL_FLAGS;
      *currentLocalFlags = 0;
      currentLocalRegisters = (numberOfRegistersToAllocate == 0 ? NULL : LOCAL_REGISTER_HEADERS_AFTER_LOCAL_FLAGS(currentLocalFlags));
      currentNumberOfLocalRegisters = numberOfRegistersToAllocate;

      #if defined(VERBOSE_REGISTERS)
        printStatus(0, "allocateLocalRegisters1", force);
      #endif //VERBOSE_REGISTERS

      // All the new local registers are real34s initialized to 0.0
      for(r=FIRST_LOCAL_REGISTER; r<FIRST_LOCAL_REGISTER+numberOfRegistersToAllocate; r++) {
        if(initLocalRegisters(r)) {
          // Not enough memory!
          for(uint16_t rr = FIRST_LOCAL_REGISTER; rr < r; rr++) {
            freeRegisterData(rr); // rr already is the register number; do not add FIRST_LOCAL_REGISTER again
          }
          reduceC47Blocks(currentSubroutineLevelData,
                          TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + numberOfRegistersToAllocate*sizeof(registerHeader_t)),
                          TO_BLOCKS(sizeof(subroutineLevelHeader_t)));
          currentLocalFlags = NULL;
          currentNumberOfLocalFlags = 0;
          currentLocalRegisters = NULL;
          currentNumberOfLocalRegisters = 0;
          displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
          return;
        }
      }

    #if defined(VERBOSE_REGISTERS)
      printStatus(0, " ", force);
    #endif //VERBOSE_REGISTERS

    }
    else {
      currentSubroutineLevelData = oldSubroutineLevelData;
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      return;
    }
  }
  else if(numberOfRegistersToAllocate != currentNumberOfLocalRegisters) {
    // The number of allocated local registers changes
    if(numberOfRegistersToAllocate > currentNumberOfLocalRegisters) { // The number of local registers increases
      uint8_t oldNumberOfLocalRegisters = currentNumberOfLocalRegisters;
      if((currentSubroutineLevelData = reallocC47Blocks(currentSubroutineLevelData,
                                                        TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + oldNumberOfLocalRegisters*sizeof(registerHeader_t)),
                                                        TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + numberOfRegistersToAllocate*sizeof(registerHeader_t))))) {
        currentLocalFlags = LOCAL_FLAGS_AFTER_SUBROUTINE_LEVEL_HEADER(currentSubroutineLevelData);
        currentLocalRegisters = LOCAL_REGISTER_HEADERS_AFTER_LOCAL_FLAGS(currentLocalFlags);
        currentNumberOfLocalRegisters = numberOfRegistersToAllocate;

        // All the new local registers are real34s initialized to 0.0
        for(r=FIRST_LOCAL_REGISTER+oldNumberOfLocalRegisters; r<FIRST_LOCAL_REGISTER+numberOfRegistersToAllocate; r++) {
          if(initLocalRegisters(r)) {
            // Not enough memory!
            for(uint16_t rr = FIRST_LOCAL_REGISTER + oldNumberOfLocalRegisters; rr < r; rr++) {
              freeRegisterData(rr); // rr already is the register number; do not add FIRST_LOCAL_REGISTER again
            }
            reduceC47Blocks(currentSubroutineLevelData,
                            TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + numberOfRegistersToAllocate*sizeof(registerHeader_t)),
                            TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + oldNumberOfLocalRegisters*sizeof(registerHeader_t)));
            currentLocalFlags = LOCAL_FLAGS_AFTER_SUBROUTINE_LEVEL_HEADER(currentSubroutineLevelData);
            currentLocalRegisters = (oldNumberOfLocalRegisters == 0 ? NULL : LOCAL_REGISTER_HEADERS_AFTER_LOCAL_FLAGS(currentLocalFlags));
            currentNumberOfLocalRegisters = oldNumberOfLocalRegisters;
            displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
            return;
          }
        }
        #if defined(VERBOSE_REGISTERS)
          printStatus(0, " ", force);
        #endif //VERBOSE_REGISTERS
      }
      else {
        currentSubroutineLevelData = oldSubroutineLevelData;
        displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
        return;
      }
    }
    else { // Ther number of local register decreases
      #if defined(VERBOSE_REGISTERS)
       printStatus(0, "allocateLocalRegisters3", force);
      #endif //VERBOSE_REGISTERS
      // free memory allocated to the data of the deleted local registers
      for(r=numberOfRegistersToAllocate; r<currentNumberOfLocalRegisters; r++) {
        freeRegisterData(FIRST_LOCAL_REGISTER + r);
      }
      reduceC47Blocks(currentSubroutineLevelData,
                      TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + currentNumberOfLocalRegisters*sizeof(registerHeader_t)),
                      TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t) + numberOfRegistersToAllocate*sizeof(registerHeader_t)));
      currentLocalFlags = LOCAL_FLAGS_AFTER_SUBROUTINE_LEVEL_HEADER(currentSubroutineLevelData);
      currentLocalRegisters = (numberOfRegistersToAllocate == 0 ? NULL : LOCAL_REGISTER_HEADERS_AFTER_LOCAL_FLAGS(currentLocalFlags));
      currentNumberOfLocalRegisters = numberOfRegistersToAllocate;
      #if defined(VERBOSE_REGISTERS)
        printStatus(0, "", force);
      #endif //VERBOSE_REGISTERS
      return;
    }
  }
  else {
    return;
  }

  if(currentSubroutineLevel == 0) {
    allSubroutineLevels.ptrToSubroutineLevel0Header = TO_C47MEMPTR(currentSubroutineLevelData);
  }
  else {
    ((subroutineLevelHeader_t *)(TO_PCMEMPTR(currentPtrToPreviousLevel)))->ptrToNextLevel = TO_C47MEMPTR(currentSubroutineLevelData);
  }
}



bool_t validateName(const char *name) {
  if(stringGlyphLength(name)  > 7) {
    return false; // Given name is too long
  }
  else if(stringGlyphLength(name) == 0) {
    return false; // Given name is empty
  }

  // Check for the 1st character
  if(                                          compareChar(name, STD_A                   ) < 0) {    //    \x41
    return false;
  }
  if(compareChar(name, STD_Z          ) > 0 && compareChar(name, STD_a                   ) < 0) {    //    \x5a      \x61
    return false;
  }
  if(compareChar(name, STD_z          ) > 0 && compareChar(name, STD_A_GRAVE             ) < 0) {    //    \x7a      \x80\xc0
    return false;
  }
  if(                                          compareChar(name, STD_CROSS               ) ==0) {
    return false;
  }
  if(                                          compareChar(name, STD_DIVIDE              ) ==0) {
    return false;
  }
  if(compareChar(name, STD_z_CARON    ) > 0 && compareChar(name, STD_iota_DIALYTIKA_TONOS) < 0) {     //   \x81\x7e   \x83\x90
    return false;
  }
  if(compareChar(name, STD_sampi      ) > 0 && compareChar(name, STD_SUB_alpha           ) < 0) {
    return false;
  }
  if(compareChar(name, STD_SUB_mu     ) > 0 && compareChar(name, STD_SUP_a               ) < 0) {     //   \xa2\x98   \xa4\x82
    return false;
  }
  if(compareChar(name, STD_SUB_Z      ) > 0                                                   ) {     //   \xa4\xe9
    return false;
  }

  // Check for the following characters
  for(name += (*name & 0x80) ? 2 : 1; *name != 0; name += (*name & 0x80) ? 2 : 1) {
    switch(*name) {
      case '+':
      case '-':
      case ':':
      case '*':
      case '/':
      case '^':
      case '(':
      case ')':
      case '=':
      case ';':
      case '|':
      case '!':
      case ' ': {
        return false;
      }
      default: {
        if(compareChar(name, STD_CROSS) == 0 || compareChar(name, STD_DIVIDE) == 0) {
          return false;
        }
    }
  }
  }

  return true;
}



bool_t isUniqueMenuName(const char *name) {

  // Built-in menu items
  for(uint32_t i = 0; i < LAST_ITEM; ++i) {
    switch(indexOfItems[i].status & CAT_STATUS) {
      case CAT_MENU: {
        if(compareString(name, indexOfItems[i].itemCatalogName, CMP_NAME) == 0) {
          return false;
        }
      }
    }
  }

  // User menus
  for(uint32_t i = 0; i < numberOfUserMenus; ++i) {
    if(compareString(name, userMenus[i].menuName, CMP_NAME) == 0) {
      return false;
    }
  }

  return true;
}



static calcRegister_t _findReservedVariable(const char *variableName) {
  #if defined(VERBOSE_REGISTERS)
    printStatus(0, "_findReservedVariable", force);
  #endif //VERBOSE_REGISTERS

  uint8_t len = stringByteLength(variableName); // gperf hash keys on byte 2 (-k'1-3'); pass byte length, not glyph count.
  const struct reservedRegister *reg = lookupReservedVariableName(variableName, len);

  if(reg != NULL) {
    return reg->reg;
  }

  #if defined(VERBOSE_REGISTERS)
    printStatus(0, " ", force);
  #endif //VERBOSE_REGISTERS
  return INVALID_VARIABLE;
}



void allocateNamedVariable(const char *variableName, dataType_t dataType, uint16_t fullDataSizeInBlocks) {
  calcRegister_t regist;
  uint8_t len;

  if(stringGlyphLength(variableName) < 1 || stringGlyphLength(variableName) > 7) {
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "the name %s", variableName);
      moreInfoOnError("In function allocateNamedVariable:", errorMessage, "is incorrect! The length must be", "from 1 to 7 glyphs!");
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
  }

  if(_findReservedVariable(variableName) != INVALID_VARIABLE) {
    displayCalcErrorMessage(ERROR_INVALID_NAME, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "the name %s", variableName);
      moreInfoOnError("In function allocateNamedVariable:", errorMessage, "clashes with a reserved variable!", NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
  }

  if(!validateName(variableName)) {
    displayCalcErrorMessage(ERROR_INVALID_NAME, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "the name %s", variableName);
      moreInfoOnError("In function allocateNamedVariable:", errorMessage, "is incorrect! The name does not follow", "the naming convention!");
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
  }

  if(numberOfNamedVariables == 0) { // First named variable
    if((allNamedVariables = allocC47Blocks(TO_BLOCKS(sizeof(namedVariableHeader_t))))) {
      numberOfNamedVariables = 1;

      regist = 0;
    }
    else { // unlikely but possible
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      return;
    }
  }
  else {
    regist = numberOfNamedVariables;
    if(regist == LAST_NAMED_VARIABLE - FIRST_NAMED_VARIABLE + 1) {
      displayCalcErrorMessage(ERROR_TOO_MANY_VARIABLES, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "%d named variables!", LAST_NAMED_VARIABLE - FIRST_NAMED_VARIABLE + 1);
        moreInfoOnError("In function allocateNamedVariable:", "you can allocate up to", errorMessage, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    namedVariableHeader_t *origNamedVariables = allNamedVariables;
    if((allNamedVariables = reallocC47Blocks(allNamedVariables, TO_BLOCKS(sizeof(namedVariableHeader_t) * numberOfNamedVariables), TO_BLOCKS(sizeof(namedVariableHeader_t) * (numberOfNamedVariables + 1))))) {
      numberOfNamedVariables++;
    }
    else {
      allNamedVariables = origNamedVariables;
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      return;
    }
  }

  #if defined(VERBOSE_REGISTERS)
    printStatus(0, "allocateNamedVariable", force);
  #endif //VERBOSE_REGISTERS
  len = stringByteLength(variableName);
  allNamedVariables[regist].variableName[0] = len;
  // Ensure that we terminate with \0 in the string to make in place comparisons easier
  memset(allNamedVariables[regist].variableName + 1, 0, 15);
  xcopy(allNamedVariables[regist].variableName + 1, variableName, len);

  regist += FIRST_NAMED_VARIABLE;
  setRegisterDataType(regist, dataType, amNone);
  setRegisterDataPointer(regist, allocC47Blocks(fullDataSizeInBlocks));
  #if defined(VERBOSE_REGISTERS)
    printStatus(0, " ", force);
  #endif //VERBOSE_REGISTERS
}



static uint16_t lastFoundNamedVariables[3] = {UINT16_MAX, UINT16_MAX, UINT16_MAX}; // indices of the last three scan hits, trusted only after the entry's stored name re-matches the query
static uint8_t  lastFoundNamedVariableInsert = 0;


void invalidateNamedVariableCache(void) {
  lastFoundNamedVariables[0] = UINT16_MAX;
  lastFoundNamedVariables[1] = UINT16_MAX;
  lastFoundNamedVariables[2] = UINT16_MAX;
}


calcRegister_t findNamedVariable(const char *variableName) {
  calcRegister_t regist = INVALID_VARIABLE;
  uint8_t len = stringGlyphLength(variableName);
  if(len < 1 || len > 7) {
    return regist;
  }

  regist = _findReservedVariable(variableName);
  if(regist != INVALID_VARIABLE) {
    return regist;
  }

  const size_t nameByteLength = stringByteLength(variableName);
  for(uint32_t c = 0; c < 3; c++) { // exact-bytes probe of the last three hits; a folded-form query misses here and takes the scan below
    const uint16_t cached = lastFoundNamedVariables[c];
    if(cached < numberOfNamedVariables) {
      const uint8_t *storedName = allNamedVariables[cached].variableName;
      if(storedName[0] == nameByteLength && memcmp(storedName + 1, variableName, nameByteLength) == 0) {
        return cached + FIRST_NAMED_VARIABLE;
      }
    }
  }

  #if defined(VERBOSE_REGISTERS)
    printStatus(0, "findNamedVariable", force);
  #endif //VERBOSE_REGISTERS
  //printf("|%20s|%20s|\n",(char *)(allNamedVariables[0].variableName + 1), variableName);
  // Exact-bytes fast path first; the second compare treats sub- and superscript glyphs as their plain form.
  uint16_t foldedName[7];
  const int32_t foldedLength = foldNameToCharCodes(variableName, foldedName, 7); // 1..7 glyphs checked at entry; on overflow (-1) no candidate compares equal
  for(int i = 0; i < numberOfNamedVariables; i++) {
    const uint8_t *storedName = allNamedVariables[i].variableName;
    if((storedName[0] == nameByteLength && memcmp(storedName + 1, variableName, nameByteLength) == 0)
        || nameEqualsPrefolded((const char *)(storedName + 1), foldedName, foldedLength)) {
      regist = i + FIRST_NAMED_VARIABLE;
      lastFoundNamedVariables[lastFoundNamedVariableInsert] = (uint16_t)i;
      lastFoundNamedVariableInsert = (lastFoundNamedVariableInsert + 1) % 3;
      break;
    }
  }
  #if defined(VERBOSE_REGISTERS)
    printStatus(0, " ", force);
  #endif //VERBOSE_REGISTERS
  return regist;
}



// Whether regist is the named variable STATS, the register findNamedVariable("STATS") returns, decided from regist alone without a list scan.
bool_t namedVariableIsStats(calcRegister_t regist) {
  if(regist < FIRST_NAMED_VARIABLE || regist >= (FIRST_NAMED_VARIABLE + numberOfNamedVariables)) {
    return false;
  }
  const uint8_t *storedName = allNamedVariables[regist - FIRST_NAMED_VARIABLE].variableName;
  uint16_t foldedName[5];
  const int32_t foldedLength = foldNameToCharCodes("STATS", foldedName, 5);
  return (storedName[0] == 5 && memcmp(storedName + 1, "STATS", 5) == 0)
      || nameEqualsPrefolded((const char *)(storedName + 1), foldedName, foldedLength);
}



// Allocate half of findOrAllocateNamedVariable(); call only after findNamedVariable() returned INVALID_VARIABLE.
calcRegister_t allocateNamedVariableOnMiss(const char *variableName) {
  calcRegister_t regist = INVALID_VARIABLE;
  uint8_t len = stringGlyphLength(variableName);
  if(len < 1 || len > 7) {
    return regist;
  }
  if(numberOfNamedVariables <= (LAST_NAMED_VARIABLE - FIRST_NAMED_VARIABLE)) {
    lastErrorCode = ERROR_NONE;  // Clears an error code latched by an earlier function
    allocateNamedVariable(variableName, dtReal34, REAL34_SIZE_IN_BLOCKS);
    if(lastErrorCode == ERROR_NONE) {
      // New variables are zero by default - although this might be immediately overridden, it might require an
      // initial value, such as when STO+
      regist = FIRST_NAMED_VARIABLE + numberOfNamedVariables - 1;
      real34SetZero(REGISTER_REAL34_DATA(regist));
    }
    else {
      // Failed attempt to allocate a new named variable: there is not enough memory or the name is invalid.
      // It is impossible to reach the limitation of number of named variables.
      return INVALID_VARIABLE;
    }
  }
  return regist;
}



calcRegister_t findOrAllocateNamedVariable(const char *variableName) {
  calcRegister_t regist = findNamedVariable(variableName);
  if(regist == INVALID_VARIABLE) {
    regist = allocateNamedVariableOnMiss(variableName);
  }
  return regist;
}



void fnDeleteVariable(uint16_t regist) {
  #if defined(VERBOSE_REGISTERS)
    printStatus(0, "fnDeleteVariable", force);
  #endif //VERBOSE_REGISTERS
  if(regist >= FIRST_NAMED_VARIABLE && regist < (FIRST_NAMED_VARIABLE + numberOfNamedVariables)) {
    if(alphaRegister == regist) {
      alphaRegister = REGISTER_K;  // Restore the default alpha register value
    }
    removeUserItemAssignments(ITM_RCL, (char *)allNamedVariables[regist - FIRST_NAMED_VARIABLE].variableName+1);   // Remove assignments before deleting the variable
    freeRegisterData(regist);
    for(uint16_t i = (regist - FIRST_NAMED_VARIABLE); i < (numberOfNamedVariables - 1); ++i) {
      allNamedVariables[i] = allNamedVariables[i + 1];
    }
    allNamedVariables[numberOfNamedVariables - 1].header.descriptor = 0;
    allNamedVariables[numberOfNamedVariables - 1].variableName[0] = 0;
    allNamedVariables[numberOfNamedVariables - 1].variableName[1] = 0;
    reduceC47Blocks(allNamedVariables, TO_BLOCKS(sizeof(namedVariableHeader_t) * numberOfNamedVariables), TO_BLOCKS(sizeof(namedVariableHeader_t) * (numberOfNamedVariables - 1)));
    numberOfNamedVariables -= 1;
    invalidateNamedVariableCache();             // one entry gone and the ones after it shifted: no remembered index still describes the table
    // The table compacted: re-anchor the cached solver/plot variable so it keeps tracking the same variable.
    if(currentSolverVariable == regist) {
      currentSolverVariable = INVALID_VARIABLE;
    }
    else if(currentSolverVariable > regist && currentSolverVariable <= LAST_NAMED_VARIABLE) {
      currentSolverVariable -= 1;
    }
    if(graphVariabl1 == regist) {
      graphVariabl1 = 0;
    }
    else if(graphVariabl1 > regist && graphVariabl1 <= LAST_NAMED_VARIABLE) {
      graphVariabl1 -= 1;
    }
    forAdjustCountersAfterVariableDelete(regist);
  }
  else if(regist >= FIRST_NAMED_VARIABLE && regist < LAST_NAMED_VARIABLE) {
    displayCalcErrorMessage(ERROR_UNDEF_SOURCE_VAR, ERR_REGISTER_LINE);
  }
  else {
    displayCalcErrorMessage(ERROR_CANNOT_DELETE_PREDEF_ITEM, ERR_REGISTER_LINE);
  }
  #if defined(VERBOSE_REGISTERS)
    printStatus(0, " ", force);
  #endif //VERBOSE_REGISTERS
}


void fnDeleteAllVariables(uint16_t confirmation) {
  if((confirmation == NOT_CONFIRMED) && (programRunStop != PGM_RUNNING)) {
    setConfirmationMode(fnDeleteAllVariables);
  }
  else {
    for(uint16_t var = numberOfNamedVariables; var > 0; var--) {  // Remove all user variables and user variables assignments
      fnDeleteVariable(FIRST_NAMED_VARIABLE + var -1);
    }
    initSimEqMatABX();
    if(programRunStop != PGM_RUNNING) {
      temporaryInformation = TI_DEL_ALL_VARIABLES;
    }
    else {
      temporaryInformation = TI_NO_INFO;
    }
  }
}


void fnClearAllVariables(uint16_t confirmation) {
  if((confirmation == NOT_CONFIRMED) && (programRunStop != PGM_RUNNING)) {
    setConfirmationMode(fnClearAllVariables);
  }
  else {
    for(uint16_t i = numberOfNamedVariables; i > 0; i--) {  // Clear all user variables
      if((compareString((char *)(allNamedVariables[i-1].variableName + 1), "STATS", CMP_NAME) != 0) &&
         (compareString((char *)(allNamedVariables[i-1].variableName + 1), "HISTO", CMP_NAME) != 0) &&
         (compareString((char *)(allNamedVariables[i-1].variableName + 1), "Mat_A", CMP_NAME) != 0) &&
         (compareString((char *)(allNamedVariables[i-1].variableName + 1), "Mat_B", CMP_NAME) != 0) &&
         (compareString((char *)(allNamedVariables[i-1].variableName + 1), "Mat_X", CMP_NAME) != 0))
      clearRegister(FIRST_NAMED_VARIABLE + i -1);
    }
    fnClSigma(CONFIRMED);                // Clear and release the memory of all statistical sums
    calcRegister_t regist;               // Clear SIM EQ Mat_A, Mat_B & Mat_X
    regist = findOrAllocateNamedVariable("Mat_A");
    if(regist != INVALID_VARIABLE) {
      initMatrixRegister(regist, 1, 1, false);
    }
    regist = findOrAllocateNamedVariable("Mat_B");
    if(regist != INVALID_VARIABLE) {
      initMatrixRegister(regist, 1, 1, false);
    }
    regist = findOrAllocateNamedVariable("Mat_X");
    if(regist != INVALID_VARIABLE) {
      initMatrixRegister(regist, 1, 1, false);
    }
    if(programRunStop != PGM_RUNNING) {
      temporaryInformation = TI_CLEAR_ALL_VARIABLES;
    }
    else {
      temporaryInformation = TI_NO_INFO;
    }
  }
}


void setRegisterMaxDataLengthInBlocks(calcRegister_t regist, uint16_t maxDataLen) {
  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
    ((strLgIntHeader_t *)TO_PCMEMPTR(globalRegister[regist].pointerToRegisterData))->dataMaxLengthInBlocks = maxDataLen;
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables > 0) {
      if(regist - FIRST_NAMED_VARIABLE < numberOfNamedVariables) {
        ((strLgIntHeader_t *)getRegisterDataPointer(regist))->dataMaxLengthInBlocks = maxDataLen;
      }
      else {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgNotDefinedMustBe], "setRegisterMaxDataLengthInBlocks", "named variable", (uint16_t)(regist - FIRST_NAMED_VARIABLE), (uint16_t)(numberOfNamedVariables - 1));
        displayBugScreen(errorMessage);
      }
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function setRegisterMaxDataLengthInBlocks:", "no named variables defined!", NULL, NULL);
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
    regist -= FIRST_RESERVED_VARIABLE;
    ((strLgIntHeader_t *)getRegisterDataPointer(regist))->dataMaxLengthInBlocks = maxDataLen;
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      if(regist-FIRST_LOCAL_REGISTER < currentNumberOfLocalRegisters) {
        ((strLgIntHeader_t *)getRegisterDataPointer(regist))->dataMaxLengthInBlocks = maxDataLen;
      }
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        else {
          sprintf(errorMessage, "local register %" PRId16 " is not defined!", (uint16_t)(regist - FIRST_LOCAL_REGISTER));
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "Must be from 0 to %" PRIu8, (uint8_t)(currentNumberOfLocalRegisters - 1));
          moreInfoOnError("In function setRegisterMaxDataLengthInBlocks:", errorMessage, errorMessage + ERROR_MESSAGE_LENGTH/2, NULL);
        }
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
       moreInfoOnError("In function setRegisterMaxDataLengthInBlocks:", "no local registers defined!", NULL, NULL);
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "setRegisterMaxDataLengthInBlocks", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }
}



uint16_t getRegisterMaxDataLengthInBlocks(calcRegister_t regist) {
  void *db = NULL;
  const uint32_t dataType = getRegisterDataType(regist); // read here: the branches below reduce regist, offset as an index from the boundary

  if(regist <= LAST_GLOBAL_REGISTER) { // Global register
      db = TO_PCMEMPTR(globalRegister[regist].pointerToRegisterData);
  }

  else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
    if(numberOfNamedVariables != 0) {
      regist -= FIRST_NAMED_VARIABLE;
      if(regist < numberOfNamedVariables) {
        db = TO_PCMEMPTR(allNamedVariables[regist].header.pointerToRegisterData);
      }
      else {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgNotDefinedMustBe], "getRegisterMaxDataLengthInBlocks", "named variable", regist, (uint16_t)(numberOfNamedVariables - 1));
        displayBugScreen(errorMessage);
      }
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function getRegisterMaxDataLengthInBlocks:", "no named variables defined!", NULL, NULL);
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else if(regist <= LAST_RESERVED_VARIABLE) { // System named variable
    regist -= FIRST_RESERVED_VARIABLE;
    db = TO_PCMEMPTR(allReservedVariables[regist].header.pointerToRegisterData);
  }

  else if(regist <= LAST_LOCAL_REGISTER) { // Local register
    if(currentLocalRegisters != NULL) {
      if(regist-FIRST_LOCAL_REGISTER < currentNumberOfLocalRegisters) {
        db = TO_PCMEMPTR(POINTER_TO_LOCAL_REGISTER(regist-FIRST_LOCAL_REGISTER)->pointerToRegisterData);
      }
      else {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgNotDefinedMustBe], "getRegisterMaxDataLengthInBlocks", "local register", (uint16_t)(regist - FIRST_LOCAL_REGISTER), (uint8_t)(currentNumberOfLocalRegisters - 1));
        displayBugScreen(errorMessage);
      }
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function getRegisterMaxDataLengthInBlocks:", "no local registers defined!", NULL, NULL);
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else {
    sprintf(errorMessage, commonBugScreenMessages[bugMsgRegistMustBeLessThan], "getRegisterMaxDataLengthInBlocks", regist, LAST_RESERVED_VARIABLE + 1);
    displayBugScreen(errorMessage);
  }

  if(db) {
    if(dataType == dtReal34Matrix) {
      return ((matrixHeader_t *)db)->matrixRows * ((matrixHeader_t *)db)->matrixColumns * REAL34_SIZE_IN_BLOCKS;
    }
    else if(dataType == dtComplex34Matrix) {
      return ((matrixHeader_t *)db)->matrixRows * ((matrixHeader_t *)db)->matrixColumns * COMPLEX34_SIZE_IN_BLOCKS;
    }
    else {
      return ((strLgIntHeader_t *)db)->dataMaxLengthInBlocks;
    }
  }
  return 0;
}



uint16_t getRegisterFullSizeInBlocks(calcRegister_t regist) {
  switch(getRegisterDataType(regist)) {
    case dtLongInteger: {
      return REGISTER_STRING_HEADER(regist)->dataMaxLengthInBlocks + TO_BLOCKS(sizeof(strLgIntHeader_t));
    }
    case dtTime: {
      return REAL34_SIZE_IN_BLOCKS;
    }
    case dtDate: {
      return REAL34_SIZE_IN_BLOCKS;
    }
    case dtString: {
      return REGISTER_LONG_INTEGER_HEADER(regist)->dataMaxLengthInBlocks + TO_BLOCKS(sizeof(strLgIntHeader_t));
    }
    case dtReal34Matrix: {
      return TO_BLOCKS((REGISTER_MATRIX_HEADER(regist)->matrixRows * REGISTER_MATRIX_HEADER(regist)->matrixColumns) * REAL34_SIZE_IN_BYTES + sizeof(matrixHeader_t));
    }
    case dtComplex34Matrix: {
      return TO_BLOCKS((REGISTER_MATRIX_HEADER(regist)->matrixRows * REGISTER_MATRIX_HEADER(regist)->matrixColumns) * COMPLEX34_SIZE_IN_BYTES + sizeof(matrixHeader_t));
    }
    case dtShortInteger: {
      return SHORT_INTEGER_SIZE_IN_BLOCKS;
    }
    case dtReal34: {
      return REAL34_SIZE_IN_BLOCKS;
    }
    #if defined(OPTION_UNIT_ALGEBRA)
    case dtUnitReal34: {
      return UNIT_REAL34_SIZE_IN_BLOCKS;
    }
    #endif // OPTION_UNIT_ALGEBRA
    case dtComplex34: {
      return COMPLEX34_SIZE_IN_BLOCKS;
    }
    case dtConfig: {
      return CONFIG_SIZE_IN_BLOCKS;
    }
    default: {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgDataTypeUnknown], "getRegisterFullSizeInBlocks", getDataTypeName(getRegisterDataType(regist), false, false));
      displayBugScreen(errorMessage);
      return 0;
    }
  }
}



void clearRegister(calcRegister_t regist) {
  if((lastIntegerBase == 0) && (Input_Default == ID_43S || Input_Default == ID_DP)) {
    if(getRegisterDataType(regist) == dtReal34) {
      real34SetZero(REGISTER_REAL34_DATA(regist));
      setRegisterTag(regist, amNone);
    }
    else{
      reallocateRegister(regist, dtReal34, 0, amNone);
      real34SetZero(REGISTER_REAL34_DATA(regist));
    }
  }
  else if((lastIntegerBase == 0) && (Input_Default == ID_CPXDP)) {
    if(getRegisterDataType(regist) == dtComplex34) {
      real34SetZero(REGISTER_REAL34_DATA(regist));
      real34SetZero(REGISTER_IMAG34_DATA(regist));
      if(getSystemFlag(FLAG_POLAR)) {
        setRegisterTag(regist, currentAngularMode | amPolar);
      }
      else {
        setRegisterTag(regist, amNone);
      }
    }
    else{
      if(getSystemFlag(FLAG_POLAR)) {
        reallocateRegister(regist, dtComplex34, 0, currentAngularMode | amPolar);
      }
      else {
        reallocateRegister(regist, dtComplex34, 0, amNone);
      }
      real34SetZero(REGISTER_REAL34_DATA(regist));
      real34SetZero(REGISTER_IMAG34_DATA(regist));
    }
  }
  else if((lastIntegerBase == 0) && (Input_Default == ID_LI)) {
    //JM comment: Not checking if already the correct type, just changing it. Wasting some steps.
    longInteger_t lgInt;
    longIntegerInit(lgInt);
    uint16_t val =0;
    uInt32ToLongInteger(val, lgInt);
    convertLongIntegerToLongIntegerRegister(lgInt, regist);
    longIntegerFree(lgInt);
  }
  else if(lastIntegerBase !=0) {
    //JM comment: Not checking if already the correct type, just changing it. Wasting some steps.
    longInteger_t lgInt;
    longIntegerInit(lgInt);
    uint16_t val =0;
    uInt32ToLongInteger(val, lgInt);
    convertLongIntegerToShortIntegerRegister(lgInt, lastIntegerBase == 0 ? 10 : lastIntegerBase, regist);
    longIntegerFree(lgInt);
  }
}



void fnClearRegisters(uint16_t confirmation) {
  if((confirmation == NOT_CONFIRMED) && (programRunStop != PGM_RUNNING)) {
    setConfirmationMode(fnClearRegisters);
  }
  else {
    calcRegister_t regist;

    for(regist=0; regist<REGISTER_X; regist++) {
      clearRegister(regist);
    }

    for(regist=0; regist<currentNumberOfLocalRegisters; regist++) {
      clearRegister(FIRST_LOCAL_REGISTER + regist);
    }

    if(!getSystemFlag(FLAG_SSIZE8)) { // Stack size = 4
      for(regist=REGISTER_A; regist<=REGISTER_D; regist++) {
        clearRegister(regist);
      }
    }

    for(regist=REGISTER_I; regist<=REGISTER_W; regist++) {
      clearRegister(regist);
    }
  }
}



void fnGetLocR(uint16_t unusedButMandatoryParameter) {
  longInteger_t locR;

  liftStack();

  longIntegerInit(locR);
  uInt32ToLongInteger(currentNumberOfLocalRegisters, locR);
  convertLongIntegerToLongIntegerRegister(locR, REGISTER_X);
  longIntegerFree(locR);
}


/* Given a real register/value, check for NaNs, infinities and sign correct zeroes */
static void adjustRealRegister(calcRegister_t reg, real34_t *val) {
  if(real34IsInfinite(val)) {
    displayCalcErrorMessage(real34IsPositive(val) ? ERROR_OVERFLOW_PLUS_INF : ERROR_OVERFLOW_MINUS_INF , ERR_REGISTER_LINE);
  }
  else if(0 && real34IsNaN(val)) {
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
  }
  else if(real34IsZero(val)) {
    real34SetPositiveSign(val);
  }
}

/********************************************//**
 * \brief round one stored Real34 result to the selected significant digits; unchanged when SDIGS is 0 or 34
 *
 * \param[in,out] val stored Real34 result
 * \return void
 ***********************************************/
void roundReal34ResultToSignificantDigits(real34_t *val) {
  if(significantDigits > 0 && significantDigits < 34) {
    real_t tmp;
    real34ToReal(val, &tmp);
    roundToSignificantDigits(&tmp, &tmp, significantDigits, &ctxtReal34);
    realToReal34(&tmp, val);
  }
}

void adjustResult(calcRegister_t res, bool_t dropY, bool_t setCpxRes, calcRegister_t op1, calcRegister_t op2, calcRegister_t op3) {
  uint32_t resultDataType;
  bool_t oneArgumentIsComplex = false;

  if(op1 >= 0) {
    oneArgumentIsComplex = oneArgumentIsComplex || getRegisterDataType(op1) == dtComplex34 || getRegisterDataType(op1) == dtComplex34Matrix;
  }

  if(op2 >= 0) {
    oneArgumentIsComplex = oneArgumentIsComplex || getRegisterDataType(op2) == dtComplex34 || getRegisterDataType(op2) == dtComplex34Matrix;
  }

  if(op3 >= 0) {
    oneArgumentIsComplex = oneArgumentIsComplex || getRegisterDataType(op3) == dtComplex34 || getRegisterDataType(op3) == dtComplex34Matrix;
  }

  resultDataType = getRegisterDataType(res);

  // Round before checking the public result so an infinity created by SDIGS takes the same special-result route as an infinity created by the function.
  if(lastErrorCode == 0 && significantDigits > 0 && significantDigits < 34) {
    switch(resultDataType) {
      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34:                                                          // the real34 leads the blob; SDIGS rounds a unit result like any other
      #endif // OPTION_UNIT_ALGEBRA
      case dtReal34: {
        roundReal34ResultToSignificantDigits(REGISTER_REAL34_DATA(res));
        break;
      }

      case dtComplex34: {
        roundReal34ResultToSignificantDigits(REGISTER_REAL34_DATA(res));
        roundReal34ResultToSignificantDigits(REGISTER_IMAG34_DATA(res));
        break;
      }

      case dtReal34Matrix: {
        real34Matrix_t matrix;
        linkToRealMatrixRegister(res, &matrix);
        for(uint32_t i = 0; i < matrix.header.matrixRows * matrix.header.matrixColumns; i++) {
          roundReal34ResultToSignificantDigits(VARIABLE_REAL34_DATA(&matrix.matrixElements[i]));
        }
        break;
      }

      case dtComplex34Matrix: {
        complex34Matrix_t matrix;
        linkToComplexMatrixRegister(res, &matrix);
        for(uint32_t i = 0; i < matrix.header.matrixRows * matrix.header.matrixColumns; i++) {
          roundReal34ResultToSignificantDigits(VARIABLE_REAL34_DATA(&matrix.matrixElements[i]));
          roundReal34ResultToSignificantDigits(VARIABLE_IMAG34_DATA(&matrix.matrixElements[i]));
        }
        break;
      }

      default: {
        break;
      }
    }
  }

  if(getSystemFlag(FLAG_SPCRES) == false && lastErrorCode == 0) {
    switch(resultDataType) {
      case dtReal34:
      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34:
      #endif // OPTION_UNIT_ALGEBRA
      case dtTime:
      case dtDate: {
        adjustRealRegister(res, REGISTER_REAL34_DATA(res));
        break;
      }

      case dtComplex34: {
        adjustRealRegister(res, REGISTER_REAL34_DATA(res));
        adjustRealRegister(res, REGISTER_IMAG34_DATA(res));
        break;
      }

      case dtReal34Matrix: {
        real34Matrix_t matrix;
        linkToRealMatrixRegister(res, &matrix);
        for(uint32_t i = 0; i < matrix.header.matrixRows * matrix.header.matrixColumns; i++) {
          adjustRealRegister(res, VARIABLE_REAL34_DATA(&matrix.matrixElements[i]));
        }
        break;
      }

      case dtComplex34Matrix: {
        complex34Matrix_t matrix;
        linkToComplexMatrixRegister(res, &matrix);
        for(uint32_t i = 0; i < matrix.header.matrixRows * matrix.header.matrixColumns; i++) {
          adjustRealRegister(res, VARIABLE_REAL34_DATA(&matrix.matrixElements[i]));
          adjustRealRegister(res, VARIABLE_IMAG34_DATA(&matrix.matrixElements[i]));
        }
        break;
      }

      default: {
        break;
    }
  }
  }

  if(lastErrorCode == 0) {
    if(resultDataType == dtTime) {
      checkTimeRange(REGISTER_REAL34_DATA(res));
    }
    if(resultDataType == dtDate) {
      checkDateRange(REGISTER_REAL34_DATA(res));
    }
  }

  if(lastErrorCode != 0) {
    #if defined(TESTSUITE_BUILD)
      if(programRunStop != PGM_RUNNING) {  // the testSuite's own error-undo, skipped inside a running program, where no per-step undo snapshot was taken
        #if defined(DEBUGUNDO)
          printf(">>> undo from adjustResult\n");
        #endif // DEBUGUNDO
        undo();
      }
    #endif //TESTSUITE_BUILD
    return;
  }

  // FLAG_CPXRES is one of the refreshStateFlags, so setSystemFlag draws the whole softmenu again for its marker: the flag is written only where it changes
  if(setCpxRes && oneArgumentIsComplex && resultDataType != dtString && !getSystemFlag(FLAG_CPXRES)) {
    fnSetFlag(FLAG_CPXRES);
  }

  if(dropY) {
    fnDropY(NOPARAM);
  }
}



void copySourceRegisterToDestRegister(calcRegister_t sourceRegister, calcRegister_t destRegister) {
  const calcRegister_t origDestRegister = destRegister;
  if(FIRST_RESERVED_VARIABLE <= destRegister && destRegister < FIRST_NAMED_RESERVED_VARIABLE) {
    destRegister = destRegister - FIRST_RESERVED_VARIABLE + REGISTER_X;
  }

  if(FIRST_RESERVED_VARIABLE <= sourceRegister && sourceRegister < FIRST_NAMED_RESERVED_VARIABLE) {
    sourceRegister = sourceRegister - FIRST_RESERVED_VARIABLE + REGISTER_X;
  }

  if(   getRegisterDataType(destRegister) != getRegisterDataType(sourceRegister) || getRegisterFullSizeInBlocks(destRegister) != getRegisterFullSizeInBlocks(sourceRegister)) {
    uint32_t sizeInBlocks;

    switch(getRegisterDataType(sourceRegister)) {
      case dtLongInteger:     sizeInBlocks = REGISTER_LONG_INTEGER_HEADER(sourceRegister)->dataMaxLengthInBlocks;                                                                               break;
      case dtString:          sizeInBlocks = REGISTER_STRING_HEADER(sourceRegister)->dataMaxLengthInBlocks;                                                                                     break;
      case dtReal34Matrix:    sizeInBlocks = TO_BLOCKS((REGISTER_MATRIX_HEADER(sourceRegister)->matrixRows * REGISTER_MATRIX_HEADER(sourceRegister)->matrixColumns) * REAL34_SIZE_IN_BYTES);    break;
      case dtComplex34Matrix: sizeInBlocks = TO_BLOCKS((REGISTER_MATRIX_HEADER(sourceRegister)->matrixRows * REGISTER_MATRIX_HEADER(sourceRegister)->matrixColumns) * COMPLEX34_SIZE_IN_BYTES); break;

      case dtTime:
      case dtDate:
      case dtShortInteger:
      case dtReal34:
      case dtComplex34:
      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34:
      #endif // OPTION_UNIT_ALGEBRA
      case dtConfig:          sizeInBlocks = 0;                                                                                                                                                 break;

      default: sprintf(errorMessage, commonBugScreenMessages[bugMsgDataTypeUnknown], "copySourceRegisterToDestRegister", getDataTypeName(getRegisterDataType(sourceRegister), false, false));
               displayBugScreen(errorMessage);
               sizeInBlocks = 0;
    }
    const uint8_t lastErrorCodeMeM = lastErrorCode;                                              // only a RAM full raised by reallocateRegister itself stops the copy
    lastErrorCode = ERROR_NONE;
    reallocateRegister(destRegister, getRegisterDataType(sourceRegister), sizeInBlocks, amNone);

    //busy checking all re-allocate to see if we can do a bit of fuzzy logic determination of POLAR/RECR

    if(lastErrorCode == ERROR_RAM_FULL) {
      return;
    }
    if(lastErrorCode == ERROR_NONE) {
      lastErrorCode = lastErrorCodeMeM;
    }
  }

  switch(getRegisterDataType(sourceRegister)) {
    case dtReal34Matrix: {
      xcopy(REGISTER_MATRIX_HEADER(destRegister),
            REGISTER_MATRIX_HEADER(sourceRegister),
            sizeof(matrixHeader_t) + (REGISTER_MATRIX_HEADER(sourceRegister)->matrixRows * REGISTER_MATRIX_HEADER(sourceRegister)->matrixColumns) * REAL34_SIZE_IN_BYTES);
      break;
    }
    case dtComplex34Matrix: {
      xcopy(REGISTER_MATRIX_HEADER(destRegister),
            REGISTER_MATRIX_HEADER(sourceRegister),
            sizeof(matrixHeader_t) + (REGISTER_MATRIX_HEADER(sourceRegister)->matrixRows * REGISTER_MATRIX_HEADER(sourceRegister)->matrixColumns) * COMPLEX34_SIZE_IN_BYTES);
      break;
    }
    default: {
      xcopy(getRegisterDataPointer(destRegister),
            getRegisterDataPointer(sourceRegister),
            TO_BYTES(getRegisterFullSizeInBlocks(sourceRegister)));
  }
  }
  setRegisterTag(destRegister, getRegisterTag(sourceRegister));

  if(origDestRegister == RESERVED_VARIABLE_IPONA || origDestRegister == RESERVED_VARIABLE_IP) {
    tvmSyncIp(origDestRegister);
  }
  else if(origDestRegister == RESERVED_VARIABLE_PPERONA || origDestRegister == RESERVED_VARIABLE_CPERONA) {   // the frequency changed, so the pair must be recomputed:
    tvmSyncIp(/*currentMenu() == -MNU_TVM2 || */false ? RESERVED_VARIABLE_IP : RESERVED_VARIABLE_IPONA);                   // TVM2 holds i% and moves I%/a, every other menu holds I%/a
  }
}



/********************************************//**
 * \brief Tests a numeric indirect-register parameter against the allocated public ranges
 *
 * \param[in] value  Public register number or internal named-variable number
 * \return true if the number identifies an available register
 ***********************************************/
static bool_t isValidIndirectRegisterParam(int16_t value) {
  return (value >= FIRST_GLOBAL_REGISTER_IN_KS_CODE && value <= LAST_GLOBAL_REGISTER_IN_KS_CODE)
      || (value >= FIRST_LOCAL_REGISTER_IN_KS_CODE && value < FIRST_LOCAL_REGISTER_IN_KS_CODE + currentNumberOfLocalRegisters)
      || (value >= FIRST_STAT_REGISTER_IN_KS_CODE && value <= LAST_SPARE_REGISTERS_IN_KS_CODE)
      || (value >= FIRST_NAMED_VARIABLE && value < FIRST_NAMED_VARIABLE + numberOfNamedVariables);
}


int16_t indirectAddressing(calcRegister_t regist, uint16_t parameterType, int16_t minValue, int16_t maxValue, bool_t tryAllocate) {
  int16_t value;
  bool_t isValidAlpha = false;

  switch(parameterType) {
    case INDPM_REGISTER: {
    // Temorarily assign the maximum value to the maximum register
    // We need to do better range checking later
      maxValue = FIRST_NAMED_VARIABLE + numberOfNamedVariables - 1;
      break;
    }
    case INDPM_FLAG: {
    // Temorarily assign the maximum value to the last additional global flag
    // We need to do better range checking later for the gap between the last local flag (143) and the first additional global flag (211)
      //maxValue = NUMBER_OF_GLOBAL_FLAGS + currentNumberOfLocalFlags - 1;
      maxValue = FLAG_W;
      break;
    }
    case INDPM_LABEL: {
      maxValue = LAST_LOCAL_LABEL;
      break;
    }
  }

  if(regist >= FIRST_LOCAL_REGISTER + currentNumberOfLocalRegisters &&
     (regist < FIRST_NAMED_VARIABLE ||
        regist >= FIRST_NAMED_VARIABLE + numberOfNamedVariables)) {
    displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "local indirection register .%02d", regist - FIRST_LOCAL_REGISTER);
      moreInfoOnError("In function indirectAddressing:", errorMessage, "is not defined!", NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return FAILED_INDIRECTION;
  }

  else if(getRegisterDataType(regist) == dtReal34 && parameterType != INDPM_MENU) {
    real34_t maxValue34plusOne;
    real34_t *parameter = REGISTER_REAL34_DATA(regist);

    int32ToReal34(maxValue+1, &maxValue34plusOne);
    if(real34IsSpecial(parameter) || real34CompareLessThan(parameter, const34_0) || real34CompareGreaterEqual(parameter, &maxValue34plusOne)) {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        real34ToString(parameter, errorMessage);
        sprintf(tmpString, "register %" PRId16 " = %s:", regist, errorMessage);
        moreInfoOnError("In function indirectAddressing:", tmpString, "this value is negative or too big!", NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return FAILED_INDIRECTION;
    }
    value = real34ToInt32(parameter);
  }

  else if(getRegisterDataType(regist) == dtLongInteger && parameterType != INDPM_MENU) {
    longInteger_t lgInt;

    convertLongIntegerRegisterToLongInteger(regist, lgInt);
    if(longIntegerIsNegative(lgInt) || longIntegerCompareUInt(lgInt, maxValue) > 0) {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        longIntegerToAllocatedString(lgInt, errorMessage, ERROR_MESSAGE_LENGTH);
        sprintf(tmpString, "register %" PRId16 " = %s:", regist, errorMessage);
        moreInfoOnError("In function indirectAddressing:", tmpString, "this value is negative or too big!", NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      longIntegerFree(lgInt);
      return FAILED_INDIRECTION;
    }
    longIntegerToUInt32(lgInt, value);
    longIntegerFree(lgInt);
  }

  else if(getRegisterDataType(regist) == dtShortInteger && parameterType != INDPM_MENU) {
    uint64_t val;
    int16_t sign;

    convertShortIntegerRegisterToUInt64(regist, &sign, &val);
    if(sign == 1 || val > 180) {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        shortIntegerToDisplayString(regist, errorMessage, false, noBaseOverride, SCREEN_WIDTH);
        sprintf(tmpString, "register %" PRId16 " = %s:", regist, errorMessage);
        moreInfoOnError("In function indirectAddressing:", tmpString, "this value is negative or too big!", NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return FAILED_INDIRECTION;
    }
    value = val;
  }

  else if(getRegisterDataType(regist) == dtString && parameterType == INDPM_REGISTER) {
    value = (tryAllocate ? findOrAllocateNamedVariable(REGISTER_STRING_DATA(regist)) : findNamedVariable(REGISTER_STRING_DATA(regist)));
    isValidAlpha = true;
    if((value == INVALID_VARIABLE) && (lastErrorCode != ERROR_ENTER_NEW_NAME)) {
      displayCalcErrorMessage(ERROR_UNDEF_SOURCE_VAR, ERR_REGISTER_LINE);
      #if defined(ANDROID_BUILD)
        LOGE("ERROR_UNDEF_SOURCE_VAR in indirectAddressing: variable '%s' not found", REGISTER_STRING_DATA(regist));
      #endif // defined(ANDROID_BUILD)
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "string '%s' is not a named variable - tryAllocate is %s", REGISTER_STRING_DATA(regist), (tryAllocate ? "true" : "false"));
        moreInfoOnError("In function indirectAddressing:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return FAILED_INDIRECTION;
    }
  }

  else if(getRegisterDataType(regist) == dtString && parameterType == INDPM_LABEL) {
    value = findNamedLabel(REGISTER_STRING_DATA(regist), ALL_LABELS);
    isValidAlpha = true;
  /* [DL] remove error here to allow INVARIABLE_VARIABLE to be passed to LBL?
          INVARIABLE_VARIABLE error is handled in the LBL, GTO, XEQ ...
    if(value == INVALID_VARIABLE) {
      displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "string '%s' is not a named label", REGISTER_STRING_DATA(regist));
        moreInfoOnError("In function indirectAddressing:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return FAILED_INDIRECTION;
    }
*/
  }

  else if(getRegisterDataType(regist) == dtString && parameterType == INDPM_MENU) {
    value = findMenu(REGISTER_STRING_DATA(regist));
    isValidAlpha = true;
    if(value == INVALID_MENU) {
      displayCalcErrorMessage(ERROR_UNDEF_MENU, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "string '%s' is not a menu name", REGISTER_STRING_DATA(regist));
        moreInfoOnError("In function indirectAddressing:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return FAILED_INDIRECTION;
    }
  }

  else {
    displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "register %" PRId16 " is %s:", regist, getRegisterDataTypeName(regist, true, false));
      moreInfoOnError("In function indirectAddressing:", errorMessage, "not suited for indirect addressing!", NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return FAILED_INDIRECTION;
  }

  if(minValue <= value && (value <= maxValue || isValidAlpha) && (parameterType != INDPM_REGISTER || isValidAlpha || isValidIndirectRegisterParam(value))) {
    if(parameterType == INDPM_REGISTER) {
      if(value <= LAST_SPARE_REGISTERS_IN_KS_CODE) { // Global register from 00 to 99, Lettered register from X to W, or Local register from .00 to .98
        value = regKStoC(value);
      }
    }
    else if((parameterType == INDPM_FLAG) && (value > LAST_LOCAL_FLAG) && (value < FLAG_M)) {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "local flag value = %d! Should be from %d to %d", value, FIRST_LOCAL_FLAG, LAST_LOCAL_FLAG);
        moreInfoOnError("In function indirectAddressing:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return FAILED_INDIRECTION;
    }
    return value;
  }
  else {
    displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "value = %d! Should be from %d to %d.", value, minValue, maxValue);
      moreInfoOnError("In function indirectAddressing:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return FAILED_INDIRECTION;
  }
}



#if !defined(DMCP_BUILD)
  void printRegisterToConsole(calcRegister_t regist, const char *before, const char *after) {
    char str[3000];

    if(getRegisterDataType(regist) == dtReal34) {
      real34ToString(REGISTER_REAL34_DATA(regist), str);
      printf("%s", before);
      printf("real34 %s %s", str, getAngularModeName(getRegisterAngularMode(regist)));
    }

    else if(getRegisterDataType(regist) == dtComplex34) {
      real34ToString(REGISTER_REAL34_DATA(regist), str);
      printf("%s", before);
      printf("complex34 %s ", str);

      real34ToString(REGISTER_IMAG34_DATA(regist), str);
      if(real34IsNegative(REGISTER_IMAG34_DATA(regist))) {
        printf("%s", before);
        printf("- ix%s", str + 1);
      }
      else {
        printf("%s", before);
        printf("+ ix%s", str);
      }
    }

    else if(getRegisterDataType(regist) == dtString) {
      stringToUtf8(REGISTER_STRING_DATA(regist), (uint8_t *)str);
      printf("%s", before);
      printf("string (%" PRIu32 " + %" PRIu32 " bytes) |%s|", (uint32_t)sizeof(strLgIntHeader_t), TO_BYTES(getRegisterMaxDataLengthInBlocks(regist)), str);
    }

    else if(getRegisterDataType(regist) == dtShortInteger) {
      uint64_t value = *(REGISTER_SHORT_INTEGER_DATA(regist));
      printf("%s", before);
      printf("short integer %08x-%08x (base %" PRIu32 ")", (unsigned int)(value>>32), (unsigned int)(value&0xffffffff), getRegisterTag(regist));
    }

    else if(getRegisterDataType(regist) == dtConfig) {
      printf("%s", before);
      printf("Configuration data");
    }

    else if(getRegisterDataType(regist) == dtLongInteger) {
      longInteger_t lgInt;

      convertLongIntegerRegisterToLongInteger(regist, lgInt);
      longIntegerToAllocatedString(lgInt, str, sizeof(str));
      longIntegerFree(lgInt);
      printf("%s", before);
      printf("long integer (%" PRIu32 " + %" PRIu32 " bytes) %s", (uint32_t)sizeof(strLgIntHeader_t), TO_BYTES(getRegisterMaxDataLengthInBlocks(regist)), str);
    }

    else if(getRegisterDataType(regist) == dtTime) {
      real34ToString(REGISTER_REAL34_DATA(regist), str);
      printf("%s", before);
      printf("time %s", str);
    }

    else if(getRegisterDataType(regist) == dtDate) {
      real34ToString(REGISTER_REAL34_DATA(regist), str);
      printf("%s", before);
      printf("date %s", str);
    }

    else if(getRegisterDataType(regist) == dtReal34Matrix) {
      uint16_t r, c;
      real34Matrix_t mat;
      linkToRealMatrixRegister(regist, &mat);
      for(r = 0; r < mat.header.matrixRows; ++r) {
        printf("ReMa %s", before);
        printf("Row %3i: ", r);
        for(c = 0; c < mat.header.matrixColumns; ++c) {
          real34ToString(&mat.matrixElements[r * mat.header.matrixColumns + c], str);
          printf("%s ", str);
        }
        printf("\n");
      }
    }

    else if(getRegisterDataType(regist) == dtComplex34Matrix) {
      uint16_t r, c;
      complex34Matrix_t mat;
      linkToComplexMatrixRegister(regist, &mat);
      for(r = 0; r < mat.header.matrixRows; ++r) {
        printf("(compact CxMa): %s", before);
        printf("Row %3i: ", r);
        for(c = 0; c < mat.header.matrixColumns; ++c) {
          real_t tmpr;
          char str[100];
          complex34_t *element = mat.matrixElements + (r * mat.header.matrixColumns + c);
          real34ToReal(VARIABLE_REAL34_DATA(element), &tmpr);
          realPlus(&tmpr, &tmpr, &ctxtReal4);       // Real part
          if(realGetExponent(&tmpr) < -50) {
            printf("[≈0 ");
          }
          else {
            realToString(&tmpr, str);
            if(strstr(str, "Infinity")) {
              char tmp[256];
              strcpy(tmp, str);
              char *p = tmp;
              char *q = str;
              while((p = strstr(p, "Infinity"))) {
                *p = 0;
                q += sprintf(q, "%s∞", tmp);
                p += 8;
                strcpy(tmp, p);
              }
              strcpy(q, tmp);
            }
            printf("[%s", str);
          }
          real34ToReal(VARIABLE_IMAG34_DATA(element), &tmpr);
          realPlus(&tmpr, &tmpr, &ctxtReal4);       // Imag part
          if(realGetExponent(&tmpr) < -50) {
            printf(" i≈0] ");
          }
          else {
            realToString(&tmpr, str);
            if(strstr(str, "Infinity")) {
              char tmp[256];
              strcpy(tmp, str);
              char *p = tmp;
              char *q = str;
              while((p = strstr(p, "Infinity"))) {
                *p = 0;
                q += sprintf(q, "%s∞", tmp);
                p += 8;
                strcpy(tmp, p);
              }
              strcpy(q, tmp);
            }
            printf(" i%s] ", str);
          }
        }
        printf("\n");
      }
    }

    else {
      printf("%s", before);
      sprintf(errorMessage, "In printRegisterToConsole: data type %s not supported", getRegisterDataTypeName(regist , false, false));
      displayBugScreen(errorMessage);
    }

    printf("%s", after);
  }


  void printStringToConsole(const char *str, const char *before, const char *after) {
    uint16_t loop = 0;
    printf("%s", before);
    char s2[2000];

    stringToASCII(str, s2);
    printf("\"%s\"", s2);

    for(int16_t ii=0; ii<stringByteLength(s2) && ii<40; ii++) {
      printf(" ");
    }
    while(str[loop] != 0) {
      if(str[loop] & 0x80) {
        printf(" %2x%2x", (uint8_t)(str[loop]), (uint8_t)(str[loop+1]));
        loop++;
        loop++;
      }
      else {
        printf("   %2x", (uint8_t)(str[loop++]));
      }
    }
    printf("%s", after);
  }


  // A single byte less than 0x80 is a single ASCII character. A byte of 0x80 or more is the first of a 2-byte character:
  //   Mask off the high bit and the two bytes give the Unicode code point as 16-bit value. Example: 0xA1 0x92 -> 0x21 0x92 -> U+2192 (right arrow).
  void printC47ShortStringToConsole(const char *s, const char *prefix, const char *suffix) {
    #if defined(PC_BUILD)
      const uint8_t *p = (const uint8_t *)s;
      int cp = 0;
      int n;
      char text[80];
      char hex[256];
      int tx = 0;
      int hx = 0;

      // Readable representation: printable ASCII as-is, anything else as '.'
      text[tx++] = '"';
      while(*p && cp < 30) {
        uint8_t b = *p;
        n = (b & 0x80) ? 2 : 1;
        if(n == 2 && p[1] == 0) {
          n = 1;
        }
        text[tx++] = (n == 1 && b >= 0x20 && b < 0x7F) ? (char)b : '.';
        for(int j = 0; j < n; j++) {
          hx += sprintf(hex + hx, "%02X", p[j]);
        }
        hex[hx++] = ' ';
        p += n;
        cp++;
      }
      text[tx++] = '"';
      text[tx] = 0;
      hex[hx] = 0;

      if(prefix) {
        printf("%s", prefix);
      }
      printf("%-20s  %-60s  (%2d cp, %2d bytes)", text, hex, cp, (int)((const char *)p - s));
      if(suffix) {
        printf("%s", suffix);
      }
    #endif // PC_BUILD
  }


  void printReal34ToConsole(const real34_t *value, const char *before, const char *after) {
    char str[100];

    real34ToString(value, str);
    printf("%sreal34 %s%s", before, str, after);
  }



  void printRealToConsole(const real_t *value, const char *before, const char *after) {
    char str[1000];

    realToString(value, str);
    printf("%s(%" PRId32 ") %s%s", before, value->digits, str, after);
  }



  void printRealInfoToConsole(const real_t *value, const char *name) {
    printRealToConsole(value, name, "\n");
    printf("  ├─ digits           = %" PRIi32 "\n", value->digits);
    printf("  ├─ exponent         = %" PRIi32 "\n", value->exponent);
    printf("  ├─ digits per unit  = %" PRIi32 "\n", DECDPUN);
    printf("  ├─ sNaN             = %s\n", (value->bits & DECSNAN) != 0 ? "yes" : "no");
    printf("  ├─ NaN              = %s\n", (value->bits & DECNAN) != 0 ? "yes" : "no");
    printf("  ├─ infinite         = %s\n", realIsInfinite(value) ? "yes" : "no");
    printf("  ├─ sign             = %c\n", realIsNegative(value) ? '-' : '+');
    printf("  └─ mantissa         =");

    if(value->digits > 0) {
      printf(" %u", value->lsu[(value->digits - 1) / DECDPUN]);
      for(int32_t i=(value->digits - 1) / DECDPUN - 1 ; i>=0; i--) {
        printf(" %03u", value->lsu[i]);
      }
      printf("\n");
    }
  }



  void printComplex34ToConsole(const complex34_t *value, const char *before, const char *after) {
    char str[100];

    real34ToString((real34_t *)value, str);
    printf("%scomplex34 %s + ", before, str);
    real34ToString((real34_t *)value + 1, str);
    printf("%si%s", str, after);
  }



  void printRegisterDescriptorToConsole(calcRegister_t regist) {
    registerHeader_t registerHeader;

    registerHeader.descriptor = 0xFFFFFFFF;

    if(regist <= LAST_GLOBAL_REGISTER) { // Global register
      registerHeader = globalRegister[regist];
    }

    else if(regist <= LAST_NAMED_VARIABLE) { // Named variable
      if(numberOfNamedVariables > 0) {
        regist -= FIRST_NAMED_VARIABLE;
        if(regist < numberOfNamedVariables) {
          registerHeader = allNamedVariables[regist].header;
        }
      }
    }

    else if(regist <= LAST_LOCAL_REGISTER) { // Local register
      if(currentNumberOfLocalRegisters > 0) {
        regist -= FIRST_LOCAL_REGISTER;
        if(regist < currentNumberOfLocalRegisters) {
          registerHeader = *POINTER_TO_LOCAL_REGISTER(regist);
        }
      }
    }

    printf("Header informations of register %d\n", regist);
    printf("    reg ptr   = %u\n", registerHeader.pointerToRegisterData);
    printf("    data type = %u = %s\n", registerHeader.dataType, getDataTypeName(registerHeader.dataType, false, false));
    if(registerHeader.dataType == dtLongInteger || registerHeader.dataType == dtString) {
      printf("    data ptr  = %u\n", registerHeader.pointerToRegisterData + 1);
      printf("    data size = %" PRIu16 "\n", *(uint16_t *)TO_PCMEMPTR(globalRegister[regist].pointerToRegisterData));
    }
    printf("    tag       = %u\n", registerHeader.tag);
  }



  void printLongIntegerToConsole(const longInteger_t value, const char *before, const char *after) {
    char str[3000];

    longIntegerToAllocatedString(value, str, sizeof(str));
    printf("%slong integer (%" PRIu64 " + %" PRIu64 " <%" PRIu64 " reserved> bytes) %s%s", before, (uint64_t)(sizeof(value->_mp_size) + sizeof(value->_mp_d) + sizeof(value->_mp_alloc)), (uint64_t)longIntegerSizeInBytes(value), (uint64_t)(value->_mp_alloc * LIMB_SIZE), str, after);
  }
#endif // !DMCP_BUILD



bool_t reallocateRegister(calcRegister_t regist, uint32_t dataType, uint16_t dataSizeWithoutDataLenBlocks, uint32_t tag) { // dataSize without data length in blocks, this includes the trailing 0 for strings
  switch(dataType) {
    case dtComplex34:       dataSizeWithoutDataLenBlocks = COMPLEX34_SIZE_IN_BLOCKS;     break;

    case dtReal34:
    case dtTime:
    case dtDate:            dataSizeWithoutDataLenBlocks = REAL34_SIZE_IN_BLOCKS;        break;

    #if defined(OPTION_UNIT_ALGEBRA)
    case dtUnitReal34:      dataSizeWithoutDataLenBlocks = UNIT_REAL34_SIZE_IN_BLOCKS;   break;
    #endif // OPTION_UNIT_ALGEBRA

    case dtShortInteger:    dataSizeWithoutDataLenBlocks = SHORT_INTEGER_SIZE_IN_BLOCKS; break;

    case dtConfig:          dataSizeWithoutDataLenBlocks = CONFIG_SIZE_IN_BLOCKS;        break;
    default: ;
  }

  uint16_t dataSizeWithDataLenBlocks = dataSizeWithoutDataLenBlocks;

  //printf("reallocateRegister: %d to %s tag=%u (%u bytes excluding maxSize) begin\n", regist, getDataTypeName(dataType, false, false), tag, dataSizeWithoutDataLenBlocks);
  if(dataType == dtString) {
    dataSizeWithDataLenBlocks = dataSizeWithoutDataLenBlocks + TO_BLOCKS(sizeof(strLgIntHeader_t));
  }
  else if(dataType == dtReal34Matrix || dataType == dtComplex34Matrix) {
    dataSizeWithDataLenBlocks = dataSizeWithoutDataLenBlocks + TO_BLOCKS(sizeof(matrixHeader_t));
  }
  else if(dataType == dtLongInteger) {
    if(TO_BYTES(dataSizeWithoutDataLenBlocks) % LIMB_SIZE != 0) {
      dataSizeWithoutDataLenBlocks = ((dataSizeWithoutDataLenBlocks / TO_BLOCKS(LIMB_SIZE)) + 1) * TO_BLOCKS(LIMB_SIZE);
    }
    dataSizeWithDataLenBlocks = dataSizeWithoutDataLenBlocks + TO_BLOCKS(sizeof(strLgIntHeader_t));
  }

  if(getRegisterDataType(regist) != dataType || ((getRegisterDataType(regist) == dtString || getRegisterDataType(regist) == dtLongInteger || getRegisterDataType(regist) == dtReal34Matrix || getRegisterDataType(regist) == dtComplex34Matrix) && getRegisterMaxDataLengthInBlocks(regist) != dataSizeWithoutDataLenBlocks)) {
    if(FIRST_RESERVED_VARIABLE <= regist && regist <= LAST_RESERVED_VARIABLE) {
      // A reserved variable owns a fixed block named by a const header: there is nothing here to free, allocate or retype.
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "reserved variable %s", allReservedVariables[regist - FIRST_RESERVED_VARIABLE].reservedVariableName + 1);
        moreInfoOnError("In function reallocateRegister:", errorMessage, "keeps the data type it was declared with!", NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }

    if(!isMemoryBlockAvailable(dataSizeWithDataLenBlocks, 2, 0.1f)) {
      #if defined(PC_BUILD)
        printf("In function reallocateRegister: required %" PRIu16 " blocks for register #%" PRId16 " but no data blocks with enough size are available!\n", dataSizeWithoutDataLenBlocks, regist);
        fflush(stdout);
      #endif // PC_BUILD
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      return false;
    }
    if(numberOfFreeMemoryRegions >= MAX_FREE_REGIONS - FREE_REGIONS_RESERVE) {  // The register is changed all the same: most callers write the new value without a test of the result
      lastErrorCode = ERROR_REPACK_RAM;  // displayCalcErrorMessage writes tmpString, which can contain the new value of a register
      errorMessageRegisterLine = ERR_REGISTER_LINE;
    }
    freeRegisterData(regist);
    setRegisterDataPointer(regist, allocC47Blocks(dataSizeWithDataLenBlocks));
    setRegisterDataType(regist, dataType, tag);

    // After reallocating a register to a matrix, you MUST set
    if(dataType == dtReal34Matrix || dataType == dtComplex34Matrix) {
      REGISTER_MATRIX_HEADER(regist)->matrixRows = 1;
      REGISTER_MATRIX_HEADER(regist)->matrixColumns = 1;
    }
    else {
      setRegisterMaxDataLengthInBlocks(regist, dataSizeWithoutDataLenBlocks);
    }
  }

  if((dataType == dtComplex34) && getSystemFlag(FLAG_POLAR)) {
    setRegisterTag(regist, currentAngularMode | amPolar);
  }
  else {
    setRegisterTag(regist, tag);
  }

  //sprintf(tmpString, "reallocateRegister %d to %s tag=%u (%u bytes including dataLen) done", regist, getDataTypeName(dataType, false, false), tag, dataSizeWithDataLenBlocks);
  //memoryDump(tmpString);
  return true;
}



void fnToReal(uint16_t unusedButMandatoryParameter) {

  if(getRegisterDataType(REGISTER_X) == dtComplex34) {
    real_t b;
    if(real34IsZero(REGISTER_IMAG34_DATA(REGISTER_X))) {
      real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &b);
      convertRealToResultRegister(&b, REGISTER_X, amNone);
      return;
    }
  }
  //else           //JM Remove comment if we don't want the usual data type error if the complex real part is not 0

  switch(getRegisterDataType(REGISTER_X)) {
    case dtLongInteger: {
      copySourceRegisterToDestRegister(REGISTER_X, REGISTER_L);
      convertLongIntegerRegisterToReal34Register(REGISTER_X, REGISTER_X);
      break;
    }

    case dtShortInteger: {
      copySourceRegisterToDestRegister(REGISTER_X, REGISTER_L);
      convertShortIntegerRegisterToReal34Register(REGISTER_X, REGISTER_X);
      setLastintegerBasetoZero();
      break;
    }

    case dtReal34: {
      copySourceRegisterToDestRegister(REGISTER_X, REGISTER_L);
      if(getRegisterExpFixed(REGISTER_X)) {
        clearRegisterExpFixed(REGISTER_X);                                        // .d clears the fixed-exponent nibble; the angle bits and the Polar bit are kept
      }
      else if(getRegisterAngularMode(REGISTER_X) != amNone) {
        if(getRegisterAngularMode(REGISTER_X) == amDMS) {
          temporaryInformation = TI_FROM_DMS;
        }
        setRegisterAngularMode(REGISTER_X, amNone);
      }
      break;
    }

    #if defined(OPTION_UNIT_ALGEBRA)
    case dtUnitReal34: {                                       // the number in coherent SI base units, kg as the base; UVAL answers the stored number
      copySourceRegisterToDestRegister(REGISTER_X, REGISTER_L);   // LASTx keeps the united value
      unitToSIReal(REGISTER_X);
      adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);   // 9E6144 km overflows, as it does in UBASE
      break;
    }
    #endif // OPTION_UNIT_ALGEBRA

    case dtTime: {
      temporaryInformation = TI_FROM_HMS;
      copySourceRegisterToDestRegister(REGISTER_X, REGISTER_L);
      convertTimeRegisterToReal34Register(REGISTER_X, REGISTER_X);
      break;
    }

    case dtDate: {
      temporaryInformation = TI_FROM_DATEX;
      copySourceRegisterToDestRegister(REGISTER_X, REGISTER_L);
      convertDateRegisterToReal34Register(REGISTER_X, REGISTER_X);
      break;
    }

    default: {
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "data type %s cannot be converted to a real34!", getRegisterDataTypeName(REGISTER_X, false, false));
        moreInfoOnError("In function fnToReal:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
  }
}
}


bool_t saveLastX(void) {
  copySourceRegisterToDestRegister(REGISTER_X, REGISTER_L);
  return lastErrorCode == ERROR_NONE;
}


/********************************************//**
 * \brief Validates a public register range and expands a zero count
 *
 * \param[in]     first   Public register number
 * \param[in,out] number  Range count
 * \return true if the range is within one public register-number band
 ***********************************************/
static bool_t getRegParamRange(uint16_t first, uint16_t *number) {
  uint16_t end;

  if(first < REGISTER_X_IN_KS_CODE) {
    end = REGISTER_X_IN_KS_CODE;
  }
  else if(first <= LAST_LETTERED_REGISTER_IN_KS_CODE) {
    end = LAST_LETTERED_REGISTER_IN_KS_CODE + 1;
  }
  else if(first >= FIRST_LOCAL_REGISTER_IN_KS_CODE && first < FIRST_LOCAL_REGISTER_IN_KS_CODE + currentNumberOfLocalRegisters) {
    end = FIRST_LOCAL_REGISTER_IN_KS_CODE + currentNumberOfLocalRegisters;
  }
  else if(first >= FIRST_STAT_REGISTER_IN_KS_CODE && first <= LAST_SPARE_REGISTERS_IN_KS_CODE) {
    end = LAST_SPARE_REGISTERS_IN_KS_CODE + 1;
  }
  else {
    return false;
  }

  if(*number == 0) {
    *number = end - first;
  }
  return first + *number <= end;
}


uint8_t getRegParam(bool_t *f, uint16_t *s, uint16_t *n, uint16_t *d) {
  real_t x, p;

  if(getRegisterDataType(REGISTER_X) == dtReal34) {
    *s = *n = 0;
    if(d) {
      *d = 0;
    }
    real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &x);
    if(!realCompareAbsLessThan(&x, const_1000)) {
      return ERROR_OUT_OF_RANGE;
    }

    if(f) {
      *f = realIsNegative(&x);
    }
    if(f == NULL && realIsNegative(&x)) {
      return ERROR_OUT_OF_RANGE;
    }
    realSetPositiveSign(&x);

    realToIntegralValue(&x, &p, DEC_ROUND_DOWN, &ctxtReal39);
    *s = realToInt32C47(&p, NULL);

    realSubtract(&x, &p, &x, &ctxtReal39);
    x.exponent += 2;
    realToIntegralValue(&x, &p, DEC_ROUND_DOWN, &ctxtReal39);
    *n = realToInt32C47(&p, NULL);

    if(d) {
      realSubtract(&x, &p, &x, &ctxtReal39);
      x.exponent += 3;
      realToIntegralValue(&x, &p, DEC_ROUND_DOWN, &ctxtReal39);
      *d = realToInt32C47(&p, NULL);
    }

    if(!getRegParamRange(*s, n)) {
      return ERROR_OUT_OF_RANGE;
    }
    if(f && *f && *s >= FIRST_LOCAL_REGISTER_IN_KS_CODE && *s <= LAST_LOCAL_REGISTER_IN_KS_CODE) {
      return ERROR_OUT_OF_RANGE;
    }

    if(d && !getRegParamRange(*d, n)) {
      return ERROR_OUT_OF_RANGE;
    }
    // Convert KeyStroke register numbers from the user to the internal C register number (eg. 112 for R.00 to 7000)
    *s = regKStoC(*s);
    if(d) {
      *d = regKStoC(*d);
    }
    return ERROR_NONE;
  }
  else {
    *s = *n = 0;
    if(d) {
      *d = 0;
    }
    return ERROR_INVALID_DATA_TYPE_FOR_OP;
  }
}


void fnRegClr(uint16_t unusedButMandatoryParameter) {
  uint16_t s, n;

  if((lastErrorCode = getRegParam(NULL, &s, &n, NULL)) == ERROR_NONE) {
    for(int i = s; i < (s + n); ++i) {
      clearRegister(i);
    }
  }
  else {
    displayCalcErrorMessage(lastErrorCode, ERR_REGISTER_LINE);
  }
}


static void sortReg(uint16_t range_start, uint16_t range_end) {
  int8_t res;

  if(range_start == range_end) {
    // do nothing
  }
  else if(range_start + 1 == range_end) {
    if(registerCmp(range_start, range_end, &res)) {
      if(res > 0) {
        registerHeader_t savedRegisterHeader = globalRegister[range_start];
        globalRegister[range_start] = globalRegister[range_end];
        globalRegister[range_end] = savedRegisterHeader;
      }
    }
  }
  else {
    const uint16_t range_center = (range_end - range_start) / 2 + range_start;
    uint16_t pos1 = range_start, pos2 = range_center + 1;
    registerHeader_t *sortedReg = allocC47Blocks(TO_BLOCKS(sizeof(registerHeader_t)) * (range_end - range_start + 1));
    if(lastErrorCode == ERROR_RAM_FULL) {
      return; // unlikely
    }

    if(sortedReg) {
      sortReg(range_start,      range_center);
      sortReg(range_center + 1, range_end   );

      for(uint16_t i = 0; i <= (range_end - range_start); ++i) {
        if(pos2 > range_end) {                                                 // one half is used up: the other follows, and nothing is compared with a register past the range
          sortedReg[i] = globalRegister[pos1++];
        }
        else if(pos1 > range_center) {
          sortedReg[i] = globalRegister[pos2++];
        }
        else if(registerCmp(pos1, pos2, &res) && res > 0) {
          sortedReg[i] = globalRegister[pos2++];
        }
        else {
          sortedReg[i] = globalRegister[pos1++];
        }
      }
      for(uint16_t i = 0; i <= (range_end - range_start); ++i) {
        globalRegister[range_start + i] = sortedReg[i];
      }
      freeC47Blocks(sortedReg, TO_BLOCKS(sizeof(registerHeader_t)) * (range_end - range_start + 1));
    }
    else { // unlikely
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
    }
  }
}


void fnRegSort(uint16_t unusedButMandatoryParameter) {
  uint16_t s, n;

  if((lastErrorCode = getRegParam(NULL, &s, &n, NULL)) == ERROR_NONE) {
    switch(getRegisterDataType(s)) {
      case dtLongInteger:
      case dtShortInteger:
      case dtReal34: {
        for(int i = s + 1; i < (s + n); ++i) {
          if((getRegisterDataType(i) != dtLongInteger) && (getRegisterDataType(i) != dtShortInteger) && (getRegisterDataType(i) != dtReal34)) {
            displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
            break;
          }
        }
        break;
      }
      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34: {                                                      // unit values of one dimension have an order: 1 ft sorts before 1 m
        for(int i = s + 1; i < (s + n); ++i) {
          if(!unitValuesConform(s, i)) {
            displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
            break;
          }
        }
        break;
      }
      #endif // OPTION_UNIT_ALGEBRA
      case dtTime:
      case dtDate:
      case dtString: {
        for(int i = s + 1; i < (s + n); ++i) {
          if(getRegisterDataType(i) != getRegisterDataType(s)) {
            displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
            break;
          }
        }
        break;
    }
      default: {                                                                // complex numbers, matrices and configurations have no order
        displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
        break;
      }
    }
    if(lastErrorCode == ERROR_NONE) {
      sortReg(s, s + n - 1);
    }
  }
  else {
    displayCalcErrorMessage(lastErrorCode, ERR_REGISTER_LINE);
  }
}


void fnRegCopy(uint16_t unusedButMandatoryParameter) {
  bool_t f;
  uint16_t s, n, d;

  if((lastErrorCode = getRegParam(&f, &s, &n, &d)) == ERROR_NONE) {
    if(f) {
      doLoad(LM_REGISTERS_PARTIAL, s, n, d, manualLoad);
    }
    else {
      if(s > d) {
        for(int i = 0; i < n; ++i) {
          copySourceRegisterToDestRegister(s + i, d + i);
          if(lastErrorCode == ERROR_RAM_FULL) {
            return; // abort if not enough memory
          }
        }
      }
      else if(s < d) {
        for(int i = n - 1; i >= 0; --i) {
          copySourceRegisterToDestRegister(s + i, d + i);
          if(lastErrorCode == ERROR_RAM_FULL) {
            return; // abort if not enough memory
          }
        }
      }
    }
  }
  else {
    displayCalcErrorMessage(lastErrorCode, ERR_REGISTER_LINE);
  }
}


void fnRegSwap(uint16_t unusedButMandatoryParameter) {
  uint16_t s, n, d;

  if((lastErrorCode = getRegParam(NULL, &s, &n, &d)) == ERROR_NONE) {
    if((d < s + n) && (s < d + n)) { // overlap
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
    }
    else {
      for(int i = 0; i < n; ++i) {
        registerHeader_t savedRegisterHeader = globalRegister[s + i];
        globalRegister[s + i] = globalRegister[d + i];
        globalRegister[d + i] = savedRegisterHeader;
      }
    }
  }
  else {
    displayCalcErrorMessage(lastErrorCode, ERR_REGISTER_LINE);
  }
}


bool_t isFunctionAllowingNewVariable(uint16_t op) {
  switch(op) {
    case ITM_INPUT:
    case ITM_STO:
    case ITM_STOADD:
    case ITM_STOSUB:
    case ITM_STOMULT:
    case ITM_STODIV:
    case ITM_KEYQ:
    case ITM_M_DIM:
    case ITM_MVAR:
    case ITM_SOLVE:
    case ITM_CSOLVE:
    case ITM_PLTf:
    case ITM_F1DRV:
    case ITM_F2DRV:
    case ITM_STOCFG:
    case ITM_STOMAX:
    case ITM_STOMIN:
    case ITM_XtoALPHA:
    case ITM_Xex:
    case ITM_Yex:
    case ITM_Zex:
    case ITM_Tex:
    case ITM_INTEGRAL:
    case ITM_INTEGRAL_YX:
    case ITM_FOR:
    case ITM_FORYX:
    case ITM_FORTOP:
    case ITM_SET_42ALPHA:
    case ITM_SET_42ALPHAX:
      return true;

    default:
      return false;
  }
}
