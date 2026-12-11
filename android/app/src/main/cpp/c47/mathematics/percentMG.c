// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file percentMG.c
 ***********************************************/

#include "c47.h"

static bool_t percentMGReal(real_t *xReal, real_t *yReal, real_t *rReal, realContext_t *realContext) {
  /*
   * Check the price x.
   */
  if(realIsZero(xReal) && !getSystemFlag(FLAG_SPCRES)) {
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function percentMGReal:", "cannot divide by a price x=0", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return false;
  }

  real_t diff;
  realSubtract(xReal, yReal, &diff, realContext);   // diff = x - y
  diff.exponent += 2;                               // diff = (x - y) * 100.0
  realDivide(&diff, xReal, rReal, realContext);     // rReal = (x - y) * 100.0 / x
  return true;
}

/********************************************//**
 * \brief regX ==> regL and PercentMG(regX, RegY) ==> regX
 * enables stack lift and refreshes the stack.
 * Calculate 100 * (x - y) / x
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void fnPercentMG(uint16_t unusedButMandatoryParameter) {
  real_t xReal, yReal, rReal;

  if(!getRegisterAsReal(REGISTER_X, &xReal) || !getRegisterAsReal(REGISTER_Y, &yReal)) {
    return;
  }

  if(!saveLastX()) {
    return;
  }

  if(percentMGReal(&xReal, &yReal, &rReal, &ctxtReal34)) {
    convertRealToResultRegister(&rReal, REGISTER_X, amNone);
  }

  adjustResult(REGISTER_X, false, true, REGISTER_X, -1, -1);

  temporaryInformation = TI_MG;
}
