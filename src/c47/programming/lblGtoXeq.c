// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors


/********************************************//**
 * \file lblGtoXeq.c
 ***********************************************/

#include "c47.h"

#if defined(ANDROID_BUILD)
  #include <android/log.h>
  #define LOG_TAG "R47Native"
  #define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#endif // defined(ANDROID_BUILD)

// Drop stale interrupt keys at top-level program start (a leftover key prior to pgm run can trip us). 1 = on, 0 = off.
#define CLEAR_KEYS_ON_PGM_START 0

void fnGoto(uint16_t label) {
  if(tam.mode || calcMode != CM_PEM) {
    if(dynamicMenuItem >= 0) {
      goToGlobalStep(label);
      return;
    }

    // Local Label 00 to 99 and A to l
    if(label <= LAST_LOCAL_LABEL) {
      // Search forwward for the the local label in the current program
      bool_t labelFound = false;
      uint16_t firstLabel = 0;
      uint16_t nextLabel = 0;
      uint16_t lbl;

      for(lbl=0; lbl<numberOfLabels; lbl++) {
        if(labelList[lbl].program > currentProgramNumber) {   // After the current program
          break;
        }
        if(labelList[lbl].program == currentProgramNumber) { // Within the current progrm
          if(labelList[lbl].step < 0 && *(labelList[lbl].labelPointer) == label &&  *(labelList[lbl].labelPointer - 1) == ITM_LBL) { // Is a local label and is the searched label
            if(!labelFound) {    // First label occurence in the current program
              firstLabel = lbl;
              labelFound = true;
            }
            uint16_t labelLocalStepNumber = (-labelList[lbl].step) - programList[currentProgramNumber - 1].step + 1;
            if(labelLocalStepNumber > currentLocalStepNumber) {
                nextLabel = lbl;  // First label occurence after the current program step
                break;
            }
          }
        }
      }
      // Goto local label found, if any
      if(labelFound) {   // If a local label found in the program
        lbl = (nextLabel != 0 ? nextLabel : firstLabel); // Will goto the first found label label after current program step or the first found label in teh program
        if(programRunStop == PGM_RUNNING) {
          currentLocalStepNumber = (-labelList[lbl].step) - programList[currentProgramNumber - 1].step + 1;
          currentStep = labelList[lbl].labelPointer - 1;
        }
        else {
          goToGlobalStep(-labelList[lbl].step);
        }
        return;
      }

      displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        if(label < REGISTER_X_IN_KS_CODE) {
          sprintf(errorMessage, "there is no local label %02u in current program", label);
        }
        else {
          sprintf(errorMessage, "there is no local label %c in current program", (label <= LAST_UC_LOCAL_LABEL ? 'A' + (label - 100) : 'a' + (label - FIRST_LC_LOCAL_LABEL)));
        }
        moreInfoOnError("In function fnGoto:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    else if(label >= FIRST_LABEL && label <= LAST_LABEL) { // Global or local named label
      if((label - FIRST_LABEL) < numberOfLabels) {
        goToGlobalStep(abs((int16_t)labelList[label - FIRST_LABEL].step));
        return;
      }
      else {
        displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          sprintf(errorMessage, "label ID %u out of range", label - FIRST_LABEL);
          moreInfoOnError("In function fnGoto:", errorMessage, NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
    }
    else {
      displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "invalid parameter %u", label);
        moreInfoOnError("In function fnGoto:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
  }
  else {
    insertStepInProgram(ITM_GTO);
  }
}



void goToGlobalStep(int32_t step) {
  if(dynamicMenuItem >= 0) {
    int16_t dupNum = 0;
    bool_t localLabel = (softmenu[softmenuStack[1].softmenuId].menuItem == -MNU_TAMLOCALLABEL);
    char *labelName = (char *)dynmenuGetLabelWithDup(dynamicMenuItem, &dupNum);

    if(*labelName == 0) {
      return;
    }
    if((softmenu[softmenuStack[0].softmenuId].menuItem != -MNU_PROG) && (softmenu[softmenuStack[0].softmenuId].menuItem != -MNU_PROGS)) {  // Don't apply the dupNum logic in configurable menus
      dupNum = 0;
    }
    uint16_t lbl = findNamedLabelWithDuplicate(labelName, dupNum, (localLabel ? LOCAL_LABELS : GLOBAL_LABELS));
    if(lbl == INVALID_VARIABLE) {
      return;
    }
    step = abs(labelList[lbl - FIRST_LABEL].step);
  }
  defineCurrentProgramFromGlobalStepNumber(step);
  currentLocalStepNumber = step - programList[currentProgramNumber - 1].step + 1;

  uint8_t *stepPointer = beginOfCurrentProgram;
  step = 1;
  while(true) {
    if(step == currentLocalStepNumber) {
      currentStep = stepPointer;
      break;
    }

    stepPointer = findNextStep(stepPointer);
    step++;
  }

  if(currentLocalStepNumber >= 3) {
    firstDisplayedLocalStepNumber = currentLocalStepNumber - 3;
    uint16_t numberOfSteps = getNumberOfSteps();
    if(firstDisplayedLocalStepNumber + 6 > numberOfSteps) {
      for(int i=3+currentLocalStepNumber-numberOfSteps; i>0; i--) {
        if(firstDisplayedLocalStepNumber > 0) {
          firstDisplayedLocalStepNumber--;
        }
      }
    }
    defineFirstDisplayedStep();
  }
  else {
    firstDisplayedLocalStepNumber = 0;
    firstDisplayedStep = beginOfCurrentProgram;
  }
}



void goToPgmStep(uint16_t program, uint16_t step) {
  int32_t globalStepNumber = programList[program - 1].step;
  goToGlobalStep(globalStepNumber + step - 1);
}



void fnGotoDot(uint16_t globalStepNumber) {
  goToGlobalStep((int16_t)globalStepNumber);
}




void fnExecute(uint16_t label) {
  if(programRunStop == PGM_RUNNING) {
    subroutineLevelHeader_t *oldCurrentSubroutineLevelData = currentSubroutineLevelData;
    allSubroutineLevels.numberOfSubroutineLevels += 1;
    currentSubroutineLevelData = isMemoryBlockAvailable(RAM_RESERVE_IN_BLOCKS, 1, 0.0f) ? allocC47Blocks(3) : NULL;
    if(currentSubroutineLevelData) {
      oldCurrentSubroutineLevelData->ptrToNextLevel = TO_C47MEMPTR(currentSubroutineLevelData);
      currentReturnProgramNumber = currentProgramNumber;
      currentReturnLocalStep = currentLocalStepNumber;
      currentNumberOfLocalRegisters = 0; // No local register
      currentNumberOfLocalFlags = 0; // No local flags
      currentSubroutineLevel = allSubroutineLevels.numberOfSubroutineLevels - 1;
      currentPtrToNextLevel = C47_NULL;
      currentPtrToPreviousLevel = TO_C47MEMPTR(oldCurrentSubroutineLevelData);
      currentLocalFlags = NULL;
      currentLocalRegisters = NULL;

      fnGoto(label);
      dynamicMenuItem = -1;
      if(lastErrorCode != ERROR_NONE) {
        fnReturn(0);
        fnBack(1);
      }
    }
    else {
      // OUT OF MEMORY
      // May occur if nested too deeply: we don't have tail recursion optimization
      currentSubroutineLevelData = oldCurrentSubroutineLevelData;
      allSubroutineLevels.numberOfSubroutineLevels -= 1;
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
    }
  }
  else {
    fnGoto(label);
    dynamicMenuItem = -1;
    if(lastErrorCode == ERROR_NONE) {
      if(tam.mode) {
        leaveTamModeIfEnabled();
        refreshScreen(2);
      }
      runProgram(false, INVALID_VARIABLE);
    }
  }
}

void fnExecutePlusSkip(uint16_t label) {
  fnExecute(label);
  if((programRunStop == PGM_RUNNING) && (lastErrorCode == ERROR_NONE)) {
    currentReturnLocalStep++;
  }
}

void fnReturn(uint16_t skip) {
  subroutineLevelHeader_t *oldCurrentSubroutineLevelData = currentSubroutineLevelData;
  uint16_t sizeToBeFreedInBlocks;

  /* Cancel INPUT */
  if(currentInputVariable != INVALID_VARIABLE) {
    currentInputVariable = INVALID_VARIABLE;
    screenUpdatingMode = SCRUPD_AUTO; // &= ~SCRUPD_MANUAL_STATUSBAR;
    refreshScreen(3);
      lcd_refresh();
  }

  /* A subroutine is running */
  if(currentSubroutineLevel > 0) {
    if(programRunStop == PGM_RUNNING) {
      currentProgramNumber = currentReturnProgramNumber;
      currentLocalStepNumber = currentReturnLocalStep + 1;
      defineCurrentStep();
    }
    else {
      uint16_t returnGlobalStepNumber = currentReturnLocalStep + programList[currentReturnProgramNumber - 1].step; // the next step
      goToGlobalStep(returnGlobalStepNumber);
    }

    if(skip > 0 && !isAtEndOfProgram(currentStep) && !isAtEndOfPrograms(currentStep)) {
      ++currentLocalStepNumber;
      currentStep = findNextStep(currentStep);
    }
    if(currentNumberOfLocalRegisters > 0) {
      allocateLocalRegisters(0);
      oldCurrentSubroutineLevelData = currentSubroutineLevelData;
    }
    sizeToBeFreedInBlocks = TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t)*(currentNumberOfLocalFlags > 0));
    currentSubroutineLevelData = TO_PCMEMPTR(currentPtrToPreviousLevel);
    freeC47Blocks(oldCurrentSubroutineLevelData, sizeToBeFreedInBlocks);
    currentPtrToNextLevel = C47_NULL;
    allSubroutineLevels.numberOfSubroutineLevels -= 1;

    currentLocalFlags = (currentNumberOfLocalFlags == 0 ? NULL : LOCAL_FLAGS_AFTER_SUBROUTINE_LEVEL_HEADER(currentSubroutineLevelData));
    currentLocalRegisters = (currentNumberOfLocalRegisters == 0 || currentNumberOfLocalFlags == 0 ? NULL : LOCAL_REGISTER_HEADERS_AFTER_LOCAL_FLAGS(currentLocalFlags));
  }

  /* Not in a subroutine */
  else {
    dynamicMenuItem = -1;  // to ensure return is correctly executed when picked from a dynamc menu
    if((lastFunc == ITM_RTNSTP) && (programRunStop == PGM_RUNNING)) { // 42 RTN rest on the instruction after the RTN when executed in a program
      // Rest one step past this RTN
      int32_t rtnGlobalStep = 1;
      for(uint8_t *stepScan = beginOfProgramMemory; stepScan != NULL && stepScan < currentStep; stepScan = findNextStep(stepScan)) {
        rtnGlobalStep++;
      }
      goToGlobalStep(rtnGlobalStep + 1);   // rest on the instruction after the RTN (next routine in the same main program)
    }
    else {
      goToPgmStep(currentProgramNumber, 1);
      pemCursorIsZerothStep = true;
    }
    cleanLocalFlagsAndRegisters();
  }
}

void fn42Return(uint16_t unusedButMandatoryParameter) {
    uint16_t previousLastFunc = lastFunc;
    lastFunc = ITM_RTNSTP;
    fnReturn(0);
    lastFunc = previousLastFunc;
}

void cleanLocalFlagsAndRegisters() {
    if(currentNumberOfLocalRegisters > 0) {
      allocateLocalRegisters(0);
    }
    if(currentNumberOfLocalFlags > 0) {
      reduceC47Blocks(currentSubroutineLevelData,
                      TO_BLOCKS(sizeof(subroutineLevelHeader_t) + sizeof(localFlags_t)),
                      TO_BLOCKS(sizeof(subroutineLevelHeader_t)));
      currentNumberOfLocalFlags = 0;
    }
    currentLocalFlags = NULL;
    currentLocalRegisters = NULL;
}

void fnRunProgram(uint16_t unusedButMandatoryParameter) {
  if(currentInputVariable != INVALID_VARIABLE) {
    if(currentInputVariable & 0x8000) {
      fnDropY(NOPARAM);
    }
    fnStore(currentInputVariable & 0x3fff);
    currentInputVariable = INVALID_VARIABLE;
  }
  dynamicMenuItem = -1;
  runProgram(false, INVALID_VARIABLE);
}



void fnStopProgram(uint16_t unusedButMandatoryParameter) {
  programRunStop = PGM_WAITING;
  screenUpdatingMode &= ~SCRUPD_MANUAL_STATUSBAR;
//  refreshStatusBar();
}



void fnFinish(uint16_t unusedButMandatoryParameter) {
  if(programRunStop != PGM_RUNNING) {                  // FINISH keyed in by hand has no string argument, so it does nothing, as REM does
    return;
  }
  char *msg = tmpStringLabelOrVariableName;
  int32_t len = 0;

  while(msg[len] != 0) {                                 // copy up to the errorMessage byte limit, stopping on a glyph boundary
    const int32_t step = (msg[len] & 0x80) ? 2 : 1;
    if(len + step >= ERROR_MESSAGE_LENGTH) {
      break;
    }
    len += step;
  }
  xcopy(errorMessage, msg, len);
  errorMessage[len] = 0;
  if(len > 0) {                                        // an empty string shows no message; the termination below still runs
    temporaryInformation = TI_FINISH;
  }
  const uint16_t theProgram = currentProgramNumber;  // the FINISH op's own program, read before the unwind moves the pointer
  forClearLoops();                                   // every open FOR gives up its row and its two local registers
  while(currentSubroutineLevel > 0) {                // every subroutine that has not returned is unwound, the same as an error does
    fnReturn(0);
  }
  cleanLocalFlagsAndRegisters();                     // the level the run started in gives up its locals
  programRunStop = PGM_STOPPED;                      // terminated, not paused: the ! icon is cleared and R/S does not resume it
  goToPgmStep(theProgram, 1);                        // the step pointer sits at the top of that program
}



static void _executeWithIndirectRegister(uint8_t *paramAddress, uint16_t op) {
  uint8_t opParam = *(uint8_t *)paramAddress;
  bool_t  tryAllocate = isFunctionAllowingNewVariable(op);
  if(opParam <= LAST_SPARE_REGISTERS_IN_KS_CODE) { // Local register from .00 to .98
      int16_t realParam = indirectAddressing(regKStoC(opParam), indirectionType(op), indexOfItems[op].tamMinMax >> TAM_MAX_BITS, indexOfItems[op].tamMinMax & TAM_MAX_MASK, tryAllocate);
      if(realParam != FAILED_INDIRECTION) {
        reallyRunFunction(op, realParam);
      }
  }
  else {
    sprintf(tmpString, "\nIn function _executeWithIndirectRegister: %s " STD_RIGHT_ARROW " %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
  }
}

static void _executeWithIndirectVariable(uint8_t *stringAddress, uint16_t op) {
  calcRegister_t regist;
  bool_t  tryAllocate = isFunctionAllowingNewVariable(op);
  getStringLabelOrVariableName(stringAddress);
  regist = findNamedVariable(tmpStringLabelOrVariableName);
  if(regist != INVALID_VARIABLE) {
      int16_t realParam = indirectAddressing(regist, indirectionType(op), indexOfItems[op].tamMinMax >> TAM_MAX_BITS, indexOfItems[op].tamMinMax & TAM_MAX_MASK, tryAllocate);
      if(realParam != FAILED_INDIRECTION) {
        reallyRunFunction(op, realParam);
      }
  }
  else {
    displayCalcErrorMessage(ERROR_UNDEF_SOURCE_VAR, ERR_REGISTER_LINE);
    #if defined(ANDROID_BUILD)
      LOGE("ERROR_UNDEF_SOURCE_VAR in _executeWithIndirectVariable: variable '%s' not found (op=%u)", tmpStringLabelOrVariableName, op);
    #endif // defined(ANDROID_BUILD)
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "string '%s' is not a named variable", tmpStringLabelOrVariableName);
      moreInfoOnError("In function _executeWithIndirectVariable:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }
}

static void _executeOp(uint8_t *paramAddress, uint16_t op, uint16_t paramMode) {
  uint8_t opParam = *(uint8_t *)(paramAddress++);
  bool_t tryAllocate = isFunctionAllowingNewVariable(op);

  switch(paramMode) {
    case PARAM_DECLARE_LABEL: {
      // nothing to do
      break;
      }

      case PARAM_LABEL: {
      if(opParam <= LAST_LOCAL_LABEL) { // Local label from 00 to 99 or from A to l
        reallyRunFunction(op, opParam);
      }
      else if((opParam == STRING_LABEL_VARIABLE) || (opParam == LOCAL_LABEL_VARIABLE)) {
        getStringLabelOrVariableName(paramAddress);
        calcRegister_t label = findNamedLabel(tmpStringLabelOrVariableName,opParam);
        if(label != INVALID_VARIABLE || op == ITM_LBLQ) {
          reallyRunFunction(op, label);
        }
        else {
          displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            sprintf(errorMessage, "string '%s' is not a named label", tmpStringLabelOrVariableName);
            moreInfoOnError("In function _executeOp:", errorMessage, NULL, NULL);
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        }
      }
      else if(opParam == INDIRECT_REGISTER) {
        _executeWithIndirectRegister(paramAddress, op);
      }
      else if(opParam == INDIRECT_VARIABLE) {
        _executeWithIndirectVariable(paramAddress, op);
      }
      else {
        sprintf(tmpString, "\nIn function _executeOp: case PARAM_LABEL, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
      }
      break;
      }

    case PARAM_FLAG: {
      if(opParam <= LAST_LOCAL_FLAG) { // Global flag from 00 to 99, Lettered flag from X to K, or Local flag from .00 to .31
        reallyRunFunction(op, opParam);
      }
      else if(FLAG_M <= opParam && opParam < FLAG_W) { // Lettered flag from M to W
         reallyRunFunction(op, opParam);
      }
      else if(opParam == SYSTEM_FLAG_NUMBER) {
        if(*paramAddress < 64) { // first 64 system flags
          reallyRunFunction(op, indexOfItems[(*paramAddress) + SFL_TDM24].param);
        }
        else { // other system flags
          reallyRunFunction(op, indexOfItems[((*paramAddress) & 0x3f) + SFL_MONIT].param);
        }
      }
      else if(opParam == INDIRECT_REGISTER) {
        _executeWithIndirectRegister(paramAddress, op);
      }
      else if(opParam == INDIRECT_VARIABLE) {
        _executeWithIndirectVariable(paramAddress, op);
      }
      else {
        sprintf(tmpString, "\nIn function _executeOp: case PARAM_FLAG, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
      }
      break;
      }

    case PARAM_NUMBER_8: {
      if(opParam <= (indexOfItems[op].tamMinMax & TAM_MAX_MASK)) { // Value from 0 to 99
        reallyRunFunction(op, opParam);
      }
      else if(opParam == INDIRECT_REGISTER) {
        _executeWithIndirectRegister(paramAddress, op);
      }
      else if(opParam == INDIRECT_VARIABLE) {
        _executeWithIndirectVariable(paramAddress, op);
      }
      else {
        sprintf(tmpString, "\nIn function _executeOp: case PARAM_NUMBER, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
      }
      break;
      }

    case PARAM_NUMBER_8_16: {
        if(opParam <= 249) { // Value from 0 to 249
          reallyRunFunction(op, opParam);
        }
        else if(opParam == CNST_BEYOND_250) { // Value from 250 to 499
          reallyRunFunction(op, 250 + *(paramAddress));
        }
        else if(opParam == INDIRECT_REGISTER) {
          _executeWithIndirectRegister(paramAddress, op);
        }
        else if(opParam == INDIRECT_VARIABLE) {
          _executeWithIndirectVariable(paramAddress, op);
        }
        else {
          sprintf(tmpString, "\nIn function _executeOp: case PARAM_NUMBER, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
        }
        break;
      }

    case PARAM_NUMBER_16: {
        if(isFunctionOldParam16(op)) {  // original Param16 functions without indirection support (little endian parameter)
          reallyRunFunction(op, opParam + 256 * *(paramAddress));
        }
        else {                        // new Param16 functions with indirection support (big endian parameter)
          if(opParam == INDIRECT_REGISTER) {
            _executeWithIndirectRegister(paramAddress, op);
          }
          else if(opParam == INDIRECT_VARIABLE) {
            _executeWithIndirectVariable(paramAddress, op);
          }
          else {
            reallyRunFunction(op, (opParam * 256) + *(paramAddress));
          }
        }
        break;
      }

    case PARAM_REGISTER:
    case PARAM_COMPARE: {
      if(opParam <= LAST_SPARE_REGISTERS_IN_KS_CODE) { // Global register from 00 to 99, Lettered register from X to K, or Local register from .00 to .98
        if(regInRange(regKStoC(opParam))) {
          reallyRunFunction(op, regKStoC(opParam));
        }
      }
      else if(opParam == STRING_LABEL_VARIABLE) {
        getStringLabelOrVariableName(paramAddress);
        calcRegister_t regist = findNamedVariable(tmpStringLabelOrVariableName);
        if(tryAllocate) {
          // Reuses the regist from findNamedVariable above; on a failed allocation regist stays INVALID_VARIABLE and is passed on.
          if(regist == INVALID_VARIABLE) {
            regist = allocateNamedVariableOnMiss(tmpStringLabelOrVariableName);
          }
          reallyRunFunction(op, regist);
        }
        else if(regist != INVALID_VARIABLE) {
          reallyRunFunction(op, regist);
        }
        else {
          displayCalcErrorMessage(ERROR_UNDEF_SOURCE_VAR, ERR_REGISTER_LINE);
          #if defined(ANDROID_BUILD)
            LOGE("ERROR_UNDEF_SOURCE_VAR in _executeOp: variable '%s' not found (op=%u)", tmpStringLabelOrVariableName, op);
          #endif // defined(ANDROID_BUILD)
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            sprintf(errorMessage, "string '%s' is not a named variable", tmpStringLabelOrVariableName);
            moreInfoOnError("In function _executeOp:", errorMessage, NULL, NULL);
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        }
      }
      else if(paramMode == PARAM_COMPARE && opParam == VALUE_0) {
        reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
        real34SetZero(REGISTER_REAL34_DATA(TEMP_REGISTER_1));
        reallyRunFunction(op, TEMP_REGISTER_1);
      }
      else if(paramMode == PARAM_COMPARE && opParam == VALUE_1) {
        reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
        real34SetOne(REGISTER_REAL34_DATA(TEMP_REGISTER_1));
        reallyRunFunction(op, TEMP_REGISTER_1);
      }
      else if(opParam == INDIRECT_REGISTER) {
        _executeWithIndirectRegister(paramAddress, op);
      }
      else if(opParam == INDIRECT_VARIABLE) {
        _executeWithIndirectVariable(paramAddress, op);
      }
      else {
        sprintf(tmpString, "\nIn function _executeOp: case PARAM_REGISTER / PARAM_COMPARE, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
      }
      break;
      }

    case PARAM_MENU: {
      if(opParam == STRING_LABEL_VARIABLE) {
        getStringLabelOrVariableName(paramAddress);
        int16_t menu_id = findMenu(tmpStringLabelOrVariableName);
        if(tryAllocate) {
          reallyRunFunction(op, findOrAllocateNamedVariable(tmpStringLabelOrVariableName));
        }
        else if(menu_id != INVALID_MENU) {
          reallyRunFunction(op, menu_id);
        }
        else {
          displayCalcErrorMessage(ERROR_UNDEF_MENU, ERR_REGISTER_LINE);
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            sprintf(errorMessage, "string '%s' is not a menu name", tmpStringLabelOrVariableName);
            moreInfoOnError("In function _executeOp:", errorMessage, NULL, NULL);
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        }
      }
      else if(opParam == INDIRECT_REGISTER) {
        _executeWithIndirectRegister(paramAddress, op);
      }
      else if(opParam == INDIRECT_VARIABLE) {
        _executeWithIndirectVariable(paramAddress, op);
      }
      else {
        sprintf(tmpString, "\nIn function _executeOp: case PARAM_REGISTER / PARAM_COMPARE, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
      }
      break;
      }

    case PARAM_SKIP_BACK:
      case PARAM_SHUFFLE: {
      reallyRunFunction(op, opParam);
      break;
      }

      default: {
      sprintf(tmpString, "\nIn function _executeOp: paramMode %u is not valid!\n", paramMode);
  }
}
  }

static void _putLiteral(uint8_t *literalAddress) {
  switch(*(literalAddress++)) {
      case BINARY_SHORT_INTEGER: {
      uint8_t base = *(literalAddress++);

      if(isShortIntegerBase(base)) {
        liftStack();
        setSystemFlag(FLAG_ASLIFT);
        reallocateRegister(REGISTER_X, dtShortInteger, 0, base);
        xcopy(getRegisterDataPointer(REGISTER_X), literalAddress, TO_BYTES(SHORT_INTEGER_SIZE_IN_BLOCKS));
      }
      else {
        displayCalcErrorMessage(ERROR_INVALID_INTEGER_INPUT, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          sprintf(errorMessage, "base %" PRIu8 ", the base of the integer must be from 2 to 16!", base);
          sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "program %" PRIu16 ", step %" PRIu16 ":", currentProgramNumber, currentLocalStepNumber);
          moreInfoOnError("In function _putLiteral:", errorMessage + ERROR_MESSAGE_LENGTH/2, errorMessage, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
      break;
      }

      //case BINARY_LONG_INTEGER: {
    //  break;
      //}

      case BINARY_REAL34: {
      real34_t realLiteral;
      xcopy(&realLiteral, literalAddress, REAL34_SIZE_IN_BYTES);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      convertReal34ToReal34Register(&realLiteral, REGISTER_X);
      break;
      }

      case BINARY_COMPLEX34: {
        complex34_t complexLiteral;
        liftStack();
        setSystemFlag(FLAG_ASLIFT);
        reallocateRegister(REGISTER_X, dtComplex34, 0, amNone);
        xcopy(VARIABLE_REAL34_DATA(&complexLiteral), literalAddress                       , REAL34_SIZE_IN_BYTES);
        xcopy(VARIABLE_IMAG34_DATA(&complexLiteral), literalAddress + REAL34_SIZE_IN_BYTES, REAL34_SIZE_IN_BYTES);
        complex34Copy(&complexLiteral, REGISTER_COMPLEX34_DATA(REGISTER_X));
        break;
      }

      //case BINARY_DATE: {
      //  break;
      //}

      //case BINARY_TIME: {
      //  break;
      //}

      case STRING_SHORT_INTEGER: {
        uint8_t base = *literalAddress;
        longInteger_t val;
        longIntegerInit(val);

        getStringLabelOrVariableName(literalAddress + 1);
        // The digits have no value in a base outside 2 to 16, so the literal is refused, as closeNIM refuses it: another base would give another number.
        if(isShortIntegerBase(base) && stringToLongInteger(tmpStringLabelOrVariableName, base, val) == 0) {  // Valid short integer string
          liftStack();
          setSystemFlag(FLAG_ASLIFT);
          convertLongIntegerToShortIntegerRegister(val, (uint32_t)(*literalAddress), REGISTER_X);
        }
        else {
          displayCalcErrorMessage(ERROR_INVALID_INTEGER_INPUT, ERR_REGISTER_LINE);
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            sprintf(errorMessage, "string %s contain a digit not allowed in base %d!", tmpStringLabelOrVariableName, base);
            sprintf(errorMessage + ERROR_MESSAGE_LENGTH/2, "program %" PRIu16 ", step %" PRIu16 ":", currentProgramNumber, currentLocalStepNumber);
            moreInfoOnError("In function _putLiteral:", errorMessage + ERROR_MESSAGE_LENGTH/2, errorMessage, NULL);
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        }
        longIntegerFree(val);
      break;
      }

      case STRING_LONG_INTEGER: {
        longInteger_t val;
        longIntegerInit(val);

        getStringLabelOrVariableName(literalAddress);
        stringToLongInteger(tmpStringLabelOrVariableName, 10, val);
        liftStack();
        setSystemFlag(FLAG_ASLIFT);
        convertLongIntegerToLongIntegerRegister(val, REGISTER_X);

        longIntegerFree(val);
        break;
      }

      case STRING_REAL34: {
      getStringLabelOrVariableName(literalAddress);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
      stringToReal34(tmpStringLabelOrVariableName, REGISTER_REAL34_DATA(REGISTER_X));
      break;
      }

      case STRING_UNIT_REAL34: {              // the number before the underscore lands in X as a plain real, the unit typed after it is attached as UENTRY does; L is not touched;
        char *underscore;                     // a build without the algebra lands the number alone, as with a unit value from a state file
        getStringLabelOrVariableName(literalAddress);
        underscore = strchr(tmpStringLabelOrVariableName, '_');
        if(underscore != NULL) {
          *underscore = 0;
        }
        liftStack();
        setSystemFlag(FLAG_ASLIFT);
        reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
        stringToReal34(tmpStringLabelOrVariableName, REGISTER_REAL34_DATA(REGISTER_X));
        #if defined(OPTION_UNIT_ALGEBRA)
          if(underscore != NULL) {
            unitAttachTyped(underscore + 1);
          }
        #endif // OPTION_UNIT_ALGEBRA
        break;
      }

      case STRING_ANGLE_RADIAN:
      case STRING_ANGLE_GRAD:
      case STRING_ANGLE_DEGREE:
      case STRING_ANGLE_MULTPI: {
        getStringLabelOrVariableName(literalAddress);
        liftStack();
        setSystemFlag(FLAG_ASLIFT);
        reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
        stringToReal34(tmpStringLabelOrVariableName, REGISTER_REAL34_DATA(REGISTER_X));
        int tmpAngle;
        switch(*(literalAddress - 1)) {
          case STRING_ANGLE_RADIAN: tmpAngle = amRadian; break;
          case STRING_ANGLE_GRAD:   tmpAngle = amGrad; break;
          case STRING_ANGLE_DEGREE: tmpAngle = amDegree; break;
          case STRING_ANGLE_MULTPI: tmpAngle = amMultPi; break;
          default: tmpAngle = amNone; break;
        }
        setRegisterAngularMode(REGISTER_X, tmpAngle);
        break;
      }


      case STRING_COMPLEX34: {
        char *imag = tmpStringLabelOrVariableName;
        getStringLabelOrVariableName(literalAddress);
        while(*imag != 'i' && *imag != 0) {
          ++imag;
        }
        if(*imag == 'i') {
          if(imag > tmpStringLabelOrVariableName && *(imag - 1) == '-') {
            *imag = '-';
            *(imag - 1) = 0;
          }
          else if(imag > tmpStringLabelOrVariableName && *(imag - 1) == '+') {
            *imag = 0;
            *(imag - 1) = 0;
            ++imag;
          }
          else {
            *imag = 0;
          }
        }
        liftStack();
        setSystemFlag(FLAG_ASLIFT);
        reallocateRegister(REGISTER_X, dtComplex34, 0, amNone);
        stringToReal34(tmpStringLabelOrVariableName, REGISTER_REAL34_DATA(REGISTER_X));
        stringToReal34(imag,                         REGISTER_IMAG34_DATA(REGISTER_X));
        break;
      }

      case STRING_LABEL_VARIABLE: {
      getStringLabelOrVariableName(literalAddress);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      reallocateRegister(REGISTER_X, dtString, TO_BLOCKS(stringByteLength(tmpStringLabelOrVariableName) + 1), amNone);
      xcopy(REGISTER_STRING_DATA(REGISTER_X), tmpStringLabelOrVariableName, stringByteLength(tmpStringLabelOrVariableName) + 1);
      break;
      }

      case STRING_DATE: {
      getStringLabelOrVariableName(literalAddress);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      reallocateRegister(REGISTER_X, dtDate, 0, amNone);
      stringToReal34(tmpStringLabelOrVariableName, REGISTER_REAL34_DATA(REGISTER_X));
      julianDayToInternalDate(REGISTER_REAL34_DATA(REGISTER_X), REGISTER_REAL34_DATA(REGISTER_X));
      break;
      }

      case STRING_TIME: {
      getStringLabelOrVariableName(literalAddress);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
      stringToReal34(tmpStringLabelOrVariableName, REGISTER_REAL34_DATA(REGISTER_X));
      hmmssInRegisterToSeconds(REGISTER_X);
      break;
      }

      case STRING_ANGLE_DMS: {
      getStringLabelOrVariableName(literalAddress);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      reallocateRegister(REGISTER_X, dtReal34, 0, amDMS);
      stringToReal34(tmpStringLabelOrVariableName, REGISTER_REAL34_DATA(REGISTER_X));
      real34FromDmsToDeg(REGISTER_REAL34_DATA(REGISTER_X), REGISTER_REAL34_DATA(REGISTER_X));
      break;
      }

    default: {
        #if !defined(DMCP_BUILD)
        printf("\nERROR: in _putLiteral() %u is not an acceptable parameter for ITM_LITERAL!\n", *(literalAddress - 1));
        printf("At address ram + %" PRIu32 "\n", (uint32_t)((literalAddress - 1) - (uint8_t *)ram));
      #endif // !DMCP_BUILD
    }
  }
}



int16_t executeOneStep(uint8_t *step) {
  uint8_t * const stepBegin = step;
  uint16_t op;

  op = *(step++);
  if(op & 0x80) {
    op &= 0x7f;
    op <<= 8;
    op |= *(step++);
  }

  // Stop before the trace below and the switch, both of which index indexOfItems[op].
  if(op >= LAST_ITEM && op != 0x7fff) { // 0x7fff is .END., handled by its own case
    displayCalcErrorMessage(ERROR_UNDEFINED_OPCODE, ERR_REGISTER_LINE);
    return 0;
  }

  #if defined(OPTION_IR_PRINTING)
    printTrace(op, NOPARAM);
  #endif //OPTION_IR_PRINTING

    #if defined(PC_BUILD) && defined(DEBUG_EXECUTE)
      printf("   >>>  executeOneStep: §%i§%s§%s§\n", op, indexOfItems[(op)].itemCatalogName, indexOfItems[(op)].itemSoftmenuName);
    #endif // PC_BUILD


  switch(op) {
    case ITM_GTO:         //     2
    case ITM_XEQ:         //     3
    case ITM_BACK:        //  1412
    case ITM_CASE:        //  1418
    case ITM_SKIP: {      //  1603
      uint8_t previousErrorCodeMeM = previousErrorCode;
      _executeOp(step, op, (indexOfItems[op].status & PTP_STATUS) >> 9);
      previousErrorCode = previousErrorCodeMeM;
      return -1;
      }

    case ITM_RTN:         //     4
    case ITM_END:         //  1458
    case ITM_RTNP1:       //  1579
    case ITM_RTNSTP: {    //  2799
      runFunction(op);
      return 0;
    }

    case ITM_IF:          //  2920
    case ITM_ELSE:        //  2921
    case ITM_ENDIF:       //  2922
    case ITM_DO:          //  2924
    case ITM_WHILE:       //  2925
    case ITM_ENDDO:       //  2926
    case ITM_REPEAT:      //  2935
    case ITM_UNTIL: {     //  2936
      _executeOp(step, op, PARAM_SKIP_BACK); // each carries the number of its structure, an operand type with no indirect form
      return -1;
    }

    case ITM_NEXT: {      //  2928
      _executeOp(step, op, PARAM_REGISTER); // NEXT places the step pointer itself, back to its FOR on a further pass and past itself on the last one
      return -1;
    }

    case ITM_FORTOP: {    //  2938
      _executeOp(step, op, PARAM_REGISTER); // FORTOP places the step pointer itself, into the body or past its NEXT when the start is already past the end
      return -1;
    }

    case 0x7fff: {        // 32767  .END.
      screenUpdatingMode = SCRUPD_AUTO;
      fnReturn(0);
      return 0;
    }

    case ITM_SOLVE:       //  1608
    case ITM_CSOLVE: {    //  2733
      currentSolverStatus &= ~SOLVER_STATUS_USES_FORMULA;
      _executeOp(step, op, PARAM_REGISTER);
      if(temporaryInformation == TI_SOLVER_FAILED) {
        if(lastErrorCode == ERROR_SOLVER_ABORT || lastErrorCode == ERROR_NESTING_TOO_DEEP) {   // abort: keep the error so the loop halts on the SOLVE step (like INT); no not-found skip
          return 0;
        }
        lastErrorCode = ERROR_NONE;
        // A STRUCT token next takes the step: an IF or WHILE reports the missing condition, and the other four must not be skipped.
        return structNoLegacySkip(stepBegin) ? 1 : 2;
      }
      else {
        return 1;
      }
    }

    default: {
      switch(indexOfItems[op].status & PTP_STATUS) {
        case PTP_NONE: {
          runFunction(op);
          break;
        }

        case PTP_DECLARE_LABEL: {
          return 1;
        }

        case PTP_DISABLED: {
          displayCalcErrorMessage(ERROR_NON_PROGRAMMABLE_COMMAND, ERR_REGISTER_LINE);
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            moreInfoOnError("In function executeOneStep:", "non-programmable function", indexOfItems[op].itemCatalogName, "appeared in the program!");
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
          return 0;
        }

        case PTP_LITERAL: {
          _putLiteral(step);
          return 1;
        }

        case PTP_REM: {
          if(op == ITM_42STRING) {
            if(*step++ == STRING_LABEL_VARIABLE) {
              getStringLabelOrVariableName(step);
              fn42Alpha(NOPARAM);
            }
          }
          else if(op == ITM_42APPEND) {
            if(*step++ == STRING_LABEL_VARIABLE) {
              if(getRegisterDataType(alphaRegister) != dtString) {
                displayCalcErrorMessage(ERROR_NO_STRING_IN_ALPHA_REGISTER, ERR_REGISTER_LINE);
                #if (EXTRA_INFO_ON_CALC_ERROR == 1)
                  sprintf(errorMessage, "cannot use 42append on %s", getRegisterDataTypeName(alphaRegister, true, false));
                  moreInfoOnError("In function executeOneStep:", errorMessage, NULL, NULL);
                #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
                return 0;
              }
              getStringLabelOrVariableName(step);
              fn42Append(NOPARAM);
            }
          }
          else if(op == ITM_FINISH) {
            if(*step++ == STRING_LABEL_VARIABLE) {
              getStringLabelOrVariableName(step);
              fnFinish(NOPARAM);
              return -1; // fnFinish has stopped the run and set the step pointer; the engine must not advance it
            }
          }
          else {  // REM
                  // just ignore it
          }
          return 1;
        }

        case PTP_KEYG_KEYX: {
          _executeOp(step, op, PARAM_NUMBER_8);
          break;
        }

        default: {
          _executeOp(step, op, (indexOfItems[op].status & PTP_STATUS) >> 9);
        }
      }
      #if defined(OPTION_IR_PRINTING)
      //  if(getSystemFlag(FLAG_TRACE) && (indexOfItems[op].status & RESULT_IN_X)) {  // Trace X if function returns result in X
      //    printTraceX(LINE_FULL);
      //  }
      #endif //OPTION_IR_PRINTING
      if(temporaryInformation != TI_TRUE && temporaryInformation != TI_FALSE) { // not a test, so the legacy rule below does not apply
        return 1;
      }
      uint16_t fusedOp = structFusedOp(stepBegin);
      if(fusedOp == 0) {
        // The legacy rule: a false test skips the step after it. A STRUCT token is never skipped, since a skipped ENDDO or ELSE breaks the structure
        // with no message. There is no IF or WHILE after this step, so only the other four have to be asked about.
        return (temporaryInformation == TI_FALSE && !structStepIsJumpTarget(findNextStep(stepBegin))) ? 2 : 1;
      }
      // A test with IF or WHILE directly after it runs as one action: that step executes on this pass, from here. Nothing runs between the two steps, so the
      // answer passes straight to it. An IF or WHILE reached any other way has no answer and stops with the error.
      currentStep = findNextStep(stepBegin);
      currentLocalStepNumber++;
      _executeOp(currentStep + 2, fusedOp, PARAM_SKIP_BACK); // both are two-byte op codes, so the number is the third byte
      return -1;
    }
  }
}



void runProgram(bool_t singleStep, uint16_t menuLabel) {
  bool_t nestedEngine = (programRunStop == PGM_RUNNING);
  uint16_t startingSubLevel = (nestedEngine && menuLabel == INVALID_VARIABLE) ? currentSubroutineLevel : 0;
  #if (CLEAR_KEYS_ON_PGM_START == 1)
    if(!nestedEngine && !singleStep) {   // top-level run start: drop stale keys so the per-step keys buffers start clean
      key_pop_all();
      clearKeyBuffer();
    }
  #endif // (CLEAR_KEYS_ON_PGM_START == 1)
  lastErrorCode = ERROR_NONE;
  hourGlassIconEnabled = true;
  programRunStop = PGM_RUNNING;
  // a top level run start is a fresh load step, so the first dispatches sample undelayed; solver and grapher evaluations re-enter per evaluation and keep the schedule
  if(!nestedEngine && !singleStep && !getSystemFlag(FLAG_INTING) && !getSystemFlag(FLAG_SOLVING) && !graphAccActive) {
    resetVbatSampleSchedule();
  }

  if(!getSystemFlag(FLAG_INTING) && !getSystemFlag(FLAG_SOLVING) && !graphAccActive) {
    screenUpdatingMode = SCRUPD_AUTO;
    screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
    showHideHourGlass();               // paints the P; a set SCRUPD_MANUAL_STATUSBAR makes it return unpainted, so it must follow the screenUpdatingMode writes above
    if(!nestedEngine && !singleStep) {
      lcd_refresh();                   // a run that draws nothing pushes only the status bar until it stops, so the rows the R/S or XEQ release marked go out
    }
  }

  if(menuLabel != INVALID_VARIABLE) {
    fnBack(1);
    if(menuLabel & 0x8000) {
      fnExecute(menuLabel & 0x7fff);
    }
    else {
      fnGoto(menuLabel & 0x7fff);
    }
  }

  while(1) {
    int16_t stepsToBeAdvanced;
    uint16_t subLevel = currentSubroutineLevel;
    uint16_t opCode = *currentStep;
    currentInputVariable = INVALID_VARIABLE; // INPUT is already executed
    if(opCode & 0x80) {
      opCode = ((uint16_t)(opCode & 0x7F) << 8) | *(currentStep + 1);
    }
    if(temporaryInformation == TI_TRUE || temporaryInformation == TI_FALSE || temporaryInformation == TI_SOLVER_FAILED || (opCode != ITM_RTN && opCode != ITM_RTNSTP && opCode != ITM_STOP && opCode != ITM_END && opCode != ITM_SNAP && opCode != 0x7fff)) {
      temporaryInformation = TI_NO_INFO;
    }
    stepsToBeAdvanced = executeOneStep(currentStep);
    #if defined(ANDROID_BUILD)
      extern void yieldToAndroid(void);
      static int stepCount = 0;
      if(++stepCount >= 10) {
        stepCount = 0;
        yieldToAndroid();
      }
    #endif // defined(ANDROID_BUILD)
    if((lastErrorCode != ERROR_NONE) && (getSystemFlag(FLAG_IGN1ER))) {  // to catch an opcode parameter error detected before reallyRunFunction is called
      lastErrorCode = ERROR_NONE;
      clearSystemFlag(FLAG_IGN1ER);
    }
    if(lastErrorCode == ERROR_NONE) {
      switch(stepsToBeAdvanced) {
        case -1: { // Already the pointer is set
          break;
        }

        case 0: { // End of the routine
          if(subLevel == startingSubLevel) {
            goto stopProgram;
          }
          break;
        }

        default: { // Find the next step
          if(programRunStop != PGM_STOPPED) {
            fnSkip((uint16_t)(stepsToBeAdvanced - 1));
          }
          break;
        }
      }
    }
    else {
      break;
    }
      static uint32_t keyPollUptimeSlot = 0; // probe the key buffer when the ~128 ms uptime slot changes: the ~1500-cycle probe is skipped in fast loops for a
      // ~94-cycle uptime read, heavy steps keep per-step R/S response, and long operations self-poll via exitKeyWaiting(); the full 32-bit slot compare costs the
      // same as a one-bit flip test (the M4 barrel shifter folds the >>7 into the compare) and has no alias period: a one-bit test goes blind on any step near an
      // even multiple of 256 ms (a 256/512/1024 ms step never flips bit 7) and then never probes at all
      if(!nestedEngine) { // only the outermost engine polls the keyboard; nested engines skip the poll and the uptime read
        const uint32_t uptimeSlot = getUptimeMs() >> 7;
        if(uptimeSlot != keyPollUptimeSlot) {
          keyPollUptimeSlot = uptimeSlot;
          int key = C47PopKeyNoBuffer(DISPLAY_WAIT_FOR_RELEASE) + 1;
//        int key = key_pop();
//        key = convertKeyCode(key);
          if(key == 36 || key == 33 ) {  //JM R/S or EXIT
            programRunStop = PGM_WAITING;
            screenUpdatingMode = SCRUPD_AUTO;
            if(getSystemFlag(FLAG_INTING) || getSystemFlag(FLAG_SOLVING)) {
              displayCalcErrorMessage(ERROR_SOLVER_ABORT, ERR_REGISTER_LINE);
            }
            refreshScreen(1);
            lcd_refresh();
            fnTimerStart(TO_KB_ACTV, TO_KB_ACTV, PROGRAM_KB_ACTV);
            wait_for_key_release(0);
            key_pop();
            break;
          }
          else if(key > 0) {
            setLastKeyCode(key);
          }
        }
      }
    if(programRunStop != PGM_RUNNING) {
      break;
    }
    if(singleStep) {
      break;
    }
    screenUpdatingMode = SCRUPD_AUTO;
    screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
  }

stopProgram:
  if(programRunStop == PGM_RUNNING && !nestedEngine) {
    programRunStop = PGM_STOPPED;
  }
  if(lastErrorCode != ERROR_NONE && !nestedEngine && engineNestingDepth == 0) {
    thereIsSomethingToUndo = false;  // a top-level program stopped by an error leaves the stack at the error point; its launcher (XEQ, R/S) must not undo it to the pre-run state
  }
  if(lastErrorCode == ERROR_RAM_FULL && !nestedEngine && engineNestingDepth == 0) {
    // The return levels are released, so that memory is available again. The program stays at the step of the error.
    uint16_t origLocalStepNumber = currentLocalStepNumber;
    uint16_t origProgramNumber = currentProgramNumber;
    uint8_t *origStep = currentStep;
    while(currentSubroutineLevel > 0) {
      fnReturn(0);
    }
    cleanLocalFlagsAndRegisters();
    currentLocalStepNumber = origLocalStepNumber;
    currentProgramNumber = origProgramNumber;
    currentStep = origStep;
  }
  if(programRunStop != PGM_RUNNING) {
    entryStatus &= 0xfe;
  }
  if(!nestedEngine) {
    stackWatermarkAfterDispatch();                               // the run's own end, ahead of the statusbar repaint so that repaint's frames are not counted
    // Force a full statusbar repaint on every halt path and clear the one-time skip bit so the bar is current despite the cadence throttling in reallyRunFunction().
    // A program-set manual statusbar mode is left as is.
    forceSBupdate();
    screenUpdatingMode &= ~SCRUPD_SKIP_STATUSBAR_ONE_TIME;
  }
  if(!getSystemFlag(FLAG_INTING) && !getSystemFlag(FLAG_SOLVING) && !graphAccActive) {
    showHideHourGlass();
    if(temporaryInformation == TI_VIEW_REGISTER) {
      screenUpdatingMode |= SCRUPD_SKIP_STACK_ONE_TIME;
    }
    if(graphToRemainOnScreen && calcMode == CM_NORMAL) {
      calcMode = CM_GRAPH;
    }
    if(screenUpdatingMode == SCRUPD_AUTO && !singleStep) {
      refreshScreen(4);
    }
  }
  return;
}



void execProgram(uint16_t label) {
  uint16_t origLocalStepNumber = currentLocalStepNumber;
  uint16_t origProgramNumber = currentProgramNumber;   // the nested run repoints to the function's program; restore it too so the caller (and the final return to the system) stays in the right program
  uint16_t origSubroutineLevel = currentSubroutineLevel;
  uint8_t *origStep = currentStep;
  fnExecute(label);
  if(programRunStop == PGM_RUNNING && (getSystemFlag(FLAG_INTING) || getSystemFlag(FLAG_SOLVING) || (currentSolverStatus & SOLVER_STATUS_RPN_GRAPHER))) {
    runProgram(false, INVALID_VARIABLE);
    // fnExecute above pushed one subroutine level to run the body, which the body's own RTN pops. A level still standing here means that RTN was never reached,
    // which is what an error does, so it is popped here: left standing it stops the calling program's own RTN from matching and that program then never ends.
    while(currentSubroutineLevel > origSubroutineLevel) {
      fnReturn(0);
    }
    currentLocalStepNumber = origLocalStepNumber;
    currentProgramNumber = origProgramNumber;
    currentStep = origStep;
  }
}



void fnCheckLabel(uint16_t label) {
  if(dynamicMenuItem >= 0) {
    label = findNamedLabel(dynmenuGetLabel(dynamicMenuItem),ALL_LABELS);
  }

  // Local Label 00 to 99 and A to l
  if(label <= LAST_LOCAL_LABEL) {
    // Search for local label
    for(uint16_t lbl=0; lbl<numberOfLabels; lbl++) {
      if(labelList[lbl].program == currentProgramNumber && labelList[lbl].step < 0 && *(labelList[lbl].labelPointer) == label &&  *(labelList[lbl].labelPointer - 1) == ITM_LBL) { // Is in the current program and is a local label and is the searched label
        temporaryInformation = TI_TRUE;
        return;
      }
    }
    temporaryInformation = TI_FALSE;
  }
  else if(label >= FIRST_LABEL && label <= LAST_LABEL) { // Global named label
    if((label - FIRST_LABEL) < numberOfLabels) {
      temporaryInformation = TI_TRUE;
      return;
    }
    temporaryInformation = TI_FALSE;
  }
  else {
    temporaryInformation = TI_FALSE;
  }
}



void fnIsTopRoutine(uint16_t unusedButMandatoryParameter) {
  /* A subroutine is running */
  if(currentSubroutineLevel > 0) {
    temporaryInformation = TI_FALSE;
  }

  /* Not in a subroutine */
  else {
    temporaryInformation = TI_TRUE;
  }
}
