// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file exp.c
 ***********************************************/

#include "c47.h"

bool_t realExpLimitCheck(const real_t *x, real_t *res, const real_t *zeroOrNegativeOne) {
  if(realIsSpecial(x)) {
    if(realIsInfinite(x)) {
inf:
      if(realIsPositive(x)) {
        realSetPlusInfinity(res);
      }
      else {
        realCopy(zeroOrNegativeOne, res);
      }
    }
    else {
      realSetNaN(res);
    }
    return false;
  }
  if(realCompareAbsGreaterThan(x, const_2e6)) {
    goto inf;
  }

  return true;
}

void realExp(const real_t *x, real_t *res, realContext_t *set) {
  if(realExpLimitCheck(x, res, const_0)) {
    if(set->digits <= 75) {
      WP34S_LnOrExp(x, res, set, true);
    }
    else {
      decNumberExp(res, x, set);
    }
  }
}

void expComplex(const cplx_t *z, cplx_t *res, realContext_t *realContext) {
  if(realIsZero(&z->Imag)) {
   realExp(&z->Real, &res->Real, realContext);
   realSetZero(&res->Imag);
   return;
  }

  if(realIsNaN(&z->Real) || realIsSpecial(&z->Imag)) {
    realSetNaN(&res->Real);
    realSetNaN(&res->Imag);
    return;
  }

  REAL_T_ALLOC(expa, 75);                                                         // three wide working reals, in a deep call chain under the solver, go on the heap not the DM42 frame
  REAL_T_ALLOC(sin,  75);
  REAL_T_ALLOC(cos,  75);
  if(expa == NULL || sin == NULL || cos == NULL) {
    REAL_T_FREE(expa, 75);
    REAL_T_FREE(sin,  75);
    REAL_T_FREE(cos,  75);
    realSetNaN(&res->Real);
    realSetNaN(&res->Imag);
    return;
  }

 realExp(&z->Real, expa, realContext);
 C47_WP34S_Cvt2RadSinCosTan(&z->Imag, amRadian, sin, cos, NULL, realContext);
 realMultiply(expa, cos, &res->Real, realContext);
 realMultiply(expa, sin, &res->Imag, realContext);
  REAL_T_FREE(expa, 75);
  REAL_T_FREE(sin,  75);
  REAL_T_FREE(cos,  75);
}

static void expReal(void) {
  real_t x;

  if(!getRegisterAsReal(REGISTER_X, &x)) {
    return;
  }

  if(realIsInfinite(&x) && !getSystemFlag(FLAG_SPCRES)) {
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function expReal:", "cannot use " STD_PLUS_MINUS STD_INFINITY " as X input of exp when flag SPCRES is not set", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
  }

  realExp(&x, &x, &ctxtReal39);
  convertRealToResultRegister(&x, REGISTER_X, amNone);
}



static void expCplx(void) {
  cplx_t z;

  if(getRegisterAsComplex(REGISTER_X, &z)) {
    expComplex(&z, &z, &ctxtReal39);
    convertComplexToResultRegister(&z, REGISTER_X);
  }
}


/********************************************//**
 * \brief regX ==> regL and exp(regX) ==> regX
 * enables stack lift and refreshes the stack
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void fnExp(uint16_t unusedButMandatoryParameter) {
  processRealComplexMonadicFunction(&expReal, &expCplx);
}
