// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file percentHPR.c
 ***********************************************/

#include "c47.h"

static void percentHPR() {
  real_t rateReal, periodsReal, r;

  /*
   * Convert register Y, the rate per period in percent.
   */
  if(!getRegisterAsReal(REGISTER_Y, &rateReal)) {
    return;
  }

  /*
   * Convert register X, the number of periods.
   */
  if(!getRegisterAsReal(REGISTER_X, &periodsReal)) {
    return;
  }

  /*
   * Calculate HPR% = 100 * ((1 + rate/100) ^ periods - 1)
   */
  real_t q;

  realCopy(&rateReal, &r);
  r.exponent -= 2;                                  // r = rate / 100
  WP34S_Ln1P(&r, &q, &ctxtReal51);                  // q = ln(1 + r)
  realMultiply(&q, &periodsReal, &q, &ctxtReal51);  // q = periods * ln(1 + r)
  WP34S_ExpM1(&q, &q, &ctxtReal51);                 // q = (1 + r) ^ periods - 1
  q.exponent += 2;                                  // q = 100 * ((1 + r) ^ periods - 1)

  convertRealToResultRegister(&q, REGISTER_X, amNone);

  temporaryInformation = TI_HPR;
}

/********************************************//**
 * \brief regX ==> regL and HPR%(regY, regX) ==> regX
 * enables stack lift and refreshes the stack.
 * Calculate the HPR%.
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void fnPercentHPR(uint16_t unusedButMandatoryParameter) {
  if(!saveLastX()) {
    return;
  }

  percentHPR();

  adjustResult(REGISTER_X, true, true, REGISTER_X, -1, -1);
  if(lastErrorCode == 0) {
    fnDropY(NOPARAM);
  }
}
