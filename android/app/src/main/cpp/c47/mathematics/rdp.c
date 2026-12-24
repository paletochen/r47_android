// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file rdp.c
 ***********************************************/

#include "c47.h"

TO_QSPI void (* const Rdp[NUMBER_OF_DATA_TYPES_FOR_CALCULATIONS])(uint16_t) = {
// regX ==> 1            2        3         4        5         6         7          8           9             10
//          Long integer Real34   Complex34 Time     Date      String    Real34 mat Complex34 m Short integer Config data
            rdpError,    rdpReal, rdpCplx,  rdpTime, rdpError, rdpError, rdpRema,   rdpCxma,    rdpError,     rdpError
};



/********************************************//**
 * \brief calculate RDP
 *
 * \param[in] source real_t*
 * \param[out] destination real_t*
 * \param[in] realContext realContext_t*
 * \param[in] digits uint16_t
 * \return void
 ***********************************************/
//Modified this function to not use temporary variables, in order to transparantly work with 159 and 1071 digits as well

void roundToDecimalPlace(const real_t *source, real_t *destination, uint16_t digits, realContext_t *realContext) {
  real_t sign, output;
  int32_t exponent;

  if(realIsZero(source) || realIsSpecial(source)) {
    if(source != destination) {
      realCopy(source, destination);
    }
    return;
  }

  if(source != destination) {
    realCopy(source, destination);
  }

  exponent = destination->digits + destination->exponent - 1;
  destination->exponent -= exponent;

  while(1) { // in case of subnormal
    realCompare(destination, const_0, &sign, &ctxtReal4);
    if(realIsNegative(&sign)) {
      realCompare(destination, const__1, &output, realContext);
      if(realIsPositive(&output)) {
        ++destination->exponent;
        --exponent;
      }
      else {
        break;
      }
    }
    else {
      realCompare(destination, const_1, &output, realContext);
      if(realIsNegative(&output)) {
        ++destination->exponent;
        --exponent;
      }
      else {
        break;
      }
    }
  }

  destination->exponent += exponent;
  destination->exponent += digits;
  realToIntegralValue(destination, destination, roundingModeTable[roundingMode], realContext);
  destination->exponent -= digits;
}



/********************************************//**
 * \brief Data type error in rdp
 *
 * \param unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void rdpError(uint16_t unusedButMandatoryParameter) {
  displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    sprintf(errorMessage, "cannot calculate RDP for %s", getRegisterDataTypeName(REGISTER_X, true, false));
    moreInfoOnError("In function rdpError:", errorMessage, NULL, NULL);
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
}



/********************************************//**
 * \brief round to given significant digits
 *
 * \param[in] digits uint16_t
 * \return void
 ***********************************************/
void fnRdp(uint16_t digits) {
  if(!saveLastX()) {
    return;
  }

  #if defined(OPTION_UNIT_ALGEBRA)
  unitBlob_t savedUnit;
  const bool_t hadUnit = unitStripToReal(REGISTER_X, &savedUnit);              // the value rounds, the unit expression stays
  #endif // OPTION_UNIT_ALGEBRA
  Rdp[getRegisterDataType(REGISTER_X)](digits);
  #if defined(OPTION_UNIT_ALGEBRA)
  if(hadUnit) {
    unitRewrap(REGISTER_X, &savedUnit);
  }
  #endif // OPTION_UNIT_ALGEBRA

  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}



void rdpTime(uint16_t digits) {
  real_t val;

  updateDisplayValueX = true;
  displayValueX[0] = 0;
  refreshRegisterLine(REGISTER_X);
  updateDisplayValueX = false;

  real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &val);
  realDivide(&val, const_3600, &val, &ctxtReal39);
  realFromDegToDms(&val, &val, &ctxtReal39);
  roundToDecimalPlace(&val, &val, digits, &ctxtReal39);
  realFromDmsToDeg(&val, &val, &ctxtReal39);
  realMultiply(&val, const_3600, &val, &ctxtReal39);

  realToReal34(&val, REGISTER_REAL34_DATA(REGISTER_X));
}



void rdpRema(uint16_t digits) {
  elementwiseRema_UInt16(rdpReal, digits);
}



void rdpCxma(uint16_t digits) {
  elementwiseCxma_UInt16(rdpCplx, digits);
}



void rdpReal(uint16_t digits) {
  real_t val;
  bool_t dms = getRegisterAngularMode(REGISTER_X) == amDMS;

  real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &val);
  if(dms && !realIsSpecial(&val)) {
    realFromDegToDms(&val, &val, &ctxtReal39);
  }
  roundToDecimalPlace(&val, &val, digits, dms ? &ctxtReal39 : &ctxtReal34);
  if(dms && !realIsSpecial(&val)) {
    realFromDmsToDeg(&val, &val, &ctxtReal39);
  }
  convertRealToReal34ResultRegister(&val, REGISTER_X);
}
/*void rdpReal(uint16_t digits) {
  real_t val;
  int32_t i;

  updateDisplayValueX = true;
  displayValueX[0] = 0;
  refreshRegisterLine(REGISTER_X);
  updateDisplayValueX = false;

  real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &val);

  if(getRegisterAngularMode(REGISTER_X) == amDMS) {
    for(i = 0; i < 2; ++i){
      val.exponent += 1;
      senaryDigitToDecimal(true, &val, &ctxtReal39);
      val.exponent += 1;
    }
    val.exponent -= 4;
  }
  roundToDecimalPlace(&val, &val, digits, &ctxtReal39);
  if(getRegisterAngularMode(REGISTER_X) == amDMS) {
    for(i = 0; i < 2; ++i){
      val.exponent += 1;
      decimalDigitToSenary(true, &val, &ctxtReal39);
      val.exponent += 1;
    }
    val.exponent -= 4;
    convertAngleFromTo(&val, amDMS, amDMS, &ctxtReal39);
  }

  convertRealToReal34ResultRegister(&val, REGISTER_X);
}*/



void rdpCplx(uint16_t digits) {
  if(getSystemFlag(FLAG_POLAR)) {
    cplx_t z;
    real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &z.Real);
    real34ToReal(REGISTER_IMAG34_DATA(REGISTER_X), &z.Imag);
    realRectangularToPolar(&z, &z.Mag, &z.Arg, &ctxtReal39);
    roundToDecimalPlace(&z.Mag, &z.Mag, digits, &ctxtReal39);
    roundToDecimalPlace(&z.Arg, &z.Arg, digits, &ctxtReal39);
    realPolarToRectangular(&z.Mag, &z.Arg, &z, &ctxtReal39);
    convertComplexToResultRegister(&z, REGISTER_X);
  }
  else {
    cplx_t z;
    real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &z.Real);
    real34ToReal(REGISTER_IMAG34_DATA(REGISTER_X), &z.Imag);
    roundToDecimalPlace(&z.Real, &z.Real, digits, &ctxtReal34);
    roundToDecimalPlace(&z.Imag, &z.Imag, digits, &ctxtReal34);
    convertComplexToResultRegister(&z, REGISTER_X);
  }
}
