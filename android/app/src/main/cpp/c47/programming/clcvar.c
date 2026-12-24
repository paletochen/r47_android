// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file clcvar.c
 ***********************************************/

#include "c47.h"

  static void _clearVar(calcRegister_t regist) {
    switch(getRegisterDataType(regist)) {
      case dtLongInteger: {
        longInteger_t l;
        longIntegerInit(l);
        convertLongIntegerToLongIntegerRegister(l, regist);
        longIntegerFree(l);
        break;
      }

      case dtReal34:
      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34:                                                        // the number clears, the unit expression stays, as every other type keeps its shape
      #endif // OPTION_UNIT_ALGEBRA
      case dtTime: {
        real34SetZero(REGISTER_REAL34_DATA(regist));
        break;
      }

      case dtComplex34: {
        real34SetZero(REGISTER_REAL34_DATA(regist));
        real34SetZero(REGISTER_IMAG34_DATA(regist));
        break;
      }

      case dtDate: {
        composeJulianDay(const34_0, const34_1, const34_1, REGISTER_REAL34_DATA(regist));
        julianDayToInternalDate(REGISTER_REAL34_DATA(regist), REGISTER_REAL34_DATA(regist));
        break;
      }

      case dtString: {
        reallocateRegister(regist, dtString, 1, amNone);
        break;
      }

      case dtReal34Matrix: {
        real34Matrix_t m;
        linkToRealMatrixRegister(regist, &m);
        for(uint32_t i = 0; i < m.header.matrixRows * m.header.matrixColumns; i++) {
          real34SetZero(VARIABLE_REAL34_DATA(&m.matrixElements[i]));
        }
        break;
      }

      case dtComplex34Matrix: {
        complex34Matrix_t m;
        linkToComplexMatrixRegister(regist, &m);
        for(uint32_t i = 0; i < m.header.matrixRows * m.header.matrixColumns; i++) {
          real34SetZero(VARIABLE_REAL34_DATA(&m.matrixElements[i]));
          real34SetZero(VARIABLE_IMAG34_DATA(&m.matrixElements[i]));
        }
        break;
      }

      case dtShortInteger: {
        convertUInt64ToShortIntegerRegister(false, 0, getRegisterTag(regist), regist);
        break;
      }

      case dtConfig: {
        break;
      }

      default: {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgDataTypeUnknown], "_clearVar", getDataTypeName(getRegisterDataType(regist), false, false));
        displayBugScreen(errorMessage);
      }
    }
  }

  static void _indirectRegister(uint8_t *paramAddress) {
    uint8_t opParam = *(uint8_t *)paramAddress;
    if(opParam <= LAST_LOCAL_REGISTER_IN_KS_CODE) { // Local register from .00 to .98
      _clearVar(regKStoC(opParam));
    }
    else {
      sprintf(tmpString, "\nIn function _indirectRegister: " STD_RIGHT_ARROW " %u is not a valid parameter!", opParam);
    }
  }

  static void _indirectVariable(uint8_t *stringAddress) {
    calcRegister_t regist;
    getStringLabelOrVariableName(stringAddress);
    regist = findOrAllocateNamedVariable(tmpStringLabelOrVariableName);
    _clearVar(regist);
  }

  static void _processOp(uint8_t *paramAddress, uint16_t op, uint16_t paramMode) {
    uint8_t opParam = *(uint8_t *)(paramAddress++);

    switch(paramMode) {
      case PARAM_DECLARE_LABEL: {
        // nothing to do
        break;
      }

      case PARAM_LABEL: {
        if(opParam <= LAST_LOCAL_LABEL) { // Local label from 00 to 99 or from A to l
          // nothing to do
        }
        else if(opParam == STRING_LABEL_VARIABLE) {
          // nothing to do
        }
        else if(opParam == INDIRECT_REGISTER) {
          _indirectRegister(paramAddress);
        }
        else if(opParam == INDIRECT_VARIABLE) {
          _indirectVariable(paramAddress);
        }
        else {
          sprintf(tmpString, "\nIn function _processOp: case PARAM_LABEL, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
        }
        break;
      }

      case PARAM_FLAG: {
        if(opParam <= LAST_LOCAL_FLAG) { // Global flag from 00 to 99, Lettered flag from X to K, or Local flag from .00 to .31
          // nothing to do
        }
        else if(FIRST_LOCAL_FLAG + NUMBER_OF_LOCAL_FLAGS <= opParam && opParam < SYSTEM_FLAG_NUMBER) { // Lettered flag from M to S or E to W, or unused codes
          // nothing to do
        }
        else if(opParam == SYSTEM_FLAG_NUMBER) { // System flag, index in the next byte
          // nothing to do
        }
        else if(opParam == INDIRECT_REGISTER) {
          _indirectRegister(paramAddress);
        }
        else if(opParam == INDIRECT_VARIABLE) {
          _indirectVariable(paramAddress);
        }
        else {
          sprintf(tmpString, "\nIn function _processOp: case PARAM_FLAG, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
        }
        break;
      }

      case PARAM_NUMBER_8: {
        if(opParam <= (indexOfItems[op].tamMinMax & TAM_MAX_MASK)) { // Value from 0 to 99
          // nothing to do
        }
        else if(opParam == INDIRECT_REGISTER) {
          _indirectRegister(paramAddress);
        }
        else if(opParam == INDIRECT_VARIABLE) {
          _indirectVariable(paramAddress);
        }
        else {
          sprintf(tmpString, "\nIn function _processOp: case PARAM_NUMBER, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
        }
        break;
      }

      case PARAM_NUMBER_8_16: {
        if(opParam <= 249) { // Value from 0 to 249
          // nothing to do
        }
        else if(opParam == CNST_BEYOND_250) { // Value from 250 to 499
          // nothing to do
        }
        else if(opParam == INDIRECT_REGISTER) {
          _indirectRegister(paramAddress);
        }
        else if(opParam == INDIRECT_VARIABLE) {
          _indirectVariable(paramAddress);
        }
        else {
          sprintf(tmpString, "\nIn function _processOp: case PARAM_NUMBER, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
        }
        break;
      }

      case PARAM_NUMBER_16: {
        uint16_t func = (*(uint8_t *)(paramAddress-3) << 8) + *(uint8_t *)(paramAddress -2);
        func &= 0x7fff;
        if(isFunctionOldParam16(func)) {  // original Param16 functions without indirection support (little endian parameter)
          // nothing to do
        }
        else {                        // new Param16 functions with indirection support (big endian parameter)
          uint16_t opParam16 = (opParam << 8) + *(uint8_t *)(paramAddress);
          if(opParam == INDIRECT_REGISTER) {
            _indirectRegister(paramAddress);
          }
          else if(opParam == INDIRECT_VARIABLE) {
            _indirectVariable(paramAddress);
          }
          else if(opParam16 <= 511) { // Value from 0 to 511
            // nothing to do
          }
          else{
            sprintf(tmpString, "\nIn function _processOp: case PARAM_NUMBER, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
          }
        }
        break;
      }

      case PARAM_SKIP_BACK:
      case PARAM_SHUFFLE: {
        // nothing to do
        break;
      }

      case PARAM_REGISTER:
      case PARAM_COMPARE: {
        if(opParam <= LAST_LOCAL_REGISTER_IN_KS_CODE) { // Global register from 00 to 99, Lettered register from X to K, or Local register from .00 to .98
          _clearVar(regKStoC(opParam));
        }
        else if(opParam == STRING_LABEL_VARIABLE) {
          getStringLabelOrVariableName(paramAddress);
          _clearVar(findOrAllocateNamedVariable(tmpStringLabelOrVariableName));
        }
        else if(paramMode == PARAM_COMPARE && (opParam == VALUE_0 || opParam == VALUE_1)) {
        // nothing to do
        }
        else if(opParam == INDIRECT_REGISTER) {
          _indirectRegister(paramAddress);
        }
        else if(opParam == INDIRECT_VARIABLE) {
          _indirectVariable(paramAddress);
        }
        else {
          sprintf(tmpString, "\nIn function _processOp: case PARAM_REGISTER / PARAM_COMPARE, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
        }
        break;
      }

      case PARAM_MENU: {
        if(opParam == STRING_LABEL_VARIABLE) {
          // nothing to do
        }
        else if(opParam == INDIRECT_REGISTER) {
          _indirectRegister(paramAddress);
        }
        else if(opParam == INDIRECT_VARIABLE) {
          _indirectVariable(paramAddress);
        }
        else {
          sprintf(tmpString, "\nIn function _processOp: case PARAM_MENU, %s  %u is not a valid parameter!", indexOfItems[op].itemCatalogName, opParam);
        }
        break;
      }

      default: {
        sprintf(tmpString, "\nIn function _processOp: paramMode %u is not valid!\n", paramMode);
      }
    }
  }



  static bool_t _processOneStep(uint8_t *step) {
    uint16_t op;

    op = *(step++);
    if(op & 0x80) {
      op &= 0x7f;
      op <<= 8;
      op |= *(step++);
    }

    if(op == ITM_END || op >= LAST_ITEM) { // stop the scan rather than index past the table
      return false;
    }
    else {
      switch(indexOfItems[op].status & PTP_STATUS) {
        case PTP_NONE:
        case PTP_DECLARE_LABEL:
        case PTP_LITERAL:
        case PTP_REM: {
          return true;
        }

        case PTP_DISABLED: {
          displayCalcErrorMessage(ERROR_NON_PROGRAMMABLE_COMMAND, ERR_REGISTER_LINE);
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            moreInfoOnError("In function _processOneStep:", "non-programmable function", indexOfItems[op].itemCatalogName, "appeared in the program!");
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
          return false;
        }

        case PTP_KEYG_KEYX: {
          uint8_t *secondParam = findKey2ndParam(step - 2);
          _processOp(step, op, PARAM_NUMBER_8);
          if(secondParam != NULL) { // findKey2ndParam returns NULL on a malformed/.END. step
            _processOp(secondParam, *secondParam, PARAM_LABEL);
          }
          return true;
        }

        default: {
          _processOp(step, op, (indexOfItems[op].status & PTP_STATUS) >> 9);
          return true;
        }
      }
    }
  }



void fnClCVar(uint16_t unusedButMandatoryParameter) {
  uint8_t *ptr = beginOfCurrentProgram;

  while(_processOneStep(ptr)) {
    ptr = findNextStep(ptr);
  }
}
