// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#include "c47.h"

void fnClX(uint16_t unusedButMandatoryParameter) {
  clearRegister(REGISTER_X);
}



void fnClearStack(uint16_t unusedButMandatoryParameter) {
  for(calcRegister_t regist=REGISTER_X; regist<=getStackTop(); regist++) {
    clearRegister(regist);
  }
  calcModeNormal();                                            // a cleared stack is only visible on the normal screen; nothing here halts a running program
}



void liftStack(void) {
  if(!isMemoryBlockAvailable(REAL34_SIZE_IN_BLOCKS, 1, 0.0f)) {
    displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
    return;
  }
  if(getSystemFlag(FLAG_ASLIFT)) {
    if(currentInputVariable != INVALID_VARIABLE) {
      currentInputVariable |= 0x8000;
    }
    freeRegisterData(getStackTop());
    for(uint16_t i=getStackTop(); i>REGISTER_X; i--) {
      globalRegister[i] = globalRegister[i-1];
    }
  }
  else {
    freeRegisterData(REGISTER_X);
  }

  setRegisterDataPointer(REGISTER_X, allocC47Blocks(REAL34_SIZE_IN_BLOCKS));
  setRegisterDataType(REGISTER_X, dtReal34, amNone);
}



void _Drop(calcRegister_t reg) {
  if(reg == getStackTop()) {
    return;
  }
  freeRegisterData(reg);
  for(uint16_t i=reg; i<getStackTop(); i++) {
    globalRegister[i] = globalRegister[i+1];
  }

  uint16_t sizeInBlocks = getRegisterFullSizeInBlocks(getStackTop());
  void *dataPtr = allocC47Blocks(sizeInBlocks);
  if(dataPtr) {
    setRegisterDataPointer(getStackTop() - 1, dataPtr);
    xcopy(getRegisterDataPointer(getStackTop() - 1), getRegisterDataPointer(getStackTop()), TO_BYTES(sizeInBlocks));
  }
  else {
    lastErrorCode = ERROR_RAM_FULL;
  }
}

void fnDrop(uint16_t unusedButMandatoryParameter) {
  _Drop(REGISTER_X);
}

void fnDropY(uint16_t unusedButMandatoryParameter) {
  _Drop(REGISTER_Y);
}

void fnDropZ(uint16_t unusedButMandatoryParameter) {
  _Drop(REGISTER_Z);
}

void fnDropT(uint16_t unusedButMandatoryParameter) {
  _Drop(REGISTER_T);
}

void fnDropN(uint16_t number) {
  for(int n = 0; n < min(8, number); n++) {
    _Drop(REGISTER_X);
  }
}


void fnRollUp(uint16_t unusedButMandatoryParameter) {
  registerHeader_t savedRegisterHeader = globalRegister[getStackTop()];

  for(uint16_t i=getStackTop(); i>REGISTER_X; i--) {
    globalRegister[i] = globalRegister[i-1];
  }
  globalRegister[REGISTER_X] = savedRegisterHeader;
}



void fnRollDown(uint16_t unusedButMandatoryParameter) {
  registerHeader_t savedRegisterHeader = globalRegister[REGISTER_X];

  for(uint16_t i=REGISTER_X; i<getStackTop(); i++) {
    globalRegister[i] = globalRegister[i+1];
  }
  globalRegister[getStackTop()] = savedRegisterHeader;
}



void fnDisplayStack(uint16_t numberOfStackLines) {
  displayStack = numberOfStackLines;
}


static void _swapRegs(uint16_t srcReg, uint16_t regist) {
  registerHeader_t savedRegisterHeader = globalRegister[srcReg];

  if(regist <= LAST_GLOBAL_REGISTER) {
    globalRegister[srcReg] = globalRegister[regist];
    globalRegister[regist] = savedRegisterHeader;
  }

  else if(regist < FIRST_NAMED_VARIABLE + numberOfNamedVariables) {
    globalRegister[srcReg] = allNamedVariables[regist - FIRST_NAMED_VARIABLE].header;
    allNamedVariables[regist - FIRST_NAMED_VARIABLE].header = savedRegisterHeader;
  }

  else if(regist < FIRST_LOCAL_REGISTER + currentNumberOfLocalRegisters) {
    globalRegister[srcReg] = currentLocalRegisters[regist - FIRST_LOCAL_REGISTER];
    currentLocalRegisters[regist - FIRST_LOCAL_REGISTER] = savedRegisterHeader;
  }

  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    else if(regist <= LAST_LOCAL_REGISTER) {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      sprintf(errorMessage, "local register .%02d", regist - FIRST_LOCAL_REGISTER);
      moreInfoOnError("In function _swapRegs:", errorMessage, "is not defined!", NULL);
    }
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)

  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    else {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      sprintf(errorMessage, "register %d", regist);
      moreInfoOnError("In function _swapRegs:", errorMessage, "is unsupported!", NULL);
    }
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
}


void fnSwapX(uint16_t regist) {
  _swapRegs(REGISTER_X, regist);
}


void fnSwapY(uint16_t regist) {
  _swapRegs(REGISTER_Y, regist);
}


void fnSwapZ(uint16_t regist) {
  _swapRegs(REGISTER_Z, regist);
}


void fnSwapT(uint16_t regist) {
  _swapRegs(REGISTER_T, regist);
}


void fnSwapN(uint16_t number) {
  for(int n = 0; n < min(4, number); n++) {
  _swapRegs(REGISTER_X + n, REGISTER_X + number + n);
  }
}


void fnDupN(uint16_t number) {
  for(int n = 0; n < min(4, number); n++) {
    setSystemFlag(FLAG_ASLIFT);
    fnRecall(REGISTER_X + (number - 1));
  }
}


void fnSwapXY(uint16_t unusedButMandatoryParameter) {
  registerHeader_t savedRegisterHeader = globalRegister[REGISTER_X];

  globalRegister[REGISTER_X] = globalRegister[REGISTER_Y];
  globalRegister[REGISTER_Y] = savedRegisterHeader;
}

void fnShuffle(uint16_t regist_order) {
  for(int i=0; i<4; i++) {
    registerHeader_t savedRegisterHeader = globalRegister[REGISTER_X + i];
    globalRegister[REGISTER_X + i] = globalRegister[i + SAVED_REGISTER_X];
    globalRegister[i + SAVED_REGISTER_X] = savedRegisterHeader;
  }
  for(int i=0; i<4; i++) {
    uint16_t regist_offset = (regist_order >> (i*2)) & 3;
    copySourceRegisterToDestRegister(SAVED_REGISTER_X + regist_offset, REGISTER_X + i);
  }
}



void fnFillStack(uint16_t unusedButMandatoryParameter) {
  uint16_t dataTypeX         = getRegisterDataType(REGISTER_X);
  uint16_t dataSizeXinBlocks = getRegisterFullSizeInBlocks(REGISTER_X);
  uint16_t tag               = getRegisterTag(REGISTER_X);

  for(uint16_t i=REGISTER_Y; i<=getStackTop(); i++) {
    freeRegisterData(i);
    setRegisterDataType(i, dataTypeX, tag);
    void *newDataPointer = allocC47Blocks(dataSizeXinBlocks);
    if(newDataPointer) {
      setRegisterDataPointer(i, newDataPointer);
      xcopy(newDataPointer, getRegisterDataPointer(REGISTER_X), TO_BYTES(dataSizeXinBlocks));
    }
    else {
      lastErrorCode = ERROR_RAM_FULL;
      return;
    }
  }
}



void fnGetStackSize(uint16_t unusedButMandatoryParameter) {
  longInteger_t stack;

  liftStack();

  longIntegerInit(stack);
  uInt32ToLongInteger(getSystemFlag(FLAG_SSIZE8) ? 8 : 4, stack);
  convertLongIntegerToLongIntegerRegister(stack, REGISTER_X);
  longIntegerFree(stack);
}



#if (MAX_ENGINE_NESTING_DEPTH > 1)
// The undo image of an engine, kept while an engine inside its function takes an image too.
struct undoImage {
  snap_t   stack[NUMBER_OF_SAVED_STACK_REGISTERS];
  uint64_t systemFlags0;
  uint64_t systemFlags1;
  real_t  *statisticalSums;
  uint16_t lrSelection;
  uint16_t lrChosen;
};



// Returns NULL where no engine has an image, and where the memory is not sufficient.
undoImage_t *keepUndoImage(void) {
  undoImage_t *image = undoImageInUse() ? allocC47Blocks(TO_BLOCKS(sizeof(undoImage_t))) : NULL;
  if(image != NULL) {
    for(uint16_t i = 0; i < NUMBER_OF_SAVED_STACK_REGISTERS; i++) {
      saveRegisterSnapshot(FIRST_SAVED_STACK_REGISTER + i, &image->stack[i]);
    }
    image->systemFlags0 = savedSystemFlags0;
    image->systemFlags1 = savedSystemFlags1;
    image->statisticalSums = savedStatisticalSumsPointer;
    image->lrSelection = lrSelectionUndo;
    image->lrChosen = lrChosenUndo;
    savedStatisticalSumsPointer = NULL;
    thereIsSomethingToUndo = false;
  }
  return image;
}



void restoreUndoImage(undoImage_t *image) {
  if(image != NULL) {
    for(uint16_t i = 0; i < NUMBER_OF_SAVED_STACK_REGISTERS; i++) {
      restoreRegisterSnapshot(FIRST_SAVED_STACK_REGISTER + i, &image->stack[i]);
    }
    freeC47Blocks(savedStatisticalSumsPointer, NUMBER_OF_STATISTICAL_SUMS * REAL_SIZE_IN_BLOCKS(75));
    savedSystemFlags0 = image->systemFlags0;
    savedSystemFlags1 = image->systemFlags1;
    savedStatisticalSumsPointer = image->statisticalSums;
    lrSelectionUndo = image->lrSelection;
    lrChosenUndo = image->lrChosen;
    thereIsSomethingToUndo = true;
    freeC47Blocks(image, TO_BLOCKS(sizeof(undoImage_t)));
  }
}
#endif // (MAX_ENGINE_NESTING_DEPTH > 1)



// True while an engine runs and has an undo image. A step of its function takes no image then.
bool_t undoImageInUse(void) {
  return thereIsSomethingToUndo && engineNestingDepth != 0;
}



void saveForUndo(void) {
                                #if defined(DEBUGUNDO)
                                  print_caller(NULL);
                                #endif
  if(((calcMode == CM_NIM || calcMode == CM_AIM || calcMode == CM_MIM) && thereIsSomethingToUndo) || undoImageInUse()) {
    #if defined(DEBUGUNDO)
      if(thereIsSomethingToUndo) {
        printf(">>> saveForUndo; calcMode = %i, nothing stored as there is something to undo\n", calcMode);
      }
      if(calcMode == CM_NIM || calcMode == CM_AIM || calcMode == CM_MIM || calcMode == CM_NO_UNDO) {
        printf(">>> saveForUndo; calcMode = %i, nothing stored, wrong mode\n", calcMode);
      }
    #endif // DEBUGUNDO
    return;
  }
  #if defined(DEBUGUNDO)
    printf(">>> in saveForUndo, saving; calcMode = %i pre:thereIsSomethingToUndo = %i ;", calcMode, thereIsSomethingToUndo);
    printf("Clearing TEMP_REGISTER_2_SAVED_STATS\n\n");
  #endif // DEBUGUNDO

  clearRegister(TEMP_REGISTER_2_SAVED_STATS); //clear it here for every saveForUndo call, and explicitly set it in fnEditMatrix() and fnEqSolvGraph() only
  SAVED_SIGMA_lastAddRem = SIGMA_NONE;

  savedSystemFlags0 = systemFlags0;
  savedSystemFlags1 = systemFlags1;

  if(currentInputVariable != INVALID_VARIABLE) {
    if(currentInputVariable & 0x8000) {
      currentInputVariable |= 0x4000;
    }
    else {
      currentInputVariable &= 0xbfff;
    }
  }

  if(entryStatus & 0x01) {
    entryStatus |= 0x02;
  }
  else {
    entryStatus &= 0xfd;
  }

  for(calcRegister_t regist=getStackTop(); regist>=REGISTER_X; regist--) {
    copySourceRegisterToDestRegister(regist, SAVED_REGISTER_X - REGISTER_X + regist);
    if(lastErrorCode == ERROR_RAM_FULL) {
      #if defined(PC_BUILD)
        printf("In function saveForUndo: not enough space for saving register #%" PRId16 "!\n", regist);
        fflush(stdout);
      #endif // PC_BUILD
      goto failed;
    }
  }

  copySourceRegisterToDestRegister(REGISTER_L, SAVED_REGISTER_L);
  if(lastErrorCode == ERROR_RAM_FULL) {
    #if defined(PC_BUILD)
      printf("In function saveForUndo: not enough space for saving register L!\n");
      fflush(stdout);
    #endif // PC_BUILD
    goto failed;
  }

  lrSelectionUndo = lrSelection;
  if(statisticalSumsPointer == NULL) { // There are no statistical sums to save for undo
    freeC47Blocks(savedStatisticalSumsPointer, NUMBER_OF_STATISTICAL_SUMS * REAL_SIZE_IN_BLOCKS(75));
    savedStatisticalSumsPointer = NULL;
  }
  else { // There are statistical sums to save for undo
    lrChosenUndo = lrChosen;
    if(savedStatisticalSumsPointer == NULL) {
      savedStatisticalSumsPointer = allocC47Blocks(NUMBER_OF_STATISTICAL_SUMS * REAL_SIZE_IN_BLOCKS(75));
    }
    xcopy(savedStatisticalSumsPointer, statisticalSumsPointer, NUMBER_OF_STATISTICAL_SUMS * REAL_SIZE_IN_BYTES(75));
  }

  thereIsSomethingToUndo = true;
  return;

failed:
  for(calcRegister_t regist=getStackTop(); regist>=REGISTER_X; regist--) {
    clearRegister(SAVED_REGISTER_X - REGISTER_X + regist);
  }
  clearRegister(SAVED_REGISTER_L);
  thereIsSomethingToUndo = false;
  lastErrorCode = ERROR_RAM_FULL;
  return;
}



void fnUndo(uint16_t unusedButMandatoryParameter) {
                                #if defined(DEBUGUNDO)
                                  print_caller(NULL);
                                #endif
  if(thereIsSomethingToUndo) {
    undo();
  }
}



void undo(void) {
  #if defined(DEBUGUNDO)
    print_caller("UNDO");
    printf(">>> Undoing, calcMode = %i ...", calcMode);
  #endif // DEBUGUNDO
                                        #if defined(DEBUGUNDO)
                                          printf("Pre-existing error code: Error number %d:%s\n", lastErrorCode, errorMessageOf(lastErrorCode));
                                          print_caller(NULL);
                                        #endif // DEBUGUNDO

  const bool_t wasSolving = getSystemFlag(FLAG_SOLVING);
  const bool_t wasInting = getSystemFlag(FLAG_INTING);

  const uint8_t lastErrorCodeMeM = lastErrorCode;
  lastErrorCode = ERROR_NONE;
  recallStatsMatrix();
  if(lastErrorCode == ERROR_NONE) {
    lastErrorCode = lastErrorCodeMeM;
  }

  if(currentInputVariable != INVALID_VARIABLE) {
    if(currentInputVariable & 0x4000) {
      currentInputVariable |= 0x8000;
    }
    else {
      currentInputVariable &= 0x7fff;
    }
  }

  if(entryStatus & 0x02) {
    entryStatus |= 0x01;
  }
  else {
    entryStatus &= 0xfe;
  }

  if(SAVED_SIGMA_lastAddRem == SIGMA_PLUS && statisticalSumsPointer != NULL) {
    fnSigmaAddRem(SIGMA_MINUS);
  }
  else if(SAVED_SIGMA_lastAddRem == SIGMA_MINUS && statisticalSumsPointer != NULL) {
    convertRealToResultRegister(&SAVED_SIGMA_LASTX, REGISTER_X, amNone);             // Can use stack, as the stack will be undone below
    convertRealToResultRegister(&SAVED_SIGMA_LASTY, REGISTER_Y, amNone);
    fnSigmaAddRem(SIGMA_PLUS);
  }

  restoreSystemFlags(savedSystemFlags0, savedSystemFlags1);

  for(calcRegister_t regist=getStackTop(); regist>=REGISTER_X; regist--) {
    copySourceRegisterToDestRegister(SAVED_REGISTER_X - REGISTER_X + regist, regist);
  }

  copySourceRegisterToDestRegister(SAVED_REGISTER_L, REGISTER_L);

  lrSelection = lrSelectionUndo;
  if(savedStatisticalSumsPointer == NULL) { // There are no statistical sums to restore
    freeC47Blocks(statisticalSumsPointer, NUMBER_OF_STATISTICAL_SUMS * REAL_SIZE_IN_BLOCKS(75));
    statisticalSumsPointer = NULL;
    lrChosen = 0;
  }
  else { // There are statistical sums to restore
    lrChosen = lrChosenUndo;
    if(statisticalSumsPointer == NULL) {
      statisticalSumsPointer = allocC47Blocks(NUMBER_OF_STATISTICAL_SUMS * REAL_SIZE_IN_BLOCKS(75));
    }
    xcopy(statisticalSumsPointer, savedStatisticalSumsPointer, NUMBER_OF_STATISTICAL_SUMS * REAL_SIZE_IN_BYTES(75));
  }

  SAVED_SIGMA_lastAddRem = SIGMA_NONE;
  thereIsSomethingToUndo = false;
  clearRegister(TEMP_REGISTER_2_SAVED_STATS);

  if(wasSolving != getSystemFlag(FLAG_SOLVING)) {
    flipSystemFlag(FLAG_SOLVING);
  }
  if(wasInting != getSystemFlag(FLAG_INTING)) {
    flipSystemFlag(FLAG_INTING);
  }

  #if defined(DEBUGUNDO)
    printf(">>> Undone, calcMode = %i\n", calcMode);
  #endif // DEBUGUNDO

}


void fillStackWithReal0(void) {
  reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
  real34SetZero(REGISTER_REAL34_DATA(REGISTER_X));
  fnFillStack(0);
}
