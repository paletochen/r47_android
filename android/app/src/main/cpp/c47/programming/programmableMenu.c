// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file programmableMenu.c
 ***********************************************/

#include "c47.h"

static uint16_t _indirectRegister(uint8_t *paramAddress) {
  uint8_t opParam = *(uint8_t *)paramAddress;
  if(opParam <= LAST_LOCAL_REGISTER_IN_KS_CODE) { // Local register from .00 to .98
      int16_t realParam = indirectAddressing(regKStoC(opParam), INDPM_REGISTER, 0, 99, false);
      if(realParam < 9999) {
        return realParam;
      }
  }
  else {
    sprintf(tmpString, "\nIn function _indirectRegister: " STD_RIGHT_ARROW " %u is not a valid parameter!", opParam);
  }
  return INVALID_VARIABLE;
}

static uint16_t _indirectVariable(uint8_t *stringAddress) {
  calcRegister_t regist;
  getStringLabelOrVariableName(stringAddress);
  regist = findNamedVariable(tmpStringLabelOrVariableName);
  if(regist != INVALID_VARIABLE) {
      int16_t realParam = indirectAddressing(regist, INDPM_REGISTER, 0, 99, false);
      if(realParam < 9999) {
        return realParam;
      }
  }
  else {
    displayCalcErrorMessage(ERROR_UNDEF_SOURCE_VAR, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "string '%s' is not a named variable", tmpStringLabelOrVariableName);
      moreInfoOnError("In function _indirectVariable:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }
  return INVALID_VARIABLE;
}

static uint16_t _get2ndParamOfKey(uint8_t *paramAddress) {
  uint8_t opParam = *(uint8_t *)(paramAddress++);

  if(opParam <= 109) { // Local label from 00 to 99 or from A to J
    return opParam;
  }
  else if((opParam == STRING_LABEL_VARIABLE) || (opParam == LOCAL_LABEL_VARIABLE)) {
    getStringLabelOrVariableName(paramAddress);
    calcRegister_t label = findNamedLabel(tmpStringLabelOrVariableName, opParam);
    if(label != INVALID_VARIABLE) {
      return label;
    }
    else {
      displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "string '%s' is not a named label", tmpStringLabelOrVariableName);
        moreInfoOnError("In function _get2ndParamOfKey:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
  }
  else if(opParam == INDIRECT_REGISTER) {
    return _indirectRegister(paramAddress);
  }
  else if(opParam == INDIRECT_VARIABLE) {
    return _indirectVariable(paramAddress);
  }
  else {
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(tmpString, "\nIn function _get2ndParamOfKey: %u is not a valid parameter!", opParam);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }
  return INVALID_VARIABLE;
}

void fnKeyGtoXeq(uint16_t keyNum) {
  uint8_t *secondParam = findKey2ndParam(currentStep);
  uint8_t *opParam;
  uint16_t label;

  if(secondParam == NULL) { // findKey2ndParam returns NULL on a malformed/.END. step
    displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
    return;
  }

  opParam = secondParam + 1;
  label = _get2ndParamOfKey(opParam);

  if(lastErrorCode != ERROR_NONE && getSystemFlag(FLAG_IGN1ER)) {
    lastErrorCode = ERROR_NONE;
    clearSystemFlag(FLAG_IGN1ER);
  }
  else if(*secondParam == ITM_XEQ) {
    keyXeq(keyNum, label);
  }
  else {
    keyGto(keyNum, label);
  }
}

void fnKeyGto(uint16_t unusedButMandatoryParameter) {
  keyGto(tam.key, tam.value);
}

void fnKeyXeq(uint16_t unusedButMandatoryParameter) {
  keyXeq(tam.key, tam.value);
}



void fnProgrammableMenu(uint16_t unusedButMandatoryParameter) {
  /* Show the programmable menu */
  if(dynamicMenuItem == -1 || softmenu[softmenuStack[0].softmenuId].menuItem != -ITM_MENU) {
    showSoftmenu(-ITM_MENU);
  }

  /* Select the programmable menu */
  else if(programmableMenu.itemParam[dynamicMenuItem] != INVALID_VARIABLE) {
    int16_t prm = dynamicMenuItem;
    dynamicMenuItem = -1;
    runProgram(false, programmableMenu.itemParam[prm]);
  }

  /* EXIT key */
  else if(dynamicMenuItem == 20) {
    dynamicMenuItem = -1;
    popSoftmenu();
  }
}



void fnClearMenu(uint16_t unusedButMandatoryParameter) {
  for(int i = 0; i < 18; ++i) {
    programmableMenu.itemName[i][0] = 0;
    programmableMenu.itemParam[i] = INVALID_VARIABLE;
  }
  for(int i = 18; i < 21; ++i) {
    programmableMenu.itemParam[i] = INVALID_VARIABLE;
  }
}



static void _setCaption(uint16_t keyNum) {
  uint16_t stringRegister;
  if(1 <= keyNum && keyNum <= 18) {
    char *ts = tmpString;
    stringRegister = (lastFuncNo() == ITM_KEY) ? REGISTER_X : alphaRegister;
    switch(getRegisterDataType(stringRegister)) {
      case dtString: {
        COPY_REGISTER_STRING_TO(tmpString, stringRegister);
        break;
      }

      case dtLongInteger: {
        longIntegerRegisterToDisplayString(stringRegister, tmpString, TMP_STR_LENGTH, SCREEN_WIDTH, 50, false);  //JM added last parameter: Allow LARGELI);
        break;
      }

      case dtTime: {
        timeToDisplayString(stringRegister, tmpString, false);
        break;
      }

      case dtDate: {
        dateToDisplayString(stringRegister, tmpString);
        break;
      }

      case dtReal34Matrix: {
        real34MatrixToDisplayString(stringRegister, tmpString);
        break;
      }

      case dtComplex34Matrix: {
        complex34MatrixToDisplayString(stringRegister, tmpString);
        break;
      }

      case dtShortInteger: {
        shortIntegerToDisplayString(stringRegister, tmpString, false, noBaseOverride, SCREEN_WIDTH);
        break;
      }

      case dtReal34: {
        real34ToDisplayString(REGISTER_REAL34_DATA(stringRegister), getRegisterAngularMode(stringRegister), tmpString, &standardFont, SCREEN_WIDTH, NUMBER_OF_DISPLAY_DIGITS, !LIMITEXP, FRONTSPACE, NOIRFRAC);
        break;
      }

      case dtComplex34: {
        complex34ToDisplayString(REGISTER_COMPLEX34_DATA(stringRegister), tmpString, &numericFont, SCREEN_WIDTH, NUMBER_OF_DISPLAY_DIGITS, !LIMITEXP, FRONTSPACE, NOIRFRAC, getComplexRegisterAngularMode(stringRegister), getComplexRegisterPolarMode(stringRegister), getRegisterExpStep(stringRegister));
        break;
      }

      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34: {
        unitValueToDisplayString(REGISTER_REAL34_DATA(stringRegister), REGISTER_UNIT_BLOB(stringRegister), tmpString, &standardFont, SCREEN_WIDTH, NUMBER_OF_DISPLAY_DIGITS, !LIMITEXP, !FRONTSPACE, NOIRFRAC);  // no space in front: a caption has 7 glyphs, 25.0_km
        break;
      }
      #endif // OPTION_UNIT_ALGEBRA

      case dtConfig: {
        xcopy(tmpString, "Configu", 8);
        break;
      }

      default: {
        tmpString[0] = 0;
      }
    }

    if(lastFunc == ITM_KEY) {  // Drop for ITM_KEY, not for ITM_42KEY
      fnDrop(NOPARAM);
    }

    for(int i = 0; i < 7 && *ts != 0; ++i) {
      ts += ((*ts) & 0x80) ? 2 : 1;
    }
    *ts = 0;

    xcopy(programmableMenu.itemName[keyNum - 1], tmpString, stringByteLength(tmpString) + 1);
  }
}



void keyGto(uint16_t keyNum, uint16_t label) {
  _setCaption(keyNum);
  programmableMenu.itemParam[keyNum - 1] = label & 0x7fff;
}



void keyXeq(uint16_t keyNum, uint16_t label) {
  _setCaption(keyNum);
  programmableMenu.itemParam[keyNum - 1] = label | 0x8000;
}
