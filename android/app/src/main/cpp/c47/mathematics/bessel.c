// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file bessel.c
 ***********************************************/

#include "c47.h"

#if defined(OPTION_BESSEL)
static void WP34S_BesselJY(const real_t *alpha, const real_t *x, bool_t is_y, real_t *res, realContext_t *realContext);

/**
 * J or Y of the order in register Y and the argument in register X. For a negative argument and x > 0:
 * J(n, -x) = exp(i n pi) J(n, x) and Y(n, -x) = exp(-i n pi) Y(n, x) + 2 i cos(n pi) J(n, x).
 */
static void besselOfRegisters(bool_t is_y) {
  real_t x, n;
  cplx_t res;
  bool_t negative, isReal;

  if(!saveLastX()) {
    return;
  }

  if(getRegisterAsReal(REGISTER_X, &x) && getRegisterAsReal(REGISTER_Y, &n)) {
    negative = realIsNegative(&x) && !realIsZero(&x);
    isReal = !negative || (!is_y && realIsAnInteger(&n));
    if(isReal || getSystemFlag(FLAG_CPXRES)) {
      realSetPositiveSign(&x);
      WP34S_BesselJY(&n, &x, is_y, &res.Real, &ctxtReal75);
      if(negative) {
        realSetZero(&res.Imag);
        if(is_y) {
          WP34S_BesselJY(&n, &x, false, &res.Imag, &ctxtReal75);
          realChangeSign(&n);                                // exp(-i n pi) for Y
        }
        C47_WP34S_Cvt2RadSinCosTan(&n, amMultPi, &x, &n, NULL, &ctxtReal75); // x = sin(n pi) and n = cos(n pi)
        realMultiply(&res.Imag, &n, &res.Imag, &ctxtReal75);
        realMultiply(&res.Imag, const_2, &res.Imag, &ctxtReal75);
        realFMA(&res.Real, &x, &res.Imag, &res.Imag, &ctxtReal75);
        realMultiply(&res.Real, &n, &res.Real, &ctxtReal75);
      }
      reallocateRegister(REGISTER_X, isReal ? dtReal34 : dtComplex34, 0, amNone);
      if(isReal) {
        convertRealToReal34ResultRegister(&res.Real, REGISTER_X);
      }
      else {
        convertComplexToResultRegister(&res, REGISTER_X);
      }
    }
    else {
      displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError(is_y ? "In function fnBesselY:" : "In function fnBesselJ:", is_y ? "negative argument for Bessel function" : "negative argument for Bessel function of non-integer degree", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
  }

  adjustResult(REGISTER_X, true, true, REGISTER_X, REGISTER_Y, -1);
}

/**
 * The end of Hankel's and Debye's expansions, with r = sqrt(q pi / 2). For trig, J = (sum[0] cos(phase) + sum[1] sin(phase)) / r and
 * Y = (sum[0] sin(phase) - sum[1] cos(phase)) / r. Otherwise J = exp(phase) (sum[0] + sum[1]) / (2 r) and Y = -exp(-phase) (sum[0] - sum[1]) / r.
 */
static void bessel_combine(real_t *sum, real_t *phase, bool_t trig, const real_t *q, bool_t is_y, real_t *res, realContext_t *realContext) {
  real_t sn, cs;

  if(trig) {
    mod2Pi(phase, phase, realContext);
    C47_WP34S_SinCosTanTaylor(phase, false, &sn, &cs, NULL, realContext);
  }
  else {
    if(is_y) {
      realChangeSign(phase);
    }
    realExp(phase, &sn, realContext);
    realMultiply(&sn, is_y ? const__1 : const_1on2, &sn, realContext);
    realCopy(&sn, &cs);
  }
  if(is_y) {
    realChangeSign(&sum[1]);
  }
  realMultiply(&sum[1], is_y ? &cs : &sn, &sum[1], realContext);
  realFMA(&sum[0], is_y ? &sn : &cs, &sum[1], &sum[0], realContext);
  realMultiply(q, const75_piOn2, res, realContext);
  realSquareRoot(res, res, realContext);
  realDivide(&sum[0], res, res, realContext);
}

// Hankel's asymptotic expansion (based on Abramowitz and Stegun, p.364)
static void bessel_asymptotic_large_x(const real_t *alpha, const real_t *x, bool_t is_y, real_t *res, realContext_t *realContext) {
  real_t sum[2], chi, mu, term, tmp, tmp2;
  int32_t k;

  realFMA(alpha, const75_piOn2, const75_piOn4, &tmp, realContext);
  mod2Pi(x, &chi, realContext);
  realSubtract(&chi, &tmp, &chi, realContext);               // x - alpha pi/2 - pi/4

  realAdd(alpha, alpha, &mu, realContext);
  realMultiply(&mu, &mu, &mu, realContext);

  realSetOne(&sum[0]);                                     // P
  realSetZero(&sum[1]);                                    // -Q
  realSetOne(&term);
  for(k = 1; k < 1000; ++k) {
    // term = term (mu - (2k - 1)^2) / (8 k x), with the signs of P and -Q in turn
    int32ToReal((2 * k - 1) * (2 * k - 1), &tmp2);
    realSubtract(&mu, &tmp2, &tmp2, realContext);
    int32ToReal(8 * k, &tmp);
    realMultiply(&tmp, x, &tmp, realContext);
    // The series is asymptotic. Once (2k - 1)^2 exceeds mu, the ratio |mu - (2k - 1)^2| / (8 k x) of a term to the one before it rises with k, so the first term
    // larger than the one before it comes right after the smallest term, and the sum diverges from there.
    if(realIsNegative(&tmp2) && realCompareAbsGreaterThan(&tmp2, &tmp)) {
      break;
    }
    realMultiply(&term, &tmp2, &term, realContext);
    realDivide(&term, &tmp, &term, realContext);
    if(k % 2 == 1) {
      realChangeSign(&term);
    }
    realAdd(&sum[k % 2], &term, &tmp, realContext);
    if(realCompareEqual(&tmp, &sum[k % 2])) {
      break;
    }
    realCopy(&tmp, &sum[k % 2]);
  }

  bessel_combine(sum, &chi, true, x, is_y, res, realContext);
}



#define DEBYE_TERMS             100
#define DEBYE_BUFFER_IN_BLOCKS  (REAL_SIZE_IN_BLOCKS(75) * (DEBYE_TERMS + 2))
/**
 * Debye's asymptotic expansions (Abramowitz and Stegun, p.366) for an order nu from 1000 and x below 0.75 nu or above 1.25 nu. There a term shrinks to 1E-92 or less
 * before the terms grow again.
 * tn is tanh(alpha) for x = nu / cosh(alpha), and tan(beta) for x = nu / cos(beta). The polynomials are U[k](1/tn) for the first form and U[k](i/tn) for the second.
 */
static __attribute__((noinline)) void bessel_asymptotic_large_order(const real_t *nu, const real_t *x, bool_t is_y, real_t *res, realContext_t *realContext) {
  const bool_t trig = realCompareGreaterThan(x, nu);
  real_t tn, t2, q, wk, zeta, u, v, tmp, sum[2];
  real_t *buffer, *c;
  int32_t j, k;

  if(!(buffer = allocC47Blocks(DEBYE_BUFFER_IN_BLOCKS))) {
    displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
    return;
  }

  realDivide(x, nu, &tmp, realContext);
  realMultiply(&tmp, &tmp, &tmp, realContext);
  realSubtract(const_1, &tmp, &tmp, realContext);          // 1 - (x/nu)^2 = tanh(alpha)^2 or -tan(beta)^2
  realDivide(const__1, &tmp, &t2, realContext);            // minus the square of the argument of U[k]
  realSetPositiveSign(&tmp);
  realSquareRoot(&tmp, &tn, realContext);
  realDivide(nu, x, &tmp, realContext);
  if(trig) {
    C47_WP34S_Acos(&tmp, &zeta, realContext);
  }
  else {
    realArcosh(&tmp, &zeta, realContext);
  }
  realSubtract(&tn, &zeta, &zeta, realContext);
  realMultiply(&zeta, nu, &zeta, realContext);             // zeta = nu (tn - alpha) or nu (tn - beta)
  realMultiply(nu, &tn, &q, realContext);

  // U[k] / nu^k is 1 / q^k times the sum of c[j] for j = 0 ... k, with the powers of t2 in c[j]. The derivative and the integral that give U[k] from U[k - 1] are
  // combined in one factor for each power.
  c = buffer + 1;
  realSetZero(&c[-1]);
  realSetOne(&c[0]);
  realSetOne(&sum[0]);                                     // even k
  realSetZero(&sum[1]);                                    // odd k
  realSetOne(&wk);
  for(k = 1; k <= DEBYE_TERMS; k++) {
    realSetZero(&c[k]);
    realSetZero(&u);
    for(j = k; j >= 0; j--) {
      const int32_t m = 2 * (k - 1 + 2 * j) + 1;

      realMultiply(&c[j - 1], &t2, &v, realContext);
      int32ToReal(m - 4, &tmp);
      realMultiply(&v, &tmp, &v, realContext);
      int32ToReal(m, &tmp);
      realFMA(&c[j], &tmp, &v, &v, realContext);
      realMultiply(&v, &tmp, &v, realContext);
      int32ToReal(4 * (m + 1), &tmp);
      realDivide(&v, &tmp, &c[j], realContext);            // c[j] = m (m c[j] + (m - 4) t2 c[j - 1]) / (4 (m + 1))
      realAdd(&u, &c[j], &u, realContext);
    }
    realDivide(&wk, &q, &wk, realContext);
    if(trig && k % 2 == 0) {
      realChangeSign(&wk);                                 // i^k, without the i of an odd k
    }
    realFMA(&u, &wk, &sum[k % 2], &tmp, realContext);
    if(realCompareEqual(&tmp, &sum[k % 2])) {
      break;
    }
    realCopy(&tmp, &sum[k % 2]);
  }
  freeC47Blocks(buffer, DEBYE_BUFFER_IN_BLOCKS);

  if(trig) {
    realSubtract(&zeta, const75_piOn4, &zeta, realContext);
  }
  bessel_combine(sum, &zeta, trig, &q, is_y, res, realContext);
}
#undef DEBYE_BUFFER_IN_BLOCKS
#undef DEBYE_TERMS



/* The code below is ported from the WP 34s repository,
 * but never implemented in it. */
static __attribute__((noinline)) void bessel(const real_t *alpha, const real_t *x, real_t *res, realContext_t *realContext) {
  real_t q, minusX2On4, term, gfac;
  int32_t k;

  realMultiply(x, const_1on2, &q, realContext);              // q = x/2
  realMultiply(&q, &q, &minusX2On4, realContext);
  realChangeSign(&minusX2On4);
  realPower(&q, alpha, &term, realContext);                  // (x/2)^alpha

  realAdd(alpha, const_1, &gfac, realContext);
  WP34S_Gamma(&gfac, &q, realContext);
  realDivide(&term, &q, &term, realContext);
  realCopy(&term, res);                                      // first term in series

  for(k = 1; k < 1000; k++) {
    realMultiply(&term, &minusX2On4, &term, realContext);
    int32ToReal(k, &q);
    realMultiply(&q, &gfac, &q, realContext);
    realDivide(&term, &q, &term, realContext);               // term = -term x^2/4 / (k (alpha + k))
    realAdd(&gfac, const_1, &gfac, realContext);
    realAdd(&term, res, &q, realContext);
    if(realCompareEqual(res, &q)) {
      return;
    }
    realCopy(&q, res);
  }
  realSetNaN(res);
}

/**
 * Copies the order alpha to a, without its sign for an integer order, and returns whether alpha is an odd integer: J and Y of order -n are (-1)^n times those of order n.
 */
static bool_t bessel_order(const real_t *alpha, real_t *a) {
  const realParity_t parity = realGetParity(alpha);

  realCopy(alpha, a);
  if(parity != REAL_PARITY_NONE) {
    realSetPositiveSign(a);
  }
  return parity == REAL_PARITY_ODD;
}

/**
 * Y of the orders mu and mu + 1 for |mu| <= 1/2, by the power series of N. M. Temme, J. Comput. Phys. 21 (1976) 343. No term is divided by sin(mu pi), so
 * nothing cancels for an order near an integer. The terms of alternating sign cancel to about x log10(e) digits.
 */
static __attribute__((noinline)) void bessel_y_temme(const real_t *mu, const real_t *x, real_t *y, real_t *y1, realContext_t *realContext) {
  real_t f, p, q, r, s, t, k, kMinusMu, kPlusMu, twoOnX, minusX2On4;
  int32_t i;

  realDivide(const_2, x, &twoOnX, realContext);
  realMultiply(&twoOnX, &twoOnX, &t, realContext);
  realDivide(const__1, &t, &minusX2On4, realContext);

  WP34S_Ln(&twoOnX, &s, realContext);
  realMultiply(mu, &s, &t, realContext);
  realExp(&t, &t, realContext);                          // t = (2/x)^mu
  WP34S_Factorial(mu, &p, realContext);
  realMultiply(&p, &t, &p, realContext);
  realDivide(&p, const75_pi, &p, realContext);
  realChangeSign(&p);                                    // p = -(2/x)^mu Gamma(1 + mu) / pi

  realMultiply(mu, const75_piOn2, &t, realContext);
  C47_WP34S_SinCosTanTaylor(&t, false, &r, &k, NULL, realContext);
  if(realIsZero(mu)) {
    realCopy(&p, &q);                                    // and r = 0
  }
  else {
    realMultiply(&r, &k, &q, realContext);
    realMultiply(&q, const75_2pi, &q, realContext);
    realMultiply(&q, &p, &q, realContext);
    realDivide(mu, &q, &q, realContext);                 // q = -(2/x)^-mu Gamma(1 - mu) / pi, from Gamma(1 + mu) Gamma(1 - mu) = mu pi / sin(mu pi)
    realMultiply(&r, &r, &r, realContext);
    realMultiply(&r, const_2, &r, realContext);
    realDivide(&r, mu, &r, realContext);                 // r = 2 sin(mu pi / 2)^2 / mu
  }

  if(realCompareAbsLessThan(mu, const_1e_24)) {
    realSubtract(const75_egamma, &s, &f, realContext);
    realDivide(&f, const75_piOn2, &f, realContext);      // f = 2 (egamma - ln(2/x)) / pi, the limit of (p - q) / mu, off by a relative mu^2
  }
  else {
    realSubtract(&p, &q, &f, realContext);
    realDivide(&f, mu, &f, realContext);                 // f = (p - q) / mu
  }

  realFMA(&r, &q, &f, y, realContext);
  realCopy(&p, y1);
  for(i = 1; i < 1000; i++) {                            // f, p and q contain the factor (-x^2/4)^k / k! of their term
    int32ToReal(i, &k);
    realSubtract(&k, mu, &kMinusMu, realContext);
    realAdd(&k, mu, &kPlusMu, realContext);
    realMultiply(&kMinusMu, &kPlusMu, &s, realContext);
    realMultiply(&s, &k, &s, realContext);
    realDivide(&minusX2On4, &s, &s, realContext);        // s = -x^2/4 / (k (k^2 - mu^2))
    realFMA(&k, &f, &p, &f, realContext);
    realAdd(&f, &q, &f, realContext);
    realMultiply(&f, &s, &f, realContext);               // f = s (k f + p + q)
    realMultiply(&p, &s, &p, realContext);
    realMultiply(&p, &kPlusMu, &p, realContext);
    realMultiply(&q, &s, &q, realContext);
    realMultiply(&q, &kMinusMu, &q, realContext);

    realFMA(&r, &q, &f, &t, realContext);
    realAdd(y, &t, y, realContext);
    realMultiply(&t, &k, &t, realContext);
    realSubtract(&p, &t, &t, realContext);
    realAdd(y1, &t, &t, realContext);
    if(realCompareEqual(y1, &t)) {                       // a term of y1 is about k times the term of y
      break;
    }
    realCopy(&t, y1);
  }
  realMultiply(y1, &twoOnX, y1, realContext);
}

/**
 * Y of an order a >= 0, and J for x >= 60, by the recurrence upwards from the two orders mu and mu + 1, where a - mu is an integer and |mu| <= 1/2. Hankel's expansion
 * for the two orders is accurate to about 2 x log10(e) digits, and Temme's series to about 75 - x log10(e), so they meet near x = 60.
 * The recurrence is stable for Y, and for J up to the order x. For an order above x, J comes from Y: J(n+1) Y(n) - J(n) Y(n+1) = 2/(pi x) makes
 * J(a) = -2/(pi x) Y(a) times the sum of 1/(Y(n) Y(n+1)) for n = a, a + 1, ... Y(n) is negative for n above x, so nothing cancels in the sum.
 */
static __attribute__((noinline)) void bessel_recur(const real_t *a, const real_t *x, bool_t is_y, real_t *res, realContext_t *realContext) {
  real_t nu, f, next, sum, twoOnX, t;
  const bool_t jFromY = !is_y && realCompareLessThan(x, a);
  int32_t loop = 0;

  realToIntegralValue(a, &t, DEC_ROUND_HALF_EVEN, realContext);
  realSubtract(a, &t, &nu, realContext);
  if(realCompareLessThan(x, const_60)) {
    bessel_y_temme(&nu, x, &f, &next, realContext);
  }
  else {
    bessel_asymptotic_large_x(&nu, x, is_y || jFromY, &f, realContext);
    realAdd(&nu, const_1, &t, realContext);
    bessel_asymptotic_large_x(&t, x, is_y || jFromY, &next, realContext);
  }

  realDivide(const_2, x, &twoOnX, realContext);
  realSetZero(&sum);
  while(true) {                                              // f and next are of the orders nu and nu + 1
    if(!realCompareLessThan(&nu, a) || realIsInfinite(&f)) {
      if(realIsZero(&sum)) {
        realCopy(&f, res);
        if(!jFromY) {
          return;
        }
      }
      realMultiply(&f, &next, &t, realContext);
      realDivide(const_1, &t, &t, realContext);
      realAdd(&sum, &t, &t, realContext);
      if(realCompareEqual(&sum, &t)) {
        break;
      }
      realCopy(&t, &sum);
    }

    realAdd(&nu, const_1, &nu, realContext);                 // Abramowitz and Stegun, p.361
    realMultiply(&nu, &twoOnX, &t, realContext);
    realMultiply(&t, &next, &t, realContext);
    realSubtract(&t, &f, &t, realContext);
    realCopy(&next, &f);
    realCopy(&t, &next);

    if(monitorExit(&loop, "Iter: ")) {
      displayCalcErrorMessage(ERROR_SOLVER_ABORT, ERR_REGISTER_LINE);
      return;
    }
  }
  realMultiply(res, &sum, res, realContext);
  realDivide(res, const75_piOn2, res, realContext);
  realDivide(res, x, res, realContext);
  realChangeSign(res);
}

/**
 * J or Y of a negative order a that is not an integer, from both functions of the order nu = -a:
 * J(-nu) = cos(nu pi) J(nu) - sin(nu pi) Y(nu) and Y(-nu) = sin(nu pi) J(nu) + cos(nu pi) Y(nu).
 */
static void bessel_reflect(const real_t *a, const real_t *x, bool_t is_y, real_t *res, realContext_t *realContext) {
  real_t nu, y, s;

  realMinus(a, &nu, realContext);
  WP34S_BesselJY(&nu, x, true, &y, realContext);
  WP34S_BesselJY(&nu, x, false, res, realContext);
  C47_WP34S_Cvt2RadSinCosTan(&nu, amMultPi, &s, &nu, NULL, realContext); // s = sin(nu pi) and nu = cos(nu pi)
  if(!is_y) {
    realChangeSign(&s);
  }
  if(is_y && realIsZero(&nu)) {                              // half-integer order: Y(nu) can be infinite
    realSetZero(&y);
  }
  else {
    realMultiply(&y, is_y ? &nu : &s, &y, realContext);
  }
  realFMA(res, is_y ? &s : &nu, &y, res, realContext);
}

/**
 * Whether the magnitude of x is above quarters / 4 times that of the order a.
 */
static __attribute__((noinline)) bool_t bessel_x_above(const real_t *x, const real_t *quarters, const real_t *a, realContext_t *realContext) {
  real_t x4, limit;

  realMultiply(x, const_4, &x4, realContext);
  realMultiply(a, quarters, &limit, realContext);
  return realCompareAbsGreaterThan(&x4, &limit);
}

/**
 * Selects the method for J and Y of the order a. A negative a is not an integer: bessel_order removes the sign of an integer order.
 */
static void bessel_jy(const real_t *a, const real_t *x, bool_t is_y, real_t *res, realContext_t *realContext) {
  if(realCompareGreaterEqual(a, const_1000)) {              // below order 1000 the recurrence is faster than Debye's expansions
    if(!bessel_x_above(x, const_3, a, realContext) || bessel_x_above(x, const_5, a, realContext)) {
      bessel_asymptotic_large_order(a, x, is_y, res, realContext);
      return;
    }
  }
  else if(realCompareGreaterEqual(x, is_y ? const_60 : const_90) && bessel_x_above(x, const_5, a, realContext) && realCompareAbsLessThan(a, const_200)) {
    bessel_asymptotic_large_x(a, x, is_y, res, realContext);
    return;
  }

  if(!is_y && realCompareLessThan(x, const_100)) {          // the terms cancel to 39 digits at order 0 and x = 90, and to 31 digits at order 80 and x = 100
    bessel(a, x, res, realContext);
  }
  else if(realIsNegative(a)) {
    bessel_reflect(a, x, is_y, res, realContext);
  }
  else {
    bessel_recur(a, x, is_y, res, realContext);
  }
}

static void WP34S_BesselJY(const real_t *alpha, const real_t *x, bool_t is_y, real_t *res, realContext_t *realContext) {
  real_t a;
  bool_t negate;

  if(realIsNaN(alpha) || realIsNaN(x) || (realIsInfinite(alpha) && (!is_y || realIsNegative(alpha)))) {
    realSetNaN(res);
    return;
  }
  if(realIsInfinite(x)) {
    realSetZero(res);
    return;
  }
  negate = bessel_order(alpha, &a) && realIsNegative(alpha);
  if(realIsZero(x)) {
    if(realIsNegative(&a)) {
      bessel_reflect(&a, x, is_y, res, realContext);
    }
    else if(is_y) {
      realSetMinusInfinity(res);
    }
    else {
      realCopy(realIsZero(&a) ? const_1 : const_0, res);
    }
  }
  else if(realIsInfinite(alpha)) {
    realSetNaN(res);
  }
  else {
    realSetNaN(res);                                         // for an error or EXIT before there is a result
    bessel_jy(&a, x, is_y, res, realContext);
  }
  if(negate) {
    realChangeSign(res);
  }
}

void fnBesselJ(uint16_t unusedButMandatoryParameter) {
  besselOfRegisters(false);
}

void fnBesselY(uint16_t unusedButMandatoryParameter) {
  besselOfRegisters(true);
}

#else // !OPTION_BESSEL

void fnBesselJ(uint16_t unusedButMandatoryParameter) {}
void fnBesselY(uint16_t unusedButMandatoryParameter) {}

#endif // OPTION_BESSEL
