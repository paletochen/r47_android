// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file comparisonReals.h
 ***********************************************/
#if !defined(COMPARISONREALS_H)
#define COMPARISONREALS_H

void fractionTolerence(real_t *tol);
void irfractionTolerence(int32_t ii, real_t *tol);
int32_t realGetExponentComp(const real_t *val);
bool_t  errorBelowTolerance         (real_t *error, const real_t *scale, int32_t tolExponent);
bool_t  errorAtOrBelowTolerance     (real_t *error, const real_t *scale, int32_t tolExponent);
bool_t compareFiniteReal34LongIntegerRegisters(calcRegister_t first, calcRegister_t second, int32_t *comparison);

bool_t  real34CompareAbsGreaterThan (const real34_t *number1, const real34_t *number2);
bool_t  real34CompareAbsGreaterEqual(const real34_t *number1, const real34_t *number2);
bool_t  real34CompareAbsLessThan    (const real34_t *number1, const real34_t *number2);
bool_t  real34CompareEqual          (const real34_t *number1, const real34_t *number2);
bool_t  real34CompareAbsEqual       (const real34_t *number1, const real34_t *number2);
bool_t  real34CompareGreaterEqual   (const real34_t *number1, const real34_t *number2);
bool_t  real34CompareGreaterThan    (const real34_t *number1, const real34_t *number2); //never used: JM returned
bool_t  real34CompareLessEqual      (const real34_t *number1, const real34_t *number2);
bool_t  real34CompareLessThan       (const real34_t *number1, const real34_t *number2);

bool_t  realCompareAbsGreaterThan   (const real_t *number1, const real_t *number2);
//bool_t  realCompareAbsGreaterEqual  (const real_t *number1, const real_t *number2); never used
bool_t  realCompareAbsLessThan      (const real_t *number1, const real_t *number2);
bool_t  realCompareEqual            (const real_t *number1, const real_t *number2);
bool_t  realCompareIdentical        (const real_t *number1, const real_t *number2);
bool_t  realCompareAbsEqual         (const real_t *number1, const real_t *number2);
bool_t  realCompareGreaterEqual     (const real_t *number1, const real_t *number2);
bool_t  realCompareGreaterThan      (const real_t *number1, const real_t *number2);
bool_t  realCompareLessEqual        (const real_t *number1, const real_t *number2);
bool_t  realCompareLessThan         (const real_t *number1, const real_t *number2);

bool_t  real34IsAnInteger           (const real34_t *x);
realParity_t realGetParity          (const real_t *x);
#define realIsAnInteger(x)          (realGetParity(x) != REAL_PARITY_NONE)  // true for an infinity as well
//int16_t realIdenticalDigits         (real_t *a, real_t *b);
//bool_t  realCompareRoundedEqualConstant(const real_t *number, const real_t *constant, int32_t nn);

#endif // !COMPARISONREALS_H
