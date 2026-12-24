// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file manage.c
 ***********************************************/

#include "c47.h"

// Structure of the program memory.
// In this example the RAM is 16384 blocks (from 0 to 16383) of 4 bytes = 65536 bytes.
// The program memory occupies the end of the RAM area.
//
//  +-----+------+----+----------+
//  |Block| Step |Code|    OP    |
//  |     |loc/gl|    |          |
//  +-----+------+----+----------+
//  |16374| 1/ 1 |   1| LBL 'P1' | <-- beginOfProgramMemory
//  |     |      | 253|          |
//  |     |      |   2|          |
//  |     |      | 'P'|          |
//  |16375|      | '1'|          |  ^
//  |     | 2/ 2 | 114| 1.       |  | 1 block = 4 bytes
//  |     |      |   6|          |  |
//  |     |      |   1|          |  v
//  |16376|      | '1'|          |
//  |     | 3/ 3 |  95| +        |
//  |     | 4/ 4 | 133| END      |
//  |     |      | 168|          |
//  |16377| 1/ 5 |   1| LBL 'P2' | <-- beginOfCurrentProgram  <-- firstDisplayedStep   firstDisplayedStepNumber = 5   firstDisplayedLocalStepNumber = 1
//  |     |      | 253|          |
//  |     |      |   2|          |
//  |     |      | 'P'|          |
//  |16378|      | '2'|          |
//  |     | 2/ 6 | 114| 22.      | <-- currentStep       this inequality is always true: beginOfCurrentProgram ≤ currentStep < endOfCurrentProgram
//  |     |      |   6|          |     currentStepNumber = 6   currentLocalStepNumber = 2
//  |     |      |   2|          |     currentProgramNumber = 2
//  |16379|      | '2'|          |
//  |     |      | '2'|          |
//  |     | 3/ 7 |  95| +        |
//  |     | 4/ 8 | 133| END      |
//  |16380|      | 168|          |
//  |     | 1/ 9 |   2| LBL 'P3' | <-- endOfCurrentProgram
//  |     |      | 253|          |
//  |     |      |   2|          |
//  |16381|      | 'P'|          |
//  |     |      | '3'|          |
//  |     | 2/10 | 114| 3.       |
//  |     |      |   6|          |
//  |16382|      |   1|          |
//  |     |      | '3'|          |
//  |     | 3/11 |  95| +        |
//  |     | 4/12 | 133| END      |
//  |16383| 5/13 | 168|          |
//  |     |      | 255| .END.    | <-- firstFreeProgramByte
//  |     |      | 255|          |
//  |     |      |   ?|          | free byte     This byte is the end of the RAM area
//  +-----+------+----+----------+
//
//  freeProgramBytes = 1

static void _pemCloseAngleInput(uint8_t literalType);
static void _pemCloseDateInput(void);
static void _pemCloseTimeInput(void);

bool_t isAtEndOfPrograms(const uint8_t *step) {
  return (step == NULL) || (*step == 255 && *(step + 1) == 255);
}



// A two-byte op code carries 0x80 in its first byte; a one-byte op is below 128 and never carries it. The bit is part of the match, so the one-byte
// steps ISE .66 (bytes 05 B2) and ISG 18 (bytes 06 12) do not match the two-byte END (1458) and REM (1554).
bool_t checkOpCodeOfStep(const uint8_t *step, uint16_t op) {
  if(op < 128) {
    return step && *step == op;
  }
  else {
    return step && *step == ((op >> 8) | 0x80) && *(step + 1) == (op & 0xff);
  }
}



// A label or variable name in a program step is preceded by a one-byte length taken from program memory on trust, and a corrupt or crafted program, a restored
// state file or an imported one, can claim more bytes than remain. The claimed length is clamped to the span before firstFreeProgramByte, so a name read stays
// inside the program region. A name starting at or past firstFreeProgramByte has no valid bytes at all, the scan being able to register a label in the gap up to
// the RAM end, and its length is zero.
uint8_t boundProgramNameLength(const uint8_t *nameStart, uint8_t claimedLength) {
  if(nameStart >= firstFreeProgramByte) {
    return 0;
  }
  if(claimedLength > firstFreeProgramByte - nameStart) {
    return (uint8_t)(firstFreeProgramByte - nameStart);
  }
  return claimedLength;
}


// A label name longer than MAX_LABEL_NAME_LENGTH cannot have been produced by the calculator and can only come from a corrupt or crafted file.
// Such a name does not fit the fixed name buffers of its consumers, ASSIGN's argumentName[16] and tamBuffer[32], so the loaders use this walk to reject it.
// The walk runs from the given step to the end of program memory; a step the walker cannot decode ends it, where scanLabelsAndPrograms() truncates too.
bool_t programMemoryHasOverlongLabelName(uint8_t *step) {
  while(programBytesAvailable(step, 2) && !isAtEndOfPrograms(step)) {
    if(checkOpCodeOfStep(step, ITM_LBL)
        && (*(step + 1) == STRING_LABEL_VARIABLE || *(step + 1) == LOCAL_LABEL_VARIABLE)
        && programBytesAvailable(step, 3)
        && *(step + 2) > MAX_LABEL_NAME_LENGTH) {
      return true;
    }
    step = findNextStep(step);
    if(step == NULL) {
      break;
    }
  }
  return false;
}


void scanLabelsAndPrograms(void) {
  uint32_t stepNumber = 0;
  uint8_t *nextStep, *step = beginOfProgramMemory;
  // Hard upper bound of the program region; a step that would advance past it has
  // a corrupt length and must not be walked, or findNextStep reads out of bounds.
  uint8_t * const programRegionEnd = (uint8_t *)(ram + RAM_SIZE_IN_BLOCKS);

  freeC47Blocks(labelList, TO_BLOCKS(sizeof(labelList_t)) * (numberOfLabels + numberOfStructureLabels));
  freeC47Blocks(programList, TO_BLOCKS(sizeof(programList_t)) * numberOfPrograms);

  numberOfLabels = 0;
  numberOfStructureLabels = 0;
  numberOfPrograms = 1;
  while(!isAtEndOfPrograms(step)) { // .END.
    // The step is validated before it is counted, matching the order of the filling pass below. Both passes therefore count the same steps, and the structure
    // section starts at the same index in each.
    nextStep = findNextStep(step);
    if(nextStep == NULL || nextStep <= step || nextStep >= programRegionEnd) {
      lastErrorCode = ERROR_UNDEFINED_OPCODE; // this step and everything after it are dropped
      break;
    }
    if(*step == ITM_LBL) { // LBL
      numberOfLabels++;
    }
  #if defined(OPTION_STRUCTURED_PGM)
    else if(structStepIsJumpTarget(step)) { // a STRUCT branch end or loop top is a jump target too
      numberOfStructureLabels++;
    }
  #endif // OPTION_STRUCTURED_PGM
    if(isAtEndOfProgram(step)) { // END
      if(!isAtEndOfPrograms(nextStep)) { // .END. following END is not the start of a new program
        numberOfPrograms++;
      }
    }
    step = nextStep;
  }

  // The STRUCT branch ends go in the same table, after every real label. Appending them keeps every existing label index unchanged, which matters
  // because a key assignment holds an index and a menu entry is built from one.
  labelList = allocC47Blocks(TO_BLOCKS(sizeof(labelList_t)) * (numberOfLabels + numberOfStructureLabels));
  if(labelList == NULL) {
    // unlikely
    lastErrorCode = ERROR_RAM_FULL;
    return;
  }

  programList = allocC47Blocks(TO_BLOCKS(sizeof(programList_t)) * numberOfPrograms);
  if(programList == NULL) {
    // unlikely
    lastErrorCode = ERROR_RAM_FULL;
    return;
  }

  #if defined(OPTION_STRUCTURED_PGM)
    uint16_t structureLabel = numberOfLabels; // the structure section starts where the real labels end, so it fills from there
  #endif // OPTION_STRUCTURED_PGM


  numberOfLabels = 0;
  step = beginOfProgramMemory;
  programList[0].instructionPointer = step;
  programList[0].step = (0 + 1);
  numberOfPrograms = 1;
  stepNumber = 1;
  while(!isAtEndOfPrograms(step)) { // .END.
    nextStep = findNextStep(step);
    if(nextStep == NULL || nextStep <= step || nextStep >= programRegionEnd) {
      lastErrorCode = ERROR_UNDEFINED_OPCODE; // the labels and programs past it are dropped
      break;
    }
    if(checkOpCodeOfStep(step, ITM_LBL)) { // LBL
      labelList[numberOfLabels].program = numberOfPrograms;
      if(*(step + 1) <= LAST_LOCAL_LABEL) { // Local label
        labelList[numberOfLabels].step = -stepNumber;
        labelList[numberOfLabels].labelPointer = step + 1;
      }
      else if(*(step + 1) == LOCAL_LABEL_VARIABLE) { // Local named label
        labelList[numberOfLabels].step = -stepNumber;
        labelList[numberOfLabels].labelPointer = step + 2;
      }
      else { // Global label
        labelList[numberOfLabels].step = stepNumber;
        labelList[numberOfLabels].labelPointer = step + 2;
      }

      labelList[numberOfLabels].instructionPointer = nextStep;
      numberOfLabels++;
    }
  #if defined(OPTION_STRUCTURED_PGM)
    // A build that cannot run the structures never looks these entries up, so it does not carry them: at 24 bytes each they are what a program full
    // of structures would exhaust the table with.
    else if(structStepIsJumpTarget(step)) { // a STRUCT jump target: labelPointer holds its number, the op code sits two bytes before it
      labelList[structureLabel].program = numberOfPrograms;
      labelList[structureLabel].step = -stepNumber;
      labelList[structureLabel].labelPointer = step + 2;
      labelList[structureLabel].instructionPointer = nextStep;
      structureLabel++;
    }
  #endif // OPTION_STRUCTURED_PGM

    if(isAtEndOfProgram(step)) { // END
      if(!isAtEndOfPrograms(nextStep)) { // .END. following END is not the start of a new program
        programList[numberOfPrograms].instructionPointer = step + 2;
        programList[numberOfPrograms].step = stepNumber + 1;
        numberOfPrograms++;
      }
    }

    step = nextStep;
    stepNumber++;
  }

  //The folowing 2 lines added to address the FFFFFFFF issue in old state files
  firstFreeProgramByte = step;
  freeProgramBytes = (((uint8_t *)(ram + RAM_SIZE_IN_BLOCKS)) - firstFreeProgramByte) - 2;

  defineCurrentProgramFromCurrentStep();
  defineFirstDisplayedStep();
}



void deleteStepsFromTo(uint8_t *from, uint8_t *to) {
  uint16_t opSize = to - from;

  // The structures left behind can be paired wrongly now, so VALID numbers them again. This runs before the bytes move: afterwards the program that
  // followed has taken this address, and clearing then would strip a program the user never touched.
  if(structRangeHasNumbered(from, to)) {
    structClearProgramNumbers();
    forClearChecked();
  }
  xcopy(from, to, (firstFreeProgramByte - to) + 2);
  firstFreeProgramByte -= opSize;
  freeProgramBytes += opSize;
  scanLabelsAndPrograms();
}



static void _removeLabelsAssignments() {
  int16_t i;
  char label[256]; // a global label name is a 1-byte-length string, so up to 255 bytes
  uint8_t labelLength;
  for(i=0; i<numberOfLabels; i++) {
    if((labelList[i].program == currentProgramNumber) && (labelList[i].step > 0)) {
      labelLength = boundProgramNameLength(labelList[i].labelPointer + 1, labelList[i].labelPointer[0]);
      xcopy(label, labelList[i].labelPointer + 1, labelLength);
      label[labelLength]=0;
      removeUserItemAssignments(ITM_XEQ, label);   // Remove label assignments
    }
  }
}



void fnClPAll(uint16_t confirmation) {
  if(confirmation == NOT_CONFIRMED) {
    setConfirmationMode(fnClPAll);
  }
  else {
    // Remove assignments of all global labels, before deleting all programs
    removeUserItemAssignments(ITM_XEQ, "");   // Remove all labels assignments

    resizeProgramMemory(1); // 1 block for an empty program
    *(beginOfProgramMemory + 0)   = (ITM_END >> 8) | 0x80;
    *(beginOfProgramMemory + 1)   =  ITM_END       & 0xff;
    *(beginOfProgramMemory + 2)   = 255; // .END.
    *(beginOfProgramMemory + 3)   = 255; // .END.
    firstFreeProgramByte          = beginOfProgramMemory + 2;
    freeProgramBytes              = 0;
    temporaryInformation          = TI_NO_INFO;
    programRunStop                = PGM_STOPPED;

    currentStep                   = beginOfProgramMemory;
    firstDisplayedStep            = beginOfProgramMemory;
    firstDisplayedLocalStepNumber = 0;
    currentLocalStepNumber        = 1;
    beginOfCurrentProgram         = beginOfProgramMemory;
    endOfCurrentProgram           = firstFreeProgramByte;

    scanLabelsAndPrograms();
    if(programRunStop != PGM_RUNNING) {
      temporaryInformation = TI_DEL_ALL_PRGMS;
    }
    else {
      temporaryInformation = TI_NO_INFO;
    }
    screenUpdatingMode = SCRUPD_AUTO;
  }
}



static int _clearProgram(void) {
  if(beginOfCurrentProgram == beginOfProgramMemory && (endOfCurrentProgram >= firstFreeProgramByte || (*endOfCurrentProgram == 255 && *(endOfCurrentProgram + 1) == 255))) { // There is only one program in memory
    fnClPAll(CONFIRMED);
    return 1;
  }
  else {
    // Remove assignments of global labels in the program being deleted, before deleting the program
    _removeLabelsAssignments();

    uint16_t savedCurrentProgramNumber = currentProgramNumber;

    goToPgmStep(currentProgramNumber, 1);  // [DL] work around for crash when label deleted is not at the beginning of the program
    firstDisplayedLocalStepNumber = 0;     // ditto

    deleteStepsFromTo(beginOfCurrentProgram, endOfCurrentProgram - ((currentProgramNumber == numberOfPrograms) ? 2 : 0));
    scanLabelsAndPrograms();
    // unlikely fails

    if(savedCurrentProgramNumber >= numberOfPrograms) { // The last program
      goToPgmStep(numberOfPrograms, 1);
    }
    else { // Not the last program
      goToPgmStep(savedCurrentProgramNumber, 1);
    }
    return 0;
  }
}



void fnClP(uint16_t label) {
  uint16_t savedCurrentLocalStepNumber = currentLocalStepNumber;
  uint16_t savedCurrentProgramNumber = currentProgramNumber;
  bool_t   deletingCurrentProgram = false;

  while(currentSubroutineLevel > 0) { // drop subroutine stack before deleting a program
    fnReturn(0);
  }
  if(programRunStop != PGM_RUNNING) {
    fnReturn(0); // 1 more time to clean local registers
  }

  goToPgmStep(savedCurrentProgramNumber, savedCurrentLocalStepNumber);

  if(label == 0 && !tam.alpha && tam.digitsSoFar == 0) {
    uint16_t savedCurrentProgramNumber = currentProgramNumber;
    const int result = _clearProgram();
    if(result == 1 && savedCurrentProgramNumber <= 1) {
      fnGotoDot(1);
    }
  }
  else if(label >= FIRST_LABEL && label <= LAST_LABEL) {
    fnGoto(label);
    deletingCurrentProgram = (currentProgramNumber == savedCurrentProgramNumber);
    if((programRunStop == PGM_RUNNING) && deletingCurrentProgram) {
      savedCurrentLocalStepNumber = 1; // If deleting current program, reset local step number to 1
    }
    const uint16_t programNumberToDelete = currentProgramNumber;
    const int result = _clearProgram();
    switch(result) {
      case 2: {
        goToPgmStep(savedCurrentProgramNumber, savedCurrentLocalStepNumber);
        break;
      }
      case 1: {
        if(savedCurrentProgramNumber <= 1) { // RAM
          fnGotoDot(1);
        }
        break;
      }
      case 0: {
        if(programNumberToDelete != savedCurrentProgramNumber) {
          if(programNumberToDelete < savedCurrentProgramNumber) {
            --savedCurrentProgramNumber;
          }
          goToPgmStep(savedCurrentProgramNumber, savedCurrentLocalStepNumber);
          break;
        }
        break;
      }
      default: {
        break;
      }
    }
  }
  else {
    displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "label %" PRIu16 " is not a global label", label);
      moreInfoOnError("In function fnClP:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }
  if((programRunStop == PGM_RUNNING) && deletingCurrentProgram) {
    fnReturn(0); // 1 more time to clean local registers
    programRunStop = PGM_STOPPED;
  }
}



uint32_t _getProgramSize(void) {
  if(currentProgramNumber == numberOfPrograms) {
    uint8_t *step = programList[currentProgramNumber - 1].instructionPointer;
    while(!(isAtEndOfProgram(step) || isAtEndOfPrograms(step))) { // END or .END.
      step = findNextStep(step);
    }
    return (uint32_t)(step - programList[currentProgramNumber - 1].instructionPointer + 2);
  }
  else {
    return (uint32_t)(programList[currentProgramNumber].instructionPointer - programList[currentProgramNumber - 1].instructionPointer);
  }
}



void defineCurrentProgramFromGlobalStepNumber(int16_t globalStepNumber) {
  currentProgramNumber = 0;
  while(globalStepNumber >= programList[currentProgramNumber].step) {
    currentProgramNumber++;
    if(currentProgramNumber >= numberOfPrograms) {
      break;
    }
  }

  if(currentProgramNumber == 0) {   // 1 based; a step number under the first program's start leaves the while at 0
    currentProgramNumber = 1;
  }

  if(currentProgramNumber == numberOfPrograms) {
    endOfCurrentProgram = programList[currentProgramNumber - 1].instructionPointer + _getProgramSize();
  }
  else {
    endOfCurrentProgram = programList[currentProgramNumber].instructionPointer;
  }
  beginOfCurrentProgram = programList[currentProgramNumber - 1].instructionPointer;
}



void defineCurrentProgramFromCurrentStep(void) {
  if(beginOfProgramMemory <= currentStep && currentStep <= firstFreeProgramByte) {
    currentProgramNumber = 0;
    while(currentStep >= programList[currentProgramNumber].instructionPointer) {
      currentProgramNumber++;
      if(currentProgramNumber >= numberOfPrograms) {
        break;
      }
    }

    if(currentProgramNumber >= numberOfPrograms) {
      endOfCurrentProgram = programList[currentProgramNumber - 1].instructionPointer + _getProgramSize();
    }
    else {
      endOfCurrentProgram = programList[currentProgramNumber].instructionPointer;
    }
    beginOfCurrentProgram = programList[currentProgramNumber - 1].instructionPointer;
  }
}



void scrollPemBackwards(void) {
  if(firstDisplayedLocalStepNumber > 0) {
    --firstDisplayedLocalStepNumber;
  }
  defineFirstDisplayedStep();
}

void scrollPemForwards(void) {
  if(getNumberOfSteps() > 6) {
    if(currentLocalStepNumber > 3) {
      ++firstDisplayedLocalStepNumber;
      firstDisplayedStep = findNextStep(firstDisplayedStep);
    }
    else if(currentLocalStepNumber == 3) {
      firstDisplayedLocalStepNumber = 1;
    }
  }
}


int32_t pemLeftOffset(int32_t y) {
  if(y > Y_POSITION_OF_REGISTER_T_LINE || X_SHIFT == X_SHIFT_R || !shiftOnTline){
    return noShiftOffset;
  }
  else {
    return shiftOffset; //Offset to allow for f/g
  }
}


static bool_t _isAngleType(uint8_t literalType) {
  switch(literalType) {
    case STRING_ANGLE_RADIAN:
    case STRING_ANGLE_GRAD:
    case STRING_ANGLE_DEGREE:
    case STRING_ANGLE_MULTPI: {
      return true;
      break;
    }
    default: {
      return false;
    }
  }
}


void fnPem(uint16_t unusedButMandatoryParameter) {
    ///////////////////////////////////////////////////////////////////////////////////////
    // For this function to work properly we need the following variables set properly:
    //  - currentProgramNumber
    //  - currentLocalStepNumber
    //  - firstDisplayedLocalStepNumber
    //  - firstDisplayedStep
    //
    uint32_t currentStepNumber, firstDisplayedStepNumber;
    uint16_t line, firstLine;
    uint16_t stepsThatWouldBeDisplayed = 7;
    uint8_t *step, *nextStep;
    bool_t lblOrEnd;
    videoMode_t vm = vmNormal;
    #if !defined(OPTION_STRUCT_INDENT)
      bool_t lblOrEndOrXeq, gto;
    #endif // !OPTION_STRUCT_INDENT
    bool_t inTamMode = tam.mode && programList[currentProgramNumber - 1].step > 0;
    uint16_t numberOfSteps = getNumberOfSteps();
    uint16_t linesOfCurrentStep = 1;
    lastIntegerBase = 0;

    if((calcMode != CM_PEM) && (calcMode != CM_CONFIRMATION)) {
      calcMode = CM_PEM;
      showSoftmenu(-MNU_PFN);
      screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
      hourGlassIconEnabled = false;
      aimBuffer[0] = 0;
      currentInputVariable = INVALID_VARIABLE;
      refreshScreen(227);
      return;
    }

    if(currentLocalStepNumber < firstDisplayedLocalStepNumber) {
      firstDisplayedLocalStepNumber = currentLocalStepNumber;
      defineFirstDisplayedStep();
    }

    if(currentLocalStepNumber == 0) {
      currentLocalStepNumber = 1;
      pemCursorIsZerothStep = true;
    }
    else if(currentLocalStepNumber > 1) {
      pemCursorIsZerothStep = false;
    }

    currentStepNumber        = currentLocalStepNumber        + programList[currentProgramNumber - 1].step - 1;
    firstDisplayedStepNumber = firstDisplayedLocalStepNumber + programList[currentProgramNumber - 1].step - 1;
    step                     = firstDisplayedStep;
    programListEnd           = false;
    lastProgramListEnd       = false;

    if(firstDisplayedLocalStepNumber == 0) {
      vm = (pemCursorIsZerothStep && !tam.mode && aimBuffer[0] == 0) ? vmReverse : vmNormal;
      showString("0000:" STD_SPACE_4_PER_EM, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE), Y_POSITION_OF_REGISTER_T_LINE, vm, false, true);
      if (vm == vmReverse) {
        lcd_fill_rect(pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE) - noShiftOffset, Y_POSITION_OF_REGISTER_T_LINE, noShiftOffset, 20, 1);
      }
      sprintf(tmpString, "{Prgm #%" PRIu16 "/%" PRIu16 ": %" PRIu32 " bytes / %" PRIu16 " step%s}", currentProgramNumber, numberOfPrograms, _getProgramSize(), numberOfSteps, numberOfSteps == 1 ? "" : "s");
      showString(tmpString, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE) + 41, Y_POSITION_OF_REGISTER_T_LINE, vmNormal, false, false);
      firstLine = 1;
    }
    else {
      firstLine = 0;
    }

    int lineOffset = 0, lineOffsetTam = 0;
    int pemIndent = 0;
    #if defined(OPTION_STRUCT_INDENT)
      // The editor draws the columns the exported listing writes, one indent being PEM_STRUCT_INDENT spaces and a space ten pixels. The window can open inside a
      // structure, so the levels above it are counted before the first line is laid out. The count runs to any depth; only the drawn column is clamped.
      int8_t structLevel = 0, drawLevel = 0;
      for(uint8_t *scanStep = programList[currentProgramNumber - 1].instructionPointer; scanStep != NULL && scanStep < firstDisplayedStep; scanStep = findNextStep(scanStep)) {
        if(structStepClosesIndent(scanStep) && structLevel > 0) {
          structLevel--;
        }
        if(structStepOpensIndent(scanStep)) {
          structLevel++;
        }
      }
    #endif // OPTION_STRUCT_INDENT

    for(line=firstLine; line<7; line++) {
      nextStep = findNextStep(step);
      //uint16_t stepSize = (uint16_t)(nextStep - step);
      sprintf(tmpString, "%04d:" STD_SPACE_4_PER_EM, firstDisplayedLocalStepNumber + line - lineOffset + lineOffsetTam);
      if(firstDisplayedStepNumber + line - lineOffset == currentStepNumber) {
        tamOverPemYPos = Y_POSITION_OF_REGISTER_T_LINE + 21 * line;
        vm = ((pemCursorIsZerothStep && !tam.mode && aimBuffer[0] == 0) || tam.mode) ? vmNormal : vmReverse;
        showString(tmpString, &standardFont, pemLeftOffset(tamOverPemYPos), tamOverPemYPos, vm, false, true);
        if (vm == vmReverse) {
          lcd_fill_rect(pemLeftOffset(tamOverPemYPos) - noShiftOffset, tamOverPemYPos, noShiftOffset, 20, 1);
        }
        currentStep = step;
      }
      else {
        showString(tmpString, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE + 21 * line), Y_POSITION_OF_REGISTER_T_LINE + 21 * line, vmNormal,  false, true);
      }

      //Automatically, when on battery (hence low processor), change to skip long processing register printing, recovering the fragmented screen here: See timer.c fnTimerEndOfActivity() , skippedStackLines
      #if defined(DMCP_BUILD)                                                      // vvv
        if( !(!runningOnSimOrUSB && !emptyKeyBuffer() && key_empty() == 1) ||(firstDisplayedStepNumber + line - lineOffset == currentStepNumber)) {
      #endif

      #if defined(OPTION_STRUCT_INDENT)
        // The left margin holds the first label of the program, END and .END., and nothing else. Every other step hangs one indent in, later labels with them.
        lblOrEnd =      (checkOpCodeOfStep(step, ITM_LBL) && firstDisplayedLocalStepNumber + line - lineOffset + lineOffsetTam == 1)
                     || isAtEndOfProgram(step) || isAtEndOfPrograms(step);
      #else // OPTION_STRUCT_INDENT
        lblOrEndOrXeq = checkOpCodeOfStep(step, ITM_LBL) || isAtEndOfProgram(step) || isAtEndOfPrograms(step) || checkOpCodeOfStep(step, ITM_XEQ);
        lblOrEnd =      checkOpCodeOfStep(step, ITM_LBL) || isAtEndOfProgram(step) || isAtEndOfPrograms(step);
        gto = checkOpCodeOfStep(step, ITM_GTO);
      #endif // OPTION_STRUCT_INDENT
      #if defined(OPTION_STRUCT_INDENT)
        if(structStepClosesIndent(step) && structLevel > 0) {
          structLevel--;         // the body ends here, so the closer prints on the column its opener printed on
        }
        // ELSE and WHILE come back one indent to their opener's column, which is the outdent the exported listing takes from its name table. The outdent comes off the
        // level, not off the column, so a clamped ELSE lands on its opener's column instead of one left of it.
        drawLevel = structLevel - (structStepOnOpenerColumn(step) && structLevel > 0 ? 1 : 0);
        // PEM_MAX_STRUCT_LEVELS is what the 400 pixel screen has room for, so anything deeper draws in that column rather than running the step off the right edge.
        pemIndent = 10 * PEM_STRUCT_INDENT * (drawLevel > PEM_MAX_STRUCT_LEVELS ? PEM_MAX_STRUCT_LEVELS : drawLevel);
      #endif // OPTION_STRUCT_INDENT
      if(programList[currentProgramNumber - 1].step > 0) {
        if((!pemCursorIsZerothStep && firstDisplayedStepNumber + line - lineOffset == currentStepNumber + 1) || (line == 1 && tam.mode && pemCursorIsZerothStep)) {
          tamOverPemYPos = Y_POSITION_OF_REGISTER_T_LINE + 21 * line;
          if(tam.mode) {
            line += 1;
            lineOffset += 1;
            lineOffsetTam += 1;
            showString(tmpString, &standardFont, pemLeftOffset(tamOverPemYPos), tamOverPemYPos, vmReverse, false, true);
            if(line >= 7) {
              break;
            }
            sprintf(tmpString, "%04d:" STD_SPACE_4_PER_EM, firstDisplayedLocalStepNumber + line - lineOffset + lineOffsetTam);
            showString(tmpString, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE + 21 * line), Y_POSITION_OF_REGISTER_T_LINE + 21 * line, vmNormal, false, true);
          }
        }
        else if(firstDisplayedStepNumber + line - lineOffset == currentStepNumber && lblOrEnd && (*step != ITM_LBL)) {
          if(tam.mode) {
            line += 1;
            lineOffset += 1;
            lineOffsetTam += 1;
            showString(tmpString, &standardFont, pemLeftOffset(tamOverPemYPos), tamOverPemYPos, vmReverse, false, true);
            if(line >= 7) {
              break;
            }
            sprintf(tmpString, "%04d:" STD_SPACE_4_PER_EM, firstDisplayedLocalStepNumber + line - lineOffset + lineOffsetTam);
            showString(tmpString, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE + 21 * line), Y_POSITION_OF_REGISTER_T_LINE + 21 * line, vmNormal, false, true);
          }
        }
      }
      decodeOneStep(step);
      if(firstDisplayedStepNumber + line - lineOffset == currentStepNumber && !tam.mode) {
        if(getSystemFlag(FLAG_ALPHA) && !inNimUnitPart()) {
          char tmpChar = tmpString[4];
          tmpString[4] = 0;
          const bool_t isRem = (strcmp(tmpString, "REM ") == 0);
          const bool_t is42 = (strcmp(tmpString, "42" STD_alpha) == 0) || (strcmp(tmpString, "42" STD_RIGHT_TACK) == 0);
          tmpString[4] = tmpChar;
          const char tmpChar7 = tmpString[7];
          tmpString[7] = 0;
          const bool_t isFinish = (strcmp(tmpString, "FINISH ") == 0);  // FINISH with its space is seven bytes, so the four-byte compare above cannot see it
          tmpString[7] = tmpChar7;
          int16_t cursorInString = isRem ? T_cursorPos + 4 : isFinish ? T_cursorPos + 7 : is42 ? T_cursorPos + 5 : T_cursorPos;
          xcopy(tmpString + 2 + cursorInString + 2, tmpString + 2 + cursorInString, stringByteLength(tmpString + 2 + cursorInString) + 1);
          tmpString[2 + cursorInString    ] = STD_CURSOR[0];
          tmpString[2 + cursorInString + 1] = STD_CURSOR[1];
        }
        else if(aimBuffer[0] != 0) {  // the number is shown as in NIM while it is entered, with its base, denominator or unit after the cursor
          char hint[20];
          lastIntegerBase = decodedIntegerBase;
          char *tstr = stringCopy(tmpString, nimBufferDisplay + 2);
          *(tstr++) = STD_CURSOR[0];
          *(tstr++) = STD_CURSOR[1];
          nimHint(hint);
          tstr = stringCopy(tstr, hint);
          #if defined(OPTION_DRG_CFG)
            uint8_t unit = nimComplexPart() ? nimPolarAngularMode : (editingLiteralType >= STRING_ANGLE_RADIAN && editingLiteralType <= STRING_ANGLE_MULTPI) ? editingLiteralType - STRING_ANGLE_RADIAN : amNone;
            if(unit == amDMS) {
              tstr = stringCopy(tstr, nimDmsMark());
            }
            else if(unit < amNone) {
              *(tstr++) = angleChars[unit * 2    ];
              *(tstr++) = angleChars[unit * 2 + 1];
            }
          #else // !OPTION_DRG_CFG
            if(_isAngleType(editingLiteralType)) {
              *(tstr++) = angleChars[(editingLiteralType - STRING_ANGLE_RADIAN) * 2    ];
              *(tstr++) = angleChars[(editingLiteralType - STRING_ANGLE_RADIAN) * 2 + 1];
            }
          #endif // OPTION_DRG_CFG
          *(tstr++) = 0;
        }
      }
      // Split long lines
      int numberOfExtraLines = 0;
      int offset = 0;
      const char *endStr = NULL;
      while(offset <= 1500 && (*(endStr = stringAfterPixels(tmpString + offset, &standardFont, 337 - pemIndent, false, false)) != 0)) { // the step is drawn pemIndent further right, so that much less of it fits the line
        int lineByteLength = endStr - (tmpString + offset);
        numberOfExtraLines++;
        xcopy(tmpString + offset + 300, tmpString + offset + lineByteLength, stringByteLength(endStr) + 1);
        tmpString[offset + lineByteLength] = 0;
        offset += 300;
      }
      stepsThatWouldBeDisplayed -= numberOfExtraLines;
      if(firstDisplayedStepNumber + line - lineOffset == currentStepNumber) {
        linesOfCurrentStep += numberOfExtraLines;
      }

      #if defined(OPTION_STRUCT_INDENT)
        showString(tmpString, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE + 21 * line) + (lblOrEnd ? 41 : 41 + 10 * PEM_STRUCT_INDENT) + pemIndent, Y_POSITION_OF_REGISTER_T_LINE + 21 * line, vmNormal,  false, false);
      #else // OPTION_STRUCT_INDENT
        showString(tmpString, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE + 21 * line) + (lblOrEndOrXeq ? 41 : gto ? 81 : 61), Y_POSITION_OF_REGISTER_T_LINE + 21 * line, vmNormal,  false, false);
      #endif // OPTION_STRUCT_INDENT
      offset = 300;
      while(numberOfExtraLines && line <= 5) {
        line++;
        showString(tmpString + offset, &standardFont, pemLeftOffset(Y_POSITION_OF_REGISTER_T_LINE + 21 * (line)) + 61 + pemIndent, Y_POSITION_OF_REGISTER_T_LINE + 21 * (line), vmNormal,  false, false);
        numberOfExtraLines--;
        offset += 300;
        lineOffset++;
      }
      #if defined(OPTION_STRUCT_INDENT)
        if(structStepOpensIndent(step)) {
          structLevel++;         // the body steps below stand one level further in
        }
      #endif // OPTION_STRUCT_INDENT
      if(isAtEndOfProgram(step)) {
        programListEnd = true;
        if(*nextStep == 255 && *(nextStep + 1) == 255) {
          lastProgramListEnd = true;
        }
        break;
      }
      if((*step == 255) && (*(step + 1) == 255)) {
        programListEnd = true;
        lastProgramListEnd = true;
        break;
      }
      step = nextStep;

      #if defined(DMCP_BUILD)   //^^
        }
      #endif //DMCP_BUILD
    }

    if(lastErrorCode != ERROR_NONE) {
      refreshRegisterLine(errorMessageRegisterLine);
    }

    if(aimBuffer[0] != 0 && linesOfCurrentStep > 4) { // Limited to 4 lines so as not to cause crash or freeze
      if(getSystemFlag(FLAG_ALPHA)) {
        pemAlpha(ITM_BACKSPACE);
      }
      else {
        pemAddNumber(ITM_BACKSPACE, true);
      }

      clearScreen(13);
      showSoftmenuCurrentPart();
      fnPem(NOPARAM);
    }
    if((currentLocalStepNumber + (inTamMode ? (currentLocalStepNumber < numberOfSteps ? 2 : 1) : 0)) >= (firstDisplayedLocalStepNumber + stepsThatWouldBeDisplayed)) {
      firstDisplayedLocalStepNumber = currentLocalStepNumber - stepsThatWouldBeDisplayed + 1 + (inTamMode ? (currentLocalStepNumber < numberOfSteps ? 2 : 1) : 0);
      if(inTamMode && (firstDisplayedLocalStepNumber > 1) && (currentLocalStepNumber + 1 >= (firstDisplayedLocalStepNumber + stepsThatWouldBeDisplayed))) {
        ++firstDisplayedLocalStepNumber;
      }

      defineFirstDisplayedStep();
      clearScreen(14);
      showSoftmenuCurrentPart();
      fnPem(NOPARAM);
    }
}



static void _insertInProgram(const uint8_t *dat, uint16_t size) {
  //#define printarr(fmt, dat, len) for (uint16_t i = 0; i < len; i++) printf(fmt, dat[i])
  //printarr("%d ", dat, size);
  //printf("\n");fflush(stdout);
  int16_t _dynamicMenuItem = dynamicMenuItem;
  uint16_t globalStepNumber;
  // Read before the copy loop below moves dat. The top bit of the first byte is what says the op takes two bytes: a one byte op followed by its
  // operand byte is two bytes long as well, and reading that pair as one op turns x= ? A into IF.
  const uint16_t insertedOp = ((dat[0] & 0x80) && size >= 2) ? (uint16_t)(dat[1] + ((dat[0] & 0x7f) << 8)) : dat[0];

  if(freeProgramBytes < size) {
    uint8_t *oldBeginOfProgramMemory = beginOfProgramMemory;
    uint32_t programSizeInBlocks = RAM_SIZE_IN_BLOCKS - TO_C47MEMPTR(beginOfProgramMemory);
    uint32_t newProgramSizeInBlocks = TO_BLOCKS(TO_BYTES(programSizeInBlocks) - freeProgramBytes + size);
    freeProgramBytes      += TO_BYTES(newProgramSizeInBlocks - programSizeInBlocks);
    resizeProgramMemory(newProgramSizeInBlocks);
    currentStep           = currentStep           - oldBeginOfProgramMemory + beginOfProgramMemory;
    firstDisplayedStep    = firstDisplayedStep    - oldBeginOfProgramMemory + beginOfProgramMemory;
    beginOfCurrentProgram = beginOfCurrentProgram - oldBeginOfProgramMemory + beginOfProgramMemory;
    endOfCurrentProgram   = endOfCurrentProgram   - oldBeginOfProgramMemory + beginOfProgramMemory;
  }

  for(uint8_t *pos = firstFreeProgramByte + 1 + size; pos > currentStep; --pos) {
    *pos = *(pos - size);
  }





  uint16_t tmpB = 0;    //convert codes for v3>xyz and xyz>v3 respecting 3D_PHYS
  if(size == 2 && (insertedOp == ITM_STKtoV3 || insertedOp == ITM_V3toSTK)) { // the size keeps the two bytes written here and the caller's size in step
    switch(insertedOp) {
      case ITM_STKtoV3 : tmpB = getSystemFlag(FLAG_3DPHYS) == false ? ITM_STKtoV3_M : ITM_STKtoV3_P; break;
      case ITM_V3toSTK : tmpB = getSystemFlag(FLAG_3DPHYS) == false ? ITM_V3toSTK_M : ITM_V3toSTK_P; break;
      default:;
    }
    *(currentStep++) = (tmpB >> 8) | 0x80;
    *(currentStep++) = tmpB & 0x00FF;
  }
  else if(size == 2 && (insertedOp == ITM_toPOL2 || insertedOp == ITM_toREC2)) {  // convert >RECT and >POLAR to the relevant ones, respecting RP_HP
    tmpB = ITM_toPOL_HP + (insertedOp - ITM_toPOL2) + (getSystemFlag(FLAG_HPRP) ? 0 : 2);
    *(currentStep++) = (tmpB >> 8) | 0x80;
    *(currentStep++) = tmpB & 0x00FF;
  }
  else {    //otherwise use the input data to add a step
    for(uint16_t i = 0; i < size; ++i) {
      *(currentStep++) = *(dat++);
    }
  }

  firstFreeProgramByte    += size;
  freeProgramBytes        -= size;
  currentLocalStepNumber  += 1;
  endOfCurrentProgram     += size;
  globalStepNumber = currentLocalStepNumber + programList[currentProgramNumber - 1].step - 1;
  scanLabelsAndPrograms();
  if(structOpHasNumber(insertedOp)) { // a numbered step joining the program repairs nothing, so VALID numbers them all again
    structClearProgramNumbers();
  }
  if(insertedOp == ITM_FORx || insertedOp == ITM_NEXTx || insertedOp == ITM_FORYXx || insertedOp == ITM_FORTOPx) { // a FOR or a NEXT joining the program unchecks the ones already there
    forClearChecked();
  }
  dynamicMenuItem = -1;
  goToGlobalStep(globalStepNumber);
  dynamicMenuItem = _dynamicMenuItem;
}

static void _closeAlphaMenus(void) {
  for(int i = 0; i < SOFTMENU_STACK_SIZE; ++i) {
    switch(-softmenu[softmenuStack[0].softmenuId].menuItem) {
      case MNU_ALPHAINTL:
      case MNU_ALPHAintl:
      case MNU_ALPHAMATH:
      case MNU_ALPHA_OMEGA:
      case MNU_alpha_omega:
      case MNU_ALPHA:
        popSoftmenu();
        break;

      case MNU_MyAlpha:
        switch(-softmenu[softmenuStack[1].softmenuId].menuItem) {
          case MNU_ALPHAINTL:
          case MNU_ALPHAintl:
          case MNU_ALPHAMATH:
          case MNU_ALPHA_OMEGA:
          case MNU_alpha_omega:
          case MNU_ALPHA:
            popSoftmenu();
            break;
          default:
            softmenuStack[0].softmenuId = 0; // MyMenu
            return;
        }

      default:
        return;
    }
  }
  // Just in case softmenuStack was filled with AIM-related menus
  for(int i = 0; i < SOFTMENU_STACK_SIZE; ++i) {
    softmenuStack[i].softmenuId = 0; // MyMenu
  }
}

static void _pemInsertText(char *tmpPtr, const char *text) {  // the length and the text of a literal after its header in tmpString, inserted as one step
  uint32_t length = stringByteLength(text);
  *(tmpPtr++) = length;
  xcopy(tmpPtr, text, length);
  _insertInProgram((uint8_t *)tmpString, length + (int32_t)(tmpPtr - tmpString));
}


void pemAlpha(int16_t item) {
  bool_t editCommand = false;
  if(item == ITM_EDIT) {
    int16_t aimFunc = currentStep[0];

    if(aimFunc & 0x80) {
      aimFunc &= 0x7f;
      aimFunc <<= 8;
      aimFunc |= currentStep[1];
    }

    tam.function = aimFunc;
    decodeOneStep(currentStep);
    uint16_t ll = stringByteLength(tmpString);
    if(aimFunc == ITM_LITERAL)  { // literal
      xcopy(aimBuffer, tmpString + 2, ll);        //purposely overshoot aimbuffer, as there is sufficient space
      aimBuffer[ll - 2 - 2] = 0;
      T_cursorPos = stringLastGlyph(aimBuffer) + 1;
      deleteStepsFromTo(currentStep, findNextStep(currentStep));
      editCommand = true;
      item = 0;
    }
    else if(aimFunc == ITM_REM || aimFunc == ITM_FINISH)   { // REM or FINISH
      const uint16_t pfx = stringByteLength(indexOfItems[aimFunc].itemCatalogName) + 3; // the name, the space and the two-byte opening quote before the text
      xcopy(aimBuffer, tmpString + pfx, ll);        //purposely overshoot aimbuffer, as there is sufficient space
      aimBuffer[ll - 2 - pfx] = 0;
      T_cursorPos = stringLastGlyph(aimBuffer) + 1;
      deleteStepsFromTo(currentStep, findNextStep(currentStep));
      tam.function = aimFunc;
      editCommand = true;
      item = aimFunc;
    }
    else {
      aimBuffer[0] = 0;
      return;
    }
  }

  if(!getSystemFlag(FLAG_ALPHA)) {
      resetShiftState();
      displayAIMbufferoffset = 0;
      if(!editCommand) {
        T_cursorPos = 0;
        aimBuffer[0] = 0;
      }


      //if(softmenuStack[0].softmenuId == 0) { // MyMenu
      //  softmenuStack[0].softmenuId = 1; // MyAlpha
      //}
      showSoftmenu(-MNU_ALPHA);
      setSystemFlag(FLAG_ALPHA);
      calcModeAimGui();

      if(tam.function < 128) { // literal
        tmpString[0] = tam.function;
        tmpString[1] = (char)STRING_LABEL_VARIABLE;
        tmpString[2] = 0;
        _insertInProgram((uint8_t *)tmpString, 3);
      }
      else { // rem or 42str
        tmpString[0] = (tam.function >> 8) | 0x80;
        tmpString[1] =  tam.function       & 0xff;
        tmpString[2] = (char)STRING_LABEL_VARIABLE;
        tmpString[3] = 0;
        _insertInProgram((uint8_t *)tmpString, 4);
      }
      --currentLocalStepNumber;
      currentStep = findPreviousStep(currentStep);
    }
    if(indexOfItems[item].func == addItemToBuffer) {
      int32_t len = stringByteLength(aimBuffer);
      item = numlockReplacements(0, item, getSystemFlag(FLAG_NUMLOCK), shiftF, shiftG);
      if(alphaCase == AC_LOWER) {
          if(ITM_A <= item && item <= ITM_Z) {
            item += (ITM_a - ITM_A);
          }
      }

      if((nextChar == NC_NORMAL) || ((item != ITM_DOWN_ARROW) && (item != ITM_UP_ARROW))) {
        item = convertItemToSubOrSup(item, nextChar);
        int32_t inputCharLength = stringByteLength(indexOfItems[item].itemSoftmenuName);
        if(len < (256 - inputCharLength) && stringGlyphLength(aimBuffer) < 196) {
          xcopy(aimBuffer + T_cursorPos + inputCharLength, aimBuffer + T_cursorPos, stringByteLength(aimBuffer + T_cursorPos) + 1);
          xcopy(aimBuffer + T_cursorPos, indexOfItems[item].itemSoftmenuName, inputCharLength);
          T_cursorPos += inputCharLength;
        }
      }
    }
    else if(item == ITM_BACKSPACE) {
      if(aimBuffer[0] == 0) {
        deleteStepsFromTo(currentStep, findNextStep(currentStep));
        clearSystemFlag(FLAG_ALPHA);
        calcModeNormalGui();
        _closeAlphaMenus();
        return;
      }
      else if(T_cursorPos == 0) {
        return;
      }
      else {
        char cursorByte = aimBuffer[T_cursorPos];
        int16_t lastGlyphPos;
        aimBuffer[T_cursorPos] = 0;
        lastGlyphPos = stringLastGlyph(aimBuffer);
        aimBuffer[T_cursorPos] = cursorByte;
        xcopy(aimBuffer + lastGlyphPos, aimBuffer + T_cursorPos, stringByteLength(aimBuffer + T_cursorPos) + 1);
        T_cursorPos = lastGlyphPos;
      }
    }
    else if(item == ITM_ENTER) {
      pemCloseAlphaInput();
      //--firstDisplayedLocalStepNumber;
      defineFirstDisplayedStep();
        _closeAlphaMenus();
      return;
    }
    else if(item == ITM_USERMODE) {
      fnFlipFlag(FLAG_USER);
      return;
    }
    else if(item == ITM_CLA) { // JM addon
      aimBuffer[0] = 0;
      T_cursorPos = 0;
      nextChar = NC_NORMAL;
    }
    else if(item == CHR_numL && !getSystemFlag(FLAG_NUMLOCK)) { // JM addon
      alphaCase = AC_UPPER;
      SetSetting(indexOfItems[CHR_num].param);
      return;
    }
    else if(item == CHR_numU && getSystemFlag(FLAG_NUMLOCK)) { // JM addon
      alphaCase = AC_UPPER;
      SetSetting(indexOfItems[CHR_num].param);
      return;
    }
    else if(item == ITM_CASEUP && alphaCase != AC_UPPER) { // JM addon
      nextChar = NC_NORMAL;
      SetSetting(indexOfItems[CHR_case].param);
      return;
    }
    else if(item == ITM_CASEDN && alphaCase != AC_LOWER) { // JM addon
      nextChar = NC_NORMAL;
      SetSetting(indexOfItems[CHR_case].param);
      return;
    }
    else if(item == CHR_num) { // JM addon
      alphaCase = AC_UPPER;
      SetSetting(indexOfItems[item].param);
      return;
    }
    else if(item == CHR_case) { // JM addon
      nextChar = NC_NORMAL;
      clearSystemFlag(FLAG_NUMLOCK);
      SetSetting(indexOfItems[item].param);
      return;
    }
    else if(item == ITM_SCR) { // JM addon
      SetSetting(indexOfItems[item].param);
      return;
    }
    else if(indexOfItems[item].func == fnT_ARROW) { // JM addon
      fnT_ARROW(indexOfItems[item].param);
      return;
    }

    int16_t aimFunc = currentStep[0];
    if(aimFunc & 0x80) {
      aimFunc &= 0x7f;
      aimFunc <<= 8;
      aimFunc |= currentStep[1];
    }

    deleteStepsFromTo(currentStep, findNextStep(currentStep));
    if(aimFunc < 128) { // literal
      tmpString[0] = aimFunc;
      tmpString[1] = (char)STRING_LABEL_VARIABLE;
      _pemInsertText(tmpString + 2, aimBuffer);
    }
    else { // rem or 42str
      tmpString[0] = (aimFunc >> 8) | 0x80;
      tmpString[1] =  aimFunc       & 0xff;
      tmpString[2] = (char)STRING_LABEL_VARIABLE;
      _pemInsertText(tmpString + 3, aimBuffer);
    }
    --currentLocalStepNumber;
    currentStep = findPreviousStep(currentStep);
    if(!programListEnd) {
      scrollPemBackwards();
    }
}

void pemCloseAlphaInput(void) {
  aimBuffer[0] = 0;
  clearSystemFlag(FLAG_ALPHA);
  calcModeNormalGui();
  ++currentLocalStepNumber;
  currentStep = findNextStep(currentStep);
  if((getNumberOfSteps() - currentLocalStepNumber) > 4) {
    ++firstDisplayedLocalStepNumber;
    firstDisplayedStep = findNextStep(firstDisplayedStep);
  }
  _closeAlphaMenus();
}


void pemAlphaEdit (uint16_t unusedButMandatoryParameter) {
  if(getSystemFlag(FLAG_ALPHA) || calcMode != CM_PEM || tam.mode) {
    hourGlassIconEnabled = false;
    return;
  }
  int16_t func = currentStep[0];
  //printf("DDDDDa func[0] [1] = %i %i\n",func, currentStep[1]);
  if(func & 0x80) {
    func &= 0x7f;
    func <<= 8;
    func |= currentStep[1];
  }
  if((func == ITM_LITERAL || func == ITM_REM || func == ITM_FINISH)) {
    pemAlpha(ITM_EDIT);
  }
  hourGlassIconEnabled = false;
}


void pemAddNumber(int16_t item, bool doInsertInProgram) {
  if(aimBuffer[0] == 0) {
    lastIntegerBase = 0;
    editingLiteralType = 0;
    tmpString[0] = ITM_LITERAL;
    tmpString[1] = STRING_LONG_INTEGER;
    tmpString[2] = 0;
    _insertInProgram((uint8_t *)tmpString, 3);
    memset(nimBufferDisplay, 0, NIM_BUFFER_LENGTH);
    --currentLocalStepNumber;
    currentStep = findPreviousStep(currentStep);
    nimStartNumber(item);
  }

  if(item == ITM_BACKSPACE && ((aimBuffer[0] == '+' && aimBuffer[1] != 0 && aimBuffer[2] == 0) || aimBuffer[1] == 0)) {
    aimBuffer[0] = 0;
  }
  else {
    addItemToNimBuffer(item);
    if(stringByteLength(aimBuffer) > 255) {
      addItemToNimBuffer(ITM_BACKSPACE);
    }
  }
  clearSystemFlag(FLAG_ALPHA);

  if(aimBuffer[0] != '!') {
    if(doInsertInProgram) {
      deleteStepsFromTo(currentStep, findNextStep(currentStep));
    }
    if(aimBuffer[0] != 0) {
      char *tmpPtr = tmpString;
      const char *numBuffer = aimBuffer[0] == '+' ? aimBuffer + 1 : aimBuffer;
      *tmpPtr++ = ITM_LITERAL;
      switch(nimNumberPart) {
        case NP_INT_10:
        case NP_INT_16: {
        //case NP_INT_BASE: {
          if(lastIntegerBase != 0) {
            *tmpPtr++ = STRING_SHORT_INTEGER;
            *tmpPtr++ = lastIntegerBase;
          }
          else {
            *tmpPtr++ = STRING_LONG_INTEGER;
          }
          break;
        }
        case NP_REAL_FLOAT_PART:
        case NP_REAL_EXPONENT:
        case NP_HP32SII_DENOMINATOR:
        case NP_FRACTION_DENOMINATOR: {
          *tmpPtr++ = STRING_REAL34;
          break;
        }
        case NP_COMPLEX_INT_PART:
        case NP_COMPLEX_FLOAT_PART:
        case NP_COMPLEX_EXPONENT: {
          *tmpPtr++ = STRING_COMPLEX34;
          break;
        }
      #if defined(OPTION_UNIT_ALGEBRA)
        case NP_INT_UNIT:
        case NP_REAL_FLOAT_UNIT:
        case NP_REAL_EXPONENT_UNIT: {
          *tmpPtr++ = STRING_UNIT_REAL34;
          break;
        }
      #endif // OPTION_UNIT_ALGEBRA
        default: {
          *tmpPtr++ = STRING_LONG_INTEGER;
          break;
        }
      }
      if(_isAngleType(editingLiteralType)) {
        *(tmpPtr - 1) = editingLiteralType;  // [DL] force literal type when editing angles
      }
      if(doInsertInProgram) {
        _pemInsertText(tmpPtr, numBuffer);
        --currentLocalStepNumber;
        currentStep = findPreviousStep(currentStep);
        if(!programListEnd) {
          scrollPemBackwards();
        }
      }
    }
    calcMode = CM_PEM;
  }
  else {
    aimBuffer[0] = 0;
    nimNumberPart = NP_EMPTY;
  }
}

void pemCloseNumberInput(void) {
  #if defined(OPTION_UNIT_ALGEBRA)
    if(inNimUnitPart() && !nimUnitPartValid()) {                                 // a unit that is not one keeps the entry open under its error, as in NIM: nothing is written
      return;
    }
    nimUnitTrimExponent();
  #endif // OPTION_UNIT_ALGEBRA
  nimCompleteNumber();
  if(editingLiteralType > 0) {     // For EDIT: close number input with the right data or angle type
    switch(editingLiteralType) {
      case STRING_DATE         : _pemCloseDateInput();            break;
      case STRING_TIME         : _pemCloseTimeInput();            break;
      case STRING_ANGLE_RADIAN :
      case STRING_ANGLE_GRAD   :
      case STRING_ANGLE_DEGREE :
      case STRING_ANGLE_DMS    :
      case STRING_ANGLE_MULTPI : _pemCloseAngleInput(editingLiteralType); break;
      default:     ;
    }
    return;
  }

  if(aimBuffer[0] != 0) {
    char *numBuffer = aimBuffer[0] == '+' ? aimBuffer + 1 : aimBuffer;
    char *tmpPtr = tmpString;
    uint32_t inputLength = stringByteLength(numBuffer);
    bool_t doneWithBinaryLiteral = false;

    if((lastIntegerBase != 0) && (nimNumberPart == NP_INT_10 || nimNumberPart == NP_INT_16)) {
      int16_t hashPos = strlen(aimBuffer);
      sprintf(aimBuffer + strlen(aimBuffer), "#%" PRIu16, (int) lastIntegerBase);
      if (checkShortIntegerDigits(aimBuffer) == false) {
        aimBuffer[hashPos] = 0;
        return;
      }
      else {
        nimNumberPart = NP_INT_BASE;
      }
    }
    else if(nimNumberPart == NP_INT_BASE) {
      if (checkShortIntegerDigits(aimBuffer) == false) {
       return;
      }
    }
    else if(nimNumberPart == NP_INT_16) {
      displayCalcErrorMessage(ERROR_INVALID_INTEGER_INPUT, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "An hexdigit is not allowed in a long integer!");
        moreInfoOnError("In function pemCloseNumberInput:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    deleteStepsFromTo(currentStep, findNextStep(currentStep));
    *(tmpPtr++) = ITM_LITERAL;
    switch(nimNumberPart) {
      //case NP_INT_16:
      case NP_INT_BASE: {
        char *basePtr = numBuffer;
        while(*basePtr != '#') {
          ++basePtr;
        }
        *(basePtr++) = 0;
        inputLength = stringByteLength(numBuffer); // we must update here since the content of numBuffer has been truncated
        if(inputLength >= sizeof(uint64_t) && numBuffer[0] != '-') {
          uint8_t base = (uint8_t)atoi(basePtr);
          uint64_t val = 0;
          *(tmpPtr++) = BINARY_SHORT_INTEGER;
          *(tmpPtr++) = (char)atoi(basePtr);
          for(unsigned int i = 0; i < inputLength; ++i) {
            if('0' <= numBuffer[i] && numBuffer[i] <= '9') {
              val *= base;
              val += numBuffer[i] - '0';
            }
            else if('A' <= numBuffer[i] && numBuffer[i] <= 'F') {
              val *= base;
              val += numBuffer[i] - 'A' + 10;
            }
            else if('a' <= numBuffer[i] && numBuffer[i] <= 'f') {
              val *= base;
              val += numBuffer[i] - 'a' + 10;
            }
          }
          for(unsigned int i = 0; i < sizeof(uint64_t); ++i) {
            *(tmpPtr++) = ((uint8_t *)(&val))[i];
          }
          _insertInProgram((uint8_t *)tmpString, (int32_t)(tmpPtr - tmpString));
          doneWithBinaryLiteral = true;
        }
        else {
          *(tmpPtr++) = STRING_SHORT_INTEGER;
          *(tmpPtr++) = (char)atoi(basePtr);
        }
        break;
      }
      case NP_REAL_FLOAT_PART:
      case NP_REAL_EXPONENT:
      case NP_HP32SII_DENOMINATOR:
      case NP_FRACTION_DENOMINATOR: {
        if(inputLength >= REAL34_SIZE_IN_BYTES || nimFractionEntered()) {  // a program literal takes no fraction, so a fraction is written as its value
          real34_t val;
          *(tmpPtr++) = BINARY_REAL34;
          if(nimFractionEntered()) {
            nimLiteralValue(&val, NULL);
          }
          else {
            stringToReal34(numBuffer, &val);
          }
          for(unsigned int i = 0; i < REAL34_SIZE_IN_BYTES; ++i) {
            *(tmpPtr++) = ((uint8_t *)(&val))[i];
          }
          _insertInProgram((uint8_t *)tmpString, (int32_t)(tmpPtr - tmpString));
          doneWithBinaryLiteral = true;
        }
        else {
          *(tmpPtr++) = STRING_REAL34;
        }
        break;
      }
    #if defined(OPTION_UNIT_ALGEBRA)
      case NP_INT_UNIT:
      case NP_REAL_FLOAT_UNIT:
      case NP_REAL_EXPONENT_UNIT: {
        int16_t lastChar = stringLastGlyph(aimBuffer);
        if(aimBuffer[lastChar] == '_') {  // no unit expression, the number is plain
          aimBuffer[lastChar] = 0;
          inputLength--;
          *(tmpPtr++) = (nimNumberPart == NP_INT_UNIT ? STRING_LONG_INTEGER : STRING_REAL34);
        }
        else {
          *(tmpPtr++) = STRING_UNIT_REAL34;
        }
        break;
      }
    #endif // OPTION_UNIT_ALGEBRA
      case NP_COMPLEX_INT_PART:
      case NP_COMPLEX_FLOAT_PART:
      case NP_COMPLEX_EXPONENT:
      case NP_COMPLEX_FRACTION_DENOMINATOR:
      case NP_COMPLEX_HP32SII_DENOMINATOR: {
        bool_t polar = nimPolarEntry();
        if(inputLength >= TO_BYTES(COMPLEX34_SIZE_IN_BLOCKS) || nimFractionEntered() || polar) {  // a program literal takes no fraction and no polar form, so these are written as their value
          real34_t re, im;
          if(nimFractionEntered() || polar) {
            nimLiteralValue(&re, &im);
          }
          else {
            char *imag = numBuffer;
            while(*imag != 'i' && *imag != 0) {
              ++imag;
            }
            if(*imag == 'i') {
              if(imag > numBuffer && *(imag - 1) == '-') {
                *imag = '-';
                *(imag - 1) = 0;
              }
              else if(imag > numBuffer && *(imag - 1) == '+') {
                *imag = 0;
                *(imag - 1) = 0;
                ++imag;
              }
              else {
                *imag = 0;
              }
            }
            stringToReal34(numBuffer, &re);
            stringToReal34(imag, &im);
          }

          *(tmpPtr++) = BINARY_COMPLEX34;
          for(unsigned int i = 0; i < REAL34_SIZE_IN_BYTES; ++i) {
            *(tmpPtr++) = ((uint8_t *)(&re))[i];
          }
          for(unsigned int i = 0; i < REAL34_SIZE_IN_BYTES; ++i) {
            *(tmpPtr++) = ((uint8_t *)(&im))[i];
          }
          _insertInProgram((uint8_t *)tmpString, (int32_t)(tmpPtr - tmpString));
          doneWithBinaryLiteral = true;
        }
        else {
          *(tmpPtr++) = STRING_COMPLEX34;
        }
        break;
      }
      default: {
        *(tmpPtr++) = STRING_LONG_INTEGER;
        break;
      }
    }
    if(!doneWithBinaryLiteral) {
      _pemInsertText(tmpPtr, numBuffer);
      pemCursorIsZerothStep = false;
    }
  }
  else {
    deleteStepsFromTo(currentStep, findNextStep(currentStep));
  }

#if defined(OPTION_UNIT_ALGEBRA)
  if(inNimUnitPart()) {
    nimUnitMenusPop();
  }
#endif // OPTION_UNIT_ALGEBRA
  aimBuffer[0] = '!';
  nimNumberPart = NP_EMPTY;
  lastIntegerBase = 0;
}

static void _pemCloseTimeInput(void) {
  switch(nimNumberPart) {
    case NP_INT_10:
    case NP_REAL_FLOAT_PART: {
      deleteStepsFromTo(currentStep, findNextStep(currentStep));
      if(aimBuffer[0] != 0) {
        char *numBuffer = aimBuffer[0] == '+' ? aimBuffer + 1 : aimBuffer;
        char *tmpPtr = tmpString;
        *(tmpPtr++) = ITM_LITERAL;
        *(tmpPtr++) = STRING_TIME;
        _pemInsertText(tmpPtr, numBuffer);
      }

      aimBuffer[0] = '!';
      break;
    }
  }
}

static void _pemCloseDateInput(void) {
  if(nimNumberPart == NP_REAL_FLOAT_PART) {
    deleteStepsFromTo(currentStep, findNextStep(currentStep));
    if(aimBuffer[0] != 0) {
      char *numBuffer = aimBuffer[0] == '+' ? aimBuffer + 1 : aimBuffer;
      char *tmpPtr = tmpString;
      *(tmpPtr++) = ITM_LITERAL;
      *(tmpPtr++) = STRING_DATE;

      reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
      stringToReal34(numBuffer, REGISTER_REAL34_DATA(TEMP_REGISTER_1));
      convertReal34RegisterToDateRegister(TEMP_REGISTER_1, TEMP_REGISTER_1, false);  //no !YYsystem needed here
      internalDateToJulianDay(REGISTER_REAL34_DATA(TEMP_REGISTER_1), REGISTER_REAL34_DATA(TEMP_REGISTER_1));

      if (lastErrorCode == 0) {
        real34ToString(REGISTER_REAL34_DATA(TEMP_REGISTER_1), numBuffer);  // the Julian day number, written over the typed date
        _pemInsertText(tmpPtr, numBuffer);
      }
    }

    aimBuffer[0] = '!';
  }
}

static void _pemCloseAngleInput(uint8_t literalType) {
  nimCompleteNumber();
  switch(nimNumberPart) {
    case NP_FRACTION_DENOMINATOR:
    case NP_HP32SII_DENOMINATOR: {  // an angle literal is text, so a fraction is written as the text of its value
      real34_t value;
      nimLiteralValue(&value, NULL);
      if(literalType == STRING_ANGLE_DMS) {
        real34FromDegToDms(&value, &value);
      }
      real34ToString(&value, aimBuffer);
      char *exponent = strchr(aimBuffer, 'E');
      if(exponent != NULL) {  // a literal takes its exponent in lower case
        *exponent = 'e';
      }
      #if !defined(OSX)
        __attribute__ ((fallthrough));
      #endif // !OSX
    }
    case NP_INT_10:
    case NP_REAL_FLOAT_PART:
    case NP_REAL_EXPONENT: {
      deleteStepsFromTo(currentStep, findNextStep(currentStep));
      if(aimBuffer[0] != 0) {
        char *numBuffer = aimBuffer[0] == '+' ? aimBuffer + 1 : aimBuffer;
        char *tmpPtr = tmpString;
        *(tmpPtr++) = ITM_LITERAL;
        *(tmpPtr++) = literalType;
        _pemInsertText(tmpPtr, numBuffer);
      }
      editingLiteralType = 0;
      aimBuffer[0] = '!';
      break;
    }
  }
}

static uint8_t _angleLiteralType(int16_t func) {  // the literal type an angle key gives the number being entered, 0 for any other key
  switch(func) {
    case ITM_DEG2: {
      return STRING_ANGLE_DEGREE;
    }
    case ITM_DMS2: {
      return STRING_ANGLE_DMS;
    }
    case ITM_GRAD2: {
      return STRING_ANGLE_GRAD;
    }
    case ITM_MULPI2: {
      return STRING_ANGLE_MULTPI;
    }
    case ITM_RAD2: {
      return STRING_ANGLE_RADIAN;
    }
    default: {
      return 0;
    }
  }
}


void insertStepInProgram(const int16_t newFunc) {
                                #if defined(DEBUG_PGM)
                                  print_caller(NULL);
                                #endif
  // A FOR or a NEXT enters in the form VALID has not passed, as a new partner number enters as 00. VALID has to run before the program will.
  const int16_t func = structNotCheckedOp(newFunc);
  uint32_t opBytes = (func >= 128) ? 2 : 1;

  if(func == ITM_END) {
    #if defined(OPTION_STRUCTURED_PGM)
      // The split leaves the steps above the END behind, out of the editor's reach and out of AVALID's on the way out. AVALID checks them here instead, and holds the
      // END back on a fault, as it holds the editor on one.
      if(getSystemFlag(FLAG_AUTOVALID) && !structEndSplitsWell()) {
        return;
      }
    #endif // OPTION_STRUCTURED_PGM
    firstDisplayedLocalStepNumber = 0;
  }

  #if defined(OPTION_UNIT_ALGEBRA)
    if(inNimUnitPart()) {                                                        // the unit of a number is being typed: a glyph goes into the unit part; anything else closes it
      int16_t glyph = func;                                                      // with its unit as ENTER does, or keeps the entry open under its error when the unit is not one
      if(nimUnitPartChar(func)) {                                                // numlock and the case toggle apply as they do to alpha entry
        glyph = numlockReplacements(0, func, getSystemFlag(FLAG_NUMLOCK), shiftF, shiftG);
        if(alphaCase == AC_LOWER && ITM_A <= glyph && glyph <= ITM_Z) {
          glyph += ITM_a - ITM_A;
        }
      }
      pemAddNumber(glyph, true);
      showFunctionNameItem = 0;
      showFunctionNameCounter = 0;
      if(inNimUnitPart() || nimUnitPartChar(func) || func == ITM_ENTER) {
        return;
      }
    }                                                                            // the number closed: the function's own step follows it, as after a plain number
  #endif // OPTION_UNIT_ALGEBRA

  if(func == ITM_AIM || (!tam.mode && getSystemFlag(FLAG_ALPHA))) {
    if(aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA)) {
      pemCloseNumberInput();
      aimBuffer[0] = 0;
    }
    tam.function = ITM_LITERAL;
    pemAlpha(func);
    pemCursorIsZerothStep = false;
    return;
  }
  else if(func == ITM_REM || func == ITM_FINISH) {
    if(aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA)) {
      pemCloseNumberInput();
      aimBuffer[0] = 0;
    }
    if(catalog) {      // If called from a catalog such as FNCS, exit catalog and Asm Mode
      leaveAsmMode();
      popSoftmenu();
      if(currentMenu() == -MNU_CATALOG) {   // drop the CAT menu too
        popSoftmenu();
      }
    }
    tam.function = func;
    pemAlpha(func);
    pemCursorIsZerothStep = false;
    return;
  }
  else if(func == ITM_42STRING || func == ITM_42APPEND) {
    tmpString[0] = (func >> 8) | 0x80;
    tmpString[1] =  func  & 0xff;
    tmpString[2] = (char)STRING_LABEL_VARIABLE;
    _pemInsertText(tmpString + 3, aimBuffer);
    aimBuffer[0] = 0;
    return;
  }

  if(   indexOfItems[func].func == addItemToBuffer
     || (!tam.mode && aimBuffer[0] != 0 && (   func == ITM_CHS || func == ITM_CC || func == ITM_op_j || func == ITM_op_j_pol || func == ITM_toINT
                                            || (nimNumberPart == NP_INT_BASE && (   ( isR47FAM && (func == ITM_SQUAREROOTX || func == ITM_YX))
                                                                                 || (!isR47FAM && (func == ITM_1ONX        || func == ITM_LOG10))
                                                                                 || func == ITM_RCL || func == ITM_EXPONENT || func == ITM_ENTER))))) {
    pemAddNumber(func, true);
    return;
  }
  else if(nimNumberPart == NP_INT_BASE) {
    return;
  }
  #if defined(OPTION_UNIT_ALGEBRA)
    // f . opens the unit part of the number
    else if(func == ITM_SHOW && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA) && lastIntegerBase == 0 && (nimNumberPart == NP_INT_10 || nimNumberPart == NP_REAL_FLOAT_PART || nimNumberPart == NP_REAL_EXPONENT)) {   // f . opens the unit part of the number
      pemAddNumber(func, true);
      return;
    }
  #endif // OPTION_UNIT_ALGEBRA
  else if(func == ITM_CONSTpi && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA) && nimPiAfterI()) {
    pemCloseNumberInput();
    aimBuffer[0] = 0;
    return;
  }
  else if(_angleLiteralType(func) != 0 && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA) && (nimNumberPart == NP_INT_10 || nimNumberPart == NP_REAL_FLOAT_PART)) {
    _pemCloseAngleInput(_angleLiteralType(func));
    aimBuffer[0] = 0;
    return;
  }
  else if((func == ITM_dotD) && editingLiteralType != 0 && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA)) {  // cancel time/date/angle type and close number input
    editingLiteralType = 0;
    pemCloseNumberInput();
    aimBuffer[0] = '!';
  }
  #if defined(OPTION_DRG_CFG)
    else if((func == ITM_DRG) && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA) && (drgConfig & (1 << DRG_NIM_BIT)) && (nimComplexPart() || nimRealOrFractionPart())) {
      if(nimComplexPart()) {
        pemAddNumber(ITM_DRG, true);    // the angle takes the unit DRG chooses, as in NIM, and the input stays open
        return;
      }
      uint16_t unit = editingLiteralType - STRING_ANGLE_RADIAN;  // STRING_ANGLE_* follow angularMode_t
      if(unit > amMultPi) {
        unit = amNone;
      }
      DRG_cycNim(&unit);
      DRG_Cycling = 0;
      editingLiteralType = (unit == amNone ? 0 : STRING_ANGLE_RADIAN + unit);
      pemAddNumber(ITM_NOP, true);    // the step in the program becomes a literal of that unit, and the input stays open
      return;
    }
  #endif // OPTION_DRG_CFG
  else if((func == ITM_DRG) && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA) && (nimNumberPart == NP_INT_10 || nimNumberPart == NP_REAL_FLOAT_PART)) {
    if(currentAngularMode > amMultPi) {
      return;
    }
    _pemCloseAngleInput(STRING_ANGLE_RADIAN + currentAngularMode);  // STRING_ANGLE_* follow angularMode_t
    aimBuffer[0] = 0;
    return;
  }

  if(!tam.mode && !tam.alpha && aimBuffer[0] != 0 && func != ITM_HMStoTM && func != ITM_EXIT1) {
    if((func == ITM_dotD) || ((editingLiteralType == STRING_DATE) && ( func != ITM_ms)))  {
      _pemCloseDateInput();
      if(aimBuffer[0] == '!') {
        aimBuffer[0] = 0;
        return;
      }
    }
    else if((func == ITM_ms) || (editingLiteralType == STRING_TIME)) {
      _pemCloseTimeInput();
      if(aimBuffer[0] == '!') {
        aimBuffer[0] = 0;
        return;
      }
    }
    else {
      pemCloseNumberInput();  // For EDIT: it closes number input with the right angle type
      if(lastErrorCode == ERROR_NONE) {
        aimBuffer[0] = 0;
      }
      if(func == ITM_ENTER) {  // just close number editing, don't insert ENTER
        return;
      }
    }
  }

  char buffer[16];
  xcopy(buffer, tmpString, 16);    // Save tmpString content for dynamic menus

  if(func < 128) {
    tmpString[0] = func;
  }
  else {
    tmpString[0] = (func >> 8) | 0x80;
    tmpString[1] =  func       & 0xff;
  }

   switch(indexOfItems[func].status & PTP_STATUS) {
    case PTP_DISABLED: {
      switch(func) {
        case ITM_KEYG:           // 1498
        case ITM_KEYX:           // 1499
        case ITM_42KEYG:         // 2795
        case ITM_42KEYX: {       // 2796
            int opLen;
            uint16_t keyFunc;
            if((func == ITM_42KEYG) || (func == ITM_42KEYX)) {
              keyFunc = ITM_42KEY;
            }
            else {
              keyFunc = ITM_KEY;
            }
            tmpString[0] = (char)((keyFunc >> 8) | 0x80);
            tmpString[1] = (char)( keyFunc       & 0xff);
            if(tam.keyAlpha) {
              uint16_t nameLength = stringByteLength(aimBuffer + AIM_BUFFER_LENGTH / 2);
              tmpString[2] = (char)INDIRECT_VARIABLE;
              tmpString[3] = (char)nameLength;
              xcopy(tmpString + 4, aimBuffer + AIM_BUFFER_LENGTH / 2, nameLength);
              opLen = nameLength + 4;
            }
            else if(tam.keyIndirect) {
              tmpString[2] = (char)INDIRECT_REGISTER;
              tmpString[3] = tam.key;
              opLen = 4;
            }
            else {
              tmpString[2] = tam.key;
              opLen = 3;
            }

            tmpString[opLen + 0] = (((func == ITM_KEYX) || (func == ITM_42KEYX)) ? ITM_XEQ : ITM_GTO);
            if(tam.alpha) {
              uint16_t nameLength = stringByteLength(aimBuffer);
              tmpString[opLen + 1] = (char)(tam.indirect ? INDIRECT_VARIABLE : tam.colon ? LOCAL_LABEL_VARIABLE : STRING_LABEL_VARIABLE);
              tmpString[opLen + 2] = nameLength;
              xcopy(tmpString + opLen + 3, aimBuffer, nameLength);
              _insertInProgram((uint8_t *)tmpString, nameLength + opLen + 3);
            }
            else if(tam.indirect) {
              tmpString[opLen + 1] = (char)INDIRECT_REGISTER;
              tmpString[opLen + 2] = tam.value;
              _insertInProgram((uint8_t *)tmpString, opLen + 3);
            }
            else {
              tmpString[opLen + 1] = tam.value;
              _insertInProgram((uint8_t *)tmpString, opLen + 2);
            }
          break;
        }

        case ITM_GTOP: {         // 1482
          break;
        }

        case ITM_DELPALL: {       // 1426
          fnClPAll(NOT_CONFIRMED);
          break;
        }

        case ITM_BST: {          // 1734
          fnBst(NOPARAM);
          break;
        }

        case ITM_SST: {          // 1736
          fnSst(NOPARAM);
          break;
        }

        case VAR_ACC: {          // 1192
          tmpString[0] = ITM_STO;
          tmpString[1] = (char)STRING_LABEL_VARIABLE;
          tmpString[2] = 3;
          tmpString[3] = 'A';
          tmpString[4] = 'C';
          tmpString[5] = 'C';
          _insertInProgram((uint8_t *)tmpString, 6);
          break;
        }

        case VAR_UEST:           // 2545
        case VAR_LEST: {         // 2546
          tmpString[0] = ITM_STO;
          tmpString[1] = (char)STRING_LABEL_VARIABLE;
          tmpString[2] = 5;
          if(func == VAR_UEST) {
            tmpString[3] = STD_UP_ARROW[0];
            tmpString[4] = STD_UP_ARROW[1];
          }
          else {
            tmpString[3] = STD_DOWN_ARROW[0];
            tmpString[4] = STD_DOWN_ARROW[1];
          }
          tmpString[5] = 'E';
          tmpString[6] = 's';
          tmpString[7] = 't';
          _insertInProgram((uint8_t *)tmpString, 8);
          break;
        }

        case VAR_ULIM:           // 1193
        case VAR_LLIM: {         // 1194
          tmpString[0] = ITM_STO;
          tmpString[1] = (char)STRING_LABEL_VARIABLE;
          tmpString[2] = 5;
          if(func == VAR_ULIM) {
            tmpString[3] = STD_UP_ARROW[0];
            tmpString[4] = STD_UP_ARROW[1];
          }
          else {
            tmpString[3] = STD_DOWN_ARROW[0];
            tmpString[4] = STD_DOWN_ARROW[1];
          }
          tmpString[5] = 'L';
          tmpString[6] = 'i';
          tmpString[7] = 'm';
          _insertInProgram((uint8_t *)tmpString, 8);
          break;
      }

        case VAR_UY:             // 2547
        case VAR_LY:             // 2548
        case VAR_UX:             // 1205
        case VAR_LX: {           // 1206
          tmpString[0] = ITM_STO;
          tmpString[1] = (char)STRING_LABEL_VARIABLE;
          tmpString[2] = 3;
          if(func == VAR_UX || func == VAR_UY) {
            tmpString[3] = STD_UP_ARROW[0];
            tmpString[4] = STD_UP_ARROW[1];
          }
          else {
            tmpString[3] = STD_DOWN_ARROW[0];
            tmpString[4] = STD_DOWN_ARROW[1];
          }
          if(func == VAR_UX || func == VAR_LX) {
            tmpString[5] = 'X';
          }
          else {
            tmpString[5] = 'Y';
          }
          _insertInProgram((uint8_t *)tmpString, 6);
          break;
      }

        case ITM_USERMODE: {     // 1729
          fnFlipFlag(FLAG_USER);
          break;
        }
      }
      break;
    }

    case PTP_NONE: {
      if(func == ITM_HMStoTM  && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA)) {
        _pemCloseTimeInput();
        if(aimBuffer[0] != '!') {
          pemCloseNumberInput();
          aimBuffer[0] = 0;
          tmpString[0] = (func >> 8) | 0x80;
          tmpString[1] =  func       & 0xff;
          _insertInProgram((uint8_t *)tmpString, 2);
        }
        aimBuffer[0] = 0;
      }
      else {
        _insertInProgram((uint8_t *)tmpString, 1 + (func >= 128));
      }
      break;
    }

    case PTP_NUMBER_16: {
      if(isFunctionOldParam16(func)) {  // original Param16 functions without indirection support (little endian parameter)
        tmpString[2] = (char)(tam.value & 0xff); // little endian
        tmpString[3] = (char)(tam.value >> 8);
        _insertInProgram((uint8_t *)tmpString, 4);
      }
      else {                        // new Param16 functions with indirection support (big endian parameter)
        if(tam.alpha && tam.indirect) {
          uint16_t nameLength = stringByteLength(aimBuffer);
          tmpString[opBytes    ] = (char)(INDIRECT_VARIABLE);
          tmpString[opBytes + 1] = nameLength;
          xcopy(tmpString + opBytes + 2, aimBuffer, nameLength);
          _insertInProgram((uint8_t *)tmpString, nameLength + opBytes + 2);
        }
        else if(tam.indirect) {
          tmpString[opBytes    ] = (char)INDIRECT_REGISTER;
          tmpString[opBytes + 1] = tam.value + (tam.dot ? FIRST_LOCAL_REGISTER : 0);
          _insertInProgram((uint8_t *)tmpString, opBytes + 2);
        }
        else {
        tmpString[2] = (char)(tam.value >> 8);   // BIG endian
        tmpString[3] = (char)(tam.value & 0xff);
        _insertInProgram((uint8_t *)tmpString, 4);
        }
      }
      break;
    }

    case PTP_LITERAL:
    case PTP_REM: {
      // nothing to do here
      break;
    }

    case PTP_SKIP_BACK: {
        // A new partner number enters as 00 and nothing prompts for one: VALID puts the numbers in. SKIP and BACK still take the value typed.
        tmpString[opBytes    ] = structOpHasNumber(func) ? 0 : (tam.dot ? tam.value + FIRST_LOCAL_REGISTER_IN_KS_CODE : tam.value);
        _insertInProgram((uint8_t *)tmpString, opBytes + 1);
      break;
    }

    default: {
      uint32_t opBytes = 1 + (func >= 128);

      if(tam.mode == TM_VALUE && ((indexOfItems[func].status & PTP_STATUS) == PTP_NUMBER_8_16) && tam.value > 250) {
        tmpString[opBytes    ] = (char)CNST_BEYOND_250;
        tmpString[opBytes + 1] = tam.value - 250;
        _insertInProgram((uint8_t *)tmpString, opBytes + 2);
      }
      else if(tam.mode == TM_CMP && tam.value == TEMP_REGISTER_1) {
        tmpString[opBytes    ] = (char)(real34IsZero(REGISTER_REAL34_DATA(TEMP_REGISTER_1)) ? VALUE_0 : VALUE_1);
        _insertInProgram((uint8_t *)tmpString, opBytes + 1);
      }
      else if((tam.mode == TM_FLAGR || tam.mode == TM_FLAGW) && tam.alpha && !tam.indirect) {
        tmpString[opBytes    ] = (char)SYSTEM_FLAG_NUMBER;
        tmpString[opBytes + 1] = tam.value;
        _insertInProgram((uint8_t *)tmpString, opBytes + 2);
      }
      else if((tam.mode == TM_MENU) && !tam.alpha && !tam.indirect) {
        uint16_t nameLength;
        tmpString[opBytes    ] = (char)STRING_LABEL_VARIABLE;
        if(tam.value == MNU_DYNAMIC) {
          nameLength  = stringByteLength(buffer);
          tmpString[opBytes + 1] = nameLength;
          xcopy(tmpString + opBytes + 2, buffer, nameLength);
          _insertInProgram((uint8_t *)tmpString, nameLength + opBytes + 2);
        }
        else {
          nameLength  = stringByteLength(indexOfItems[tam.value].itemCatalogName);
          tmpString[opBytes + 1] = nameLength;
          xcopy(tmpString + opBytes + 2, indexOfItems[tam.value].itemCatalogName, nameLength);
          _insertInProgram((uint8_t *)tmpString, nameLength + opBytes + 2);
        }
      }
      else if(tam.alpha) {
        uint16_t nameLength = stringByteLength(aimBuffer);
        tmpString[opBytes    ] = (char)(tam.indirect ? INDIRECT_VARIABLE : tam.colon ? LOCAL_LABEL_VARIABLE : STRING_LABEL_VARIABLE);
        tmpString[opBytes + 1] = nameLength;
        xcopy(tmpString + opBytes + 2, aimBuffer, nameLength);
        _insertInProgram((uint8_t *)tmpString, nameLength + opBytes + 2);
      }
      else if(tam.indirect) {
        tmpString[opBytes    ] = (char)INDIRECT_REGISTER;
        tmpString[opBytes + 1] = (tam.dot ? tam.value + FIRST_LOCAL_REGISTER_IN_KS_CODE : regCtoKS(tam.value));
        _insertInProgram((uint8_t *)tmpString, opBytes + 2);
      }
      else {
        tmpString[opBytes    ] = (tam.dot ? tam.value + FIRST_LOCAL_REGISTER_IN_KS_CODE : (tam.mode == TM_LABEL || tam.mode == TM_LBLONLY) ? tam.value : regCtoKS(tam.value));
        _insertInProgram((uint8_t *)tmpString, opBytes + 1);
      }
  }
  }

  if(func != ITM_EDIT) {
    aimBuffer[0] = 0;
  }
}


void insertUserItemInProgram(int16_t func, char *funcParam) {
  uint32_t opBytes=0;
  uint16_t nameLength = stringByteLength(funcParam);

  if((!pemCursorIsZerothStep) && ((aimBuffer[0] == 0 && !getSystemFlag(FLAG_ALPHA)) || tam.mode) && !isAtEndOfProgram(currentStep) && !isAtEndOfPrograms(currentStep)) {
    currentStep = findNextStep(currentStep);
    ++currentLocalStepNumber;
  }
  if(func < 128) {
    tmpString[opBytes++] = func;
  }
  else {
    tmpString[opBytes++] = (func >> 8) | 0x80;
    tmpString[opBytes++] =  func       & 0x7f;
  }

  tmpString[opBytes    ] = (char)STRING_LABEL_VARIABLE;
  tmpString[opBytes + 1] = nameLength;
  xcopy(tmpString + opBytes + 2, funcParam, nameLength);
  _insertInProgram((uint8_t *)tmpString, nameLength + opBytes + 2);

  currentStep = findPreviousStep(currentStep);
  if(currentLocalStepNumber > 1) {
    --currentLocalStepNumber;
  }
  pemCursorIsZerothStep = false;
  if(!programListEnd) {
    scrollPemBackwards();
  }
}

void insertNumericParamItemInProgram(int16_t func, uint16_t param) {             // a parameterized item with its numeric value already decided (a UNITS
  const bool_t  savedAlpha    = tam.alpha;                                       // cell, an assigned unit key): addStepInProgram owns the cursor, so the
  const bool_t  savedIndirect = tam.indirect;                                    // step lands AFTER the current one with the pointer on it; the TAM slots
  const int16_t savedValue    = tam.value;                                       // only take the parameter in and come back untouched
  tam.alpha    = false;
  tam.indirect = false;
  tam.value    = (int16_t)param;
  addStepInProgram(func);
  tam.alpha    = savedAlpha;
  tam.indirect = savedIndirect;
  tam.value    = savedValue;
}


void addStepInProgram(int16_t func) {
                                #if defined(DEBUG_PGM)
                                  print_caller(NULL);
                                #endif
  const bool_t cursorWasZerothStep = pemCursorIsZerothStep;
  if((!pemCursorIsZerothStep) && ((aimBuffer[0] == 0 && !getSystemFlag(FLAG_ALPHA)) || tam.mode) && !isAtEndOfProgram(currentStep) && !isAtEndOfPrograms(currentStep)) {
    currentStep = findNextStep(currentStep);
    ++currentLocalStepNumber;
  }
  insertStepInProgram(func);
  if((aimBuffer[0] == 0 && !getSystemFlag(FLAG_ALPHA)) || tam.mode) {
    currentStep = findPreviousStep(currentStep);
    if(currentLocalStepNumber > 1) {
      --currentLocalStepNumber;
    }
    pemCursorIsZerothStep = false;
    if((indexOfItems[func].status & PTP_STATUS) == PTP_DISABLED) {
      switch(func) {
        case VAR_ACC:            // 1192
        case VAR_ULIM:           // 1193
        case VAR_LLIM:           // 1194
        case VAR_UX:             // 1205
        case VAR_LX:             // 1206
        case VAR_UEST:           // 2545
        case VAR_LEST:           // 2546
        case VAR_UY:             // 2547
        case VAR_LY:             // 2548
        case ITM_DELPALL:        // 1426
        case ITM_GTOP:           // 1482
        case ITM_KEYG:           // 1498
        case ITM_KEYX:           // 1499
        case ITM_42KEYG:         // 2795
        case ITM_42KEYX:         // 2796
        case ITM_BST:            // 1734
        case ITM_SST: {          // 1736
          break;
        }
        default: {
          pemCursorIsZerothStep = cursorWasZerothStep;       // no step went in, so the cursor stays where it was
          return;
        }
      }
    }
    if(!programListEnd) {
      scrollPemBackwards();
    }
  }
}



calcRegister_t findNamedLabel(const char *labelName, uint8_t labelType) {
  return findNamedLabelWithDuplicate(labelName, 0, labelType);
}



// The label list index of the program a command names, for every command that keeps a program rather than jumping to it: PGMSLV, PGMINT, PGMPLT, PGMDRV, VARMNU,
// the sums and products, and the interactive arm of SOLVE, the integral, PLT f and the derivatives. A local label 00 to 99 or A to l is searched in the running
// program the way GTO and XEQ search it, a named label arrives already resolved, and a lettered register names a global label. INVALID_VARIABLE comes back with
// the reason already reported, so every caller stores only on a good answer and none of them repeats the three cases. caller is the "In function x:" text.
calcRegister_t findProgramLabel(uint16_t label, const char *caller) {
  if(label <= LAST_LOCAL_LABEL) { // Local label from 00 to 99 or from A to l
    for(uint16_t lbl=0; lbl<numberOfLabels; lbl++) {
      if(labelList[lbl].program > currentProgramNumber) { // After the current program
        break;
      }
      if(labelList[lbl].program == currentProgramNumber && labelList[lbl].step < 0 && *(labelList[lbl].labelPointer) == label && *(labelList[lbl].labelPointer - 1) == ITM_LBL) {
        return lbl + FIRST_LABEL;
      }
    }
    displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "there is no local label %02u in current program", label);
      moreInfoOnError(caller, errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return INVALID_VARIABLE;
  }
  if(FIRST_LABEL <= label && label <= LAST_LABEL) {
    return label;
  }
  if(REGISTER_X <= label && label <= REGISTER_T) { // Interactive mode
    char buf[2];
    buf[0] = letteredRegisterName((calcRegister_t)label);
    buf[1] = 0;
    label = findNamedLabel(buf, GLOBAL_LABELS);
    if(label == INVALID_VARIABLE) {
      displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "string '%s' is not a named label", buf);
        moreInfoOnError(caller, errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    return label;
  }
  displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    sprintf(errorMessage, "unexpected parameter %u", label);
    moreInfoOnError(caller, errorMessage, NULL, NULL);
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  return INVALID_VARIABLE;
}



calcRegister_t findNamedLabelWithDuplicate(const char *labelName, int16_t dupNum, uint8_t labelType) {
  if((labelType == ALL_LABELS) || (labelType == LOCAL_LABELS)) {       // Start searching for local named labels
    bool_t labelFound = false;
    uint16_t firstLabel = 0;
    uint16_t nextLabel = 0;
    uint16_t lbl;

    for(lbl=0; lbl<numberOfLabels; lbl++) {
      if(labelList[lbl].program > currentProgramNumber) {   // After the current program
        break;
      }
      if(labelList[lbl].program == currentProgramNumber) { // Within the current progrm
        if(labelList[lbl].step < 0 &&  *(labelList[lbl].labelPointer - 1) == LOCAL_LABEL_VARIABLE) { // Is a named local label
          uint8_t lblNameLen = boundProgramNameLength(labelList[lbl].labelPointer + 1, *(labelList[lbl].labelPointer));
          xcopy(tmpString, labelList[lbl].labelPointer + 1, lblNameLen);
          tmpString[lblNameLen] = 0;
          if(compareString(tmpString, labelName, CMP_BINARY) == 0) {   // Label name match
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
    }
    // return local label found, if any
    if(labelFound) {   // If a local label found in the program
      lbl = (nextLabel != 0 ? nextLabel : firstLabel); // First found label label after current program step or the first found label in the program
      return lbl + FIRST_LABEL;
    }
  }
  if((labelType == ALL_LABELS) || (labelType == GLOBAL_LABELS)) {      // then search global labels
    for(uint16_t lbl = 0; lbl < numberOfLabels; lbl++) {
      if(labelList[lbl].step > 0) {
        uint8_t lblNameLen = boundProgramNameLength(labelList[lbl].labelPointer + 1, *(labelList[lbl].labelPointer));
        xcopy(tmpString, labelList[lbl].labelPointer + 1, lblNameLen);
        tmpString[lblNameLen] = 0;
        if(compareString(tmpString, labelName, CMP_BINARY) == 0) {
          if(dupNum <= 0) {
            return lbl + FIRST_LABEL;
          }
          else {
            --dupNum;
          }
        }
      }
    }
  }
  return INVALID_VARIABLE;
}



uint16_t getNumberOfSteps(void) {
  if(currentProgramNumber == numberOfPrograms) {
    uint16_t numberOfSteps = 1;
    uint8_t *step = programList[currentProgramNumber - 1].instructionPointer;
    while(!(isAtEndOfProgram(step) || isAtEndOfPrograms(step))) { // END or .END.
      ++numberOfSteps;
      step = findNextStep(step);
    }
    return numberOfSteps;
  }
  else {
    return programList[currentProgramNumber].step - programList[currentProgramNumber - 1].step;
  }
}
