// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file percentAER.c
 ***********************************************/

#include "c47.h"

static void percentAER() {
  real_t gainReal, periodsReal, r;

  /*
   * Convert register Y, the total return in percent.
   */
  if(!getRegisterAsReal(REGISTER_Y, &gainReal)) {
    return;
  }

  /*
   * Convert register X, the number of periods.
   */
  if(!getRegisterAsReal(REGISTER_X, &periodsReal)) {
    return;
  }

  /*
   * Calculate %AER = 100 * ((1 + gain/100) ^ (1/periods) - 1)
   */
  real_t q;

  realCopy(&gainReal, &r);
  r.exponent -= 2;                                  // r = gain / 100
  WP34S_Ln1P(&r, &q, &ctxtReal51);                  // q = ln(1 + r)
  realDivide(&q, &periodsReal, &q, &ctxtReal51);    // q = ln(1 + r) / periods
  WP34S_ExpM1(&q, &q, &ctxtReal51);                 // q = (1 + r) ^ (1/periods) - 1
  q.exponent += 2;                                  // q = 100 * ((1 + r) ^ (1/periods) - 1)

  convertRealToResultRegister(&q, REGISTER_X, amNone);

  temporaryInformation = TI_AER;
}

/********************************************//**
 * \brief regX ==> regL and AER(regY, regX) ==> regX
 * enables stack lift and refreshes the stack.
 * Calculate the %AER.
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void fnPercentAER(uint16_t unusedButMandatoryParameter) {
  if(!saveLastX()) {
    return;
  }

  percentAER();

  adjustResult(REGISTER_X, true, true, REGISTER_X, -1, -1);
  if(lastErrorCode == 0) {
    fnDropY(NOPARAM);
  }
}
