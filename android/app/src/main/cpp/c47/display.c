// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#include "c47.h"

//#define EEX_NO_CONVERT_LI_SI    //JM defined = <-ENG/ENG-> leave LI and SI unchanged; undefined = convert a LI of 34 digits or fewer, or a base-ten SI, to Real, and refuse a longer or non-decimal one
#define isComplex true
#define isReal    false
static void real34ToDisplayString2(const real34_t *real34, char *displayString, int16_t displayHasNDigits, bool_t limitExponent, bool_t noFix, bool_t frontSpace, bool_t complex, irfracOption_t limitIrfrac);

typedef struct {
  bool_t   valid;
  real34_t value;
} irfracMiss_t;                                                                    // the last value the IRFRAC search found no multiple for

static bool_t irfracFound;                                                         // the last real34ToDisplayString2() call wrote an IRFRAC form

static void complex34ToDisplayString2(const complex34_t *complex34, char *displayString, int16_t displayHasNDigits, bool_t limitExponent, bool_t frontSpace, const uint16_t tagAngle, const bool_t tagPolar, const int16_t expStep, irfracOption_t limitIrfrac, rectToPolarCache_t *cache, irfracMiss_t *miss);
static void insertSepsIntoIntegerText(char *displayString);
static int32_t appendRadixMark(char *displayString, int32_t charIndex);           // defined below, used before its definition by emitSciDigits


static void fnDisplayFormatReset(uint16_t displayFormatN) {
  displayFormatDigits = displayFormatN > DSP_MAX ? DSP_MAX : displayFormatN;
  clearSystemFlag(FLAG_FRACT);
  DM_Cycling = 0;
}

/********************************************//**
 * \brief Sets the display format FIX and refreshes the stack
 *
 * \param[in] displayFormatN uint16_t Display format
 * \return void
 ***********************************************/
void fnDisplayFormatFix(uint16_t displayFormatN) {
  fnDisplayFormatReset(displayFormatN);
  displayFormat = DF_FIX;
  fnRefreshState();                              //drJM
}


/********************************************//**
 * \brief Sets the display format SCI and refreshes the stack
 *
 * \param[in] displayFormatN uint16_t Display format
 * \return void
 ***********************************************/
void fnDisplayFormatSci(uint16_t displayFormatN) {
  fnDisplayFormatReset(displayFormatN);
  displayFormat = DF_SCI;
  fnRefreshState();                              //drJM
}


/********************************************//**
 * \brief Sets the display format ENG and refreshes the stack
 *
 * \param[in] displayFormatN uint16_t Display format
 * \return void
 ***********************************************/
void fnDisplayFormatEng(uint16_t displayFormatN) {
  fnDisplayFormatReset(displayFormatN);
  displayFormat = DF_ENG;
  fnRefreshState();                              //drJM
}


static bool_t engFixedActive = false;                          // set while a register with the fixed-exponent bit is rendered, so the ENG display is forced
static int32_t engFixedExp = 0;                                // the forced shown exponent for that register, read from the signed tag step times three

/********************************************//**
 * \brief Returns true when a part of a rectangular complex, shown at the fixed exponent of step, has its leading digit more than
 *        34 digits from the radix mark. The line shows fewer, and the formatter indexes a part with a byte.
 ***********************************************/
static bool_t expStepOffTheLine(const real34_t *part, int16_t step) {
  return !real34IsSpecial(part) && !real34IsZero(part) && abs(real34GetExponent(part) + (int32_t)real34Digits(part) - 3 * step) > 34;
}


static void binaryPrefixToDisplayValue(char *shownValue, int32_t exponent) {   // the value shown is the mantissa times 1024^(exponent/3)
  real_t shown;
  stringToReal(shownValue, &shown, &ctxtReal75);
  for(int32_t k = exponent / 3; k > 0; k--) {
    realMultiply(&shown, const_1024, &shown, &ctxtReal75);
  }
  realPlus(&shown, &shown, &ctxtReal34);                                       // 34 digits: a complex writes two parts into the 80 bytes of displayValueX
  realToString(&shown, shownValue);
}


/********************************************//**
 * \brief Steps X's fixed display exponent by three, keeping the stored value. The first press seeds the step at the natural ENG
 *        exponent and sets the tag; when X already sits on a multiple of three the first press also steps one in the key's
 *        direction. Later presses step the signed tag step. direction +1 raises the shown exponent (←ENG), -1 lowers it (ENG→).
 ***********************************************/
static void engExpShift(int16_t direction) {
  if(calcMode == CM_NIM) {
    closeNim();                                                  // finish the entry first, then act on X as in normal mode
  }
  bool_t isCplx  = (getRegisterDataType(REGISTER_X) == dtComplex34);

  #if defined(EEX_NO_CONVERT_LI_SI)
    if(getRegisterDataType(REGISTER_X) == dtLongInteger || getRegisterDataType(REGISTER_X) == dtShortInteger) {
      return;
    }
  #else //!EEX_NO_CONVERT_LI_SI
    if(getRegisterDataType(REGISTER_X) == dtLongInteger || getRegisterDataType(REGISTER_X) == dtShortInteger) {
      if(!convertIntRegisterToRealOrError(REGISTER_X)) {
        return;                                                     // X is out of range for the conversion: the error is shown and X is unchanged
      }
    }
  #endif //EEX_NO_CONVERT_LI_SI

  bool_t isUnit = false;
  #if defined(OPTION_UNIT_ALGEBRA)
    isUnit = (getRegisterDataType(REGISTER_X) == dtUnitReal34);    // a unit value takes the fixed exponent where its prefix has no step
  #endif // OPTION_UNIT_ALGEBRA

  if(getRegisterDataType(REGISTER_X) != dtReal34 && !isCplx && !isUnit) {
    return;                                                        // only a Real scalar or a Complex takes the fixed exponent
  }
  if(!isCplx && (real34IsSpecial(REGISTER_REAL34_DATA(REGISTER_X)) || real34IsZero(REGISTER_REAL34_DATA(REGISTER_X)))) {
    return;                                                        // a special or zero Real has no exponent to fix
  }
  bool_t bitSet = (getRegisterExpFixed(REGISTER_X) != 0);          // the keys write only this per-register tag, never the global display format
  #if defined(OPTION_UNIT_ALGEBRA)
    if(isUnit && !bitSet && displayFormat != DF_UN && unitEngStep(direction)) {  // the prefix steps and the number with it. PFX already shows the prefix on the unit,
      fnRefreshState();                                                          // so there the keys scale the display, and once the display is scaled they go on
      return;                                                                    // scaling it
    }
  #endif // OPTION_UNIT_ALGEBRA
  {
    int16_t  step;
    uint32_t oldTag   = getRegisterTag(REGISTER_X);
    bool_t   savedUpd = updateDisplayValueX;
    int16_t  teWidth  = stringWidth("TE", &standardFont, true, true) + noShiftOffset;   // the fixed-exponent register shows the TE prefix on the left, so a step is measured against the line less that width
    #if defined(OPTION_UNIT_ALGEBRA)
      if(isUnit) {
        char unitSuffix[160];                                      // the stack line shows the unit beside the digits, so its width comes off the line too
        unitSuffix[0] = '_';
        unitToDisplayString(REGISTER_UNIT_BLOB(REGISTER_X), unitSuffix + 1);
        teWidth += stringWidth(unitSuffix, &numericFont, false, true);
      }
    #endif // OPTION_UNIT_ALGEBRA
    if(bitSet) {
      step = (int16_t)(getRegisterExpStep(REGISTER_X) + direction);    // already on the ladder: step the signed tag step
    }
    else {
      real_t  x;
      int32_t e;
      if(isCplx && getComplexRegisterPolarMode(REGISTER_X) == amPolar) {
        cplx_t  z;
        real_t  arg;
        real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &z.Real);
        real34ToReal(VARIABLE_IMAG34_DATA(REGISTER_COMPLEX34_DATA(REGISTER_X)), &z.Imag);
        realRectangularToPolar(&z, &x, &arg, &ctxtReal39);            // a Polar complex shows its magnitude, so the arrows seed from the magnitude, not the rectangular real part
      }
      else {
        real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &x);
      }
      e = realGetExponent(&x);                                        // the adjusted base-ten exponent of the leading digit
      step = (int16_t)((e - modulo(e, 3)) / 3);                       // the first press seeds the scaler to the natural ENG exponent
      if(modulo(e, 3) == 0) {                                   // already on a triplen exponent: step on to the next boundary in the key's direction, never staying on it
        step = (int16_t)(step + direction);
      }
    }
    if(isCplx && getComplexRegisterPolarMode(REGISTER_X) != amPolar && (expStepOffTheLine(REGISTER_REAL34_DATA(REGISTER_X), step) || expStepOffTheLine(REGISTER_IMAG34_DATA(REGISTER_X), step))) {
      step = EXP_STEP_OFF;                                      // too wide for the line: the tag stays as it is
    }
    if(step >= -7 && step <= 7) {                               // the usable step range -7..+7; -8 (nibble 0) is the off sentinel and is never set by stepping
      setRegisterExpStep(REGISTER_X, step);                     // set the bit and the step, then render it and measure the real width of the fixed display
      updateDisplayValueX = false;
      if(isCplx) {
        complex34ToDisplayString(REGISTER_COMPLEX34_DATA(REGISTER_X), tmpString, &numericFont, SCREEN_WIDTH - teWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, NOIRFRAC, getComplexRegisterAngularMode(REGISTER_X), getComplexRegisterPolarMode(REGISTER_X) == amPolar, step);
      }
      else {
        real34ToDisplayString(REGISTER_REAL34_DATA(REGISTER_X), getRegisterTag(REGISTER_X), tmpString, &numericFont, SCREEN_WIDTH - teWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, NOIRFRAC);
      }
      updateDisplayValueX = savedUpd;
      if(stringWidth(tmpString, &numericFont, false, true) > SCREEN_WIDTH - teWidth) {
        setRegisterTag(REGISTER_X, oldTag);                     // too wide for the line beside the TE prefix: block the climb, restore the tag exactly as it was
      }
    }
    fnRefreshState();                                           // refresh for the permanent integer conversion, and for the step when it was kept
  }
}


/********************************************//**
 * \brief Clears X's fixed display exponent, returning X to the normal format
 ***********************************************/
void fnEngExpClear(uint16_t unusedButMandatoryParameter) {
  if(calcMode == CM_NIM) {
    fnCln(NOPARAM);
  }
  calcRegister_t regist;
  for(regist = REGISTER_X; regist <= (getSystemFlag(FLAG_SSIZE8) ? REGISTER_D : REGISTER_T); regist++) {
    clearRegisterExpFixed(regist);                             // .d clears the fixed-exponent nibble; the angle bits and the Polar bit are kept
  }
  #if defined(OPTION_UNIT_ALGEBRA)
    unitEngClear();                                            // the prefix ←ENG and ENG→ step on a unit value
  #endif // OPTION_UNIT_ALGEBRA
}


/********************************************//**
 * \brief Steps X's displayed exponent up by three, moving the radix left; the stored value is unchanged
 ***********************************************/
void fnEngExpLeft(uint16_t unusedButMandatoryParameter) {
  engExpShift(+1);
}


/********************************************//**
 * \brief Steps X's displayed exponent down by three, moving the radix right; the stored value is unchanged
 ***********************************************/
void fnEngExpRight(uint16_t unusedButMandatoryParameter) {
  engExpShift(-1);
}


/********************************************//**
 * \brief Sets the display format ALL and refreshes the stack
 *
 * \param[in] displayFormatN uint16_t Display format
 * \return void
 ***********************************************/
void fnDisplayFormatAll(uint16_t displayFormatN) {
  fnDisplayFormatReset(displayFormatN);
  displayFormat = DF_ALL;
  fnRefreshState();                              //drJM
}


/********************************************//**
 * \Set SIGFIG mode
 *
 * FROM DISPLAY.C
 ***********************************************/
void fnDisplayFormatSigFig(uint16_t displayFormatN) {
  fnDisplayFormatReset(displayFormatN);
  displayFormat = DF_SF;
  fnRefreshState();
}


/********************************************//**
 * \Set UNIT mode
 *
 * FROM DISPLAY.C
 ***********************************************/
void fnDisplayFormatUnit(uint16_t displayFormatN) {
  fnDisplayFormatReset(displayFormatN);
  displayFormat = DF_UN;
  fnRefreshState();
}


/********************************************//**
 * \brief Sets the number of digits afer the period and refreshes the stack
 *
 * \param[in] displayFormatN uint16_t Display format
 * \return void
 ***********************************************/
void fnDisplayFormatDsp(uint16_t displayFormatN) {
  displayFormatN = displayFormatN > DSP_MAX ? DSP_MAX : displayFormatN;
  displayFormatDigits = displayFormatN;
  clearSystemFlag(FLAG_FRACT);
  fnRefreshState();                              //drJM
}


/********************************************//**
 * \brief Sets the display format for time and refreshes the stack
 *
 * \param[in] displayFormatN uint16_t Display format
 * \return void
 ***********************************************/
void fnDisplayFormatTime(uint16_t displayFormatN) {
  timeDisplayFormatDigits = displayFormatN > DSP_MAX ? DSP_MAX : displayFormatN;
}


/********************************************//**
 * \brief Adds the power of 10 using numeric font to displayString
 *
 * \param[out] displayString char*     Result string
 * \param[in]  exponent int32_t Power of 10 to format
 * \return void
 ***********************************************/
void exponentToDisplayString(int32_t exponent, char *displayString, char *displayValueString, bool_t nimMode) {
  strcpy(displayString, PRODUCT_SIGN);
  displayString += 2;
  strcpy(displayString, STD_SUB_10);
  displayString += 2;
  displayString[0] = 0;

  if(displayValueString != NULL) {
    *displayValueString++ = 'e';
    *displayValueString = 0;
  }

  if(nimMode) {
    if(exponent != 0) {
      supNumberToDisplayString(exponent, displayString, displayValueString, false);
    }
  }
  else {
    supNumberToDisplayString(exponent, displayString, displayValueString, false);
  }
}


void supNumberToDisplayString(int32_t supNumber, char *displayString, char *displayValueString, bool_t insertGap) {
  if(displayValueString != NULL) {
    sprintf(displayValueString, "%" PRId32, supNumber);
  }

  if(supNumber == 0) {
    strcat(displayString, STD_SUP_0);
  }
  else {
    int16_t digitCount=0;
    bool_t greaterThan9999;

    if(supNumber < 0) {
      supNumber = -supNumber;
      strcat(displayString, STD_SUP_MINUS);
      displayString += 2;
    }

    greaterThan9999 = (supNumber > 9999);
    while(supNumber > 0) {
      int16_t digit;

      digit = supNumber % 10;
      supNumber /= 10;

      xcopy(displayString + 2, displayString, stringByteLength(displayString) + 1);

      displayString[0] = STD_SUP_0[0];
      displayString[1] = STD_SUP_0[1];
      displayString[1] += digit;

      if(insertGap && greaterThan9999 && supNumber > 0 && !GROUPLEFT_DISABLED && ((++digitCount) % GROUPWIDTH_LEFT) == 0) {
        if(SEPARATOR_LEFT[1]!=1) {
          xcopy(displayString + 2, displayString, stringByteLength(displayString) + 1);
          displayString[0] = SEPARATOR_LEFT[0];
          displayString[1] = SEPARATOR_LEFT[1];
        }
        else if(SEPARATOR_LEFT[0]!=1) {
          xcopy(displayString + 1, displayString, stringByteLength(displayString) + 1);
          displayString[0] = SEPARATOR_LEFT[0];
        }
      }
    }
  }

  strcat(displayString, STD_SPACE_HAIR);
}


void subNumberToDisplayString(int32_t subNumber, char *displayString, char *displayValueString) {
  if(displayValueString != NULL) {
    sprintf(displayValueString, "%" PRId32, subNumber);
  }

  if(subNumber < 0) {
    subNumber = -subNumber;
    strcat(displayString, STD_SUB_MINUS);
    displayString += 2;
  }

  if(subNumber == 0) {
    strcat(displayString, STD_SUB_0);
  }
  else {
    while(subNumber > 0) {
      int16_t digit = subNumber % 10;
      subNumber /= 10;

      xcopy(displayString + 2, displayString, stringByteLength(displayString) + 1);

      displayString[0] = STD_SUB_0[0];
      displayString[1] = STD_SUB_0[1];
      displayString[1] += digit;
    }
  }
}


void real34ToDisplayString(const real34_t *real34, uint32_t tag, char *displayString, const font_t *font, int16_t maxWidth, int16_t displayHasNDigits, bool_t limitExponent, bool_t frontSpace, irfracOption_t limitIrfrac) {
  // Save display format, restored on exit
  uint8_t savedDisplayFormatDigits = displayFormatDigits;
  uint8_t savedDisplayFormat       = displayFormat;
  bool_t  ovrENG = getSystemFlag(FLAG_ENGOVR);

  if(calcMode == CM_PEM) {
    displayFormat = DF_ALL;         // Display all digits for reals in PEM
    clearSystemFlag(FLAG_ENGOVR);   // Default to SCI display in PEM for large reals
  }

  bool_t expFixedFlag = ((tag & EXP_FIELD_MASK) != 0);
  engFixedActive = expFixedFlag && !real34IsSpecial(real34) && !real34IsZero(real34);
  if(expFixedFlag) {
    engFixedExp = (((int32_t)((tag & EXP_FIELD_MASK) >> EXP_FIELD_SHIFT)) - 8) * 3;   // the nibble in bits 5-8 is V; the signed step is V-8 and the shown exponent is three times it
    tag = amNone;                                                 // a fixed real has no angle: the dispatch and the scalar path read it as amNone
  }
  tag &= ~EXP_FIELD_MASK;                                         // strip the exponent-step nibble before the angle dispatch

  if(engFixedActive && calcMode != CM_PEM) {                     // the fixed view ignores the global format: ENG, or UNIT when the global is UNIT, at m digits
    displayFormatDigits = (displayFormat == DF_ALL) ? 19 : max(displayFormatDigits, 12);   // m from the global setting: ALL gives 19, the rest max(n,12)
    displayFormat       = (displayFormat == DF_UN) ? DF_UN : DF_ENG;
  }

  if(displayFormat == DF_SF && checkHP) {        //This portion limits the SIGFIG digits to really n digits, even in the case of SIG3 12345000000000 to be displayed as 1.2340 x 10^5
    displayHasNDigits =  10;
  }

  // Shrink digit count until the formatted string fits maxWidth
  do {
    if(updateDisplayValueX) {
      displayValueX[0] = 0;
    }
    if(tag == amNone) {
      real34ToDisplayString2(real34, displayString, displayHasNDigits, limitExponent, false, frontSpace, isReal, limitIrfrac);
    }
    else {
      angle34ToDisplayString2(real34, tag, displayString, displayHasNDigits, limitExponent, frontSpace, limitIrfrac);
    }
    if(!irfracFound) {
      limitIrfrac = NOIRFRAC;                                     // the value stays the same when the digits are reduced, so the search is not repeated
    }

    if(displayFormat == DF_ALL || displayFormat == DF_SF) {
      if(displayHasNDigits == 2) {
        break;
      }
      displayHasNDigits--;
    }
    else {
      if(displayFormatDigits == 0) {
        break;
      }
      displayFormatDigits--;
    }
  } while(stringWidth(displayString, font, true, true) > maxWidth);

  // Restore display format
  displayFormat       = savedDisplayFormat;
  displayFormatDigits = savedDisplayFormatDigits;
  if(ovrENG) {
    setSystemFlag(FLAG_ENGOVR);
  }
  engFixedActive = false;
}


/********************************************//**
 * \brief Formats a D.MS angle for one screen line. Where it does not fit maxWidth in the standard font, the degrees are written with a ten exponent
 *        and fewer digits, without the digits of the minutes and seconds
 *
 * \param[in] regist calcRegister_t The register shown on the line
 * \param[in,out] displayString char* The text of the line, unchanged for any other value than a D.MS angle
 * \param[in] maxWidth int16_t Width of the line in pixels
 * \return const font_t* standardFont for a D.MS angle wider than the line in numericFont, otherwise numericFont
 ***********************************************/
const font_t *dmsToScreenLine(calcRegister_t regist, char *displayString, int16_t maxWidth) {
  int16_t digits = 34;

  if(getRegisterDataType(regist) != dtReal34 || getRegisterAngularMode(regist) != amDMS) {
    return &numericFont;
  }

  do {
    real34ToDisplayString(REGISTER_REAL34_DATA(regist), amDMS, displayString, &standardFont, maxWidth, digits, LIMITEXP, FRONTSPACE, FULLIRFRAC);
    digits--;
  } while(digits >= 2 && stringWidth(displayString, &standardFont, true, true) > maxWidth);
  return stringWidth(displayString, &numericFont, true, true) > maxWidth ? &standardFont : &numericFont;
}


// Mantissa trailing-zero handling for emitSciDigits: pad to the full digit count, or trim zeros to the digits actually carried.
typedef enum {
  KEEP_TRAILING_ZEROS  = 0,
  STRIP_TRAILING_ZEROS = 1
} trailingZeros_t;

static bool_t hp35Round10 = false;  // HP35 profile on the real34 route: roundBcdAt rounds a value kept with 10 digits or more to 10 digits
static uint8_t polarTieDigits = 0;  // the digits a polar value is computed to while it is being formatted, 0 for 39 digits and for any other value
static bool_t polarNearTie  = false;  // set under polarTieDigits: within 100 units of the last computed digit from a rounding boundary; the exact value may round either way

/********************************************//**
 * \brief Starts the test for a polar value near a rounding boundary, before the value is formatted
 *
 * \param[in] digits uint8_t The digits the value is computed to; 39 digits need no test
 * \return void
 ***********************************************/
void polarTieStart(uint8_t digits) {
  polarTieDigits = (digits < 39 ? digits : 0);
  polarNearTie = false;
}

/********************************************//**
 * \brief Ends the test started by polarTieStart
 *
 * \return bool_t True when the value is to be computed again at 39 digits and formatted again
 ***********************************************/
bool_t polarTieEnd(void) {
  const bool_t nearTie = polarNearTie;

  polarTieDigits = 0;
  polarNearTie = false;
  return nearTie;
}

/********************************************//**
 * \brief True when the kept digit d[kept] goes up by one under DRM, d[kept+1] to d[last] being dropped
 *
 * \param[in] d const uint8_t* Digits, one per byte, MSD first; a byte that is not a digit is skipped
 * \param[in] kept int16_t Index of the last kept digit
 * \param[in] last int16_t Index of the last dropped digit
 * \param[in] sign bool_t True for a negative value
 * \param[in] zero uint8_t 0 for bcd[] and '0' for text
 * \param[in] sticky bool_t True when a dropped digit after d[last] is not zero
 * \return bool_t
 ***********************************************/
static bool_t roundUpDrm(const uint8_t *d, int16_t kept, int16_t last, bool_t sign, uint8_t zero, bool_t sticky) {
  uint8_t next = 10, tail = sticky, m = displayRoundingMode;
  for(int16_t i = kept + 1; i <= last; i++) {
    uint8_t v = d[i] - zero;
    if(v > 9) {
      continue;
    }
    if(next == 10) {
      next = v;
    }
    else {
      tail |= v;
    }
  }
  if(next == 10) {
    next = 0;
  }
  if(polarTieDigits != 0) {
    int16_t first = 0;
    while(first < last && d[first] == zero) {
      first++;
    }
    const int16_t end = first + polarTieDigits - 3;  // the last two computed digits are not tested
    const uint8_t run = (next == 5 || next == 0) ? 0 : 9;
    bool_t nearTie = (m >= RM_UP ? (next == 0 || next == 9) : (next == 4 || next == 5));
    for(int16_t i = kept + 2; nearTie && i <= end; i++) {
      nearTie = ((i <= last ? d[i] - zero : 0) == run);
    }
    if(nearTie || kept >= end) {
      polarNearTie = true;
    }
  }
  if(m >= RM_UP) {  // UP, DOWN, CEIL and FLOOR test only for a non-zero dropped digit: UP goes up, CEIL for a positive and FLOOR for a negative value, DOWN never
    return (next | tail) && (m == RM_UP || (m == RM_CEIL && !sign) || (m == RM_FLOOR && sign));
  }
  return next > 5 || (next == 5 && (m == RM_HALF_UP || tail || (m == RM_HALF_EVEN && ((d[kept] - zero) & 1))));
}

/********************************************//**
 * \brief Rounds bcd[] at d under DRM; a digit that reaches 10 becomes 0 and adds one on its left
 *
 * \param[in,out] bcd uint8_t* Digits, one per byte, MSD first
 * \param[in] d int16_t Index of the last kept digit
 * \param[in] last int16_t Index of the last dropped digit
 * \param[in] sign bool_t True for a negative value
 * \return int16_t Index of the leftmost digit changed, d when no digit reaches 10
 ***********************************************/
static int16_t roundBcdAt(uint8_t *bcd, int16_t d, int16_t last, bool_t sign) {
  int16_t first = 0;
  while(hp35Round10 && first < d && bcd[first] == 0) {
    first++;
  }
  if(hp35Round10 && d - first >= 9) {  // HP35 profile, 10 digits or more kept: the value to 10 digits, a tie rounded away from zero, and the digits after it cleared
    d = first + 9;
    if(bcd[d + 1] >= 5) {
      bcd[d]++;
    }
    memset(bcd + d + 1, 0, last - d);
  }
  else if(roundUpDrm(bcd, d, last, sign, 0, false)) {
    bcd[d]++;
  }
  while(bcd[d] == 10) {
    bcd[d--] = 0;
    bcd[d]++;
  }
  return d;
}

// emitSciDigits: the DF_SCI body lifted out, fed from a digit-per-byte bcd[] (MSD first) so a long real can supply up to digitsToDisplay digits.
static void emitSciDigits(uint8_t *bcd, int16_t firstDigit, int16_t lastDigit, int16_t numDigits, int32_t exponent, bool_t sign,
                          int16_t digitToRound, int16_t digitsToDisplay, bool_t frontSpace, trailingZeros_t stripTrailingZeros,
                          char *displayString, char *displayValueX, bool_t updateDisplayValueX) {
  int32_t charIndex  = 0;
  int32_t valueIndex = (updateDisplayValueX ? strlen(displayValueX) : 0);   // displayValueX appends to any existing prefix
  int16_t digitCount, digitPointer;
  bool_t  firstDigitAfterPeriod = true;

  // Separator and radix byte-lengths, computed once. SEPARATOR_RIGHT is 2 bytes, 1 byte or absent; RADIX34_MARK_STRING is 2 or 1.
  const char *sepRight = SEPARATOR_RIGHT;
  int sepLen   = (sepRight[0] != STD_NOCHAR) ? ((sepRight[1] != STD_NOCHAR) ? 2 : 1) : 0;

  // Round the displayed number
  int16_t roundedAt = roundBcdAt(bcd, digitToRound, lastDigit, sign);
  numDigits -= digitToRound - roundedAt;
  digitToRound = roundedAt;
  // Case when 9.9999 rounds to 10.0000
  if(digitToRound < firstDigit) {
    firstDigit--;
    numDigits = 1;
    exponent++;
  }
  // SIG no-zero: clamp to the significant digits (ignore noise past numDigits), then drop trailing zeros left by the value or by rounding
  if(stripTrailingZeros) {
    if(digitsToDisplay > numDigits - 1) {
      digitsToDisplay = numDigits - 1;
    }
    while(digitsToDisplay > 0 && bcd[firstDigit + digitsToDisplay] == 0) {
      digitsToDisplay--;
    }
  }
  // Sign
  if(sign) {
    displayString[charIndex++] = '-';
    if(updateDisplayValueX) {
      displayValueX[valueIndex++] = '-';
    }
  }
  else {
    if(frontSpace) {
      displayString[charIndex++] = ' ';
    }
  }
  // First digit
  displayString[charIndex++] = '0' + bcd[firstDigit];
  if(updateDisplayValueX) {
    displayValueX[valueIndex++] = '0' + bcd[firstDigit];
  }
  // Radix mark
  charIndex = appendRadixMark(displayString, charIndex);
  if(updateDisplayValueX) {
    displayValueX[valueIndex++] = '.';
  }
  // Significant digits
  for(digitCount=-1, digitPointer=firstDigit+1; digitPointer<firstDigit+min(numDigits, digitsToDisplay+1); digitPointer++, digitCount--) {
    if(!firstDigitAfterPeriod && !GROUPRIGHT_DISABLED && modulo(digitCount, (uint16_t)GROUPWIDTH_RIGHT) == (uint16_t)GROUPWIDTH_RIGHT - 1) {
      xcopy(displayString + charIndex, sepRight, sepLen);
      charIndex += sepLen;
    }
    else {
      firstDigitAfterPeriod = false;
    }
    displayString[charIndex++] = '0' + bcd[digitPointer];
    if(updateDisplayValueX) {
      displayValueX[valueIndex++] = '0' + bcd[digitPointer];
    }
  }
  // The ending zeros
  for(digitPointer=0; digitPointer<=digitsToDisplay-numDigits; digitPointer++, digitCount--) {
    if(!firstDigitAfterPeriod && !GROUPRIGHT_DISABLED && modulo(digitCount, (uint16_t)GROUPWIDTH_RIGHT) == (uint16_t)GROUPWIDTH_RIGHT - 1) {
      xcopy(displayString + charIndex, sepRight, sepLen);
      charIndex += sepLen;
    }
    else {
      firstDigitAfterPeriod = false;
    }
    displayString[charIndex++] = '0';
    if(updateDisplayValueX) {
      displayValueX[valueIndex++] = '0';
    }
  }
  displayString[charIndex] = 0;
  if(updateDisplayValueX) {
    displayValueX[valueIndex] = 0;
  }
  // Append the ten exponent
  if(exponent != 0) {
    if(updateDisplayValueX) {
      exponentToDisplayString(exponent, displayString + charIndex, displayValueX + valueIndex, false);
    }
    else {
      exponentToDisplayString(exponent, displayString + charIndex, NULL, false);
    }
  }
}



/********************************************//**
 * \brief Formats a real
 *
 * \param[out] displayString char* Result string
 * \param[in]  x const real34_t*  Value to format
 * \return void
 ***********************************************/
static int32_t appendSeparatorRight(char *displayString, int32_t charIndex) {  // SEPARATOR_RIGHT is 2 bytes, 1 byte or absent
  const char *sepRight = SEPARATOR_RIGHT;
  int32_t sepLen = (sepRight[0] != STD_NOCHAR) ? ((sepRight[1] != STD_NOCHAR) ? 2 : 1) : 0;
  xcopy(displayString + charIndex, sepRight, sepLen);
  return charIndex + sepLen;
}


static int32_t appendSeparatorLeft(char *displayString, int32_t charIndex) {    // SEPARATOR_LEFT is 2 bytes, 1 byte or absent; SCI, ENG and UNIT borrow it to group the integer part
  const char *sepLeft = SEPARATOR_LEFT;
  int32_t sepLen = (sepLeft[0] != STD_NOCHAR) ? ((sepLeft[1] != STD_NOCHAR) ? 2 : 1) : 0;
  xcopy(displayString + charIndex, sepLeft, sepLen);
  return charIndex + sepLen;
}


static void radixMarkToString(char *tt) {                                       // RADIX34_MARK_STRING is 2 bytes or 1; copies it into a nul-terminated buffer the callers splice
  if(RADIX34_MARK_STRING[1] != 1) {
    strcpy(tt, RADIX34_MARK_STRING);
  }
  else {
    tt[0] = RADIX34_MARK_STRING[0];
    tt[1] = 0;
  }
}


static int32_t appendRadixMark(char *displayString, int32_t charIndex) {        // every render that writes a point borrows this
  char tt[4];
  displayString[charIndex] = 0;
  radixMarkToString(tt);
  strcat(displayString, tt);
  return charIndex + (int32_t)strlen(tt);
}


static void real34ToDisplayString2(const real34_t *real34, char *displayString, int16_t displayHasNDigits, bool_t limitExponent, bool_t noFix, bool_t frontSpace, bool_t complex, irfracOption_t limitIrfrac) {
  #undef MAX_DIGITS
  #define MAX_DIGITS 37 // 34 + 1 before (used when rounding from 9.999 to 10.000) + 2 after (used for rounding and ENG display mode)
  #define exponentUNlimit1024max (getSystemFlag(FLAG_PFX_ALL) ? 7 : 5) //1024^7 is the maximum UNIT_1024^n before skipping over to standard unit presentation

  uint8_t charIndex, valueIndex, valueStart;
  int16_t digitToRound=0;
  uint8_t *bcd;
  int16_t digitsToDisplay=0, numDigits, digitPointer, firstDigit, lastDigit, i, digitCount, digitsToTruncate=0, exponent, roundedAt;
  int32_t sign;
  bool_t  ovrSCI=false, ovrENG=false, firstDigitAfterPeriod=true;
  real34_t value34;

  hp35Round10 = checkHP;

  //Convert the incoming number in decimal, to the equivalent number in base 1024, multipled by 1000.
  //Example: 1025 -> 1024^1.000140819 -> 1024^.000140819 * 1024^1 -> 1.000976559 * Ki -> 1.001 Ki
  //             ln(1025)/ln(1024) = 1.000140819;

  int32_t exponentUNlimit = 0;
  bool_t flag2To10 = getSystemFlag(FLAG_2TO10);
  bool_t flag2To10_baseunit_integer = false;
  real_t tmpIp;
  real34_t scaled34;
  const real34_t *unscaled = real34;
  if(flag2To10 && displayFormat == DF_UN) {
    real_t x, xx;
    real34ToReal(real34, &x);

    if(engFixedActive ? engFixedExp > 0 : !realCompareAbsLessThan(&x, const_1024)) {
      // rescale |x| from 1024^IP to 1000^IP so SI prefixes (k, M, G...) line up, via IP(log1024|x|)
      bool_t neg = realIsNegative(&x);
      if(neg) {
        realSetPositiveSign(&x);
      }

      realCopy(&x, &xx);

      //get log base 1024 of real34
      decContext c = ctxtReal39;
      int maxExponent = x.exponent + x.digits;
      c.digits = (SHOWMODE ? 39 : min(75, max(0, maxExponent) + NUMBER_OF_DISPLAY_REAL_CONTEXT_DIGITS));
      WP34S_Ln(&x, &x, &c);                                //x = ln|real34|
      maxExponent = x.exponent + x.digits;
      c.digits = (SHOWMODE ? 39 : min(75, max(0, maxExponent) + NUMBER_OF_DISPLAY_REAL_CONTEXT_DIGITS));
      realDivide(&x, const39_ln2, &x, &c);                 //ln(1024) = ln(2^10) = 10 ln(2)
      x.exponent--;                                        // x = x / 10, so x = log1024|real34|

      //get IP of log1024|real34|
      realToIntegralValue(&x, &tmpIp, DEC_ROUND_DOWN, &c); // tmpIp = Integer Part log base1024 of Real34, e.g. 1
      int tmpx = realToInt32C47(&tmpIp, NULL);
      if(engFixedActive) {
        tmpx = engFixedExp / 3;                            // the fixed exponent names the prefix, whatever the size of the value
      }
      if(tmpx > exponentUNlimit1024max) {
        goto overRange;
      }
      exponentUNlimit = tmpx;
      int32ToReal(exponentUNlimit, &tmpIp);

      // new real34 = real34 / 1024^IP * 1000^IP = real34 * (1000/1024)^IP
      realDivide(const_1000, const_1024, &x, &ctxtReal39); // x = 1000 / 1024
      realPower(&x, &tmpIp, &x, &ctxtReal39);              // x = (1000/1024) ^ tmpIp
      realMultiply(&xx, &x, &x, &ctxtReal39);              // x = real34 * (1000/1024)^IP

      if(neg) {
        realSetNegativeSign(&x);
      }
      c.digits = 34;
      c.round = DEC_ROUND_05UP;
      realPlus(&x, &x, &c);                                // 05UP at 34 digits, so realToReal34 takes the value exactly and the display rounds it once
      realToReal34(&x, &scaled34);
      real34 = &scaled34;                                  // the caller's value stays as it is
    }
    else {
      flag2To10_baseunit_integer = !engFixedActive;

overRange:
      flag2To10 = false;
    }
  }


  // IRFRAC multiples and fractions of constants
  //   Not checked for reals smaller than 1x10^-6 and integers
  //   Fractions are switched off id MULTPI is used
  //   Checking and showing pure fractions, see table below
  //   Checking and showing fractions with √3, pi, e, √2, see table below
  //   Checking and showing fractions with ɸ, √5, √7, √𝝅, 1/𝝅, 1/e, see table below
  real_t value;

#define oneOverPi "(" STD_pi STD_SUP_MINUS STD_SUP_1 STD_SPACE_HAIR ")"    //OPT1
//#define oneOverPi STD_pi STD_SUP_MINUS STD_SUP_1                         //OPT2 (original)
//#define oneOverPi "(" STD_SUP_1 "/" STD_pi ")"                           //OPT3
//#define oneOverPi STD_pi STD_SUP_MINUS STD_SUP_1 STD_SPACE_4_PER_EM      //OPT4
  //#define oneOverPi "(1/" STD_pi ")"
  //#define oneOverPi "(" STD_SUP_1 "/" STD_SUB_pi ")"   //really not nice
#define oneOverE "(" STD_EulerE STD_SUP_MINUS STD_SUP_1 STD_SPACE_HAIR ")" //OPT1
//#define oneOverE STD_EulerE STD_SUP_MINUS STD_SUP_1                      //OPT2 (original)
//#define oneOverE "(" STD_SUP_1 "/" STD_EulerE ")"                        //OPT3
//#define oneOverE STD_EulerE STD_SUP_MINUS STD_SUP_1 STD_SPACE_4_PER_EM   //OPT4
  //#define oneOverE "(1/" STD_EulerE ")"
  //#define oneOverE "(" STD_SUP_1 "/" STD_SUB_e ")"     //really ungly

  //printf(">>>## flag_proper %u\n",getSystemFlag(FLAG_PROPFR));
  //printReal34ToConsole(real34, "Irfrac: ","\n");
  irfracFound = false;
  if(limitIrfrac != NOIRFRAC) {
    if(getSystemFlag(FLAG_IRFRAC) && IrFractionsCurrentStatus != CF_OFF && !real34CompareAbsLessThan(unscaled, const34_1e_24) && !real34IsAnInteger(unscaled)) {      // LIMITIRFRAC [Real Matrixes, Complex Matrixes] & LIGHTIRFRAC [Vectors] for USB/BAT/SIM; FULLIRFRAC [Real, Complex] : pure fractions
      const real_t *toleranceIrrational = const_1e_24;
      real_t valueReal, valueRealAbs;
      TO_QSPI static const struct {
        const real_t *cnst;         // 4 bytes
        const char name[14];        // 14 bytes
        char terminator;            // 15 bytes
        const unsigned char option; // 16 bytes containts an irfracOption_t
      } replacements[] = {
          { const_1,          "",                           0, NOIRFRAC },
          { const39_rt3,      STD_SQUARE_ROOT STD_SUB_3,    0, LIMITIRFRAC },
          { const39_root2,    STD_SQUARE_ROOT STD_SUB_2,    0, LIMITIRFRAC },
          { const39_pi,       STD_pi,                       0, LIMITIRFRAC },
          { const39_eE,       STD_EulerE,                   0, LIGHTIRFRAC },
          { const39_PHI,      STD_phi_m,                    0, LIGHTIRFRAC },
          { const39_rt5,      STD_SQUARE_ROOT STD_SUB_5,    0, LIGHTIRFRAC },
          { const39_rt7,      STD_SQUARE_ROOT STD_SUB_7,    0, LIGHTIRFRAC },
          { const39_rtpi,     STD_SQUARE_ROOT STD_pi,       0, LIGHTIRFRAC },
          { const39_1onpi,    oneOverPi,                    0, LIGHTIRFRAC },
          { const39_1oneE,    oneOverE,                     0, LIGHTIRFRAC },
          { const39_pisq,     "(" STD_pi STD_SUP_2 STD_SPACE_HAIR STD_SPACE_HAIR ")",     0, FULLIRFRAC },
          { const39_eEsq,     "(" STD_EulerE STD_SUP_2 STD_SPACE_HAIR STD_SPACE_HAIR ")", 0, FULLIRFRAC },
          { const39_1onpisq,  "(" STD_pi STD_SUP_MINUS STD_SUP_2 STD_SPACE_HAIR STD_SPACE_HAIR ")",     0, FULLIRFRAC },
          { const39_1oneEsq,  "(" STD_EulerE STD_SUP_MINUS STD_SUP_2 STD_SPACE_HAIR STD_SPACE_HAIR ")", 0, FULLIRFRAC },
      };

      real34ToReal(unscaled, &valueReal);
      realCopyAbs(&valueReal, &valueRealAbs);
      for(unsigned int i=0; i<nbrOfElements(replacements); i++) {
        if((limitIrfrac >= replacements[i].option && runningOnSimOrUSB) || limitIrfrac == FULLIRFRAC) {
          if(checkForAndChange(displayString, &valueReal, &valueRealAbs, replacements[i].cnst, toleranceIrrational, replacements[i].name, frontSpace, complex)) {
            if(updateDisplayValueX) {                            // the fraction shown is the value: an integer and a ten exponent, so that two parts of 34 digits fit displayValueX
              const int32_t tenExponent = valueReal.exponent;
              valueReal.exponent = 0;
              realToString(&valueReal, displayValueX + strlen(displayValueX));
              sprintf(displayValueX + strlen(displayValueX), "E%" PRId32, tenExponent);
            }
            IrFractionsCurrentStatus = CF_NORMAL;
            irfracFound = true;
            return;
          }
        }
      }
    }
  }
  IrFractionsCurrentStatus = CF_NORMAL;

  bool_t forceSigZeroes = getSystemFlag(FLAG_SIGZEROS);
  //sigfig
  //printReal34ToConsole(real34, " ------- 001 >>>>>", " <<<<<\n");   //JM
  if(displayFormat == DF_SF) {                                 //convert real34 to string, eat away all zeroes from the right and give back to FIX as a real
    exponent = real34GetExponent(real34) + real34Digits(real34) - 1;
    if(abs(exponent) <= displayHasNDigits) {
      char tmpString100[100];                           //cleaning up the REAL
      real34_t reduced;
      real_t tmp1;

      // printReal34ToConsole(real34, " ------- 002a >>>>>", " <<<<<\n");   //JM
      real34ToReal(real34, &tmp1);
      decContext c = ctxtReal39;
      c.digits = (SHOWMODE ? 39 : NUMBER_OF_DISPLAY_REAL_CONTEXT_DIGITS);
      if(forceSigZeroes && !(checkHP && displayFormatDigits >= 9)) {
        uint8_t savedRoundingMode = roundingMode;
        if(polarTieDigits != 0 && !realIsZero(&tmp1)) {
          real_t above, below, units;
          realCopy(const_1, &units);
          units.exponent = tmp1.exponent + tmp1.digits - polarTieDigits + 2;        // 100 units of the last computed digit
          realAdd(&tmp1, &units, &above, &ctxtReal39);
          realSubtract(&tmp1, &units, &below, &ctxtReal39);
          roundingMode = (displayRoundingMode >= RM_UP ? RM_DOWN : RM_HALF_UP);
          roundToSignificantDigits(&above, &above, displayFormatDigits+1, &c);
          roundToSignificantDigits(&below, &below, displayFormatDigits+1, &c);
          if(!realCompareEqual(&above, &below)) {                                   // a rounding boundary is between the two
            polarNearTie = true;
          }
        }
        roundingMode = displayRoundingMode;
        roundToSignificantDigits(&tmp1, &tmp1, displayFormatDigits+1, &c); //  &ctxtReal75);
        roundingMode = savedRoundingMode;
      }
      realToReal34(&tmp1, &reduced);
      // printReal34ToConsole(&reduced, " ------- 002b >>>>>", " <<<<<\n");   //JM
      real34Reduce(&reduced, &reduced);
      // printReal34ToConsole(&reduced, " ------- 002c >>>>>", " <<<<<\n");   //JM
      real34ToString(&reduced, tmpString100);
      // printf("------- 003 displayFormatDigits=%u >>>>>%s\n",displayFormatDigits, tmpString100);
      int8_t ii=0;
      while(tmpString100[ii]!=0) {                       //skip all zeroes
        while(tmpString100[ii] == '0') {
          ii++;
        }                                                //counter at first non-'0' or at end
        if(tmpString100[ii] == 0) {                      //Stop at the terminator: the zero-skip above lands on it when the digits run out, and every scan below indexes from ii.
          break;
        }
        if(tmpString100[ii] == '.') {
        // printf("------- 004 >>>>%s|, %i\n",tmpString100, ii);

            ii++;                                        //move to first non-'.' and skip all zeroes
            while(tmpString100[ii] == '0') {
              ii++;
            }                                            //counter at first non-'0' or end, eg. 3.14159265358979E+15
            // printf("------- 004a >>>>%s|, %i, displayFormatDigits=%i\n",tmpString100, ii, displayFormatDigits);

            if(tmpString100[ii] != 0 && forceSigZeroes) {   //TRL0 clear keeps full precision for the FIX stage to round; only TRL0 set truncates here
              //Hold the sum in int and clamp it to the terminator: displayFormatDigits is not bounded by the digits present, and an int8_t sum of the two wraps negative.
              int stringLength = (int)strlen(tmpString100);
              int digitsEnd    = ii + displayFormatDigits + 1;   //2023-06-01 added 1 digit, giving FIX one extra digit for rounding. If it does not work properly, to do rounding here.
              ii = (int8_t)(digitsEnd > stringLength ? stringLength : digitsEnd);
              int8_t jj = ii;
              //round here

              while(tmpString100[jj] != 0 && tmpString100[jj] != 'E') {   //find E or first non-zero
                jj++;
              }
              if(tmpString100[jj] == 'E') {              //If E, then move over the exponent to have only the specified significant digts, eg. 3.141E+15
                while(tmpString100[jj] != 0) {
                  tmpString100[ii] = tmpString100[jj];
                  jj++;
                  ii++;
                }
                tmpString100[ii] = 0;
              }
            }
          // printf("------- 005 >>>>%s|\n",tmpString100);
          break;
        }
        else {
          ii++;
        }

      }

      stringToReal(tmpString100, &value, &ctxtReal39);
      // printRealToConsole(&value, " ------- 006 >>>>>", " <<<<<\n\n");   //JM
    }
    else {
      real34ToReal(real34, &value);
    }
  }
  else {
    real34ToReal(real34, &value);
  }
  //printRealToConsole(&value, " ------- 006 >>>>>", " <<<<<\n\n");   //JM

  if(checkHP && (displayFormat == DF_ALL ? displayHasNDigits >= 10 : displayFormat == DF_SF && displayFormatDigits >= 9)) {
    // HP35 profile, 10 digits or more shown in ALL or SIG: the value to 10 digits, a tie rounded away from zero; roundBcdAt takes this step in the other formats
    decContext c = ctxtReal39;
    c.digits = 10;
    c.round = DEC_ROUND_HALF_UP;
    realPlus(&value, &value, &c);
  }

  realToReal34(&value, &value34);
  if(displayFormat == DF_SF) {
    real34Reduce(&value34, &value34);  //JM NEW SIG 2023-03-18
  }
  if(real34IsNegative(real34)) {
    real34SetNegativeSign(&value34);
  }

  // Explode value34 into a digit-per-byte bcd[], MSD first
  char tmpString100[100];
  bcd = (uint8_t *)(tmpString100);
  memset(bcd, 0, MAX_DIGITS);

  sign = real34GetCoefficient(&value34, bcd + 1);
  exponent = real34GetExponent(&value34);

  // Calculate the number of significant digits
  for(digitPointer=1; digitPointer<=MAX_DIGITS-3; digitPointer++) {
    if(bcd[digitPointer] != 0) {
      break;
    }
  }

  if(digitPointer >= MAX_DIGITS-2) { // *real = 0.0
    firstDigit = 0;
    lastDigit  = 0;
    numDigits  = 1;
    exponent   = 0;
  }
  else {
    firstDigit = digitPointer;

    for(digitPointer=MAX_DIGITS-3; digitPointer>=1; digitPointer--) {
      if(bcd[digitPointer] == 0) {
        exponent++;
      }
      else {
        break;
      }
    }
    lastDigit = digitPointer;

    numDigits = lastDigit - firstDigit;
    exponent += numDigits++;
  }
/*
  if(limitExponent && abs(exponent) > exponentLimit) {
    if(exponent > exponentLimit) {
      if(real34IsPositive(&value34)) {
        realToReal34(const_plusInfinity, &value34);
      }
      else {
        realToReal34(const_minusInfinity, &value34);
      }
    }
    else if(exponent < -exponentLimit) {
      real34SetZero(&value34);

      bcd = (uint8_t *)(tmpString + 256 - MAX_DIGITS);
      memset(bcd, 0, MAX_DIGITS);

      sign = 0;
      exponent = 0;
      firstDigit = 0;
      lastDigit  = 0;
      numDigits  = 1;
      exponent   = 0;
    }
  }*/

  // printf("value34 (INT)=%i exponent=%i limitExponent=%i (exponentLimit=%i) (exponentHideLimit=%i) \n", real34ToUInt32(&value34),  exponent, limitExponent, exponentLimit, exponentHideLimit);

  // Clamp out-of-range exponents to signed infinity or near-zero
  if(limitExponent) {
    if(exponent > exponentLimit) {
      if(real34IsPositive(&value34)) {
        if(frontSpace) {
          strcpy(displayString, " " STD_LEFT_SINGLE_QUOTE STD_INFINITY STD_RIGHT_SINGLE_QUOTE);
        }
        else {
          strcpy(displayString, STD_LEFT_SINGLE_QUOTE STD_INFINITY STD_RIGHT_SINGLE_QUOTE);
        }
        if(updateDisplayValueX) {
          strcpy(displayValueX + strlen(displayValueX), "9e9999");
        }
      }
      else if(real34IsNegative(&value34)) {
        strcpy(displayString, "-" STD_LEFT_SINGLE_QUOTE STD_INFINITY STD_RIGHT_SINGLE_QUOTE);
        if(updateDisplayValueX) {
          strcpy(displayValueX + strlen(displayValueX), "-9e9999");
        }
      }
      return;
    }
    else if(exponent < -exponentLimit || (exponentHideLimit != 0 && exponent < -exponentHideLimit && currentMenu() != -MNU_XXFCNS)) {
      if(real34IsPositive(&value34)) {
        strcpy(displayString, STD_ALMOST_EQUAL "0");
        if(updateDisplayValueX) {
          strcpy(displayValueX + strlen(displayValueX), "0");
        }
      }
      else if(real34IsNegative(&value34)) {
        strcpy(displayString, STD_ALMOST_EQUAL "-0");
        if(updateDisplayValueX) {
          strcpy(displayValueX + strlen(displayValueX), "-0");
        }
      }
      return;
    }
  }

  // Infinity
  if(real34IsInfinite(&value34)) {
    if(real34IsNegative(&value34)) {
      strcpy(displayString, "-" STD_INFINITY);
      if(updateDisplayValueX) {
        strcpy(displayValueX + strlen(displayValueX), "-9e9999");
      }
    }
    else {
      strcpy(displayString, " " STD_INFINITY);
      if(updateDisplayValueX) {
        strcpy(displayValueX + strlen(displayValueX), "9e9999");
      }
    }
    return;
  }

  // NaN
  if(real34IsNaN(&value34)) {
    real34ToString(&value34, displayString);
    if(updateDisplayValueX) {
      real34ToString(&value34, displayValueX + strlen(displayValueX));
    }
    return;
  }

  // Reset output indices; displayValueX appends to any existing prefix
  charIndex = 0;
  valueIndex = (updateDisplayValueX ? strlen(displayValueX) : 0);
  valueStart = valueIndex;

  //////////////
  // ALL mode //
  //////////////
  if(displayFormat == DF_ALL) {
    // Number of digits to truncate
    digitsToTruncate = max(numDigits - displayHasNDigits, 0);
    numDigits -= digitsToTruncate;
    lastDigit -= digitsToTruncate;

    // Round the final 9s.
    if(bcd[lastDigit+1] == 9) {
      roundedAt = roundBcdAt(bcd, lastDigit, lastDigit + digitsToTruncate, sign);
      // Clearing the dropped digits to prevent the "Round the displayed number"
      // step to bump the same digit a second time.
      memset(bcd + lastDigit + 1, 0, digitsToTruncate);
      if(getSystemFlag(FLAG_SIGZEROS)) {  // TRL0 set: the zeros a round up leaves are shown digits
        if(roundedAt < firstDigit) {  // 9.9999 rounds to 10.000: one digit more on the left, one less on the right
          firstDigit--;
          lastDigit--;
          exponent++;
        }
      }
      else {
        numDigits -= lastDigit - roundedAt;
        lastDigit = roundedAt;

        // Case when 9.9999 rounds to 10.0000
        if(lastDigit < firstDigit) {
          firstDigit--;
          lastDigit = firstDigit;
          numDigits = 1;
          exponent++;
        }
      }
    }

    if(noFix || exponent >= displayHasNDigits ||
        exponent <= -displayHasNDigits ||
        (displayFormatDigits != 0 && exponent < -(int32_t)displayFormatDigits) ||
        (displayFormatDigits == 0 && exponent < numDigits - displayHasNDigits)) { // Display in SCI or ENG format
      digitsToDisplay = min(displayHasNDigits, numDigits - 1);
      digitToRound    = min(firstDigit + digitsToDisplay, lastDigit);
      ovrSCI = !getSystemFlag(FLAG_ENGOVR);
      ovrENG = getSystemFlag(FLAG_ENGOVR);
    }
    else { // display all digits without ten exponent factor
      // Round the displayed number
      roundedAt = roundBcdAt(bcd, lastDigit, lastDigit + digitsToTruncate, sign);
      if(getSystemFlag(FLAG_SIGZEROS)) {  // TRL0 set: the zeros a round up leaves are shown digits
        if(roundedAt < firstDigit) {  // 9.9999 rounds to 10.000: one digit more on the left, one less on the right
          firstDigit--;
          lastDigit--;
          exponent++;
        }
      }
      else {
        numDigits -= lastDigit - roundedAt;
        lastDigit = roundedAt;

        // Case when 9.9999 rounds to 10.0000
        if(lastDigit < firstDigit) {
          firstDigit--;
          lastDigit = firstDigit;
          numDigits = 1;
          exponent++;
        }
      }

      // Remove trailling zeros
      while(!(getSystemFlag(FLAG_SIGZEROS)) && numDigits > 1 && bcd[lastDigit] == 0) {
        lastDigit--;
        numDigits--;
      }

      // The sign
      if(sign) {
        displayString[charIndex++] = '-';
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '-';
        }
      }
      else {
        if(frontSpace) {
          displayString[charIndex++] = ' ';
        }
      }

      if(exponent < 0) { // negative exponent
        // first 0 and radix mark
        displayString[charIndex++] = '0';
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '0';
        }
        charIndex = appendRadixMark(displayString, charIndex);
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '.';
        }

        // Zeros before first significant digit
        for(digitCount=0, i=exponent+1; i<0; i++, digitCount--) {
          if(digitCount != 0 && !GROUPRIGHT_DISABLED && digitCount%(uint16_t)GROUPWIDTH_RIGHT == 0) {
            charIndex = appendSeparatorRight(displayString, charIndex);
          }
          displayString[charIndex++] = '0';
          if(updateDisplayValueX) {
            displayValueX[valueIndex++] = '0';
          }
        }

        // Significant digits
        for(digitPointer=firstDigit; digitPointer<firstDigit+min(displayHasNDigits - 1 - exponent, numDigits); digitPointer++, digitCount--) {
          if(digitCount != 0 && !GROUPRIGHT_DISABLED && digitCount%(uint16_t)GROUPWIDTH_RIGHT == 0) {
            charIndex = appendSeparatorRight(displayString, charIndex);
          }
          displayString[charIndex++] = '0' + bcd[digitPointer];
          if(updateDisplayValueX) {
            displayValueX[valueIndex++] = '0' + bcd[digitPointer];
          }
        }
      }
      else { // zero or positive exponent
        for(digitCount=exponent, digitPointer=firstDigit; digitPointer<=lastDigit + max(exponent - numDigits + 1, 0); digitPointer++, digitCount--) {

//vvGRP handling
          if(digitCount!=-1 && digitCount!=exponent && GROUPWIDTH_(digitCount)!=0
                            && IS_SEPARATOR_(digitCount)
                            && (GROUP1_OVFL(digitCount, exponent)==0 || bcd[digitPointer-1] >= GROUP1_OVFL(digitCount, exponent) + 1)   ) {
            //printf("GROUPWIDTH_=%2i digitCountNEW=%2i IS_SEPARATOR_=%2i \n",GROUPWIDTH_(digitCount), digitCountNEW(digitCount), IS_SEPARATOR_(digitCount) );
            xcopy(displayString + charIndex, SEPARATOR_(digitCount), 2);
//^^GRP handling

//          if(digitCount != -1 && digitCount != exponent && !GROUPLEFT_DISABLED && modulo(digitCount, (uint16_t)GROUPWIDTH_LEFT) == (uint16_t)GROUPWIDTH_LEFT - 1) {
  //          xcopy(displayString + charIndex, SEPARATOR_LEFT, 2);
            charIndex += 2;
          }

          // Significant digit or zero
          if(digitPointer <= lastDigit) {
            displayString[charIndex++] = '0' + bcd[digitPointer];
            if(updateDisplayValueX) {
              displayValueX[valueIndex++] = '0' + bcd[digitPointer];
            }
          }
          else {
            displayString[charIndex++] = '0';
            if(updateDisplayValueX) {
              displayValueX[valueIndex++] = '0';
            }
          }

          // Radix mark
          if(digitCount == 0) {
            charIndex = appendRadixMark(displayString, charIndex);
            if(updateDisplayValueX) {
              displayValueX[valueIndex++] = '.';
            }
          }
        }
      }

      displayString[charIndex] = 0;
      if(updateDisplayValueX) {
        displayValueX[valueIndex] = 0;
      }
      return;
    }
  }

  //////////////
  // FIX mode //
  //////////////
#undef SIG_VARIABLE_JUMP

  if((displayFormat == DF_FIX || displayFormat == DF_SF || flag2To10_baseunit_integer)) {                        //DF_UN starts here, to override displaying 2^10 values of between 1000 and 1024 as ENG notation
    if(noFix || exponent >= (checkHP ? 10+1 : displayHasNDigits) ||
         #if defined(SIG_VARIABLE_JUMP)
           exponent < -(int32_t)displayFormatDigits ||                                           //allow zero digits .00...1 to track n
         #else
           ((displayFormat == DF_SF) && (exponent < (getSystemFlag(FLAG_ENGOVR) ? -2 : -3))) ||  //in SIG & ENGOVR,  allow 1 zero digit .01 then jump, in SIG & !ENGOVR, allow 2 zero digits .001 then jump
           ((displayFormat != DF_SF) && (exponent < -(int32_t)(displayFormatDigits))) ||
         #endif //SIG_VARIABLE_JUMP
         ( displayFormat == DF_SF && exponent -(int32_t)displayFormatDigits < -(checkHP ? 10+1 : displayHasNDigits)) ||
         ( displayFormat == DF_SF && !checkHP && exponent -(int32_t)displayFormatDigits > GROUPWIDTH_LEFT1)
      ) { // Display in SCI or ENG format
      digitsToDisplay = min(displayFormatDigits, (checkHP ? 10+1 : displayHasNDigits) - 1);
      digitToRound    = min(firstDigit + digitsToDisplay, lastDigit);
      ovrSCI = !getSystemFlag(FLAG_ENGOVR);
      ovrENG = getSystemFlag(FLAG_ENGOVR);
    }
    else { // display fix number of digits without ten exponent factor
      // Number of digits to truncate

      uint8_t displayFormatDigits_Active;
      if(displayFormat == DF_SF) {
        displayFormatDigits_Active =  min(max(((int16_t)displayFormatDigits+1)-exponent-1, 0), 255); //Convert SIG to FIX.
      }
      else {
        displayFormatDigits_Active = displayFormatDigits;
      }
      //printf(">>>## displayFormatDigits_Active=%u displayFormatDigits=%u numDigits=%u exponent=%i\n", displayFormatDigits_Active, displayFormatDigits, numDigits, exponent);
      digitsToTruncate = max(numDigits - (int16_t)displayFormatDigits_Active - exponent - 1, 0);   //SIGFIGNEW hackpoint
      numDigits -= digitsToTruncate;
      lastDigit -= digitsToTruncate;

      // SIG zeroing path rounds at the sig boundary; every other case rounds at the units digit shown
      if(displayFormat == DF_SF && firstDigit + displayFormatDigits <= 34 && forceSigZeroes) {
        digitToRound = firstDigit + displayFormatDigits;
      }
      else {
        digitToRound = lastDigit;
      }
      //printf(">>> ###A numDigits:%d firstDigit:%d lastDigit:%d digitToRound:%d exponent:%d |", numDigits, firstDigit, lastDigit, digitToRound, exponent);
      //for(i=firstDigit; i<=lastDigit; i++) {
      //  printf("%c",48+bcd[i]);
      //}
      //printf("\n");

      // Round the displayed number
      roundedAt = roundBcdAt(bcd, digitToRound, lastDigit + digitsToTruncate, sign);
      if(displayFormat == DF_SF) {
        numDigits -= digitToRound - roundedAt;
      }
      digitToRound = roundedAt;

      if(displayFormat == DF_SF && forceSigZeroes) {
        lastDigit = digitToRound;
      }

      // Case when 9.9999 rounds to 10.0000
      if(digitToRound < firstDigit) {
        firstDigit--;
        lastDigit = firstDigit;
        numDigits = 1;
        if(displayFormat == DF_SF) {
          displayFormatDigits_Active--;
        }
        exponent++;
        if(displayFormat == DF_FIX && !checkHP && exponent >= displayHasNDigits) {  // the rounding took the integer part past its limit: the exponent form, as for any larger number
          digitsToTruncate = 0;                                           // the value is rounded already, and the dropped digits are not read again
          digitsToDisplay  = min(displayFormatDigits, displayHasNDigits - 1);
          digitToRound     = min(firstDigit + digitsToDisplay, lastDigit);
          ovrSCI = !getSystemFlag(FLAG_ENGOVR);
          ovrENG = getSystemFlag(FLAG_ENGOVR);
          goto fixCarriedPastLimit;
        }
      }

      if(displayFormat == DF_SF && !forceSigZeroes) {                     // no-zero: a kept decimal the rounding leaves as 0 is a trailing zero as well
        while(lastDigit > firstDigit && lastDigit > firstDigit + exponent && bcd[lastDigit] == 0) {
          lastDigit--;
        }
      }

      //JM SIGFIG - blank out non-sig digits to the right                 //JM SIGFIGNEW vv
      if(displayFormat == DF_SF && forceSigZeroes) {
        if((displayFormatDigits+1)-exponent-1 < 0) {
           for(digitCount = firstDigit + (displayFormatDigits+1); digitCount <= 34; digitCount++) {
            bcd[digitCount] = 0;
           }
        }
      }                                                                   //JM SIGFIG

      // The sign
      if(sign) {
        displayString[charIndex++] = '-';
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '-';
        }
      }
      else {
        if(frontSpace) {
          displayString[charIndex++] = ' ';
        }
      }

      if(exponent < 0) { // negative exponent
        // first 0 and radix mark
        displayString[charIndex++] = '0';
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '0';
        }
        charIndex = appendRadixMark(displayString, charIndex);
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '.';
        }
//WHY is THIS . and displayValueX
        // Zeros before first significant digit
        for(digitCount=0, i=exponent+1; i<0; i++, digitCount--) {
          if(digitCount!=0 && !GROUPRIGHT_DISABLED && digitCount%(uint16_t)GROUPWIDTH_RIGHT==0) {
            charIndex = appendSeparatorRight(displayString, charIndex);
          }
          displayString[charIndex++] = '0';
          if(updateDisplayValueX) {
            displayValueX[valueIndex++] = '0';
          }
        }

        // Significant digits
        for(digitPointer=firstDigit; digitPointer<=lastDigit; digitPointer++, digitCount--) {
          if(digitCount!=0 && !GROUPRIGHT_DISABLED && digitCount%(uint16_t)GROUPWIDTH_RIGHT==0) {
            charIndex = appendSeparatorRight(displayString, charIndex);
          }
          displayString[charIndex++] = '0' + bcd[digitPointer];
          if(updateDisplayValueX) {
            displayValueX[valueIndex++] = '0' + bcd[digitPointer];
          }
        }

        // Zeros after last significant digit
        int16_t zerosAfter = (int16_t)displayFormatDigits_Active+exponent+1-numDigits;
        if(displayFormat == DF_SF && !forceSigZeroes) {                                              // no-zero: emit no trailing fractional zeros
          zerosAfter = 0;
        }
        for(i=1; i<=zerosAfter; i++, digitCount--) {   //JM SIGFIGNEW hackpoint
          if(!GROUPRIGHT_DISABLED && digitCount%(uint16_t)GROUPWIDTH_RIGHT==0) {
            charIndex = appendSeparatorRight(displayString, charIndex);
          }
          displayString[charIndex++] = '0';
          if(updateDisplayValueX) {
            displayValueX[valueIndex++] = '0';
          }
        }
      }
      else { // zero or positive exponent
  //JM SIGFIGNEW hackpoint
        int16_t fixLoopEnd = firstDigit + exponent + (int16_t)displayFormatDigits_Active;
        if(displayFormat == DF_SF && !forceSigZeroes) {                                            // no-zero: stop at the last significant digit, never before the integer part (radix still emitted)
          fixLoopEnd = min(fixLoopEnd, max(lastDigit, firstDigit + exponent));
        }
        for(digitCount=exponent, digitPointer=firstDigit; digitPointer<=fixLoopEnd; digitPointer++, digitCount--) { // This line is for FIX n displaying more than 16 digits. e.g. in FIX 15: 123 456.789 123 456 789 123
        //for(digitCount=exponent, digitPointer=firstDigit; digitPointer<=firstDigit + min(exponent + (int16_t)displayFormatDigits, 15); digitPointer++, digitCount--) { // This line is for fixed number of displayed digits, e.g. in FIX 15: 123 456.789 123 456 8

//vvGRP handling
          //printf(">>>> digitCount=(%2i)digitPointer=(%2i) bcd[digitPointer]=%2u GROUP1_OVFL=%2i GROUPWIDTH_LEFT1=%2u: %i ?? %i :",digitCount, digitPointer, bcd[digitPointer], GROUP1_OVFL(digitCount, exponent), GROUPWIDTH_LEFT1, bcd[digitPointer-1] , GROUP1_OVFL(digitCount, exponent) + 1);
          if(digitCount!=-1 && digitCount!=exponent && GROUPWIDTH_(digitCount)!=0
                            && IS_SEPARATOR_(digitCount)
                            && (GROUP1_OVFL(digitCount, exponent)==0 || bcd[digitPointer-1] >= GROUP1_OVFL(digitCount, exponent) + 1)   ) {
            //printf("GROUPWIDTH_=%2i digitCountNEW=%2i IS_SEPARATOR_=%2i \n",GROUPWIDTH_(digitCount), digitCountNEW(digitCount), IS_SEPARATOR_(digitCount) );
            xcopy(displayString + charIndex, SEPARATOR_(digitCount), 2);
//^^GRP handling

            charIndex += 2;
          }
          //else printf("\n");


          // Significant digit or zero
          if(digitPointer <= lastDigit) {
            displayString[charIndex++] = '0' + bcd[digitPointer];
            if(updateDisplayValueX) {
              displayValueX[valueIndex++] = '0' + bcd[digitPointer];
            }
          }
          else {
            displayString[charIndex++] = '0';
            if(updateDisplayValueX) {
              displayValueX[valueIndex++] = '0';
            }
          }

          // Radix mark
          if(digitCount == 0) {
            charIndex = appendRadixMark(displayString, charIndex);
            if(updateDisplayValueX) {
              displayValueX[valueIndex++] = '.';
            }
          }
        }
      }

      displayString[charIndex] = 0;
      if(updateDisplayValueX) {
        displayValueX[valueIndex] = 0;
      }
      return;
    }
  }

fixCarriedPastLimit:
  //////////////
  // SCI mode //
  //////////////
  if(ovrSCI || displayFormat == DF_SCI) {
    if(!ovrSCI) {
      digitsToDisplay = displayFormatDigits;
      digitToRound    = min(firstDigit + (int16_t)displayFormatDigits, lastDigit);
    }
    emitSciDigits(bcd, firstDigit, lastDigit + digitsToTruncate, numDigits, exponent, sign, digitToRound, digitsToDisplay, frontSpace, ((displayFormat == DF_SF && !forceSigZeroes) || (displayFormat == DF_ALL && !(getSystemFlag(FLAG_SIGZEROS)))) ? STRIP_TRAILING_ZEROS : KEEP_TRAILING_ZEROS, displayString, displayValueX, updateDisplayValueX);
    return;
  }

  //////////////
  // ENG mode //
  //////////////
  if(ovrENG || displayFormat == DF_ENG || displayFormat == DF_UN) {
    // Round the displayed number
    if(!ovrENG) {
      digitsToDisplay = displayFormatDigits;
      digitToRound    = min(firstDigit + digitsToDisplay, lastDigit);
    }
    if(engFixedActive) {                                         // the fixed view keeps the integer digits at the forced exponent and rounds the fraction to the format, so the value shows at the display precision and no leading digit is fabricated
      int32_t fixedIntDigits = exponent - engFixedExp + 1;
      int32_t keep = max(fixedIntDigits, (int32_t)displayFormatDigits + 1);   // round to the format precision, displayFormatDigits+1 significant figures, keeping more only where the forced exponent's integer part needs them
      digitsToDisplay = keep;
      digitToRound    = min(firstDigit + keep - 1, lastDigit);
    }

    roundedAt = roundBcdAt(bcd, digitToRound, lastDigit + digitsToTruncate, sign);

    // Ensure rounding before the radix mark for DSP 0 & DSP 1
    bcd[digitToRound + 1] = 0;
    bcd[digitToRound + 2] = 0;

    numDigits -= digitToRound - roundedAt;
    digitToRound = roundedAt;

    if(engFixedActive) {
      lastDigit = digitToRound;                                  // the fixed view rounded to the display digits, so the loop stops at the rounded digit, not the full precision; the narrow line fits and the fixed view is kept
    }

    // Case when 9.9999 rounds to 10.0000
    if(digitToRound < firstDigit) {
      firstDigit--;
      numDigits = 1;
      exponent++;
    }

    // SIG no-zero, and ALL without (getSystemFlag(FLAG_SIGZEROS)): clamp to the significant digits (ignore noise past numDigits), then drop trailing zeros left by the value or by rounding
    if((displayFormat == DF_SF && !forceSigZeroes) || (displayFormat == DF_ALL && !(getSystemFlag(FLAG_SIGZEROS)))) {
      if(digitsToDisplay > numDigits - 1) {
        digitsToDisplay = numDigits - 1;
      }
      while(digitsToDisplay > 0 && bcd[firstDigit + digitsToDisplay] == 0) {
        digitsToDisplay--;
      }
    }

    // The sign
    if(sign) {
      displayString[charIndex++] = '-';
      if(updateDisplayValueX) {
        displayValueX[valueIndex++] = '-';
      }
    }
    else {
      if(frontSpace){
        displayString[charIndex++] = ' ';
      }
    }

    // Digits before radix mark
    if(engFixedActive) {                                      // fixed exponent: render the value at engFixedExp; the key handler already blocked a step too wide to fit the line
      int32_t shownExp  = engFixedExp;
      int32_t intDigits = exponent - engFixedExp + 1;         // digits left of the radix in value divided by ten to engFixedExp
      int32_t pos       = firstDigit;
      int32_t d, f;
      char    ch;
      if(intDigits >= 1) {
        for(d = 0; d < intDigits; d++, pos++) {
          if(d != 0 && !GROUPLEFT_DISABLED && GROUPWIDTH_LEFT != 0 && ((intDigits - d) % GROUPWIDTH_LEFT) == 0) {
            charIndex = appendSeparatorLeft(displayString, charIndex);
          }
          ch = (pos <= lastDigit) ? (char)('0' + bcd[pos]) : '0';
          displayString[charIndex++] = ch;
          if(updateDisplayValueX) {
            displayValueX[valueIndex++] = ch;
          }
        }
      }
      else {
        displayString[charIndex++] = '0';
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '0';
        }
      }
      charIndex = appendRadixMark(displayString, charIndex);
      if(updateDisplayValueX) {
        displayValueX[valueIndex++] = '.';
      }
      for(f = 0; f < -intDigits; f++) {                       // leading zeros when the value is below one, grouped with the fraction
        if(f != 0 && !GROUPRIGHT_DISABLED && GROUPWIDTH_RIGHT != 0 && (f % GROUPWIDTH_RIGHT) == 0) {
          charIndex = appendSeparatorRight(displayString, charIndex);
        }
        displayString[charIndex++] = '0';
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '0';
        }
      }
      for(; pos <= lastDigit; pos++, f++) {                   // the significant digits as the fraction, grouping continuing from the leading zeros
        if(f != 0 && !GROUPRIGHT_DISABLED && GROUPWIDTH_RIGHT != 0 && (f % GROUPWIDTH_RIGHT) == 0) {
          charIndex = appendSeparatorRight(displayString, charIndex);
        }
        ch = (char)('0' + bcd[pos]);
        displayString[charIndex++] = ch;
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = ch;
        }
      }
      displayString[charIndex] = 0;
      if(updateDisplayValueX) {
        displayValueX[valueIndex] = 0;
      }
      if(shownExp != 0) {
        if(displayFormat == DF_UN) {
          exponentToUnitDisplayString(shownExp, flag2To10, displayString + charIndex, updateDisplayValueX ? displayValueX + valueIndex : NULL, false);   // UNIT shows the SI prefix for the fixed exponent
          if(updateDisplayValueX && flag2To10) {
            binaryPrefixToDisplayValue(displayValueX + valueStart, shownExp);
          }
        }
        else {
          exponentToDisplayString(shownExp, displayString + charIndex, updateDisplayValueX ? displayValueX + valueIndex : NULL, false);                  // ENG shows the power of ten
        }
      }
      return;
    }
    else {
      displayString[charIndex++] = '0' + bcd[firstDigit];
      if(updateDisplayValueX) {
        displayValueX[valueIndex++] = '0' + bcd[firstDigit];
      }
      firstDigit++;
      numDigits--;
      digitsToDisplay--;
      while(modulo(exponent, 3) != 0) {
        exponent--;
        displayString[charIndex++] = '0' + bcd[firstDigit];
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '0' + bcd[firstDigit];
        }
        firstDigit++;
        numDigits--;
        digitsToDisplay--;
      }
    }

//The digits are not in groups of three, as the underlying ENG display needs no more than 3 digits left of the radix.
//Therefore 1024^ & UN scheme is limited to 1024^5 --> ^6, if larger numbers are required, separators must be added here.

    if(flag2To10 && displayFormat == DF_UN) {
      while(exponent != exponentUNlimit * 3) {
        //printf("%i \n",exponent);
        if(exponent > exponentUNlimit * 3) {
          exponent--;
        }
        else if(exponent < exponentUNlimit * 3) {
          exponent++;
        }
        displayString[charIndex++] = '0' + bcd[firstDigit];
        if(updateDisplayValueX) {
          displayValueX[valueIndex++] = '0' + bcd[firstDigit];
        }
        firstDigit++;
        numDigits--;
        digitsToDisplay--;
      }
    }


    // Radix Mark
    charIndex = appendRadixMark(displayString, charIndex);
    if(updateDisplayValueX) {
      displayValueX[valueIndex++] = '.';
    }

    // Digits after radix mark
    for(digitCount=-1, digitPointer=firstDigit; digitPointer<firstDigit+min(numDigits, digitsToDisplay+1); digitPointer++, digitCount--) {
      if(!firstDigitAfterPeriod && !GROUPRIGHT_DISABLED && modulo(digitCount, (uint16_t)GROUPWIDTH_RIGHT) == (uint16_t)GROUPWIDTH_RIGHT - 1) {
        charIndex = appendSeparatorRight(displayString, charIndex);
      }
      else {
        firstDigitAfterPeriod = false;
      }

      displayString[charIndex++] = '0' + bcd[digitPointer];
      if(updateDisplayValueX) {
        displayValueX[valueIndex++] = '0' + bcd[digitPointer];
      }
    }

    // The ending zeros
    for(digitPointer=0; digitPointer<=digitsToDisplay-max(0, numDigits); digitPointer++, digitCount--) {
      if(!firstDigitAfterPeriod && !GROUPRIGHT_DISABLED && modulo(digitCount, (uint16_t)GROUPWIDTH_RIGHT) == (uint16_t)GROUPWIDTH_RIGHT - 1) {
        charIndex = appendSeparatorRight(displayString, charIndex);
      }
      else {
        firstDigitAfterPeriod = false;
      }

      displayString[charIndex++] = '0';
      if(updateDisplayValueX) {
        displayValueX[valueIndex++] = '0';
      }
    }

    displayString[charIndex] = 0;
    if(updateDisplayValueX) {
      displayValueX[valueIndex] = 0;
    }

    if(exponent != 0) {
      if(displayFormat != DF_UN) {                                                        //JM UNIT
        if(updateDisplayValueX) {    //DF_ENG
          exponentToDisplayString(exponent, displayString + charIndex, displayValueX + valueIndex, false);
        }
        else {
          exponentToDisplayString(exponent, displayString + charIndex, NULL,                       false);
        }
      }                                                                                 //JM UNIT
      else {  //DF_UN                                                                   //JM UNIT
        exponentToUnitDisplayString(exponent, flag2To10, displayString + charIndex, updateDisplayValueX ? displayValueX + valueIndex : NULL, false);          //JM UNIT
        if(updateDisplayValueX && flag2To10) {
          binaryPrefixToDisplayValue(displayValueX + valueStart, exponent);
        }
      }                                                                                 //JM UNIT
    }

  }
}


void complex34ToDisplayString(const complex34_t *complex34, char *displayString, const font_t *font, int16_t maxWidth, int16_t displayHasNDigits, bool_t limitExponent, bool_t frontSpace, irfracOption_t limitIrfrac, const uint16_t tagAngle, const bool_t tagPolar, const int16_t expStep) {
  rectToPolarCache_t cache = { .valid = false };
  irfracMiss_t miss[2] = {{ .valid = false }, { .valid = false }};
  uint8_t savedDisplayFormatDigits = displayFormatDigits;
  uint8_t saveddisplayFormat       = displayFormat;

  if(expStep != EXP_STEP_OFF) {                                  // the fixed view ignores the global format: ENG, or UNIT when the global is UNIT, at m digits
    displayFormatDigits = (displayFormat == DF_ALL) ? 6 : max(displayFormatDigits, 4);   // m from the global setting: ALL gives 6, the rest max(n,4)
    displayFormat       = (displayFormat == DF_UN) ? DF_UN : DF_ENG;
  }

  int16_t digitWidth = stringWidth("0", font, false, false);

  if(updateDisplayValueX) {
    displayValueX[0] = 0;
  }

  complex34ToDisplayString2(complex34, displayString, displayHasNDigits, limitExponent, frontSpace, tagAngle, tagPolar, expStep, limitIrfrac, &cache, miss);
  bool noFix = false;
  // bool overflown = false;
  int16_t overflow = stringWidth(displayString, font, true, true) - maxWidth;
  while(overflow > 0) {
    // overflown = true;
    int16_t overflowDigits = max(overflow / digitWidth / 4, 1);

    //complex34ToDisplayString2(complex34, displayString, displayHasNDigits, limitExponent, frontSpace, tagAngle, tagPolar);
    //printf("#### Xw=%i displayHasNDigits=%u  displayFormatDigits=%u str:%s\n", stringWidth(displayString, font, true, true), displayHasNDigits, displayFormatDigits, displayString);

    if(displayHasNDigits == 2) {
      break;
    }

    if(displayFormat == DF_ALL) {
      displayHasNDigits = max(displayHasNDigits - overflowDigits, 2);
    }
    else {
      if(displayFormat == DF_FIX) {
        if(displayFormatDigits == 0 || noFix) {
          noFix = true;
          displayHasNDigits = max(displayHasNDigits - overflowDigits, 2);
          displayFormatDigits = min(displayHasNDigits - 1, savedDisplayFormatDigits);
        }
        else {
          displayFormatDigits = max(displayFormatDigits - overflowDigits, 0);
        }
      }
      else {
        if(expStep != EXP_STEP_OFF) {                                   // the fixed view reduces m toward zero to fit; a step too wide even at zero is refused by the key handler, so the view is never dropped to DF_ALL
          displayFormatDigits = max(displayFormatDigits - overflowDigits, 0);
          if(displayFormatDigits == 0) {
            break;
          }
        }
        else {
          displayFormatDigits = max(displayFormatDigits - overflowDigits, 3);
          if(displayFormatDigits == 3) {
            displayFormat = DF_ALL;
          }
        }
      }
    }

    if(updateDisplayValueX) {
      displayValueX[0] = 0;
    }

    complex34ToDisplayString2(complex34, displayString, displayHasNDigits, limitExponent, frontSpace, tagAngle, tagPolar, expStep, limitIrfrac, &cache, miss);
    overflow = stringWidth(displayString, font, true, true) - maxWidth;
  }
  // if(overflown && overflow < -3 * digitWidth) {
  //   printf("oops: %d\n", overflow);
  // }

  displayFormatDigits = savedDisplayFormatDigits;
  displayFormat       = saveddisplayFormat;
}


void strPrepend(char*dest, char*prefix) {
  int16_t ii =stringByteLength(prefix);
  if(ii == 0 || ii > 20) {                  //refuse to work with abnormal prefix lengths
    return;
  }
  while(ii > 0) {
    strcat(dest, " ");
    ii--;
  }
  int16_t jj = stringByteLength(dest)-1;
  ii =stringByteLength(prefix);
  while(jj-ii >= 0) {
    dest[jj] = dest[jj-ii];
    jj--;
  }
  ii--;
  while(ii >= 0) {
  dest[ii] = prefix[ii];
  ii--;
  }
}



#if defined(PC_BUILD_TELLTALE)
  static void printTempDisplayString(char *displayString, char *displayString2) {
  printf("Real:");
  int gg = 0;
  while(gg<10){
    if((uint8_t)(displayString[gg] == 0)) {
      break;
    }
    printf("§%s§%c %u\n", displayString, (uint8_t)(displayString[gg]), (uint8_t)(displayString[gg]));
    gg++;
  }
  printf("\nImag:");
   gg = 0;
  while(gg<10){
    if((uint8_t)(displayString2[gg] == 0)) {
      break;
    }
    printf("§%s§%c %u\n", displayString2, (uint8_t)(displayString2[gg]), (uint8_t)(displayString2[gg]));
    gg++;
  }
  printf("\n");
  }
#endif //PC_BUILD_TELLTALE

// The IRFRAC search depends on the value alone, not on the digits shown: a repeated value without a match is formatted as a decimal directly.
static irfracOption_t irfracLimitAfterMiss(const irfracMiss_t *miss, const real34_t *value, irfracOption_t limitIrfrac) {
  return (miss->valid && memcmp(&miss->value, value, sizeof(real34_t)) == 0) ? NOIRFRAC : limitIrfrac;
}


static void irfracNoteMiss(irfracMiss_t *miss, const real34_t *value, irfracOption_t limitIrfrac) {
  miss->valid = (limitIrfrac != NOIRFRAC && !irfracFound);
  real34Copy(value, &miss->value);
}


/********************************************//**
 * \brief Rounds a polar magnitude or angle computed at 39 digits to POLAR_DISPLAY_KEPT_DIGITS, by RM
 *
 * \param[in,out] value real_t* The magnitude or the angle
 * \return void
 ***********************************************/
void polarRound(real_t *value) {
  realContext_t c = ctxtReal39;

  if(!realIsZero(value)) {  // realPlus clears the sign of -0
    c.digits = POLAR_DISPLAY_KEPT_DIGITS;
    c.round = ctxtReal34.round;  // RM, the mode of a result written into a register
    realPlus(value, value, &c);
  }
}


static void complex34ToDisplayString2(const complex34_t *complex34, char *displayString, int16_t displayHasNDigits, bool_t limitExponent, bool_t frontSpace, const uint16_t tagAngle, const bool_t tagPolar, const int16_t expStep, irfracOption_t limitIrfrac, rectToPolarCache_t *cache, irfracMiss_t *miss) {
  int16_t imagOffset = 100;
  real34_t real34, imag34, absimag34;
  cplx_t z;
  bool_t polarAt39 = POLAR_DISPLAY_AT_39 || (cache->valid && cache->digits == 39);  // the width reduction lowers displayFormatDigits; a value computed at 39 digits is not computed again at fewer
  size_t valueXLength = strlen(displayValueX);

polarFormat:
  if(tagPolar) { // polar mode
    real34ToReal(VARIABLE_REAL34_DATA(complex34), &z.Real);
    real34ToReal(VARIABLE_IMAG34_DATA(complex34), &z.Imag);

    decContext c = ctxtReal39;
    // Compute the polar form at a fixed display precision (POLAR_DISPLAY_COMPUTE_DIGITS),
    // not at a precision scaled by the operands' exponent: hypot and atan2 are
    // well conditioned, so this reproduces the display exactly for all magnitudes
    // (MR !1615; gated by polar_display_cov) while the repeated-input calls hit
    // the trig cache. SHOW keeps its full 39 digits.
    c.digits = min(displayHasNDigits + 2, (SHOWMODE ? 39 : POLAR_DISPLAY_COMPUTE_DIGITS));
    if(polarAt39) {
      c.digits = 39;
    }
    polarTieStart(c.digits);  // a value near a rounding boundary is computed again at 39 digits
    realRectangularToPolarCached(&z, &z.Mag, &z.Arg, &c, cache);             // imagIc in radian
    // convertAngleFromTo runs at the same c.digits; radian->grad (x 200/pi) is
    // the worst case for the conversion and stays inside that precision.
    convertAngleFromTo(&z.Arg, amRadian, tagAngle == amNone ? currentAngularMode : tagAngle, &c);

    if(c.digits == 39 && !SHOWMODE) {
      polarRound(&z.Mag);
      polarRound(&z.Arg);
    }
    realToReal34(&z.Mag, &real34);
    realToReal34(&z.Arg, &imag34);
  }
  else { // rectangular mode
    real34Copy(VARIABLE_REAL34_DATA(complex34), &real34);
    real34Copy(VARIABLE_IMAG34_DATA(complex34), &imag34);
  }

  // expFixed on a complex: the real and imaginary parts (rectangular), or the magnitude (polar), show at the one fixed exponent; the polar angle is never scaled, so it is exempt
  bool_t cplxExpOn = (expStep != -8);
  if(cplxExpOn) {
    engFixedExp = (int32_t)expStep * 3;
  }
  engFixedActive = cplxExpOn && !real34IsSpecial(&real34) && !real34IsZero(&real34);
  real34ToDisplayString2(&real34, displayString, displayHasNDigits, limitExponent, false, frontSpace, isComplex, irfracLimitAfterMiss(&miss[0], &real34, limitIrfrac));
  irfracNoteMiss(&miss[0], &real34, limitIrfrac);
  engFixedActive = false;
  if(updateDisplayValueX) {
    if(tagPolar) {
      strcat(displayValueX, "j");
    }
    else {
      strcat(displayValueX, "i");
    }
  }

  const bool_t savedUpdateDisplayValueX = updateDisplayValueX;
  updateDisplayValueX = updateDisplayValueX && !tagPolar;              // the polar angle is written into displayValueX by angle34ToDisplayString2 below
  engFixedActive = cplxExpOn && !tagPolar && !real34IsSpecial(&imag34) && !real34IsZero(&imag34);   // the imaginary part is fixed in rectangular; the polar angle is exempt
  real34ToDisplayString2(&imag34, displayString + imagOffset, displayHasNDigits, limitExponent, false, !FRONTSPACE, isComplex, irfracLimitAfterMiss(&miss[1], &imag34, limitIrfrac));
  irfracNoteMiss(&miss[1], &imag34, limitIrfrac);
  engFixedActive = false;
  updateDisplayValueX = savedUpdateDisplayValueX;

  #if defined(PC_BUILD_TELLTALE)
    printTempDisplayString(displayString, displayString + imagOffset);
    printStringToConsole(displayString, "Real$$$: ", "\n");
  #endif //PC_BUILD_TELLTALE


  if(!real34IsZero(&real34) && strncmp(displayString + imagOffset, STD_ALMOST_EQUAL, 2) == 0) { //if real is not zero, and almost equal char in front of IM part, transfer it to the Left (Real) side
    displayString[imagOffset] = STD_NOCHAR;    //0x01 is the new 'no char' character
    displayString[imagOffset + 1] = STD_NOCHAR;  //0x01 is the new 'no char' character
    if(strncmp(displayString, STD_ALMOST_EQUAL, 2) != 0) {
      strPrepend(displayString, STD_ALMOST_EQUAL);
    }
  }

  #if defined(PC_BUILD_TELLTALE)
    printTempDisplayString(displayString, displayString + imagOffset);
    printStringToConsole(displayString, "Imag$$$: ", "\n");
  #endif //PC_BUILD_TELLTALE


  if(tagPolar) { // polar mode
    strcat(displayString, STD_SPACE_4_PER_EM STD_MEASURED_ANGLE STD_SPACE_4_PER_EM);
    uint16_t kk = stringByteLength(displayString);
    angle34ToDisplayString2(&imag34, tagAngle == amNone ? currentAngularMode : tagAngle, displayString + kk, displayHasNDigits, limitExponent, false, irfracLimitAfterMiss(&miss[1], &imag34, limitIrfrac));
    if(strncmp(displayString + kk, STD_ALMOST_EQUAL, 2) == 0) {          //if almost equal char in front of IM part, transfer it to the Left (Real) side
      displayString[kk] = STD_NOCHAR;    //0x01 is the new 'no char' character
      displayString[kk+1] = STD_NOCHAR;  //0x01 is the new 'no char' character
    }
    if(polarTieEnd()) {
      polarAt39 = true;
      displayValueX[valueXLength] = 0;  // the first formatting appended to displayValueX
      goto polarFormat;
    }
  }
  else { // rectangular mode
    if(strncmp(displayString + stringByteLength(displayString) - 2, STD_SPACE_HAIR, 2) != 0) {
      strcat(displayString, STD_SPACE_HAIR);
    }

    if(real34IsZero(&real34) &&                                     // This section handles and shortend 0+i.n to i.n, if real part = 0
       !(real34IsNegative(&real34)) &&                              //   except when any Re is -0, i.e. -0 + i
       !(real34IsZero(&imag34))                                     //   except when Im = 0, i.e. for 0 + 0.i or 0 -0.i
       ) {
      #if defined(PC_BUILD_TELLTALE)
        char tmp_a[100];
        char tmp_b[100];
        stringToASCII(displayString + imagOffset, tmp_a);
        stringToASCII(displayString, tmp_b);
        printf("AA10 %i Real is zero: §%s§%s§\n", imagOffset + stringByteLength(displayString + imagOffset) - 1, tmp_b, tmp_a);
      #endif //PC_BUILD_TELLTALE
      displayString[0]=0;                 // force a zero real not to display the real part
    }
    else {                                // JM normal full display of the full imag part, + and - shown
      int ii = imagOffset;
      bool_t imagNegative = false;
      //determine if second term is negative
      while(ii < imagOffset + min(4, stringByteLength(displayString + imagOffset))) {    //scan first 4 chars, covering two glyphs

        #if defined(PC_BUILD_TELLTALE)
          char tmp_a[100];
          char tmp_b[100];
          stringToASCII(displayString + imagOffset, tmp_a);
          stringToASCII(displayString, tmp_b);
          printf("AA1: %i/%i Real is non-zero: §%s§%s§ %c § %i §\n", ii, imagOffset + stringByteLength(displayString + imagOffset) - 1, tmp_b, tmp_a, (uint8_t)(displayString[ii]), (uint8_t)(displayString[ii]));
        #endif //PC_BUILD_TELLTALE

        if((displayString[ii] >= '0' && displayString[ii] <= '9')) { // if digit is reached, it is not negative
          break;
        }
        if(displayString[ii]=='-') {
          displayString[ii] = STD_NOCHAR; // blank no space char in beginning of imag
          strcat(displayString, "-");     // add the - to trail the real value
          imagNegative = true;
          break;
        }
        ii = imagOffset + stringNextGlyph(displayString + imagOffset, ii - imagOffset);
      }

      if(!imagNegative) {               //there is no '-', then add a '+' trailing real
        strcat(displayString, "+");
      }
    }

    if(getSystemFlag(FLAG_CPXMULT)) {                  // i x 1.0
      strcat(displayString, COMPLEX_UNIT);
      real34CopyAbs(&imag34, &absimag34);
//      if(!real34CompareEqual(&absimag34, const34_1)) {     //JM force a |imag|=1 not to display. Maybe make it part of IRFRAC.
        strcat(displayString, PRODUCT_SIGN);
        xcopy(strchr(displayString, '\0'), displayString + imagOffset, strlen(displayString + imagOffset) + 1);
//      }
    }

    if(!getSystemFlag(FLAG_CPXMULT)) {                   // 1.0 i
      real34CopyAbs(&imag34, &absimag34);
//      if(!real34CompareEqual(&absimag34, const34_1)) {     //JM force a |imag|=1 not to display.  Maybe make it part of IRFRAC.
        xcopy(strchr(displayString, '\0'), displayString + imagOffset, strlen(displayString + imagOffset) + 1);
//      }
      strcat(displayString, STD_SPACE_HAIR);
      strcat(displayString, STD_SPACE_HAIR);
      strcat(displayString, COMPLEX_UNIT);
    }
  }
}


void _numerator(uint64_t numer, char *displayString, int16_t *endingZero) {
  // Numerator
  int16_t  u, insertAt, gap;
  insertAt = *endingZero;
  gap = -1;
  do {
    gap++;
    if(gap == GROUPWIDTH_LEFT) {
      gap = 0;
      (*endingZero)++;
      xcopy(displayString + insertAt + 2, displayString + insertAt, (*endingZero)++ - insertAt);
      displayString[insertAt]     = SEPARATOR_FRAC[0];
      displayString[insertAt + 1] = SEPARATOR_FRAC[1];
    }

    u = numer % 10;
    numer /= 10;
    (*endingZero)++;
    xcopy(displayString + insertAt + 2, displayString + insertAt, (*endingZero)++ - insertAt);

    displayString[insertAt]     = STD_SUP_0[0];
    displayString[insertAt + 1] = STD_SUP_0[1];
    displayString[insertAt + 1] += u;
  } while(numer != 0);
}


void _denominator(uint64_t denom, char *displayString, int16_t *endingZero) {
  // Denominator
  int16_t  u, insertAt, gap;
  insertAt = *endingZero;
  gap = -1;
  do {
    gap++;
    if(gap == GROUPWIDTH_LEFT) {
      gap = 0;
      (*endingZero)++;
      xcopy(displayString + insertAt + 2, displayString + insertAt, (*endingZero)++ - insertAt);
      displayString[insertAt]     = SEPARATOR_FRAC[0];
      displayString[insertAt + 1] = SEPARATOR_FRAC[1];
    }

    u = denom % 10;
    denom /= 10;
    (*endingZero)++;
    xcopy(displayString + insertAt + 2, displayString + insertAt, (*endingZero)++ - insertAt);
    displayString[insertAt]     = STD_SUB_0[0];
    displayString[insertAt + 1] = STD_SUB_0[1];
    displayString[insertAt + 1] += u;
  } while(denom != 0);
}



/********************************************//**
 * \brief formats a fraction
 *
 * \param regist calcRegister_t
 * \param displayString char*
 * \return void
 ***********************************************/
void fractionToDisplayString(calcRegister_t regist, char *displayString) {
  int16_t  sign, lessEqualGreater;
  uint64_t intPart, numer, denom;
  int16_t  u, insertAt, endingZero, gap;

  //printf("regist = "); printRegisterToConsole(regist); printf("\n");
  bool_t prependFraction = fraction(regist, &sign, &intPart, &numer, &denom, &lessEqualGreater);

  //printf("result of fraction(...) = %c%" PRIu64 " %" PRIu64 "/%" PRIu64 "\n", sign==-1 ? '-' : ' ', intPart, numer, denom);
  //printf("  prependFraction=%u fractionDigits=%u\n",prependFraction, fractionDigits);


  // Comparison sign
  if(getSystemFlag(FLAG_FRCSRN)) {
    if(lessEqualGreater == -1) {
      sprintf(displayString, "%c" STD_SPACE_PUNCTUATION ">" STD_SPACE_PUNCTUATION, "xyzt"[regist - REGISTER_X]);
    }
    else if(lessEqualGreater ==  0) {
      sprintf(displayString, "%c" STD_SPACE_PUNCTUATION "=" STD_SPACE_PUNCTUATION, "xyzt"[regist - REGISTER_X]);
    }
    else if(lessEqualGreater ==  1) {
      sprintf(displayString, "%c" STD_SPACE_PUNCTUATION "<" STD_SPACE_PUNCTUATION, "xyzt"[regist - REGISTER_X]);
    }
    else {
      strcpy(displayString, "?" STD_SPACE_PUNCTUATION);
      sprintf(errorMessage, commonBugScreenMessages[bugMsgValueFor], "fractionToDisplayString", lessEqualGreater, "lessEqualGreater");
      displayBugScreen(errorMessage);
    }
  }
  else if(prependFraction) {
    if(lessEqualGreater == -1) {
      sprintf(displayString, ">" STD_SPACE_PUNCTUATION);
    }
    else if(lessEqualGreater ==  0) {
      displayString[0] = 0;
    }
    else if(lessEqualGreater ==  1) {
      sprintf(displayString, "<" STD_SPACE_PUNCTUATION);
    }
    else {
      strcpy(displayString, "?" STD_SPACE_PUNCTUATION);
      sprintf(errorMessage, commonBugScreenMessages[bugMsgValueFor], "fractionToDisplayString", lessEqualGreater, "lessEqualGreater");
      displayBugScreen(errorMessage);
    }
  }
  else {
    displayString[0] = 0;
  }


  endingZero = strlen(displayString);

  if(getSystemFlag(FLAG_PROPFR) && intPart != 0) { // a b/c
    if(updateDisplayValueX) {
      sprintf(displayValueX, "%s%" PRIu32 " %" PRIu32 "/%" PRIu32, (sign == -1 ? "-" : ""), (uint32_t)intPart, (uint32_t)numer, (uint32_t)denom);
    }

    if(sign == -1) {
      strcat(displayString, "-");
      endingZero++;
    }

    // Integer part
    insertAt = endingZero;
    gap = -1;
    do {
      gap++;
      if(gap == GROUPWIDTH_LEFT) {
        gap = 0;
        endingZero++;
        xcopy(displayString + insertAt + 2, displayString + insertAt, endingZero++ - insertAt);
        displayString[insertAt]     = SEPARATOR_LEFT[0];
        displayString[insertAt + 1] = SEPARATOR_LEFT[1];
      }

      u = intPart % 10;
      intPart /= 10;
      endingZero++;
      xcopy(displayString + insertAt + 1, displayString + insertAt, endingZero - insertAt);
      displayString[insertAt] = '0' + u;
    } while(intPart != 0);

    strcat(displayString, STD_SPACE_PUNCTUATION);
    endingZero += 2;
  }

  else { // FT_IMPROPER d/c
    if(updateDisplayValueX) {
      sprintf(displayValueX, "%s%" PRIu32 "/%" PRIu32, (sign == -1 ? "-" : ""), (uint32_t)numer, (uint32_t)denom);
    }

    if(sign == -1) {
      strcat(displayString, STD_SUP_MINUS);
      endingZero += 2;
    }
  }


  _numerator(numer, displayString, &endingZero);

  // Fraction bar
  strcat(displayString, "/");
  endingZero++;

  _denominator(denom, displayString, &endingZero);
  #if defined(OPTION_DRG_CFG)
    strcat(displayString, angularUnitGlyph(getRegisterAngularMode(regist)));  // a tagged angle shows its unit after the fraction, as the decimal display does
  #endif // OPTION_DRG_CFG
}


const char *angularUnitGlyph(uint8_t mode) {  // the mark after a number in that angular unit; nothing for no unit, and for D.MS, whose marks are among the digits
  switch(mode) {
    case amRadian: {
      return STD_SUP_BOLD_r;
    }
    case amGrad: {
      return STD_SUP_BOLD_g;
    }
    case amDegree: {
      return STD_DEGREE;
    }
    case amMultPi: {
      return STD_SUP_pir;
    }
    case amSecond: {
      return "s";
    }
    default: {
      return "";
    }
  }
}


void angle34ToDisplayString2(const real34_t *angle34, uint8_t modeIn, char *displayString, int16_t displayHasNDigits, bool_t limitExponent, bool_t frontSpace, irfracOption_t limitIrfrac) {
  const uint8_t mode = (modeIn & amAngleMask);
  if(mode == amDMS) {
    char degStr[100];
    uint32_t m, s, fs;
    int16_t sign;
    real_t angleDms, degrees, minutes, seconds;

    if(real34IsSpecial(angle34)) {
      real34ToDisplayString2(angle34, displayString, displayHasNDigits, limitExponent, false, frontSpace, true, limitIrfrac);
      strcat(displayString, STD_DEGREE);
      return;
    }

    real34ToReal(angle34, &angleDms);

    sign = realIsNegative(&angleDms);
    realSetPositiveSign(&angleDms);

    // Get the degrees
    const bool_t degreesOnly = realGetExponent(&angleDms) >= displayHasNDigits;  // written with a ten exponent: the fraction stays in the degrees, no minutes and seconds
    if(degreesOnly) {
      realCopy(&angleDms, &degrees);
    }
    else {
      realToIntegralValue(&angleDms, &degrees, DEC_ROUND_DOWN, &ctxtReal39);
    }

    // Get the minutes
    realSubtract(&angleDms, &degrees, &angleDms, &ctxtReal39);
    realMultiply(&angleDms, const_60, &angleDms, &ctxtReal39);
    realToIntegralValue(&angleDms, &minutes, DEC_ROUND_DOWN, &ctxtReal39);

    // Get the seconds
    realSubtract(&angleDms, &minutes, &angleDms, &ctxtReal39);
    realMultiply(&angleDms, const_60, &angleDms, &ctxtReal39);
    realToIntegralValue(&angleDms, &seconds, DEC_ROUND_DOWN, &ctxtReal39);

    // Get the fractional seconds
    realSubtract(&angleDms, &seconds, &angleDms, &ctxtReal39);
    angleDms.exponent += 2; // angleDms = angleDms * 100

    realToIntegralValue(&angleDms, &angleDms, DEC_ROUND_HALF_UP, &ctxtReal39);
    fs = realToUint32C47(&angleDms, NULL);
    s  = realToUint32C47(&seconds, NULL);
    m  = realToUint32C47(&minutes, NULL);

    if(fs >= 100) {
      fs -= 100;
      s++;
    }

    if(s >= 60) {
      s -= 60;
      m++;
    }

    if(m >= 60) {
      m -= 60;
      realAdd(&degrees, const_1, &degrees, &ctxtReal39);
    }

    //Change to make proper real number before the °
    real34_t tmp;
    realToReal34(&degrees, &tmp);
    uint8_t savedDisplayFormatDigits = displayFormatDigits;
    uint8_t savedDisplayFormat       = displayFormat;
    //format without decimals
    displayFormatDigits = 0;
    displayFormat = DF_ALL;
    const size_t dmsValueStart = (updateDisplayValueX ? strlen(displayValueX) : 0);
    real34ToDisplayString2(&tmp, degStr, displayHasNDigits, limitExponent, false, frontSpace, true, limitIrfrac);
    if(updateDisplayValueX) {                                         // displayValueX takes the angle the line shows: (d x 360000 + m x 6000 + s x 100 + fs) / 360000
      real_t shown, part;
      realMultiply(&degrees, const_360000, &shown, &ctxtReal75);
      int32ToReal(m * 6000 + s * 100 + fs, &part);
      realAdd(&shown, &part, &shown, &ctxtReal75);
      if(sign) {
        realSetNegativeSign(&shown);
      }
      realDivide(&shown, const_360000, &shown, &ctxtReal34);
      realToString(&shown, displayValueX + dmsValueStart);
    }
    if(degStr[0] == ' ' && degStr[1] != 0) {       //degStr has a leading space as it is always positive, and the sign is separately handled.
      memmove(degStr, degStr + 1, strlen(degStr));
    }
    displayFormatDigits = savedDisplayFormatDigits;
    displayFormat       = savedDisplayFormat;
    //remove the '.' radix indicating it is a real
    stripTrailingRadix(degStr);


    char tt[4];
    radixMarkToString(tt);

    displayString += sprintf(displayString, "%s%s" STD_DEGREE, sign ? "-" : " ", degStr);
    if(degreesOnly) {
      strcpy(displayString, STD_RIGHT_SINGLE_QUOTE STD_RIGHT_DOUBLE_QUOTE);
    }
    else {
      sprintf(displayString, "%2" PRIu32 STD_RIGHT_SINGLE_QUOTE "%2" PRIu32 "%s%02" PRIu32 STD_RIGHT_DOUBLE_QUOTE, m, s, tt, fs);
    }
  }
  else if(mode == amMultPi) {
//    IrFractionsCurrentStatus = CF_OFF;        //JM
    real34ToDisplayString2(angle34, displayString, displayHasNDigits, limitExponent, mode == amSecond, frontSpace, isReal, limitIrfrac);
    strcat(displayString, STD_SUP_pir);
  }
  else {
    real34ToDisplayString2(angle34, displayString, displayHasNDigits, limitExponent, mode == amSecond, frontSpace, isReal, limitIrfrac);

    if(mode == amRadian || mode == amGrad || mode == amDegree || mode == amSecond) {
      strcat(displayString, angularUnitGlyph(mode));
    }
    else {
      strcat(displayString, "?");
      sprintf(errorMessage, commonBugScreenMessages[bugMsgValueFor], "angle34ToDisplayString2", mode, "mode");
      displayBugScreen(errorMessage);
    }
  }
}



void addBaseNumber(char *displayString, int16_t base) {
  if(base <= 16) {
    strcat(displayString, STD_BASE_2);
    displayString[strlen(displayString) - 1] += base - 2;
  }
  else {
    strcat(displayString, STD_SUB_0);
    displayString[strlen(displayString) - 1] += (base / 10);
    strcat(displayString, STD_SUB_0);
    displayString[strlen(displayString) - 1] += (base % 10);
  }
}


void longIntegerToHexDisplayString(calcRegister_t regist, char *displayString, bool_t determineFont, uint8_t baseOverride, int32_t width) {
  uint16_t i = TMP_STR_LENGTH / 2;
  displayString[0] = 0;
  if(dispBase < 2) {
    return;
  }

  longInteger_t lgInt;
  bool_t sign;
  int32_t digit;

  convertLongIntegerRegisterToLongInteger(regist, lgInt);

  if(longIntegerIsZero(lgInt)) {
    displayString[0] = '0';
    displayString[1] = 0;
    addBaseNumber(displayString, dispBase);
    longIntegerFree(lgInt);
    fontForShortInteger = &numericFont;
    return;
  }

  sign = (lgInt->_mp_size < 0);

  while(!longIntegerIsZero(lgInt)) {
    digit = (int32_t)longIntegerModuloUInt(lgInt, (int32_t)(dispBase));
    longIntegerDivideUInt(lgInt, (int32_t)(dispBase), lgInt);
    displayString[i++] = baseDigits[digit];
  }

  longIntegerFree(lgInt);

  if(sign){
    displayString[i++] = '-';
  }

  for(uint16_t k = i-1, j = 0; k >= TMP_STR_LENGTH / 2; k--, j++) {
    displayString[j] = displayString[k];
    displayString[j+1] = 0;
  }

  if( stringWidth(displayString, &numericFont, false, true) +
      stringWidth(STD_SUB_0 STD_SUB_0, &numericFont, false, true) +
      stringWidth("  X:" STD_INTEGER_Z_SMALL ": ", &standardFont, false, true)
      <= width) {
    fontForShortInteger = &numericFont;
    addBaseNumber(displayString, dispBase);
  }
  else if( stringWidth(displayString, &standardFont, false, true) + stringWidth(STD_SUB_0 STD_SUB_0, &standardFont, false, true) + stringWidth("  X:" STD_INTEGER_Z_SMALL ": ", &standardFont, false, true) <= width) {
    fontForShortInteger = &standardFont;
    addBaseNumber(displayString, dispBase);
  }
  else {
    fontForShortInteger = &tinyFont;
    #define lastTinyCharIfTooLong 256
    if( stringWidth(displayString, &tinyFont, true, true) +
        stringWidth(STD_SUB_0 STD_SUB_0, &tinyFont, true, true) //+
        //stringWidth("  X:" STD_INTEGER_Z_SMALL ": ", &tinyFont, false, true)
        >= width * 4) {
      displayString[lastTinyCharIfTooLong + 0] = STD_ELLIPSIS[0];
      displayString[lastTinyCharIfTooLong + 1] = STD_ELLIPSIS[1];
      displayString[lastTinyCharIfTooLong + 2] = 0;
    }
    addBaseNumber(displayString, dispBase);
  }
}


void shortIntegerToDisplayString(calcRegister_t regist, char *displayString, bool_t determineFont, uint8_t baseOverride, int16_t maxWidth) {   //JM maxWidth: the room the caller has, so a temporary information prefix is not painted over
  int16_t i, j, k, unit, gap, digit, bitsPerDigit, maxDigits, base;
  uint64_t orgnumber, number, sign;

//  //JM Pre-load X:
//  char str3[3];
//  j = 0;
//  str3[j] = displayString[j];
//  j++;
//  str3[j] = displayString[j];
//  j++;
//  str3[j] = displayString[j];

  number  = *(REGISTER_SHORT_INTEGER_DATA(regist));
  orgnumber = number;

  bool_t bcdFlag = false;   //JM BCDvv Base 1 is reserved for BCD, 10
  if(baseOverride == 1) {
    base = 10;
    bcdFlag = true;
  }                         ////JMBCD ^^ Base 1 is reserved for BCD, 10
  else if(baseOverride == 0) {
    base = getRegisterTag(regist);
    if(base <= 1 || base >= 17) {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgValueFor], "shortIntegerToDisplayString", base, "base");
      displayBugScreen(errorMessage);
      base = 10;
    }
  }
  else {
    base = baseOverride;
  }


  //number &= shortIntegerMask;

  if(shortIntegerMode == SIM_UNSIGN || base == 2 || base == 4 || base == 8 || base == 16) {
    sign = 0;
  }
  else {
    sign = number & shortIntegerSignBit;
  }

  if(sign) {
    if(shortIntegerMode == SIM_2COMPL) {
      number |= ~shortIntegerMask;
      number = ~number + 1;
    }
    else if(shortIntegerMode == SIM_1COMPL) {
      number = ~number;
    }
    else if(shortIntegerMode == SIM_SIGNMT) {
      number &= ~shortIntegerSignBit;
    }
    else {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgValueFor], "shortIntegerToDisplayString", shortIntegerMode, "shortIntegerMode");
      displayBugScreen(errorMessage);
    }

    number &= shortIntegerMask;
  }

  i = ERROR_MESSAGE_LENGTH / 2;

  if(number == 0) {
    if(base == 10 && bcdFlag) {           //JM BCDvv
      char ss[5];
      if(bcdDisplaySign == BCD9c) {
        strcpy(displayString + i, "1001");
        strcpy(ss, STD_BASE_9);
      }
      else if(bcdDisplaySign == BCD10c) {
        strcpy(displayString + i, "0000");
        strcpy(ss, STD_SUB_o);
      }
      else {
        strcpy(displayString + i, "0000");
        strcpy(ss, STD_SUB_o);
      }
      i += 4;
      digit = 1;
      displayString[i++] = ss[1];
      displayString[i++] = ss[0];
    }
    else {                              //JM BCD^^
      displayString[i++] = '0';
      digit = 1;
    }
  }
  else {
    digit = 0;
  }

  if(GROUPLEFT_DISABLED) {
    gap = 0;
  }
  else {
    if(base == 2) {
      gap = grpGroupingBin;
    }
    else if(base == 16) {
      gap = grpGroupingHex;
    }
    else if(base == 4) {
      gap = 2;
    }
    else if(base == 8) {
      gap = 3;
    }
    else if(base == 10 && bcdFlag) {
      gap = 1;
    }
    else if(base <= 16) {
      gap = 3;
    }
    else { //for large base display, use 0-9, a-z, A-Z.
      gap = 4;
    }
  }

  uint8_t firstNonZero = 0;
  while(number) {
    if(gap != 0 && digit != 0 && digit%gap == 0) {
      displayString[i++] = ' ';
    }
    digit++;

    unit = number % base;
    number /= base;
    if(unit != 0) {
      firstNonZero++;
    }

    if(bcdFlag && base == 10) {                //JM BCDVV conversion - Note base 17 is code for BCD display of base 10
      if(bcdDisplaySign == BCD9c) {
        unit = 9 - unit;
      }
      else if(bcdDisplaySign == BCD10c) {           //see https://madformath.com/calculators/digital-systems/complement-calculators/10-s-complement-calculator-alternative/10-s-complement-calculator-alternative
        if(firstNonZero == 0) {
          unit = 0;
        }
        else if(firstNonZero == 1) {
          unit = 9 - unit + 1;
          firstNonZero++;
        }
        else {
          unit = 9 - unit;
          firstNonZero++;
        }
      }

      displayString[i++] = '0' + ((unit & 0x0001) );
      displayString[i++] = '0' + ((unit & 0x0002) >> 1);
      displayString[i++] = '0' + ((unit & 0x0004) >> 2);
      displayString[i++] = '0' + ((unit & 0x0008) >> 3);

      if((orgnumber & 0x0FFFFFFFFFFFFFFF) <= 99999999999) {    //JM BCD add decimal to each BCD nibble
        char ss[5];
        if(unit == 0) {
          strcpy(ss, STD_SUB_o);
          displayString[i++] = ss[1];
          displayString[i++] = ss[0];
        }
        else {
          strcpy(ss, STD_BASE_1);
          displayString[i++] = ss[1] + unit - 1;
          displayString[i++] = ss[0];
        }
      }
    }
    else {                                   //JM BCD^^
      displayString[i++] = baseDigits[unit];
    }                                          //JM

  }

  // Add leading zeros
  if(getSystemFlag(FLAG_LEAD0)) {
    if(base ==  2) {
      bitsPerDigit = 1;
    }
    else if(base ==  4) {
      bitsPerDigit = 2;
    }
    else if(base ==  8) {
      bitsPerDigit = 3;
    }
    else if(base == 16) {
      bitsPerDigit = 4;
    }
    else {
     bitsPerDigit = 0;
    }

    if(bitsPerDigit != 0) {
      maxDigits = shortIntegerWordSize / bitsPerDigit;
      if(shortIntegerWordSize % bitsPerDigit) {
        maxDigits++;
      }

      while(digit < maxDigits) {
        if(gap != 0 && digit%gap == 0) {
          displayString[i++] = ' ';
        }
        digit++;

        displayString[i++] = '0';
      }
    }
  }

  if(sign) {
    displayString[i++] = '-';
  }

 // //JM SHOW //ONLY ADD REGISTER NAME IF IT IS A LETTERED REGISTER - NO SPACE FOR MORE
 // if(str3[0] >= 'A' && str3[0] <= 'Z' && str3[1] == ':' && str3[2] == ' ' && !(base == 2 && orgnumber > 0x3FFF)) {
 //   displayString[i++] = str3[2];
 //   displayString[i++] = str3[1];
 //   displayString[i++] = str3[0];
 // }
 // if(str3[1] >= '0' && str3[1] <= '9' && str3[2] >= '0' && str3[2] <= '9' && str3[0] == 'R' && !(base == 2 && orgnumber > 0x3FFF)) {
 //   displayString[i++] = ':';
 //   displayString[i++] = str3[2];
 //   displayString[i++] = str3[1];
 // }

  if(determineFont) { // The font is not yet determined
    // 1st try: numeric font digits from 30 to 39
    fontForShortInteger = &numericFont;

    for(k=i-1, j=0; k>=ERROR_MESSAGE_LENGTH / 2; k--, j++) {
      if(displayString[k] == ' ') {
        displayString[j++] = STD_SPACE_PUNCTUATION[0];
        displayString[j]   = STD_SPACE_PUNCTUATION[1];
      }
      else {
        displayString[j] = displayString[k];
      }
    }
    displayString[j] = 0;

    if(bcdFlag && base == 10) {                              //JM BCD id display instead of base 10
      strcat(displayString, STD_SUB_b STD_SUB_c STD_SUB_d);
    }
    else {
      addBaseNumber(displayString, base);
    }

    if(stringWidth(displayString, fontForShortInteger, false, false) < maxWidth) {
      return;
    }

    // 2nd try: numeric font digits from 2487 to 2490
    for(k=i-1, j=0; k>=ERROR_MESSAGE_LENGTH / 2; k--, j++) {
      if(displayString[k] == ' ') {
        displayString[j++] = STD_SPACE_PUNCTUATION[0];
        displayString[j]   = STD_SPACE_PUNCTUATION[1];
      }
      else if(0x30 <= displayString[k] && displayString[k] <= 0x39) {
        displayString[j++] = NUM_0_b[0];
        displayString[j]   = NUM_0_b[1] - '0' + displayString[k];
      }
      else {
        displayString[j] = displayString[k];
      }
    }
    displayString[j] = 0;

    if(bcdFlag && base == 10) {                             //JM BCD id display instead of base 10
      strcat(displayString, STD_SUB_b STD_SUB_c STD_SUB_d);
    }
    else {
      addBaseNumber(displayString, base);
    }


    if(stringWidth(displayString, fontForShortInteger, false, false) < maxWidth) {
      return;
    }

    // 3rd try: standard font digits from 30 to 39
    fontForShortInteger = &standardFont;

    for(k=i-1, j=0; k>=ERROR_MESSAGE_LENGTH / 2; k--, j++) {
      if(displayString[k] == ' ') {
        displayString[j++] = STD_SPACE_PUNCTUATION[0];
        displayString[j]   = STD_SPACE_PUNCTUATION[1];
      }
      else {
       displayString[j] = displayString[k];
      }
    }
    displayString[j] = 0;

    if(bcdFlag && base == 10) {                             //JM BCD id display instead of base 10
      strcat(displayString, STD_SUB_b STD_SUB_c STD_SUB_d);
    }
    else {
      addBaseNumber(displayString, base);
    }

    if(/*temporaryInformation == TI_SHOW_REGISTER_BIG ||*/ stringWidth(displayString, fontForShortInteger, false, false) < maxWidth) {     //JMSHOW
      return;
    }

    // 4th and last try: standard font digits 220e and 2064 (binary)
    for(k=i-1, j=0; k>=ERROR_MESSAGE_LENGTH / 2; k--, j++) {
      if(displayString[k] == ' ') {
        displayString[j++] = STD_SPACE_PUNCTUATION[0];
        displayString[j]   = STD_SPACE_PUNCTUATION[1];
      }
      else if(displayString[k] == '0') {
        displayString[j++] = STD_BINARY_ZERO[0];
        displayString[j]   = STD_BINARY_ZERO[1];
      }
      else if(displayString[k] == '1') {
        displayString[j++] = STD_BINARY_ONE[0];
        displayString[j]   = STD_BINARY_ONE[1];
      }
      else {
        displayString[j] = displayString[k];
      }
    }
    displayString[j] = 0;

    if(bcdFlag && base == 10) {                             //JM BCD id display instead of base 10
      strcat(displayString, STD_SUB_b STD_SUB_c STD_SUB_d);
    }
    else {
      addBaseNumber(displayString, base);
    }

    if(stringWidth(displayString, fontForShortInteger, false, false) < maxWidth) {
      return;
    }

    if(maxWidth < SCREEN_WIDTH) {                             //JM no font fits beside the caller's prefix, so take the whole line rather than report
      shortIntegerToDisplayString(regist, displayString, determineFont, baseOverride, SCREEN_WIDTH);
      return;
    }

    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function shortIntegerToDisplayString: the integer data representation is too wide (1)!", displayString, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)

    strcpy(displayString, "Integer data representation too wide!");
  }

  else { // the font is already determined (standard font)
    fontForShortInteger = &standardFont;

    // 1st try: standard font digits from 30 to 39
    for(k=i-1, j=0; k>=ERROR_MESSAGE_LENGTH / 2; k--, j++) {
      if(displayString[k] == ' ') {
        displayString[j++] = STD_SPACE_PUNCTUATION[0];
        displayString[j]   = STD_SPACE_PUNCTUATION[1];
      }
      else {
        displayString[j] = displayString[k];
      }
    }
    displayString[j] = 0;

    if(bcdFlag && base == 10) {                             //JM BCD id display instead of base 10
      strcat(displayString, STD_SUB_b STD_SUB_c STD_SUB_d);
    }
    else {
      addBaseNumber(displayString, base);
    }

    if(stringWidth(displayString, fontForShortInteger, false, false) < maxWidth) {
      return;
    }

    // 2nd and last try: standard font digits 220e and 2064 (binary)
    for(k=i-1, j=0; k>=ERROR_MESSAGE_LENGTH / 2; k--, j++) {
      if(displayString[k] == ' ') {
        displayString[j++] = STD_SPACE_PUNCTUATION[0];
        displayString[j]   = STD_SPACE_PUNCTUATION[1];
      }
      else if(displayString[k] == '0') {
        displayString[j++] = STD_BINARY_ZERO[0];
        displayString[j]   = STD_BINARY_ZERO[1];
      }
      else if(displayString[k] == '1') {
        displayString[j++] = STD_BINARY_ONE[0];
        displayString[j]   = STD_BINARY_ONE[1];
      }
      else {
       displayString[j] = displayString[k];
      }
    }
    displayString[j] = 0;

    if(bcdFlag && base == 10) {                             //JM BCD id display instead of base 10
      strcat(displayString, STD_SUB_b STD_SUB_c STD_SUB_d);
    }
    else {
      addBaseNumber(displayString, base);
    }

    if(stringWidth(displayString, fontForShortInteger, false, false) < maxWidth) {
      return;
    }

    if(maxWidth < SCREEN_WIDTH) {                             //JM no font fits beside the caller's prefix, so take the whole line rather than report
      shortIntegerToDisplayString(regist, displayString, determineFont, baseOverride, SCREEN_WIDTH);
      return;
    }

    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function shortIntegerToDisplayString: the integer data representation is too wide (2)!", displayString, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)

    strcpy(displayString, "Integer data representation to wide!");
  }
}


void longIntegerRegisterToDisplayString(calcRegister_t regist, char *displayString, int32_t strLg, int16_t max_Width, int16_t maxExp, bool_t allowLARGELI) { //JM mod max_Width;   //JM added last parameter: Allow LARGELI
  longInteger_t lgInt;
  convertLongIntegerRegisterToLongInteger(regist, lgInt);
  longIntegerToDisplayString(lgInt, displayString, strLg, max_Width, maxExp, allowLARGELI);
  longIntegerFree(lgInt);
}


// realSCIToDisplayString renders work in SCI form into displayString via emitSciDigits, showing digitsToDisplay digits after the radix.
// bcd points to caller-supplied scratch (>= maxDigits bytes): a local for normal display, errorMessage for the long SHOW path.
void realSCIToDisplayString(const real_t *work, char *displayString, int16_t digitsToDisplay, bool_t frontSpace, uint8_t *bcd, int16_t maxDigits) {
  int16_t numDigits, digitPointer, firstDigit, lastDigit, digitToRound, exponent;
  int32_t sign;

  hp35Round10 = false;
  memset(bcd, 0, maxDigits);

  // A real_t is left significant: realGetCoefficient writes work->digits digit-bytes MSD first at bcd[1] with no leading zeros, and the place value of the last written digit bcd[work->digits] is work->exponent. This mirrors the real34 path where bcd[1] is the MSD and real34GetExponent gives the LSD place value; only the right edge moves from a fixed 34 to work->digits.
  sign     = realIsNegative(work) ? 1 : 0;
  exponent = (int16_t)work->exponent;
  realGetCoefficient(work, bcd + 1);

  for(digitPointer=1; digitPointer<=work->digits; digitPointer++) {
    if(bcd[digitPointer] != 0) {
      break;
    }
  }

  if(digitPointer > work->digits) { // value is 0.0
    firstDigit = 0;
    lastDigit  = 0;
    numDigits  = 1;
    exponent   = 0;
  }
  else {
    firstDigit = digitPointer;
    // Fold trailing zeros into the exponent so a long integer ending in zeros shows as e.g. 1.376...09024 x10^43 rather than carrying the integer's trailing zeros into the mantissa.
    for(digitPointer=work->digits; digitPointer>=1; digitPointer--) {
      if(bcd[digitPointer] == 0) {
        exponent++;
      }
      else {
        break;
      }
    }
    lastDigit = digitPointer;
    numDigits = lastDigit - firstDigit;
    exponent += numDigits++; // exponent is now the power of the MSD, numDigits the inclusive count
  }

  digitsToDisplay = min(digitsToDisplay, numDigits - 1); // no trailing zeros

  digitToRound = min(firstDigit + digitsToDisplay, lastDigit);

  emitSciDigits(bcd, firstDigit, lastDigit, numDigits, exponent, sign, digitToRound, digitsToDisplay, frontSpace, KEEP_TRAILING_ZEROS, displayString, displayValueX, updateDisplayValueX);
}


void longIntegerRegisterToRealDisplayString(calcRegister_t regist, char *displayString, int32_t strLg, int16_t maxWidth, int32_t minimum, bool_t removeTrailingRadix) {    //This function depends on real34ToDisplayString2, which depends on the getSystemFlag(FLAG_2TO10) && displayFormat == DF_UN to be set
  longInteger_t lgInt;
  convertLongIntegerRegisterToLongInteger(regist, lgInt);
  longIntegerToAllocatedString(lgInt, displayString, strLg);
  longIntegerFree(lgInt);
  real_t tmp4, tmpReal;
  decContext c = ctxtReal75;
  c.round = DEC_ROUND_05UP;  // a dropped digit that is not zero leaves the last kept digit neither 0 nor 5, so a later rounding to fewer digits gives that of the exact integer
  stringToReal(displayString, &tmpReal, &c);
  int32ToReal(minimum, &tmp4);
  if(minimum == 0 || !realCompareAbsLessThan(&tmpReal, &tmp4)) {
    const font_t *font = getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont;
    // The long path is only for the wide-LI caller, which selects DF_ALL and sets displayFormatDigits above DSP_MAX. Every other caller (capped at DSP_MAX) and every other format uses the old real34 delegation, which honours plain-integer fallback and the non-SCI layouts.
    if(displayFormat == DF_ALL && displayFormatDigits > DSP_MAX) {
      const int16_t regDispMaxDigits = 48; // buffer ceiling for shown digits; the wide-LI caller's cap (max 42) starts the width iteration
      char bcdScratch[100];
      c.digits = regDispMaxDigits;
      realPlus(&tmpReal, &tmpReal, &c);
      int16_t digitsToDisplay = regDispMaxDigits - 1; // fill the width; -1 drops the leading digit to get digits after the radix
      do {
        realSCIToDisplayString(&tmpReal, displayString, digitsToDisplay, !FRONTSPACE, (uint8_t *)bcdScratch, sizeof(bcdScratch));
        if(digitsToDisplay == 0) {
          break;
        }
        digitsToDisplay--;
      } while(stringWidth(displayString, font, true, true) > maxWidth);
    }
    else {
      real34_t tmpReal34;
      c.digits = 34;
      realPlus(&tmpReal, &tmpReal, &c);  // 05UP at 34 digits as well, so realToReal34 takes the value exactly and the display rounds it once
      realToReal34(&tmpReal, &tmpReal34);
      real34ToDisplayString(&tmpReal34, amNone, displayString, font, maxWidth, 34, LIMITEXP, !FRONTSPACE, NOIRFRAC);
    }
    if(removeTrailingRadix) {
      int lastGlyphPosition = stringLastGlyph(displayString);
      //check the radix. Two options, a single byte or two-byte radix. Delete the radix if at the right edge of the string.
      if(displayString[lastGlyphPosition]==RADIX34_MARK_STRING[0] && (displayString[lastGlyphPosition+1]==RADIX34_MARK_STRING[1] || RADIX34_MARK_STRING[1]==1)) {
        displayString[lastGlyphPosition] = 0;
      }
    }
  }
}


static char *gapWithSkipByte(char separator) {  //set second character to skip character 0x01
  switch(separator) {
    case ',': {
      return (char *)"," STD_NOCHAR_STRING;
    }
    case '.': {
      return (char *)"." STD_NOCHAR_STRING;
    }
    case '\'': {
      return (char *)"\'" STD_NOCHAR_STRING;
    }
    case '_': {
      return (char *)"_" STD_NOCHAR_STRING;
    }
    default: {
      return NULL;
    }
  }
}

char *getGapChar1Left(void) {  // the default gap takes two bytes, so the length is tested first
  char *lt = Lt;
  if(lt[1] == 0 && lt[2] == 0) {
    char *gap = gapWithSkipByte(lt[0]);
    if(gap != NULL) {
      return gap;
    }
  }
  return lt;
}

char *getGapChar1Right(void) {  // a gap of two bytes also satisfies the length test, so the character is tested first
  char *rt = Rt;
  char *gap = gapWithSkipByte(rt[0]);
  if(gap != NULL && (rt[1] == 0 || rt[2] == 0)) {
    return gap;
  }
  return rt;
}

char *getGapChar1Radix(void) {  // the default radix mark is a period
  char *rx = Rx;
  if(rx[1] == 0 || rx[2] == 0) {
    if(rx[0] == '.') {
      return (char *)"." STD_NOCHAR_STRING;
    }
    if(rx[0] == ',') {
      return (char *)"," STD_NOCHAR_STRING;
    }
  }
  return rx;
}

char getRadix34MarkChar(void) {  //map comma and wide comma to comma, and dot and period and wdot and wperiod to period
  const char *radix = gapChar1Radix;
  return (radix[0] == ',' || (radix[0] == STD_WCOMMA[0] && radix[1] == STD_WCOMMA[1]) ? ',' : '.');
}


//this procedure is meant to be integrated into the integer parts of Real, Integer, sup & sub text.
//TODO. It needs careful consideration and will save some bytes

static void insertSepsIntoIntegerText(char *displayString){
  //IPGRP IPGRP1 IPGRP1x handling
  if(!GROUPLEFT_DISABLED && GROUPWIDTH_LEFT1 > 0) {
    const char *sepLeft = SEPARATOR_LEFT;
    //Handle IPGRP1, bearing in mind with a negative number, the digits start one deeper
    int16_t len = strlen(displayString);
    //printf("len %u %u %u %u\n",len, displayString[0], displayString[1], displayString[2]);
    int16_t digitOne = displayString[0] == '-' ? 1 : 0;
    int16_t Grp1 = ( (GROUPWIDTH_LEFT1X > 0)
                  && (displayString[digitOne] - 48 <= GROUPWIDTH_LEFT1X)
                  && (len - digitOne == GROUPWIDTH_LEFT1 + 1) ? GROUPWIDTH_LEFT1 + 1 : GROUPWIDTH_LEFT1);
    Grp1 = len >= (checkHP ? 10 : 20) ? GROUPWIDTH_LEFT : Grp1;
    int16_t i = len - Grp1;
    if(i > 0 && (i != 1 || displayString[0] != '-')) {
      if(sepLeft[1]!=STD_NOCHAR) {
        xcopy(displayString + i + 2, displayString + i, len - i + 1);
        displayString[i] = sepLeft[0];
        displayString[i + 1] = sepLeft[1];
      }
      else if(sepLeft[0] != STD_NOCHAR) {
        xcopy(displayString + i + 1, displayString + i, len - i + 1);
        displayString[i] = sepLeft[0];
      }

      //Handle repeating IPGRP
      len = strlen(displayString);
      for(i=len - GROUPWIDTH_LEFT - (Grp1 + (sepLeft[1] == STD_NOCHAR ? 1 : 2)); i>0; i-=GROUPWIDTH_LEFT) {
        if(i != 1 || displayString[0] != '-') {
          if(sepLeft[1] != STD_NOCHAR) {
            xcopy(displayString + i + 2, displayString + i, len - i + 1);
            displayString[i] = sepLeft[0];
            displayString[i + 1] = sepLeft[1];
            len += 2;
          }
          else if(sepLeft[0] != STD_NOCHAR) {
            xcopy(displayString + i + 1, displayString + i, len - i + 1);
            displayString[i] = sepLeft[0];
            len += 1;
          }
        }
      }
    }
  }
}

void longIntegerToDisplayString(longInteger_t lgInt, char *displayString, int32_t strLg, int16_t max_Width, int16_t maxExp, bool_t allowLARGELI) { //JM mod max_Width;   //JM added last parameter: Allow LARGELI
  int16_t exponentStep, exponentStep1;
  uint32_t exponentShift, exponentShiftLimit, shiftRemainder = 0;
  int16_t maxWidth;                   //JM align longints

  if(longIntegerIsNegative(lgInt)) {  //JM align longints
    maxWidth = max_Width;
  }
  else {                              //JM align longints
    maxWidth = max_Width - 8;
  }

  exponentShift = (longIntegerBits(lgInt) - 1) * 0.3010299956639811952137;
  const char *sepLeft = SEPARATOR_LEFT;
  exponentStep = (GROUPWIDTH_LEFT  == 0 || (sepLeft[0]==STD_NOCHAR && sepLeft[1]==STD_NOCHAR) ? 1 : GROUPWIDTH_LEFT);   //TOCHECK
  exponentStep1= (                         (sepLeft[0]==STD_NOCHAR && sepLeft[1]==STD_NOCHAR) ? 1 : GROUPWIDTH_LEFT1);  //TOCHECK

  exponentShift = (exponentShift / exponentStep  + 1) * exponentStep;
  exponentShiftLimit = ((maxExp-exponentStep1) / exponentStep + 1) * exponentStep;
  //printf("exponentShift=%i exponentShiftLimit=%i\n", exponentShift, exponentShiftLimit);
  if(exponentShift > exponentShiftLimit) {
    exponentShift -= exponentShiftLimit;

    // Why do the following lines not work (for a big exponentShift) instead of the for loop below ?
    //longIntegerInitSizeInBits(divisor, longIntegerBits(lgInt));
    //longIntegerPowerUIntUInt(10u, exponentShift, divisor);
    //longIntegerDivide(lgInt, divisor, lgInt);
    //longIntegerFree(divisor);
    for(int32_t i=(int32_t)exponentShift; i>=1; i--) {
      if(i >= 9) {
        shiftRemainder |= longIntegerDivideUInt(lgInt, 1000000000, lgInt);
        i -= 8;
      }
      else if(i >= 4) {
        shiftRemainder |= longIntegerDivideUInt(lgInt,      10000, lgInt);
        i -= 3;
      }
      else {
        shiftRemainder |= longIntegerDivideUInt(lgInt,         10, lgInt);
      }
    }
  }
  else {
    exponentShift = 0;
  }

  //printf("B exponentShift=%i exponentShiftLimit=%i\n", exponentShift, exponentShiftLimit);
  longIntegerToAllocatedString(lgInt, displayString, strLg);


  if(updateDisplayValueX) {
    strcpy(displayValueX, displayString);
  }

  insertSepsIntoIntegerText(displayString);

  //for any exponent display, further manipulation of GRP is not needed
  if(stringWidth(displayString, allowLARGELI && getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont, false, false) > maxWidth) {      //JM
    char exponentString[24];                    // ×, ₁₀, the sign, five digits and a gap at 2 bytes each, and the terminator: any int16_t exponent
    int16_t lastChar, stringStep, tenExponent, lastIndex = strlen(displayString) - 1;

    stringStep = (GROUPLEFT_DISABLED ? 1 : GROUPWIDTH_LEFT + (sepLeft[1] == STD_NOCHAR ? 1 : 2));
    tenExponent = exponentStep + exponentShift;
    lastChar = strlen(displayString) - stringStep;
    char cutChar = displayString[lastChar];
    displayString[lastChar] = 0;
    if(updateDisplayValueX) {
      displayValueX[strlen(displayValueX) - max(GROUPWIDTH_LEFT, 1)] = 0;
    }
    exponentString[0] = 0;
    exponentToDisplayString(tenExponent, exponentString, NULL, false);
    // the cut stops at the first digit group when no width is left for it
    while(lastChar > stringStep && stringWidth(displayString,   allowLARGELI && getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont, false, true) + stringWidth(exponentString,   allowLARGELI && getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont, true, false) > maxWidth) {  //JM getSystemFlag(FLAG_LARGELI)
      displayString[lastChar] = cutChar;  // the byte under the previous cut is written back: with the separator NONE it is a dropped digit, which roundUpDrm takes into the rounding
      lastChar -= stringStep;
      tenExponent += exponentStep;
      cutChar = displayString[lastChar];
      displayString[lastChar] = 0;
      if(updateDisplayValueX) {
        displayValueX[strlen(displayValueX) - max(GROUPWIDTH_LEFT, 1)] = 0;
      }
      exponentString[0] = 0;
      exponentToDisplayString(tenExponent, exponentString, NULL, false);
    }

    displayString[lastChar] = cutChar;  // the first dropped byte is written back for roundUpDrm and cut again after it
    bool_t roundUp = roundUpDrm((const uint8_t *)displayString, lastChar - 1, lastIndex, displayString[0] == '-', '0', shiftRemainder != 0);
    displayString[lastChar] = 0;
    if(roundUp) {  // Round up
      lastChar = strlen(displayString) - 1;
      displayString[lastChar]++;
      while(displayString[lastChar] > '9') {
        displayString[lastChar--] = '0';
        while(lastChar >= 0 && (displayString[lastChar] < '0' || displayString[lastChar] > '9')) {
          lastChar--;
        }
        if(lastChar >= 0) {
          displayString[lastChar]++;
        }
        else { // We are rounding up from 9999... to 10000...
          lastChar = (displayString[0] == '-' ? 1 : 0);
          xcopy(displayString + lastChar + 1, displayString + lastChar, strlen(displayString) + 1);
          displayString[lastChar] = '1';
          if(sepLeft[1] != STD_NOCHAR) {
            if(!GROUPLEFT_DISABLED && displayString[lastChar + GROUPWIDTH_LEFT + 2] == sepLeft[1]) { // We need to insert a new goup SEPARATOR_LEFT
              xcopy(displayString + lastChar + 3, displayString + lastChar + 1, strlen(displayString));
              displayString[lastChar + 1] = sepLeft[0];
              displayString[lastChar + 2] = sepLeft[1];
            }
          }
          else if(sepLeft[0] !=STD_NOCHAR ){
            if(!GROUPLEFT_DISABLED && displayString[lastChar + GROUPWIDTH_LEFT + 1] == sepLeft[0]) { // We need to insert a new goup SEPARATOR_LEFT
              xcopy(displayString + lastChar + 2, displayString + lastChar + 1, strlen(displayString));
              displayString[lastChar + 1] = sepLeft[0];
            }
          }

          // Has the string become too long?
          if(stringWidth(displayString,   allowLARGELI && getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont, false, true) + stringWidth(exponentString,   allowLARGELI && getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont, true, false) > maxWidth) {   //JM getSystemFlag(FLAG_LARGELI)
            lastChar = strlen(displayString) - stringStep;
            tenExponent += exponentStep;
            displayString[lastChar] = 0;
            if(updateDisplayValueX) {
              displayValueX[strlen(displayValueX) - max(GROUPWIDTH_LEFT, 1)] = 0;
            }
            exponentString[0] = 0;
            exponentToDisplayString(tenExponent, exponentString, NULL, false);
          }
        }
      }

      if(updateDisplayValueX) {
        lastChar = strlen(displayValueX) - 1;
        displayValueX[lastChar]++;
        while(lastChar>0 && '0' <= displayValueX[lastChar - 1] && displayValueX[lastChar - 1] <= '9' && displayValueX[lastChar] > '9') {
          displayValueX[lastChar--] = '0';
          displayValueX[lastChar]++;
        }

        if(displayValueX[lastChar] > '9') { // We are rounding 9999... to 10000...
          xcopy(displayValueX + 1, displayValueX, strlen(displayValueX) + 1);
          displayValueX[lastChar++] = '1';
          displayValueX[lastChar] = '0';
        }
      }
    }

    strcat(displayString, exponentString);

    if(updateDisplayValueX) {
      sprintf(displayValueX + strlen(displayValueX), "e%d", tenExponent);
    }
  }
}


void longIntegerToAllocatedString(const longInteger_t lgInt, char *str, int32_t strLen) {
  int32_t numberOfDigits, stringLen;

  str[0] = '0';
  str[1] = 0;
  if(lgInt->_mp_size == 0) {
    return;
  }

  numberOfDigits = longIntegerBase10Digits(lgInt); // GMP documentation says the result can be 1 to big
  if(lgInt->_mp_size < 0) {
    stringLen = numberOfDigits + 2; // 1 for the trailing 0 and 1 for the minus sign
  }
  else {
    stringLen = numberOfDigits + 1; // 1 for the trailing 0
  }

  if(strLen < stringLen) {
    sprintf(errorMessage, "In function longIntegerToAllocatedString: the string str (%" PRId32 " bytes) is too small to hold the base 10 representation of lgInt, %" PRId32 " are needed!", strLen, stringLen);
    displayBugScreen(errorMessage);
    return;
  }

  longIntegerToString(lgInt, 10, str);
}


void dateToDisplayString(calcRegister_t regist, char *displayString) {
  real34_t j, y, yy, m, d;
  uint64_t yearval64;
  char sign[] = {0, 0};

  internalDateToJulianDay(REGISTER_REAL34_DATA(regist), &j);
  decomposeJulianDay(&j, &y, &m, &d);
  if(real34IsNegative(&y)) {
    sign[0] = '-';
  }
  real34CopyAbs(&y, &y);
  real34CopyAbs(&y, &yy);
  real34DivideRemainder(&y, const34_2p32, &y);
  real34Divide(&yy, const34_2p32, &yy);
  real34ToIntegralValue(&yy, &yy, DEC_ROUND_DOWN);
  yearval64 = (((uint64_t)real34ToUInt32(&yy) << 32) | ((uint64_t)real34ToUInt32(&y)));

  if(getSystemFlag(FLAG_DMY)) {
    sprintf(displayString, "%02" PRIu32 ".%02" PRIu32 ".%s%04" PRIu32, real34ToUInt32(&d), real34ToUInt32(&m), sign, (uint32_t)yearval64);
  }
  else if(getSystemFlag(FLAG_MDY)) {
    sprintf(displayString, "%02" PRIu32 "/%02" PRIu32 "/%s%04" PRIu32, real34ToUInt32(&m), real34ToUInt32(&d), sign, (uint32_t)yearval64);
  }
  else { // YMD
    sprintf(displayString, "%s%04" PRIu32 "-%02" PRIu32 "-%02" PRIu32, sign, (uint32_t)yearval64, real34ToUInt32(&m), real34ToUInt32(&d));
  }
}


void timeToDisplayString(calcRegister_t regist, char *displayString, bool_t ignoreTDisp) {
  real_t real, value, tmp, h, m, s;
  longInteger_t hli;
  int32_t sign, i;
  uint32_t digits, tDigits = 0u, bDigits, m32, s32;
  char digitBuf[16], digitBuf2[48];
  char* bufPtr;
  bool_t isValid12hTime = false, isAfternoon = false;
  uint8_t savedDisplayFormat = displayFormat, savedDisplayFormatDigits = displayFormatDigits;

  // A special value has no HMS decomposition.
  if(real34IsSpecial(REGISTER_REAL34_DATA(regist))) {
    real34ToString(REGISTER_REAL34_DATA(regist), displayString);
    return;
  }

  real34ToReal(REGISTER_REAL34_DATA(regist), &real);
  sign = realIsNegative(&real);

  // Short time (displayed like SCI/ENG)
  if(timeDisplayFormatDigits == 0) {
    realDivide(const_1, const_1000, &value, &ctxtReal39);
  }
  else if((timeDisplayFormatDigits == 1) || (timeDisplayFormatDigits == 2)) {
    realCopy(const_60, &value);
  }
  else {
    realSetOne(&value);
    for(i = 3; i < timeDisplayFormatDigits; ++i) {
      --value.exponent;
      if(i == 5) {
        break;
      }
    }
  }
  if(realCompareAbsLessThan(&real, const_1)) {
    realSetOne(&tmp);
    tmp.exponent -= 33;
    realDivideRemainder(&real, &tmp, &tmp, &ctxtReal39);
  }
  else {
    realSetZero(&tmp);
  }
  if(realCompareAbsLessThan(&real, &value) || (ignoreTDisp && (!realIsZero(&tmp)))) {
    if(ignoreTDisp || (timeDisplayFormatDigits == 0)) {
      displayFormat = DF_ALL;
      displayFormatDigits = 0;
    }
    else {
      displayFormat = getSystemFlag(FLAG_ENGOVR) ? DF_ENG : DF_SCI;
      displayFormatDigits = 3;
    }
    real34ToDisplayString(REGISTER_REAL34_DATA(regist), amSecond, displayString, &standardFont, 2000, ignoreTDisp ? 34 : 16, !LIMITEXP, !FRONTSPACE, NOIRFRAC);
    displayFormatDigits = savedDisplayFormatDigits;
    displayFormat = savedDisplayFormat;
    return;
  }
  displayFormatDigits = savedDisplayFormatDigits;
  displayFormat = savedDisplayFormat;

  // Hours
  realDivide(&real, const_3600, &h, &ctxtReal39);
  realSetPositiveSign(&h);
  realToIntegralValue(&h, &h, DEC_ROUND_DOWN, &ctxtReal39);

  // Pre-rounding
  if(!ignoreTDisp) {
    switch(timeDisplayFormatDigits) {
      case 0: {
        isValid12hTime = (!sign) && (!getSystemFlag(FLAG_TDM24)) && realCompareLessThan(&real, const_86400);
        if(realCompareAbsLessThan(&h, const_100)) {
          bDigits = 0;
        }
        else {
          bDigits = 16 - 2*isValid12hTime;
        }
        tDigits = 15 - 2*isValid12hTime;
        isValid12hTime = false;
        goto do_rounding;
      }
      case 1:
      case 2: { // round to minutes
        realDivide(&real, const_60, &real, &ctxtReal39);
        realToIntegralValue(&real, &real, DEC_ROUND_DOWN, &ctxtReal39);
        realMultiply(&real, const_60, &real, &ctxtReal39);
        break;
      }
      default: { // round to seconds, milliseconds, microseconds, ...
        tDigits = timeDisplayFormatDigits + 1;
        bDigits = 4u;
      do_rounding:
        for(digits = bDigits; digits < tDigits; ++digits) {
          ++real.exponent;
        }
        realToIntegralValue(&real, &real, timeDisplayFormatDigits == 0 ? DEC_ROUND_HALF_UP : DEC_ROUND_DOWN, &ctxtReal39);
        for(digits = bDigits; digits < tDigits; ++digits) {
          --real.exponent;
        }
        tDigits = 0u;
      }
    }
  }
  if(!ignoreTDisp && timeDisplayFormatDigits == 0) {
    realDivide(&real, const_3600, &h, &ctxtReal39);
    realSetPositiveSign(&h);
    realToIntegralValue(&h, &h, DEC_ROUND_DOWN, &ctxtReal39);
  }
  realSetPositiveSign(&real);

  // Seconds
  realToIntegralValue(&real, &s, DEC_ROUND_DOWN, &ctxtReal39);
  realSubtract(&real, &s, &real, &ctxtReal39); // Fractional part
  // Minutes
  realDivide(&s, const_60, &m, &ctxtReal39);
  realToIntegralValue(&m, &m, DEC_ROUND_DOWN, &ctxtReal39);
  realDivideRemainder(&s, const_60, &s, &ctxtReal39);
  realDivideRemainder(&m, const_60, &m, &ctxtReal39);
  // 12-hour time
  if((!getSystemFlag(FLAG_TDM24)) && (!sign)) {
    if(realCompareLessThan(&h, const_24)) {
      isValid12hTime = true;
      if(realCompareGreaterEqual(&h, const_12)) {
        isAfternoon = true;
        if(!realCompareLessEqual(&h, const_12)) {
          realSubtract(&h, const_12, &h, &ctxtReal39);
        }
      }
      else if(realIsZero(&h)) {
        realAdd(&h, const_12, &h, &ctxtReal39);
      }
    }
  }

  // Display Hours
  strcpy(displayString, sign ? "-" : " ");
  longIntegerInit(hli);
  convertRealToLongInteger(&h, hli, DEC_ROUND_DOWN);
  longIntegerToAllocatedString(hli, digitBuf2, sizeof(digitBuf2));
  longIntegerFree(hli);

  bufPtr = digitBuf2;
  digitBuf[1] = '\0';
  for(digits = strlen(digitBuf2); digits > 0; --digits){
    digitBuf[0] = *bufPtr++;
    strcat(displayString, digitBuf);
    if((digits % GROUPWIDTH_LEFT == 1) && (digits > 1)) {
      char tt[4];
      tt[0]=0;
      if(SEPARATOR_LEFT[1]!=1) {
        strcpy(tt, SEPARATOR_LEFT);
      }
      else if(SEPARATOR_LEFT[0]!=1) {
        tt[0] = SEPARATOR_LEFT[0];
        tt[1] = 0;
      }
      strcat(displayString, tt);
    }
    ++tDigits;
  }

  if((!ignoreTDisp) && (timeDisplayFormatDigits == 1 || timeDisplayFormatDigits == 2 || (++tDigits) > (isValid12hTime ? 16 : 18))) {
    // Display Minutes
    m32 = realToUint32C47(&m, NULL);
    sprintf(digitBuf, ":%02" PRIu32, m32);
    strcat(displayString, digitBuf);
  }

  else {
    // Display MM:SS
    m32 = realToUint32C47(&m, NULL);
    s32 = realToUint32C47(&s, NULL);
    sprintf(digitBuf, ":%02" PRIu32 ":%02" PRIu32, m32, s32);
    strcat(displayString, digitBuf);

    // Display fractional part of seconds
    digits = 0u;
    realSetZero(&value);
    while(1) {
      realSubtract(&real, &value, &real, &ctxtReal39);
      if(ignoreTDisp || (timeDisplayFormatDigits == 0)) {
        if(realIsZero(&real)) {
          break;
        }
      }
      else {
        if(digits + 4 > timeDisplayFormatDigits) {
          break;
        }
      }
      if((!ignoreTDisp) && ((++tDigits) > (isValid12hTime ? 16 : 18))) {
        break;
      }
      real.exponent++; // real = real * 10
      realToIntegralValue(&real, &value, DEC_ROUND_DOWN, &ctxtReal39);

      if(digits == 0u) {
        char tt[4];
        radixMarkToString(tt);
        strcat(displayString, tt);
      }
      else if(digits % GROUPWIDTH_RIGHT == 0u) {
        char tt[4];
        tt[0]=0;
        if(SEPARATOR_RIGHT[1] != 1) {
          strcpy(tt, SEPARATOR_RIGHT);
        }
        else if(SEPARATOR_RIGHT[0] != 1) {
          tt[0] = SEPARATOR_RIGHT[0];
          tt[1] = 0;
        }
        strcat(displayString, tt);
      }

      s32 = realToUint32C47(&value, NULL);
      sprintf(digitBuf, "%" PRIu32, s32);
      strcat(displayString, digitBuf);
      ++digits;
    }
  }

  // for 12-hour time
  if(isAfternoon) {
    strcat(displayString, "p.m.");
  }
  else if(isValid12hTime) {
    strcat(displayString, "a.m.");
  }
}


void real34MatrixToDisplayString(calcRegister_t regist, char *displayString) { // [n×n Matrix]
  #if defined(OPTION_VECTOR)
    if(isRegisterMatrix2dVector(regist)) {
      sprintf(displayString, "[2D Vector]%s", getVectorRegisterPolarMode(regist) == amPolar ? STD_SPACE_HAIR STD_SUP_p : "");
    }
    else if(isRegisterMatrix3dVector(regist)) {
      sprintf(displayString, "[3D Vector]%s", getVectorRegisterPolarMode(regist) == amPolarSPH ? STD_SPACE_HAIR STD_SUP_s : getVectorRegisterPolarMode(regist) == amPolarCYL ? STD_SPACE_HAIR STD_SUP_c : "");
    }
    else
  #endif //OPTION_VECTOR
  {
  matrixHeader_t *matrixHeader = REGISTER_MATRIX_HEADER(regist);
  sprintf(displayString, "[%" PRIu16 STD_CROSS "%" PRIu16" Matrix]", matrixHeader->matrixRows, matrixHeader->matrixColumns);
  }
}


void complex34MatrixToDisplayString(calcRegister_t regist, char *displayString) {
  matrixHeader_t* matrixHeader = REGISTER_MATRIX_HEADER(regist);
  sprintf(displayString, "[%" PRIu16 STD_CROSS "%" PRIu16 " " STD_COMPLEX_C " Matrix]", matrixHeader->matrixRows, matrixHeader->matrixColumns);
}


bool_t vectorToDisplayString(calcRegister_t regist, char *displayString) {
  if(getRegisterDataType(regist) == dtReal34Matrix) {
    matrixHeader_t *matrixHeader = REGISTER_MATRIX_HEADER(regist);
    if(isMatrixVector(matrixHeader->matrixRows, matrixHeader->matrixColumns)) {
      real34Matrix_t matrix;
      linkToRealMatrixRegister(regist, &matrix);
      showRealMatrix(&matrix, 0, regXp, displayString);
      //if(stringWidth(tmpString, &numericFont, true, true) + 1 > SCREEN_WIDTH) {
      //  return false;     //this is to revert to [4x4 Matrix] if the digits in the default standard font is too wide. Not needed as it is managed by reducing the font
      //}
      return displayString[0] != 0;                    // empty means showRealMatrix refused, then shows [n×n Matrix]
    }
  }
  return false;
}


static void _complex34ToShowTmpString(const real34_t *r, const real34_t *i) {
  int16_t last;
  real34_t real34;

  // Real part
  real34ToDisplayString(r, amNone, tmpString, &standardFont, 2000, 34, !LIMITEXP, !FRONTSPACE, NOIRFRAC);

  // +/- i×
  real34Copy(i, &real34);
  last = SHOWLineSize;
  while(tmpString[last]) {
    last++;
  }
  xcopy(tmpString + last++, (real34IsNegative(&real34) ? "-" : "+"), 1);
  xcopy(tmpString + last++, COMPLEX_UNIT, 2);
  xcopy(tmpString + last, PRODUCT_SIGN, 3);

  // Imaginary part
  real34SetPositiveSign(&real34);
  real34ToDisplayString(&real34, amNone, tmpString + 2*SHOWLineSize, &standardFont, 2000, 34, !LIMITEXP, !FRONTSPACE, NOIRFRAC);

  if(stringWidth(tmpString + SHOWLineSize, &standardFont, true, true) + stringWidth(tmpString + 2*SHOWLineSize, &standardFont, true, true) <= SCREEN_WIDTH) {
    last = SHOWLineSize;
    while(tmpString[last]) {
      last++;
    }
    xcopy(tmpString + last, tmpString + 2*SHOWLineSize, strlen(tmpString + 2*SHOWLineSize) + 1);
    tmpString[2*SHOWLineSize] = 0;
  }

  if(stringWidth(tmpString, &standardFont, true, true) + stringWidth(tmpString + SHOWLineSize, &standardFont, true, true) <= SCREEN_WIDTH) {
    last = 0;
    while(tmpString[last]) {
      last++;
    }
    xcopy(tmpString + last, tmpString + SHOWLineSize, strlen(tmpString + SHOWLineSize) + 1);
    xcopy(tmpString + SHOWLineSize,  tmpString + 2*SHOWLineSize, strlen(tmpString + 2*SHOWLineSize) + 1);
    tmpString[2*SHOWLineSize] = 0;
  }
}


void mimShowElement(void) {
  uint8_t savedDisplayFormat = displayFormat, savedDisplayFormatDigits = displayFormatDigits;

  int16_t i = getIRegisterAsInt(true);
  int16_t j = getJRegisterAsInt(true);

  displayFormat = DF_ALL;
  displayFormatDigits = 0;

  uint8_t ix;
  for(ix=0; ix<=SHOWLineMax; ix++) { //L1 ... L7
    tmpString[ix*SHOWLineSize]=0;
  }

  temporaryInformation = TI_SHOW_REGISTER;

  if(getRegisterDataType(matrixIndex) == dtReal34Matrix) {
    real34ToDisplayString(&openMatrixMIMPointer.realMatrix.matrixElements[i * openMatrixMIMPointer.header.matrixColumns + j], amNone, tmpString, &standardFont, 2000, 34, !LIMITEXP, !FRONTSPACE, NOIRFRAC);
  }

  else {
    _complex34ToShowTmpString(VARIABLE_REAL34_DATA(&openMatrixMIMPointer.complexMatrix.matrixElements[i * openMatrixMIMPointer.header.matrixColumns + j]),
                              VARIABLE_IMAG34_DATA(&openMatrixMIMPointer.complexMatrix.matrixElements[i * openMatrixMIMPointer.header.matrixColumns + j]));
  }

  displayFormat = savedDisplayFormat;
  displayFormatDigits = savedDisplayFormatDigits;
}


#if defined(OPTION_SHOW)

static void RegName(void) {    //JM using standard reg name, using showRegis
  viewRegName2(tmpString + 2100);
  //printf("|%s|%d|\n",tmpString + 2100, 2100+stringByteLength(tmpString + 2100));
}


static void SHOW_reset(void){
  uint8_t ix;
  for(ix=0; ix<=SHOWLineMax; ix++) { //L1 ... L7
    tmpString[ix*SHOWLineSize]=0;
  }

  temporaryInformation = TI_SHOW_REGISTER_SMALL;
  RegName();
}


static void printXSHOW(int16_t am, int16_t d, int16_t df, int16_t dfd, int16_t dt, bool_t tagPolar) {
  displayFormat = df;
  displayFormatDigits = dfd;
  int16_t last, source, dest, ww;
  RegName();
  ww = stringWidth(tmpString + 2100, &numericFont, true, true);

  if(dt == dtReal34) {
    real34_t real34;
    real34Copy(REGISTER_REAL34_DATA(showRegis), &real34);
    convertAngle34FromTo(&real34, getRegisterAngularMode(showRegis), am);
    real34ToDisplayString(&real34, am, tmpString + 2100 + stringByteLength(tmpString + 2100), &numericFont, SCREEN_WIDTH - ww - 8*2, 34, !LIMITEXP, !FRONTSPACE, NOIRFRAC);
  }
  else if(dt == dtComplex34) {
    complex34ToDisplayString(REGISTER_COMPLEX34_DATA(showRegis), tmpString + 2100 + stringByteLength(tmpString + 2100), &numericFont, SCREEN_WIDTH - ww - 8*2, 34 , !LIMITEXP, !FRONTSPACE, NOIRFRAC, getComplexRegisterAngularMode(showRegis), tagPolar, getRegisterExpStep(showRegis));
  }

  if(stringWidth(tmpString + 2100, &numericFont, true, true) > SCREEN_WIDTH) {
    tmpString[2100] = 0; //clear the line if it comes out too long by some fluke
  }


  last = 2100 + stringByteLength(tmpString + 2100);
  source = 2100;
  dest = d;
  while(source < last && stringWidth(tmpString + d, &numericFont, true, true) <= SCREEN_WIDTH - 8*2) {
    tmpString[dest] = tmpString[source];
    if(tmpString[dest] & 0x80) {
      tmpString[++dest] = tmpString[++source];
    }
    source++;
    tmpString[++dest] = 0;
  }
}


static void dispM(uint16_t regist, char * prefix) {
  uint32_t prefixWidth = 0;
  const int16_t baseY = 20;
  bool_t prefixPre = false;
  bool_t prefixPost = false;
  prefixWidth = stringWidth(prefix, &standardFont, true, true);
  temporaryInformation = TI_SHOWNOTHING;
  if(getRegisterDataType(regist) == dtReal34Matrix) {
    real34Matrix_t matrix;
    linkToRealMatrixRegister(regist, &matrix);
    showRealMatrix(&matrix, prefixWidth, !regXp, NULL);
    //printf("#### tmpString=%s prefix=%s prefixWidth=%u lastErrorCode=%u temporaryInformation=%u\n",tmpString, prefix, prefixWidth, lastErrorCode, temporaryInformation);
    if(lastErrorCode != 0) {
      refreshRegisterLine(errorMessageRegisterLine);
    }
    if(prefixWidth > 0) {
      showString(prefix, &standardFont, 1, baseY, vmNormal, prefixPre, prefixPost);
    }
    if(temporaryInformation == TI_INACCURATE && regist == REGISTER_X) {
      showString("This result may be inaccurate", &standardFont, 1, Y_POSITION_OF_ERR_LINE, vmNormal, true, true);
    }
  }
  else if(getRegisterDataType(regist) == dtComplex34Matrix) {
    complex34Matrix_t matrix;
    linkToComplexMatrixRegister(regist, &matrix);
    showComplexMatrix(&matrix, prefixWidth, getComplexRegisterAngularMode(regist), getComplexRegisterPolarMode(regist) == amPolar, !regXp);
    //printf("#### tmpString=%s prefix=%s prefixWidth=%u lastErrorCode=%u temporaryInformation=%u\n", tmpString, prefix, prefixWidth, lastErrorCode, temporaryInformation);
    if(lastErrorCode != 0) {
      refreshRegisterLine(errorMessageRegisterLine);
    }
    if(prefixWidth > 0) {
      showString(prefix, &standardFont, 1, baseY, vmNormal, prefixPre, prefixPost);
    }
    if(temporaryInformation == TI_INACCURATE && regist == REGISTER_X) {
      showString("This result may be inaccurate", &standardFont, 1, Y_POSITION_OF_ERR_LINE, vmNormal, true, true);
    }
  }
}




#undef MONITOR_SHOW

static void prepIntoLines(const char *src, bool_t grouped, int16_t last, int16_t *source, const font_t *fontToUse, int16_t maxWidth, int16_t numberOfLines, int16_t startingLine) {
        /* src is errorMessage for a number and the register for a string. A string is not grouped: it takes no separator */
        /* allowance, no eat-back, and its terminator prints as the closing quote.                                        */
        /* checktmpStringSep macro:           */
        /* previous 2 bytes = double byte sep */
        /* previous byte = single byte sep    */
        /* previous 2 bytes are STD_SPACE_FIGURE used in XFN to compact the display */
#define checktmpStringSep(SEP, a) ( !(   (SEP[1] != 1 && tmpString[a-2] == SEP[0] &&              tmpString[a-1] == SEP[1]             ) \
                                      || (SEP[1] == 1 && tmpString[a-1] == SEP[0]                                                      ) \
                                      || (               tmpString[a-2] == STD_SPACE_FIGURE[0] && tmpString[a-1] == STD_SPACE_FIGURE[1]) \
                                    ))
  char *SEP = SEPARATOR_LEFT;
  int8_t GRPWID = GROUPWIDTH_LEFT;
  bool_t GRP_DISABLED = GROUPLEFT_DISABLED;

  if(strchr(src, '.') || strstr(src, RADIX34_MARK_STRING)) {
    //in XFN decimal mode, a decimal point changes the seps to the right hand style
    SEP = SEPARATOR_RIGHT;
    GRPWID = GROUPWIDTH_RIGHT;
    GRP_DISABLED = GROUPRIGHT_DISABLED;
  }
  int16_t Width_0 = grouped ? stringWidth(SEP, fontToUse, true, true) : 0;
  #if defined(MONITOR_SHOW)
    printf("000: source=%d %d %d [%d] %d %d\n", *source, src[*source-2], src[*source-1], src[*source], src[*source+1], src[*source+2]);
    printf("Width_0 = %d\n", Width_0);
  #endif //MONITOR_SHOW

  int16_t d;
  int16_t dest = 0;
  int16_t sourceReturn = 0;
  for(d=0; d <= (numberOfLines)*SHOWLineSize ; d+=SHOWLineSize) {   //0 to (n-1)+1 one more that the displayed strings, to detect run-over
    tmpString[d] = 0;
  }
  for(d = (startingLine)*SHOWLineSize; d <= (startingLine + (numberOfLines-1+1))*SHOWLineSize; d += SHOWLineSize) { //0 to (n-1)+1 one more that the displayed strings, to detect run-over
    int16_t dCounter = d - (startingLine)*SHOWLineSize;
    //printf("dCounter=%i d=%i startingLine=%i last=%i source=%i dest=%i ...", dCounter, d, startingLine, last, *source, dest);
    dest = dCounter;
    if(!grouped && dCounter == 0 && *source == 0) {         //a string leads its first page with the register name and the opening quote
      xcopy(tmpString, tmpString + 2100, stringByteLength(tmpString + 2100) + 1);
      dest += stringByteLength(tmpString);
      tmpString[dest++] = '\'';
      tmpString[dest] = 0;
    }


    while((*source < last) && (dest < TMP_STR_LENGTH - 6) && (dest - dCounter < SHOWLineSize - 2)) {   //the slot bounds the line as well as the width
      // Add the character(s)
      tmpString[dest] = src[*source] ? src[*source] : '\'';
      int bytesToAdd = 1;

      if(tmpString[dest] & 0x80) {
        tmpString[++dest] = src[++*source];
        bytesToAdd = 2;
        #if defined(MONITOR_SHOW)
          printf("(%u)\n", (uint8_t)((tmpString + (dest))[0]));
        #endif
      }
      tmpString[++dest] = 0;
      (*source)++;

      // Check width validity
      int16_t currentWidth = stringWidth(tmpString + dCounter, fontToUse, true, true);
      int16_t allowedWidth = maxWidth - (dCounter == 0 ? 0 : Width_0);

      if(currentWidth >= allowedWidth) {
        // Width exceeded - remove added character(s) and break
        dest -= bytesToAdd;
        *source -= bytesToAdd;
        tmpString[dest] = 0;
        break;
      }
      // Width is valid

      #if defined(MONITOR_SHOW)
        printf("dCounter = %d, Width_0 =%d, %s : Width=%d <> %d\n", dCounter, Width_0, tmpString + dCounter, currentWidth, allowedWidth);
        printf("02--->d=%i startingLine=%i last=%i source=%i dest=%i wid=%i??maxwid=%i <<:%u ", d, startingLine, last, *source, dest, currentWidth, allowedWidth, dest < TMP_STR_LENGTH - 6);
        printf("03    ==>%c (%u)", ((tmpString + (dest-1))[0]), (uint8_t)((tmpString + (dest-1))[0]));
        if(((uint8_t)((tmpString + (dest-1))[0]) & 0x80) == 0) {
          printf("\n");
        }
      #endif
    }


    #if defined(MONITOR_SHOW)
      printf("  --->d=%i wid=%i\n", d, (int16_t)(stringWidth(tmpString + dCounter, fontToUse, true, true)));
    #endif
    uint8_t cnt = GRPWID+1;
    while(cnt-- != 0 && *source < last && grouped && !GRP_DISABLED ) { //Eat away characters at the end to line, up to and excluding the last seperator.
      if(checktmpStringSep(SEP, dest)) {                     //try the actual sep char, or any other double byte unicode character to split it there. That excludes all ligit digits
        dest--;                                              //line does not end on separator, so reduce the characters until it does
        (*source)--;
      }
      else {
        dest--;       //line ends on a seperator so reduce only the target and let the next line begins onthe number, not separator
        (*source)--;
        if(SEP[0] & 0x80 && SEP[1] != 1) { //line ends on a double byte seperator
          dest--;
          (*source)--;
        }
        break;
      }
    }
    //source sits on the next, not yet printed digit


    #if defined(MONITOR_SHOW)
      printf("AAA: source=%d %d %d [%d] %d %d\n", (uint8_t)*source, (uint8_t)src[*source-2], (uint8_t)src[*source-1], (uint8_t)src[*source], (uint8_t)src[*source+1], (uint8_t)src[*source+2]);
      printf("AAA: dest  =%d %d %d [%d] %d %d\n", (uint8_t)dest  , (uint8_t)tmpString[dest  -2],    (uint8_t)tmpString[dest  -1],    (uint8_t)tmpString[dest  ],    (uint8_t)tmpString[dest  +1],    (uint8_t)tmpString[dest  +2]);
      printf("---: d=%d (startingLine + (numberOfLines-1))*SHOWLineSize=%d\n", d, (startingLine + (numberOfLines-1))*SHOWLineSize);
    #endif //MONITOR_SHOW

    tmpString[dest] = 0;
    if(d == (startingLine + (numberOfLines-1))*SHOWLineSize) {
      sourceReturn = *source; //numberOfLines-1 is the last visible line
    }

    //printf("source=%i dest=%i [..3]=%i %i %i\n", *source, dest, tmpString[dest-2], tmpString[dest-1], tmpString[dest-0]);
    //printf(">>>AA %u %u |%s|\n", d, (uint8_t)tmpString[d], tmpString+d);
    //printf(">>>BB source=%i last=%i dest=%i\n", *source, last, dest);
  }

  *source = sourceReturn;

  #if defined(MONITOR_SHOW)
    printf("###%s###\n", src + dest);
    printf("BBB: source=%d %d %d [%d] %d %d\n", (uint8_t)*source, (uint8_t)src[*source-2], (uint8_t)src[*source-1], (uint8_t)src[*source], (uint8_t)src[*source+1], (uint8_t)src[*source+2]);
    printf("BBB: dest  =%d %d %d [%d] %d %d\n", (uint8_t)dest  , (uint8_t)tmpString[dest  -2],    (uint8_t)tmpString[dest  -1],    (uint8_t)tmpString[dest  ],    (uint8_t)tmpString[dest  +1],    (uint8_t)tmpString[dest  +2]);
  #endif //MONITOR_SHOW
}


static void checkAndEat(int16_t *source, int16_t last, int16_t *dest) {
  uint8_t ix;
  if(*source < last && !GROUPLEFT_DISABLED) {                  //Not in the last line
    for(ix=0; ix<16; ix++) { //Eat away characters at the end to line up the last space
      if((uint8_t)tmpString[(*dest)-2] == (uint8_t)STD_SPACE_PUNCTUATION[0] && (uint8_t)tmpString[(*dest)-1] == (uint8_t)STD_SPACE_PUNCTUATION[1]) break;
      if(tmpString[(*dest)-1] == 32) break;
      (*dest)--;
      (*source)--;
    }
    tmpString[*dest] = 0;
  }
}


static void showShortIntegerLine(calcRegister_t showRegis, int16_t tag, int16_t startOffset, int16_t numLines, bool_t showName) {
  int16_t source, last, d, dest;
  int16_t lastSlot = startOffset + (numLines - 1) * SHOWLineSize;
  const int16_t scratch = 12 * SHOWLineSize;                            //the digits are built from scratch + ERROR_MESSAGE_LENGTH / 2 on, and they end below 2100
  setRegisterTag(showRegis, tag);
  if(showName) {
    viewRegName2(tmpString + scratch);                                  //name at scratch, where the digits are put after it
  }
  else {
    tmpString[scratch] = 0;
  }
  shortIntegerToDisplayString(showRegis, tmpString + scratch + stringByteLength(tmpString + scratch), true, noBaseOverride, SCREEN_WIDTH);
  last = scratch + stringByteLength(tmpString + scratch);
  source = scratch;
  tmpString[startOffset] = 0;
  for(d = startOffset; d <= lastSlot ; d += SHOWLineSize) {
    dest = d;
    tmpString[d] = 0;
    if(dest != startOffset) {
      strcat(tmpString + dest, "  ");
      dest += 2;
    }
    while(source < last && (dest - d) < SHOWLineSize - 2) {
      tmpString[dest] = tmpString[source];
      if(tmpString[dest] & 0x80) {
        tmpString[++dest] = tmpString[++source];
      }
      source++;
      tmpString[++dest] = 0;
    }
    checkAndEat(&source, last, &dest);
  }
}
#endif //OPTION_SHOW



int16_t startingLine = 0;
int16_t IntShowMode = 0;
int16_t source = 0;
uint16_t savedShowRegis = 0;        // the SHOW paging of the page now on screen, kept by storeShowStatus() on every fnC47Show() paint so recallShowStatus() repaints that same page
int16_t savedSource = 0;
int16_t savedStartingLine = 0;
int16_t savedIntShowMode = 0;
#define SHOWAUTO 0
#define SHOWSML 1
#define SHOWTNY 2

void fnC47Show(uint16_t fnShow_param) {
#if defined(OPTION_SHOW)
    uint8_t savedDisplayFormat = displayFormat, savedDisplayFormatDigits = displayFormatDigits;
    uint64_t ssf0 = systemFlags0;
    uint64_t ssf1 = systemFlags1;
    int16_t dest = 0, last = 0, d, i, aa, bb, cc, dd, numberOfLines = 0;

    displayFormat = DF_ALL;
    displayFormatDigits = 0;
    #if defined(OPTION_MX_SHOW)
      // Stash the user format
      showMatrixUserDisplayFormat = savedDisplayFormat;
      showMatrixUserDisplayFormatDigits = savedDisplayFormatDigits;
    #endif // OPTION_MX_SHOW


    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
    switch(fnShow_param) {
      case NOPARAM:
               showSoftmenu(-MNU_SHOW); //continue, don't use 'break'
               source = 0;
               showRegis = REGISTER_X;
               startingLine = 0;
               IntShowMode = SHOWAUTO;
               break;

      case ITM_RS: //change page on SHOW LI, if in StandardFont
               if(getRegisterDataType(showRegis) == dtLongInteger || isXFNShowing(showRegis)) {
                 if(IntShowMode == SHOWTNY) {
                   startingLine = 0;
                   source = 0;
                   IntShowMode = SHOWAUTO;
                 }
                 else if(IntShowMode != SHOWSML) {
                   startingLine = 0;
                   source = 0;
                   IntShowMode = SHOWSML;
                 }
                 else {
                   startingLine += 10;
                   if(startingLine >= 30 || source == last) {
                     startingLine = 0;
                     source = 0;
                     IntShowMode = SHOWTNY;
                   }
                 }
               }
               else if(getRegisterDataType(showRegis) == dtString) {   //a string pages on source alone, one screen at a time, big then standard then tiny
                 if(IntShowMode == SHOWTNY) {
                   source = 0;
                   IntShowMode = SHOWAUTO;
                 }
                 else if(IntShowMode != SHOWSML) {
                   source = 0;
                   IntShowMode = SHOWSML;
                 }
                 else if(source > stringByteLength(REGISTER_STRING_DATA(showRegis))) {   //source passes the length only once the closing quote is printed
                   source = 0;
                   IntShowMode = SHOWTNY;
                 }
               }
               break;

      case ITM_UP1: //was 1
               source = 0;
               startingLine = 0;
               IntShowMode = SHOWAUTO;
               if(showRegis == 9999) {
                 showRegis = REGISTER_X;
               }
               else {
                 if(showRegis >= FIRST_NAMED_VARIABLE + numberOfNamedVariables - 1) {
                   showRegis = FIRST_GLOBAL_REGISTER;
                 }
                 else if(showRegis == LAST_SPARE_REGISTER) {
                   showRegis = FIRST_NAMED_VARIABLE;
                 }
                 else {
                   showRegis++;
                 }

                 while(!regInRange(showRegis) && showRegis < FIRST_NAMED_VARIABLE + numberOfNamedVariables) {
                   showRegis++;
                 }
               }
               #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
                 printf("R=%u TI=%u\n", showRegis, temporaryInformation);
               #endif // PC_BUILD && MONITOR_CLRSCR
               break;

      case ITM_DOWN1: //was 2
               source = 0;
               startingLine = 0;
               IntShowMode = SHOWAUTO;
               if(showRegis == 9999) {
                 showRegis = REGISTER_X;
               }
               else {
                 if(showRegis == FIRST_GLOBAL_REGISTER) {
                   showRegis = FIRST_NAMED_VARIABLE + numberOfNamedVariables - 1;
                 }
                 else if(showRegis == FIRST_NAMED_VARIABLE) {
                   showRegis = LAST_SPARE_REGISTER;
                 }
                 else {
                   showRegis--;
                 }
                 while(!regInRange(showRegis) && showRegis != FIRST_GLOBAL_REGISTER) {
                   showRegis--;
                 }
               }
               #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
                 printf("R=%u TI=%u\n", showRegis, temporaryInformation);
               #endif // PC_BUILD && MONITOR_CLRSCR
               break;
      case ITM_NOP:                                       //Allow fnView to enter a value into Show without changing the register number
               break;
      default:
        break;
    }
    #pragma GCC diagnostic pop

    storeShowStatus();                                 // the switch above has chosen the page; keep its start so a later recallShowStatus() repaints this same page, not the next one

// printf("fnC47Show: fnShow_param=%i startingLine=%i IntShowMode=%i source=%i\n",fnShow_param, startingLine, IntShowMode, source);


    #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
      printf(">>> ---- clearScreenOld from display.c fnC47Show\n");
    #endif // PC_BUILD && MONITOR_CLRSCR
      //      clearScreenOld(!clrStatusBar, clrRegisterLines, !clrSoftkeys); //Clear screen content while NEW SHOW

    SHOW_reset();
    overrideShowBottomLine = 0;                          //the real34 page sets it again below; every other page keeps the standard line at two registers




    #define dtXFN 100
    int selection = getRegisterDataType(showRegis);

    if(isXFNShowing(showRegis)) {
      switch(showRegis) {
        case 90:
        case 93:
        case 96:
        case REGISTER_X:
        case REGISTER_T:
          selection = dtXFN;
          break;
        default:;
      }
    }



    switch(selection) {
      case dtXFN : {
          //XFN Format is real, constructed into a string, into the LI display function
          strcpy(errorMessage, tmpString + 2100);
          if(registerFMAOutputString(showRegis, showRegis == REGISTER_X ? "XY+Z = " :
                                                showRegis == REGISTER_T ? "TA+B = " :
                                                                          "FMA: ",     errorMessage + stringByteLength(errorMessage))) {
            goto XFNentryPoint;
          }
          break;
        }

      case dtLongInteger:

        #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
          printf("SHOW:Longint\n");
        #endif // VERBOSE_SCREEN && PC_BUILD

        strcpy(errorMessage, tmpString + 2100);
        longIntegerRegisterToDisplayString(showRegis, errorMessage + stringByteLength(tmpString + 2100), WRITE_BUFFER_LEN, 25*SCREEN_WIDTH, /*10*50-3*/ 1010, false);  //JM added last parameter: AglyphNumberow LARGELI
XFNentryPoint:

        last = stringByteLength(errorMessage);
        int16_t glyphNumber = stringGlyphLength(errorMessage);

        //printf("glyphNumber %i\n",glyphNumber);

        //LARGE font, one page
        if(IntShowMode == SHOWAUTO){
          if(glyphNumber < 170){ //using 170 as an obvious cutoff. Longer than 170 definately wont work. Shorter must be tried.
            temporaryInformation = TI_SHOW_REGISTER_BIG;
            numberOfLines = 6;
            startingLine = 0;
            int16_t sourcemem = source;
            prepIntoLines(errorMessage, true, last, &source, &numericFont, SCREEN_WIDTH, numberOfLines, startingLine);
            //printf("001 ll=%i source=%i last=%i\n",glyphNumber, source, last);
            if(tmpString[numberOfLines*SHOWLineSize] == 0) {
              break;
            }
            source = sourcemem;
            IntShowMode = SHOWSML; // if not broken out, go smaller
          }
          else {
            IntShowMode = SHOWSML;  // if >170 chars, go smaller
          }
        }


        //STANDARD font, three pages
        if(IntShowMode == SHOWSML) {
          SHOW_reset();
          temporaryInformation = TI_SHOW_REGISTER_SMALL;
          numberOfLines = 10;
          prepIntoLines(errorMessage, true, last, &source, &standardFont, SCREEN_WIDTH, numberOfLines, startingLine);
          if(tmpString[0] != 0) {
            goto goBreak1; //break if first line first character is non-terminator and display
          }
          else {
            startingLine = 0;
            source = 0;
            dest = 0;
            IntShowMode = SHOWTNY;
          }
        }


        //TINY font, one page
        if(IntShowMode == SHOWTNY) {
          SHOW_reset();
          temporaryInformation = TI_SHOW_REGISTER_TINY;
          numberOfLines = min(21, SHOWLineMax);
          startingLine = 0;
          prepIntoLines(errorMessage, true, last, &source, &tinyFont, SCREEN_WIDTH, numberOfLines, startingLine);

goBreak1:

          if(tmpString[numberOfLines*SHOWLineSize]!=0) {                                         // The long integer is too long for the last display string

            int16_t ii = stringLastGlyph(tmpString + (numberOfLines-1)*SHOWLineSize);            // last char of last display string; note that dest is the terminator
            source = stringPrevNumberGlyph(errorMessage, source);                                 // ssource is still pointing to the next unprinted digit: hift source by one, to match the dest

            if(IntShowMode == SHOWSML) {
                while(ii > 10 && (int16_t)((stringWidth(tmpString + (numberOfLines-1)*SHOWLineSize, &standardFont, true, true) + stringWidth(STD_ELLIPSIS, &standardFont, true, true) + stringWidth(STD_SPACE_6_PER_EM, &standardFont, true, true)) >= SCREEN_WIDTH)) {
                  source = stringPrevNumberGlyph(errorMessage, source);
                  tmpString[+ (numberOfLines-1)*SHOWLineSize + ii] = 0;
                  ii = stringPrevNumberGlyph(tmpString + (numberOfLines-1)*SHOWLineSize, ii);
                }
            }

            xcopy(tmpString + (numberOfLines-1)*SHOWLineSize + ii, STD_ELLIPSIS, 2);        // * Ellipsis needes 6perEM space to line up with two digitss
            ii += 2;                                                                        // *
            xcopy(tmpString + (numberOfLines-1)*SHOWLineSize + ii, STD_SPACE_6_PER_EM, 2);  // *
            ii += 2;                                                                        // *
            tmpString[(numberOfLines-1)*SHOWLineSize + ii++] = 0;                           // *
          }
        }
        break;

      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34:                                                         // the digits show like a real; the unit expression takes its own line
      #endif // OPTION_UNIT_ALGEBRA
      case dtReal34:
        #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
          printf("SHOW:Real\n");
        #endif // VERBOSE_SCREEN && PC_BUILD
        temporaryInformation = TI_SHOW_REGISTER_BIG;
        int16_t angleM = getRegisterAngularMode(showRegis);
        if(angleM == amDMS) {
          angleM = amDegree;
        }
        real34ToDisplayString(REGISTER_REAL34_DATA(showRegis), angleM, tmpString + 2100+stringByteLength(tmpString + 2100), &numericFont, SCREEN_WIDTH * 2, 34, !LIMITEXP, !FRONTSPACE, NOIRFRAC);
        last = 2100 + stringByteLength(tmpString + 2100);
        source = 2100;
        for(d=0; d<=3*SHOWLineSize ; d+=SHOWLineSize) {
          dest = d;
          tmpString[d] = 0;
          while(source < last && stringWidth(tmpString + d, &numericFont, true, true) <= SCREEN_WIDTH - 8*2-5) {
            //check if a full triplet of digits will fit otherwise break line
            if((tmpString[source] == SEPARATOR_LEFT[0] && (SEPARATOR_LEFT[1]==1 ? true : tmpString[source + 1] == SEPARATOR_LEFT[1])     ) ||
               (tmpString[source] == SEPARATOR_RIGHT[0] && (SEPARATOR_RIGHT[1]==1 ? true : tmpString[source + 1] == SEPARATOR_RIGHT[1]) )) {
              aa = source;
              if(tmpString[aa] & 0x80) aa += 2;
              if(tmpString[aa] & 0x80) aa += 2;
              if(tmpString[aa] & 0x80) aa += 2;
              if(tmpString[aa] & 0x80) aa += 2;
              char tmpString20[20];
              tmpString20[0] = 0;
              xcopy(tmpString20, tmpString + source, aa - source);
              tmpString20[aa - source] = 0;
              if(stringWidth(tmpString + d, &numericFont, true, true) + stringWidth(tmpString20, &numericFont, true, true) > SCREEN_WIDTH - 8*2-5) {
                break;
              }
            }

            tmpString[dest] = tmpString[source];
            if(tmpString[dest] & 0x80) {
              tmpString[++dest] = tmpString[++source];
            }
            source++;
            tmpString[++dest] = 0;
          }
        }

        #if defined(OPTION_UNIT_ALGEBRA)
        if(getRegisterDataType(showRegis) == dtUnitReal34) {
          tmpString[4 * SHOWLineSize] = '_';                                     // the underscore the stack shows between the digits and the unit
          unitToDisplayString(REGISTER_UNIT_BLOB(showRegis), tmpString + 4 * SHOWLineSize + 1);
          break;
        }
        #endif // OPTION_UNIT_ALGEBRA
        if(getRegisterAngularMode(showRegis) != amNone) {
          aa = 0;
          bb = 0;
          cc = 0;
          dd = 0;
          switch(getRegisterAngularMode(showRegis)) {
            case amDegree: aa = amDMS;    bb = amRadian; cc = amMultPi; dd = amGrad;   break;
            case amRadian: aa = amMultPi; bb = amDegree; cc = amDMS;    dd = amGrad;   break;
            case amGrad:   aa = amDegree; bb = amDMS;    cc = amRadian; dd = amMultPi; break;
            case amMultPi: aa = amRadian; bb = amDegree; cc = amDMS;    dd = amGrad;   break;
            case amDMS:    aa = amDMS;    bb = amRadian; cc = amMultPi; dd = amGrad;   break;  //note amDMS displays the same way as amDegree, to show all 34 digits in the top line
            default: ;
          }

          overrideShowBottomLine = 40;     //from bototm, total 5
          printXSHOW(aa, 2*SHOWLineSize, displayFormat, displayFormatDigits, dtReal34, false);
          printXSHOW(bb, 3*SHOWLineSize, displayFormat, displayFormatDigits, dtReal34, false);
          printXSHOW(cc, 4*SHOWLineSize, displayFormat, displayFormatDigits, dtReal34, false);
          printXSHOW(dd, 5*SHOWLineSize, displayFormat, displayFormatDigits, dtReal34, false);
        }
        else {
          overrideShowBottomLine = 30;    // from bottom, total 5
          setSystemFlag(FLAG_ENGOVR);
          printXSHOW(amNone, 3*SHOWLineSize, DF_SF, 6, dtReal34, false);
          printXSHOW(amNone, 4*SHOWLineSize, DF_UN, 3, dtReal34, false);
          printXSHOW(amNone, 5*SHOWLineSize, DF_SCI, 3, dtReal34, false);
        }
        break;

      case dtComplex34:
        #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
          printf("SHOW:Complex\n");
        #endif // VERBOSE_SCREEN && PC_BUILD
        temporaryInformation = TI_SHOW_REGISTER_BIG;

        complex34ToDisplayString(REGISTER_COMPLEX34_DATA(showRegis), tmpString, &numericFont, 2000, 34, LIMITEXP, FRONTSPACE, NOIRFRAC, getComplexRegisterAngularMode(showRegis), getComplexRegisterPolarMode(showRegis), getRegisterExpStep(showRegis));
        for(i=stringByteLength(tmpString) - 1; i>0; i--) {
          if(tmpString[i] == 0x08) { //change punctuation space to EM4
            tmpString[i] = 0x05;
          }
        }

        //copy result into destination 2100 (label already in 2100-2102)
        last = 2100;
        while(tmpString[last]) {
          last++;
        }
        xcopy(tmpString + last, tmpString + 0,  strlen(tmpString + 0) + 1);
        tmpString[0] = 0;


        int32_t strWid = stringWidth(tmpString + 2100, &numericFont, true, true);
        d = 2100;
        int16_t hadFirstRealDigit = 0;
        while( d < 2100 + stringByteLength(tmpString + 2100)) {
          if(hadFirstRealDigit == 0 && tmpString[d] >= '0' && tmpString[d] <='9') {
            hadFirstRealDigit = d - 2100;
          }
          if(hadFirstRealDigit > 0 && (tmpString[d] == '+' || tmpString[d] == '-')) {
            break;
          }
          d = 2100 + stringNextGlyph(tmpString + 2100, d - 2100);
        }
        int8_t tmpp = tmpString[d];
        tmpString[d] = 0;
        int32_t strWidReal = stringWidth(tmpString + 2100, &numericFont, true, true);
        tmpString[d] = tmpp;
        int32_t strWidImag = stringWidth(tmpString + d, &numericFont, true, true);
        int32_t strWidCur = 0;
        bool_t changedOverToImag = false;

        //printf("\ntmpString: %i %s %i %i %i\n",hadFirstRealDigit, tmpString + 2100, strWid, strWidReal, strWidImag);
        //printStringToConsole(tmpString + 2100, "tmpStr ", "\n");

        //write 2100+ into four lines, 0+ to 750+
        last = 2100 + stringByteLength(tmpString + 2100);
        source = 2100;
        for(d=0; d<=3*SHOWLineSize ; d+=SHOWLineSize) {
          dest = d;
          tmpString[d] = 0;
          while(source < last && stringWidth(tmpString + d, &numericFont, true, true) <= SCREEN_WIDTH - 8*2-5) {
            tmpString[dest] = tmpString[source];
            if(tmpString[dest] & 0x80) {
              tmpString[++dest] = tmpString[++source];
            }
            source++;
            tmpString[++dest] = 0;

            #define strWidLim ((55*(changedOverToImag ? (strWidImag) : (strWidReal)))/100)

            strWidCur = stringWidth(tmpString + d, &numericFont, true, true);

            if((strWidCur >= SCREEN_WIDTH-60 && strWidCur > strWidLim) && (uint8_t)tmpString[source-2] == 160 && (uint8_t)tmpString[source-1]==5) {
              break;   // breaking on seps
            }
            if(d == 0 && source - 2100 > hadFirstRealDigit && strWid > SCREEN_WIDTH && ( !(getComplexRegisterPolarMode(showRegis) == amPolar) && (tmpString[source]=='+' || tmpString[source]=='-'))) {
              break;     // break before the + -)
            }
            if(source - 2100 > hadFirstRealDigit && ((uint8_t)tmpString[source]=='+' || (uint8_t)tmpString[source+1]=='-')) {
              changedOverToImag = true;
            }
            if(d>0 &&
              (    ( !(getComplexRegisterPolarMode(showRegis) == amPolar) && (tmpString[source]=='+' || tmpString[source]=='-'))       //break before the + -
                   || (stringWidth(tmpString + d, &numericFont, true, true) >= (SCREEN_WIDTH*4)/5 && (uint8_t)tmpString[source]==RADIX34_MARK_STRING[0] && (uint8_t)tmpString[source+1]==RADIX34_MARK_STRING[1])  //break before the radix
                   || (getSystemFlag(FLAG_CPXMULT) && (uint8_t)tmpString[source]==COMPLEX_UNIT[0] && (uint8_t)tmpString[source+1]==COMPLEX_UNIT[1])  //break before the complex operator
              ) ) {
              break;
            }
          }
        }

        overrideShowBottomLine = 20;   //2 from bottom, total 5
        setSystemFlag(FLAG_ENGOVR);
        printXSHOW(amNone, 4*SHOWLineSize, DF_SF, 4, dtComplex34, true);
        printXSHOW(amNone, 5*SHOWLineSize, DF_SF, 4, dtComplex34, false);

        //if(tmpString[300]==0) {                          //shift up if line is empty
        //  //vv new       strcpy(tmpString + 300, tmpString + 600);
        //  xcopy(tmpString + 300, tmpString + 600,  min(300, strlen(tmpString + 600) + 1));
        //  //vv new        strcpy(tmpString + 600, tmpString + 900);
        //  xcopy(tmpString + 600, tmpString + 900,  min(300, strlen(tmpString + 900) + 1));
        //  tmpString[900] = 0;
        //}

        //if(tmpString[600]==0) {                          //shift up if line is empty
        //  //vv new        strcpy(tmpString + 600, tmpString + 900);
        //  xcopy(tmpString + 600, tmpString + 900,  min(300, strlen(tmpString + 900) + 1));
        //  tmpString[900] = 0;
        //}

        break;

      case dtShortInteger:
        #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
          printf("SHOW:Shortint\n");
        #endif // VERBOSE_SCREEN && PC_BUILD
        temporaryInformation = TI_SHOW_REGISTER_BIG;

        int16_t aa2 = 0, aa3 = 0, aa4 = 0, aa5 = 0;
        aa = getRegisterTag(showRegis);
        switch(aa) {
          case  2: aa2 =  8;  aa3 = 10;  aa4 = 16;  aa5 = aa;  break;   //skip 2
          case  4: aa2 =  2;  aa3 =  8;  aa4 = 16;  aa5 = aa;  break;   //drop 10 (keep 2 8 16)
          case  8: aa2 =  2;  aa3 = 10;  aa4 = 16;  aa5 = aa;  break;   //skip 8
          case 10: aa2 =  2;  aa3 =  8;  aa4 = 16;  aa5 = aa;  break;   //skip 10
          case 16: aa2 =  2;  aa3 =  8;  aa4 = 10;  aa5 = aa;  break;   //skip 16
          case  3:
          case  5:
          case  6:
          case  7:
          case  9:
          case 11:
          case 12:
          case 13:
          case 14:
          case 15: aa2 =  2;  aa3 = 10;  aa4 = 16;  aa5 = aa;  break;   //drop 8 (keep 2 10 16)
          default:;
        }
        showShortIntegerLine(showRegis, aa2,              0, 2, true );  //first non-actual base on lines 0+1 with name prefix
        showShortIntegerLine(showRegis, aa3, 2*SHOWLineSize, 1, false);  //line 2
        showShortIntegerLine(showRegis, aa4, 3*SHOWLineSize, 1, false);  //line 3
        showShortIntegerLine(showRegis, aa5, 4*SHOWLineSize, 2, false);  //actual base on line 4

        setRegisterTag(showRegis, aa);
        break;

      case dtTime:
        //SHOW_reset();
        strcpy(tmpString, tmpString + 2100);
        temporaryInformation = TI_SHOW_REGISTER_BIG;
        timeToDisplayString(showRegis, tmpString + stringByteLength(tmpString + 2100), true);
        break;

      case dtDate:
        //SHOW_reset();
        strcpy(tmpString, tmpString + 2100);
        temporaryInformation = TI_SHOW_REGISTER_BIG;
        dateToDisplayString(showRegis, tmpString + stringByteLength(tmpString + 2100));
        break;


      case dtString:
        #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
          printf("SHOW:String\n");
        #endif // VERBOSE_SCREEN && PC_BUILD

        last = stringByteLength(REGISTER_STRING_DATA(showRegis)) + 1;        //one past the string, where the terminator prints as the closing quote

        if(IntShowMode == SHOWAUTO) {                                        //the big font keeps the string up to four lines
          temporaryInformation = TI_SHOW_REGISTER_BIG;
          numberOfLines = 4;
          prepIntoLines(REGISTER_STRING_DATA(showRegis), false, last, &source, &numericFont, SCREEN_WIDTH, numberOfLines, 0);
          if(tmpString[numberOfLines*SHOWLineSize] == 0) {
            break;
          }
          source = 0;
          IntShowMode = SHOWSML;
        }

        if(IntShowMode == SHOWSML) {
          temporaryInformation = TI_SHOW_REGISTER_SMALL;
          numberOfLines = 10;
          prepIntoLines(REGISTER_STRING_DATA(showRegis), false, last, &source, &standardFont, SCREEN_WIDTH, numberOfLines, 0);
        }
        else {
          temporaryInformation = TI_SHOW_REGISTER_TINY;
          numberOfLines = 20;                                                //21 are drawn, but a 21st run-over slot sits past tmpString; 20 lines take 1180 glyphs
          prepIntoLines(REGISTER_STRING_DATA(showRegis), false, last, &source, &tinyFont, SCREEN_WIDTH, numberOfLines, 0);
        }

        if(tmpString[numberOfLines*SHOWLineSize] != 0) {                     //more to come: the last visible line ends in an ellipsis and R/S brings the next page
          const font_t *pageFont = (temporaryInformation == TI_SHOW_REGISTER_SMALL) ? &standardFont : &tinyFont;
          d = (numberOfLines-1)*SHOWLineSize;
          i = stringByteLength(tmpString + d);
          while(i > 0 && (i > SHOWLineSize - 7 || stringWidth(tmpString + d, pageFont, true, true) + stringWidth(STD_ELLIPSIS, pageFont, true, true) >= SCREEN_WIDTH)) {
            i = stringPrevGlyph(tmpString + d, i);
            tmpString[d + i] = 0;
            source = stringPrevGlyph(REGISTER_STRING_DATA(showRegis), source);   //a glyph the ellipsis displaces is printed again on the next page
          }
          xcopy(tmpString + d + i, STD_ELLIPSIS, 2);
          tmpString[d + i + 2] = 0;
        }
        break;


      case dtConfig:
        temporaryInformation = TI_SHOW_REGISTER_BIG;
        xcopy(tmpString, "Configuration data", 19);
        break;

      case dtReal34Matrix:
      case dtComplex34Matrix:
        clearScreenOld(!clrStatusBar, clrRegisterLines, clrSoftkeys);
        dispM(showRegis, tmpString + 2100);                   //then display the matrix
        drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_T_LINE-4);
        hourGlassIconEnabled = false;                         //clear hourglass as refresh below is skipped
        showHideHourGlass();
        screenUpdatingMode |= (SCRUPD_MANUAL_MENU | SCRUPD_MANUAL_STACK);   //the matrix is drawn here, refresh to leave the stack and menu
        temporaryInformation = TI_SHOWNOTHING;                //then tell the system it is in show nothing mode,
        if(programRunStop == PGM_RUNNING) {   //this needs to be checked - maybe needed for all show items not only here
          refreshScreen(150);
          fnPause(10);
          temporaryInformation = TI_NO_INFO;
        }
        break;


      default:
        temporaryInformation = TI_NO_INFO;
        displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          sprintf(errorMessage, "cannot SHOW %s%s", tmpString + 2100, getRegisterDataTypeName(showRegis, true, false));
          moreInfoOnError("In function fnC47Show:", errorMessage, NULL, NULL);
        #endif
        return;
    }


    displayFormat = savedDisplayFormat;
    displayFormatDigits = savedDisplayFormatDigits;
    systemFlags0 = ssf0;
    systemFlags1 = ssf1;

    refreshScreen(153);

    #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
      printf("SHOW:Done |%s|\n", tmpString);
    #endif

#else
    fnView(REGISTER_X); // Re-direct to use VIEW instead. No more accuracy though
#endif // !OPTION_SHOW
}

void storeShowStatus(void) {     //keep the SHOW paging of the page now on screen, so recallShowStatus() can repaint that same page after a capture or a preview label overwrote it
  savedShowRegis = showRegis;
  savedSource = source;
  savedStartingLine = startingLine;
  savedIntShowMode = IntShowMode;
}

void recallShowStatus(void) {    //put back the paging storeShowStatus() kept; fnC47Show(ITM_NOP) then re-renders the page that was on screen, from its own start
  showRegis = savedShowRegis;
  source = savedSource;
  startingLine = savedStartingLine;
  IntShowMode = savedIntShowMode;
}

void _view(uint16_t regist) {
  if(regInRange(regist)) {
    currentViewRegister = regist;
    temporaryInformation = TI_VIEW_REGISTER;
    if(programRunStop == PGM_RUNNING) {
      screenUpdatingMode &= ~(SCRUPD_MANUAL_STATUSBAR | SCRUPD_SKIP_STATUSBAR_ONE_TIME);
      refreshScreen(151);
//      temporaryInformation = TI_NO_INFO;  //JM removed to signal to STOP, so that STOP does not clear the screen after VIEW
    }
  }
}

void fnView(uint16_t regist) {
  _view(regist);
  #if defined(OPTION_IR_PRINTING)
    printViewAview(ITM_VIEW, regist);
  #endif //OPTION_IR_PRINTING
}

void fnAview(uint16_t regist) {
  _view(regist);
  #if defined(OPTION_IR_PRINTING)
    printViewAview(ITM_AVIEW, regist);
  #endif //OPTION_IR_PRINTING
}

void fnPrompt(uint16_t regist) {
  _view(regist);
  #if defined(OPTION_IR_PRINTING)
    printInputPrompt(ITM_PROMPT, regist);
  #endif //OPTION_IR_PRINTING
  fnStopProgram(NOPARAM);
}
