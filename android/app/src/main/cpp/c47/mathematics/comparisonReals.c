// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file comparisonReals.c
 ***********************************************/

#include "c47.h"

void irfractionTolerence(int32_t ii, real_t *tol) {
  int32ToReal((int32_t)ii, tol);
  tol->exponent -= ((fractionDigits == 0 || fractionDigits >= 34) ? 34 : fractionDigits);
}

void fractionTolerence(real_t *tol) {
  irfractionTolerence(2, tol);
}


// Helper to make the exponent -99999 when the input is 0
// This is used where the exponent is used to determine convergence close to 0, hence 0 is seen as 10^-99999
int32_t realGetExponentComp(const real_t *val) {
  if(realIsZero(val)) {
    return -999999;
  }
  return realGetExponent(val);
}


/********************************************//**
 * \brief Compares one finite Real34 register with one long-integer register
 *
 * \param[in] first first register
 * \param[in] second second register
 * \param[out] comparison negative, zero or positive when first is less than, equal to or greater than second
 * \return true for a supported finite pair, false otherwise
 ***********************************************/
bool_t compareFiniteReal34LongIntegerRegisters(calcRegister_t first, calcRegister_t second, int32_t *comparison) {
  const uint32_t firstType = getRegisterDataType(first);
  const uint32_t secondType = getRegisterDataType(second);
  calcRegister_t realRegister, integerRegister;
  int32_t exponent, value;
  longInteger_t coefficient, integer, scale;

  if(firstType == dtReal34 && secondType == dtLongInteger) {
    realRegister = first;
    integerRegister = second;
  }
  else if(firstType == dtLongInteger && secondType == dtReal34) {
    realRegister = second;
    integerRegister = first;
  }
  else {
    return false;
  }

  if(real34IsSpecial(REGISTER_REAL34_DATA(realRegister))) {
    return false;
  }

  convertReal34ToScaledLongInteger(REGISTER_REAL34_DATA(realRegister), coefficient, &exponent);
  convertLongIntegerRegisterToLongInteger(integerRegister, integer);
  longIntegerInit(scale);

  if(exponent > 0) {
    longIntegerPowerUIntUInt(10u, (uint32_t)exponent, scale);
    longIntegerMultiplyUnbounded(coefficient, scale, coefficient);
  }
  else if(exponent < 0) {
    longIntegerPowerUIntUInt(10u, (uint32_t)-exponent, scale);
    longIntegerMultiplyUnbounded(integer, scale, integer);
  }

  value = longIntegerCompare(coefficient, integer);
  value = value < 0 ? -1 : value > 0 ? 1 : 0;
  *comparison = firstType == dtReal34 ? value : -value;
  longIntegerFree(scale);
  longIntegerFree(integer);
  longIntegerFree(coefficient);
  return true;
}


bool_t real34CompareAbsGreaterThan(const real34_t *number1, const real34_t *number2) {
  real34_t num1, num2;

  real34CopyAbs(number1, &num1);
  real34CopyAbs(number2, &num2);
  real34Compare(&num1, &num2, &num2);
  return !real34IsNaN(&num2) && real34IsPositive(&num2) && !real34IsZero(&num2);
}



bool_t real34CompareAbsLessThan(const real34_t *number1, const real34_t *number2) {
  real34_t num1, num2;

  real34CopyAbs(number1, &num1);
  real34CopyAbs(number2, &num2);
  real34Compare(&num1, &num2, &num2);
  return !real34IsNaN(&num2) && real34IsNegative(&num2) && !real34IsZero(&num2);
}



bool_t real34CompareEqual(const real34_t *number1, const real34_t *number2) {
  real34_t compare;

  real34Compare(number1, number2, &compare);
  return real34IsZero(&compare);
}


bool_t real34CompareAbsEqual(const real34_t *number1, const real34_t *number2) {
  real34_t compare;
  real34_t num1, num2;

  real34CopyAbs(number1, &num1);
  real34CopyAbs(number2, &num2);

  real34Compare(&num1, &num2, &compare);
  return real34IsZero(&compare);
}


bool_t real34CompareGreaterEqual(const real34_t *number1, const real34_t *number2) {
  real34_t compare;

  real34Compare(number1, number2, &compare);
  return !real34IsNaN(&compare) && (real34IsPositive(&compare) || real34IsZero(&compare));
}


bool_t real34CompareGreaterThan(const real34_t *number1, const real34_t *number2) {
  real34_t compare;

  real34Compare(number1, number2, &compare);
  return !real34IsNaN(&compare) && real34IsPositive(&compare) && !real34IsZero(&compare);
}


bool_t real34CompareLessEqual(const real34_t *number1, const real34_t *number2) {
  real34_t compare;

  real34Compare(number1, number2, &compare);
  return !real34IsNaN(&compare) && (real34IsNegative(&compare) || real34IsZero(&compare));
}



bool_t real34CompareLessThan(const real34_t *number1, const real34_t *number2) {
  real34_t compare;

  real34Compare(number1, number2, &compare);
  return !real34IsNaN(&compare) && real34IsNegative(&compare) && !real34IsZero(&compare);
}

#if defined(OPTION_CUBIC_159) || defined(OPTION_EIGEN_159)
  #define ALLOW_159
#else
  #undef ALLOW_159
#endif


// Returns -1, 0 or 1 as |number1| is less than, equal to or greater than |number2|, and 2 when an operand is NaN, without writing an operand. With opposite
// signs the operand of fewer digits is copied and given the sign of the other. With a common sign the operands compare in place, reversed when negative.
// The comparison result is written over the copy buffer, which decNumber permits for an operand. The buffer is sized at run time to the operand of fewer
// digits, and to no less than the context digits, as a NaN result takes the NaN operand's payload up to that many digits.
static int32_t realCompareAbs(const real_t *number1, const real_t *number2) {
  realContext_t context = ctxtReal39;
  const int32_t k = max(context.digits, min(number1->digits, number2->digits));
  REAL_T_PTR(copy, k);
  const real_t *operand1 = number1;
  const real_t *operand2 = number2;
  if(realIsNegative(number1) != realIsNegative(number2)) {
    if(number1->digits <= number2->digits) {
      realCopy(number1, copy);
      realSetSignFrom(number2, copy);
      operand1 = copy;
    }
    else {
      realCopy(number2, copy);
      realSetSignFrom(number1, copy);
      operand2 = copy;
    }
  }
  if(realIsNegative(operand1)) {
    realCompare(operand2, operand1, copy, &context);
  }
  else {
    realCompare(operand1, operand2, copy, &context);
  }
  if(realIsNaN(copy)) {
    return 2;
  }
  if(realIsZero(copy)) {
    return 0;
  }
  return realIsNegative(copy) ? -1 : 1;
}


bool_t realCompareAbsGreaterThan(const real_t *number1, const real_t *number2) {
  return realCompareAbs(number1, number2) == 1;
}


/*
bool_t realCompareAbsGreaterEqual(const real_t *number1, const real_t *number2) {
  REAL_T_PTR(num1, 159);
  REAL_T_PTR(num2, 159);
  realContext_t c = ctxtReal75;
  c.digits = max(max(75, number1->digits), number2->digits);
  if(c.digits > 159) {
    sprintf(errorMessage, "Exceed 159 digits in comparisonReals.c");
    displayBugScreen(errorMessage);
  }
  realCopyAbs(number1, num1);
  realCopyAbs(number2, num2);
  realCompare(num1, num2, num2, &c);
  return realIsPositive(num2) || realIsZero(num2);
}
*/


bool_t realCompareAbsLessThan(const real_t *number1, const real_t *number2) {
  return realCompareAbs(number1, number2) == -1;
}


/**
 * \brief Tests |error| < 10^tolExponent |scale| without rounding, by moving the exponent of error.
 *
 * \param[in,out] error Error to test, its exponent is changed
 * \param[in] scale Value the error is relative to, const_1 for an absolute test
 * \param[in] tolExponent Exponent of the tolerance
 * \return true when the error is below the tolerance
 */
bool_t errorBelowTolerance(real_t *error, const real_t *scale, int32_t tolExponent) {
  realAdjustExponent(error, -tolExponent);
  return realCompareAbsLessThan(error, scale);
}


/********************************************//**
 * \brief Tests |error| <= 10^tolExponent |scale| without rounding, by adjusting the exponent of error
 *
 * \param[in,out] error Error to test, its exponent is changed
 * \param[in] scale Value the error is relative to, const_1 for an absolute test
 * \param[in] tolExponent Exponent of the tolerance
 * \return true when the error is at or below the tolerance
 ***********************************************/
bool_t errorAtOrBelowTolerance(real_t *error, const real_t *scale, int32_t tolExponent) {
  realAdjustExponent(error, -tolExponent);
  return !realCompareAbsGreaterThan(error, scale);
}



bool_t realCompareEqual(const real_t *number1, const real_t *number2) {
  real_t compare;
  realContext_t context = ctxtReal39;
  realCompare(number1, number2, &compare, &context);
  return realIsZero(&compare);
}



// True when both real_t are identical, i.e. equal digits, exponent and bits, then equal units to the digit count. A 39-digit tests 26 of 36 bytes instead of 60.
// Faster than realCompareEqual, which subtracts. -0 and +0 differ. 1 and 1.0 return false: a byte compare, not numeric.
bool_t realCompareIdentical(const real_t *number1, const real_t *number2) {
  if(number1->digits != number2->digits || number1->exponent != number2->exponent || number1->bits != number2->bits) {
    return false;
  }
  if(realIsSpecial(number1)) {
    return true;
  }
  return memcmp(number1->lsu, number2->lsu, ((number1->digits + DECDPUN - 1) / DECDPUN) * sizeof(decNumberUnit)) == 0;
}



bool_t realCompareAbsEqual(const real_t *number1, const real_t *number2) {
  return realCompareAbs(number1, number2) == 0;
}



bool_t realCompareGreaterEqual(const real_t *number1, const real_t *number2) {
  real_t compare;
  realContext_t context = ctxtReal39;
  realCompare(number1, number2, &compare, &context);
  return !realIsNaN(&compare) && (realIsPositive(&compare) || realIsZero(&compare));
}



bool_t realCompareGreaterThan(const real_t *number1, const real_t *number2) {
  real_t compare;
  realContext_t context = ctxtReal39;
  realCompare(number1, number2, &compare, &context);
  return !realIsNaN(&compare) && realIsPositive(&compare) && !realIsZero(&compare);
}



bool_t realCompareLessEqual(const real_t *number1, const real_t *number2) {
  real_t compare;
  realContext_t context = ctxtReal39;
  realCompare(number1, number2, &compare, &context);
  return !realIsNaN(&compare) && (realIsNegative(&compare) || realIsZero(&compare));
}



bool_t realCompareLessThan(const real_t *number1, const real_t *number2) {
  real_t compare;
  realContext_t context = ctxtReal39;
  realCompare(number1, number2, &compare, &context);
  return !realIsNaN(&compare) && realIsNegative(&compare) && !realIsZero(&compare);
}



bool_t real34IsAnInteger(const real34_t *x) {
  real34_t y;

  if(real34IsNaN(x) || real34IsInfinite(x)) {
    return false;
  }

  real34ToIntegralValue(x, &y, DEC_ROUND_DOWN);
  real34Subtract(x, &y, &y);

  return real34CompareEqual(&y, const34_0);
}



/********************************************//**
 * \brief Returns the parity of a real
 *
 * The coefficient keeps DECDPUN digits a unit, the lowest unit first, and the units digit is at position -exponent. The digits below it are zero for an integer.
 *
 * \param[in] x const real_t* the real
 * \return realParity_t REAL_PARITY_NONE for NaN or a real that is not an integer
 ***********************************************/
realParity_t realGetParity(const real_t *x) {
  int32_t units = -x->exponent;  // position of the units digit in the coefficient
  uint32_t unit;

  if(realIsNaN(x)) {
    return REAL_PARITY_NONE;
  }

  if(realIsInfinite(x)) {
    return REAL_PARITY_INF;
  }

  if(units < 0) {
    return REAL_PARITY_EVEN;
  }

  if(units >= x->digits) {
    return realIsZero(x) ? REAL_PARITY_EVEN : REAL_PARITY_NONE;
  }
  for(int32_t index = 0; index < units / DECDPUN; index++) {
    if(x->lsu[index] != 0) {
      return REAL_PARITY_NONE;
    }
  }
  unit = x->lsu[units / DECDPUN];
  for(units %= DECDPUN; units > 0; units--) {
    if(unit % 10 != 0) {
      return REAL_PARITY_NONE;
    }
    unit /= 10;
  }
  return (unit & 1) != 0 ? REAL_PARITY_ODD : REAL_PARITY_EVEN;
}



/*
int16_t realIdenticalDigits(real_t *a, real_t *b) {
  int16_t counter, smallest;

  if(realGetExponent(a) != realGetExponent(b)) {
    return 0;
  }

  realGetCoefficient(a, tmpString);
  realGetCoefficient(b, tmpString + TMP_STR_LENGTH/2);
  smallest = min(a->digits, b->digits);
  counter = 0;

  while(counter < smallest && tmpString[counter] == tmpString[TMP_STR_LENGTH/2 + counter]) {
    counter++;
  }

  return counter;
}
*/




//   #if defined FUTURE_USE_IRFRAC
//   // realCompareRoundedEqualConstant
//
//   // Compares number to constant (2pi) at appropriate precision to avoid comparing a dirty rounding digit.
//   // If both operands have equal digit counts and both fit within 1071 digits, compares at full
//   // precision (no rounding occurs). If lengths differ, both are rounded to one digit less than the
//   // shorter before comparison to avoid the dirty rounding digit. If nn > 0, verifies first nn digits
//   // match (accounting for trailing zeros stripped by decNumber). If nn == 0, compares all input
//   // digits. Returns false for an input number +-5 digits longer/shorter than the target, allowing
//   // for up to 5 trailing zeros either side. Returns true if equal, false otherwise.
//
//   // This portion identifies pi(1034) and if found, extends pi precision to 2139 digits.
//
//   // Test: Using XPI, and adding and subtracting 1 ULP to verify recognition
//   //
//   // pi(1034)-Delta: is NOT recognized
//   //   R11 = -1.238094855978690282734422681276933E-1000 <=== note the last digit
//   //   R10 = 6283185307179586476925286766559005768394338798...398
//   //   R09 = 1E-999
//   //
//   // pi(1034)+Delta: : is NOT recognized
//   //   R08 = -1.238094855978690282734422681276931E-1000 <=== note the last digit
//   //   R07 = 6283185307179586476925286766559005768394338798...398
//   //   R06 = 1E-999
//   //
//   // Delta
//   //   R05 = 0.
//   //   R04 = 1
//   //   R03 = 1E-1033
//   //
//   // pi(1034): : is recognized
//   //   R02 = -1.238094855978690282734422681276932E-1000 <=== note the last digit
//   //   R01 = 6283185307179586476925286766559005768394338798...398
//   //   R00 = 1E-999
//
//
//   bool_t realCompareRoundedEqualConstant(const real_t *number, const real_t *constant, int32_t nn) {
//     int32_t checkDigits = (nn > 0) ? nn : number->digits;
//
//     if(abs(number->digits - checkDigits) > 5) {
//       return false;
//     }
//
//     if(realGetExponent(number) != realGetExponent(constant)) {
//       return false;
//     }
//
//     REAL_T_PTR(pii, 1071);
//     REAL_T_PTR(n1, 1071);
//     realContext_t c = ctxtReal75;
//
//     // Extract constant at appropriate precision
//     int32_t piPrecision = (number->digits == checkDigits && checkDigits <= 1071) ? checkDigits : 1071;
//     c.digits = piPrecision;
//     realPlus(constant, pii, &c);
//     realGetCoefficient(pii, tmpString);
//
//     // Check trailing zeros if needed
//     if(number->digits < checkDigits) {
//       for(int32_t i = number->digits; i < min(checkDigits, number->digits + 3); i++) {
//         if(tmpString[i] != '0') {
//           return false;
//         }
//       }
//       checkDigits = number->digits;
//     }
//     else if(nn > 0 && number->digits > checkDigits) {
//       return false;
//     }
//
//     // Extract input at appropriate precision
//     if(number->digits == checkDigits && checkDigits <= 1071) {
//       realGetCoefficient(number, tmpString + TMP_STR_LENGTH/2);
//       c.digits = checkDigits;
//     }
//     else {
//       int32_t minDigits = min(number->digits, 1071);
//       c.digits = minDigits > 1 ? minDigits - 1 : 1;
//       realPlus(number, n1, &c);
//       realGetCoefficient(n1, tmpString + TMP_STR_LENGTH/2);
//     }
//
//     // Compare strings
//     int32_t compareDigits = min(checkDigits, c.digits);
//     for(int32_t i = 0; i < compareDigits; i++) {
//       if(tmpString[i] != tmpString[TMP_STR_LENGTH/2 + i]) {
//         return false;
//       }
//     }
//
//     return true;
//   }
//   #endif //!FUTURE_USE_IRFRAC
