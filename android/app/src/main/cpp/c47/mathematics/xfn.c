// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#include "c47.h"


// Replacement Taylor sin/cos/tan function for high accuracy
// Capable of 1071 digit input and a final accuracy parameter, being the number of required digits.
// Only the mod reduction needs double the digits. The Taylor function uses 1071 only, and the internal angle manipulation (and reduction) is on 1071.
// The major bignumber reduction must be done outside Taylor

#undef DEBUG_XFN
#undef DEBUGRESULT_ONLY_XFN

#if !defined(PC_BUILD)
  #undef DEBUG_XFN
  #undef DEBUGRESULT_ONLY_XFN
#endif


#if !defined(OPTION_XFN_1000)
  void fnXfnIndirect(uint16_t registerNo, uint16_t function) {
  }
  void fnXXfn(uint16_t function) {
  }
  void fnXSHOW(uint16_t unusedButMandatoryParameter) {
  }
  bool_t registerFMAOutputString(calcRegister_t regist, char* prefix, char *displayString) {
  return 0;
  }
  void fnXXfn_ToDEG               (uint16_t registerNo) {
  }
  void fnXXfn_ToRAD               (uint16_t registerNo) {
  }
  void fnXXfn_sin                 (uint16_t registerNo) {
  }
  void fnXXfn_cos                 (uint16_t registerNo) {
  }
  void fnXXfn_tan                 (uint16_t registerNo) {
  }
  void fnXXfn_pi                  (uint16_t registerNo) {
  }
  void fnXXfn_atan2               (uint16_t registerNo) {
  }
  void fnXXfn_arcsin              (uint16_t registerNo) {
  }
  void fnXXfn_arccos              (uint16_t registerNo) {
  }
  void fnXXfn_arctan              (uint16_t registerNo) {
  }
  void fnXXfn_LN                  (uint16_t registerNo) {
  }
  void fnXXfn_LOG                 (uint16_t registerNo) {
  }
  void fnXXfn_EXP                 (uint16_t registerNo) {
  }
  void fnXXfn_10X                 (uint16_t registerNo) {
  }
  void fnXXfn_POWER               (uint16_t registerNo) {
  }
  void fnXXfn_SQRT                (uint16_t registerNo) {
  }
  void fnXXfn_1ONX                (uint16_t registerNo) {
  }
  void fnXXfn_ADD                 (uint16_t registerNo) {
  }
  void fnXXfn_SUB                 (uint16_t registerNo) {
  }
  void fnXXfn_MULT                (uint16_t registerNo) {
  }
  void fnXXfn_DIV                 (uint16_t registerNo) {
  }
  void fnXXfn_MOD                 (uint16_t registerNo) {
  }
  void fnXXfn_MODANG              (uint16_t registerNo) {
  }
  void fnXXfn_TO                  (uint16_t registerNo) {
  }
  void fnXXfn_DRG                 (uint16_t registerNo) {
  }
  void fnXXfn_SQR                 (uint16_t registerNo) {
  }
  void fnXXfn_YRTX                (uint16_t registerNo) {
  }
  void fnXXfn_RDP                 (uint16_t digits) {
  }
  void fnXXfn_RSD                 (uint16_t digits) {
  }
  void fnXXfn_CHS                 (uint16_t registerNo) {
  }
  void fnXXfn_ABS                 (uint16_t registerNo) {
  }
  void fnXXfn_toREAL              (uint16_t registerNo) {
  }


#else //OPTION_XFN_1000


  #define debugLongNumberLimit       100
  #define modulus(a)                 (a == amRadian ? const2139_2pi : a == amDegree || a == amDMS ? const_360 : a == amGrad ? const_400 : a == amMultPi ? const_2 : const_1)

  static void C47Cvt2RadSinCosTan1071(real_t *an, angularMode_t angularMode, real_t *sinOut, real_t *cosOut, real_t *tanOut, realContext_t *realContext) {
    explicitTaylorIterVisibilitySelection = true;
    C47_WP34S_Cvt2RadSinCosTan(an, angularMode, sinOut, cosOut, tanOut, realContext);
  }
  static void C47_WP34S_Asin1071(real_t *x, real_t *angle, realContext_t *realContext) {
    explicitTaylorIterVisibilitySelection = true;
    C47_WP34S_Asin(x, angle, realContext);
  }
  static void C47_WP34S_Acos1071(real_t *x, real_t *angle, realContext_t *realContext) {
    explicitTaylorIterVisibilitySelection = true;
    C47_WP34S_Acos(x, angle, realContext);
  }
  static void C47_WP34S_Atan1071(real_t *x, real_t *angle, realContext_t *realContext) {
    explicitTaylorIterVisibilitySelection = true;
    C47_WP34S_Atan(x, angle, realContext);
  }
  static void C47_WP34S_Atan2_1071(real_t *y, real_t *x, real_t *atan, realContext_t *realContext) {
    explicitTaylorIterVisibilitySelection = true;
    C47_WP34S_Atan2(y, x, atan, realContext);
  }



// Python code to check XFN
// import mpmath
//
// # Set VERY high precision for intermediate calculations
// mpmath.mp.dps = 5000  # Much higher than needed for intermediate work
// print("Computing with ultra-high precision...")
//
// # Your large number - use exact string representation
// big_num_str = '828750482128618081847748861163357'
// big_num = mpmath.mpf(big_num_str)
// power_of_ten = mpmath.mpf(10) ** 958
// full_number = big_num * power_of_ten
// offset = mpmath.mpf('0.01')
// total = full_number + offset
//
// # Calculate 2π with very high precision
// two_pi = 2 * mpmath.pi
// print("Step 2: 2π computed with high precision")
//
// # Critical: Use fmod for better numerical stability with large numbers
// mod_result = mpmath.fmod(total, two_pi)
// print("Step 3: Modulo operation completed")
//
// # Calculate sine
// result = mpmath.sin(mod_result)
// print("Step 4: Sine computed")
//
// # Display intermediate results for verification
// print(f"\nIntermediate mod result (first 1070 digits):")
// print(mpmath.nstr(mod_result, 1071))
//
// print(f"\nFinal sine result (1071 decimal places):")
// # Set final output precision to exactly 1071
// final_result = mpmath.nstr(result, 1071)
// print(final_result)
//
// # Verification: compute sin of just the mod result again
// verification = mpmath.sin(mod_result)
// print(f"\nVerification (should match above):")
// print(mpmath.nstr(verification, 1071))



// sine(828750482128618081847748861163357*1E958 + 0.01)
//
// PYTHON
// Intermediate mod result (first 1070 digits):
// 0.00999999999999999999999999999999991814885893445064422653625528425365316545581953952090469113185628665043733893027080294246576255799624916492090580928341203716963235919507905294264589743146454719532618107341558043169524829017019655050718265859153945024514576959509785098429870467904362402857871970677952284363621425264416384163752566897684332098917619947601931690757044690385178939900639461872624431478968452883037867524595065030330527898870393637804585537512849811147957563083468262913096446074534997011144137575125252181183986245469624315826513790029251505353196858731095651770471821186268165128873540403080943374132678037356016006569941578455819530923337651576168203877996886921302863909892834074235217412636488459607831326808030515844522014285588168489372383240038783267970114902284801153209292440939018522158301093396953707532538635258467568427681542439856158318232971025114920529175544937676510041211042672855284774409177480736721294429908611370473686953902734260514642574760872988949248409864440172671518055632351184646717593537629145137124203303517899831871579423177
// Final sine result (1071 decimal places):
// 0.00999983333416666468254243826909964719191584275956241665060790038109737751943136062939182678813774992554629473229750332370715621490346771274042364260733481207579930091833666676865890516708312946658232415495074187566808782438690170848819366309250557240217689230883539964588501343345942503424345401918092640381708871245561262047626890390014927053715590184931856775150614365468723544769684479980591372101638466376032901017889632492616369602918954241317181784298429785029919065092556265136383832781265412371057494279679338767411538542308606925978688772822504718716194090443738323711329780142274102858347138370409683460820768287949200219622288621626395908529914668913564803675082144201652535388459730308277315146734661602328132581896297324525376510542274221570889669260386819583302831170951465269835060685433596401023466236694429027943523078704870353804056216760518070198456557633718920657033656393388926507047300101643252827101266993919619632371422883695358328510790801517693915153363916841513959977838611691213280308131376074641588281164896256764878574949537949167383853119218
//
// Taylor 2139, WP34S_BigMod & WP34S_Mod the same: Full accuracy 1071 digits !!!
// C47 REDUCED ANGLE
// 0.00999999999999999999999999999999991814885893445064422653625528425365316545581953952090469113185628665043733893027080294246576255799624916492090580928341203716963235919507905294264589743146454719532618107341558043169524829017019655050718265859153945024514576959509785098429870467904362402857871970677952284363621425264416384163752566897684332098917619947601931690757044690385178939900639461872624431478968452883037867524595065030330527898870393637804585537512849811147957563083468262913096446074534997011144137575125252181183986245469624315826513790029251505353196858731095651770471821186268165128873540403080943374132678037356016006569941578455819530923337651576168203877996886921302863909892834074235217412636488459607831326808030515844522014285588168489372383240038783267970114902284801153209292440939018522158301093396953707532538635258467568427681542439856158318232971025114920529175544937676510041211042672855284774409177480736721294429908611370473686953902734260514642574760872988949248409864440172671518055632351184646717593537629145137124203303517899831871579423177
// C47 Sine
// 0.00999983333416666468254243826909964719191584275956241665060790038109737751943136062939182678813774992554629473229750332370715621490346771274042364260733481207579930091833666676865890516708312946658232415495074187566808782438690170848819366309250557240217689230883539964588501343345942503424345401918092640381708871245561262047626890390014927053715590184931856775150614365468723544769684479980591372101638466376032901017889632492616369602918954241317181784298429785029919065092556265136383832781265412371057494279679338767411538542308606925978688772822504718716194090443738323711329780142274102858347138370409683460820768287949200219622288621626395908529914668913564803675082144201652535388459730308277315146734661602328132581896297324525376510542274221570889669260386819583302831170951465269835060685433596401023466236694429027943523078704870353804056216760518070198456557633718920657033656393388926507047300101643252827101266993919619632371422883695358328510790801517693915153363916841513959977838611691213280308131376074641588281164896256764878574949537949167383853119215
//
// Taylor 1071, WP34S_BigMod & WP34S_Mod the same: accuracy 80 digits !!!


// ******************************************************
// ** XFN: Full 1071 digit Math, 2139 internal mod reduction
// ** XFN reg with the command to be executed in X in a string COS, SIN, PI, etc.
// ** input register reg, reg+1, and X
// ** Reg   : Real / Longinteger containing the real multiplier, typically the exponent 1E-234, but could be any real multiplier
// ** Reg+1 : Longinteger containing the 1000 digit mantissa
// ** Reg+2 : Real addtion after multiplication
// ** output register X & Y & Z (the command in X is dropped)
// ** if the input register reg = Y, YZT will be dropped.
// ** Typ: SIN( Y*Z+T ) or SIN (r00*r01+r02) or SIN (M*N+O)
// **
// ******************************************************


void fnXShow(uint16_t unusedButMandatoryParameter) {
  showSoftmenu(-MNU_XXFCNS);
  fnC47Show(NOPARAM);
}


#define maxAllowedDigits  1000
#define maxContextDigits  1071


int32_t xfnTargetDigits(void) {
  return (xSignificantDigits == 0 || xSignificantDigits > 1034) ? 1034 : xSignificantDigits;  // XSDIGS target, 0 means the default 1034, the same rule as the clip
}

int32_t xfnWorkingDigits(void) {
  return xfnTargetDigits() + (maxContextDigits - 1034);  // the target plus the guard, so the default XSDIGS 1034 computes at 1071 as before
}


int32_t realGetDigits(const real_t *x) {
  return realStoredDigits(x);
}

void decomposeReal(const real_t *x, longInteger_t integerPart, real_t *fractionalPart, realContext_t *c) {
    // integer part has at most maxAllowedDigits (1000) digits
    #if defined(DEBUG_XFN)
      realToString(x, tmpString);
      tmpString[debugLongNumberLimit] = 0;
      printf("decomposeReal 000: input: %s\n", tmpString);
    #endif //DEBUG_XFN
//--------//--------//--------//--------//-------- pre-check on original x
    if(realIsSpecial(x) || realIsZero(x)) {
      goto returnUnity;
    }
    int32_t digits = realGetDigits(x);
    digits = (digits < c->digits) ? digits : c->digits;   // smaller of reported digits or context precision
    if(digits <= 34) {                                    // if the data fits a real, assign the integer to 1
      goto returnUnity;
    }

//--------//--------//--------//--------//-------- normalize using realPlus() and re-check if it fits
    REAL_T_PTR(mantissa, 1071);
    realPlus(x, mantissa, c);
    int32_t actualDigits = realGetDigits(mantissa);      // Get actual significant digits after normalization
    if(actualDigits <= 34 || realIsZero(mantissa)) {     // Fits in real34: integer = 1, fractional = original
      goto returnUnity;
    }

//--------//--------//--------//--------//-------- adjust mantissa to form integer 'mantissa'
    int32_t actualExponent = realGetExponent(mantissa);  // For numbers with >34 digits: extract all significant digits as integer, up to 1000
    if(actualDigits > maxAllowedDigits) {
      actualDigits = maxAllowedDigits;
    }
    int32_t scaleAmount = actualDigits - 1 - actualExponent;  // Scale to make all digits into integer
    realAdjustExponent(mantissa, scaleAmount);
    realContext_t cc = *c;                                    // convert scaled mantissa to integral part
    cc.round = DEC_ROUND_HALF_UP;
    cc.status = 0;                                            // decNumberToIntegralExact folds the incoming status into its result, and an error flag turns it into NaN
    decNumberToIntegralExact(mantissa, mantissa, &cc);
    realSetPositiveSign(mantissa);
    if(realIsZero(mantissa)) {
      goto returnUnity;
    }

    int32_t fullIntLen = realGetDigits(mantissa) + realGetUnadjustedExponent(mantissa);
    realReduce(mantissa, mantissa, &cc);
    int32_t redDigits = realGetDigits(mantissa);
    const realHeader_t *mHdr = TO_REAL_HEADER(mantissa);
    int32_t topUnit = (mHdr->digits + DECDPUN - 1) / DECDPUN - 1;
    uInt32ToLongInteger((uint32_t)mantissa->lsu[topUnit], integerPart);
    for(int32_t uIdx = topUnit - 1; uIdx >= 0; uIdx--) {
      longIntegerMultiplyUInt(integerPart, 1000, integerPart);
      longIntegerAddUInt(integerPart, (uint32_t)mantissa->lsu[uIdx], integerPart);
    }
    realSetUnadjustedExponent(mantissa, 0);                   // mantissa = integerPart, in the form convertLongIntegerToReal gives it

    if(actualExponent >= 0 && actualExponent <= 34 && fullIntLen > actualExponent && redDigits < actualExponent + 1) {
      uint32_t padZeros = (uint32_t)(actualExponent + 1 - redDigits);
      longInteger_t tenPad;
      longIntegerInit(tenPad);
      longIntegerPowerUIntUInt(10, padZeros, tenPad);
      mpz_mul(integerPart, integerPart, tenPad);
      longIntegerFree(tenPad);
      convertLongIntegerToReal(integerPart, mantissa, c);
    }

    realDivide(x, mantissa, fractionalPart, &ctxtReal75);     // the only caller rounds the quotient to 75 digits
    return;

returnUnity:
    uInt32ToLongInteger(1, integerPart);
    realCopy(x, fractionalPart);
    #if defined(DEBUG_XFN)
      realToString(fractionalPart, tmpString);
      tmpString[debugLongNumberLimit] = 0;
      printf("decomposeReal 003: fractionalPart: %s\n", tmpString);
    #endif //DEBUG_XFN
    return;
}



  #define NOANG       200
  #define FORCEANG    201

typedef struct {
  int function_id;
  int function_type;
  int function_angle;
} FunctionLookup;


  TO_QSPI static const FunctionLookup FUNCTION_TABLE[] = {
      { ITM_pi_XFN     , FT_NILADIC, NOANG},
      { ITM_TO_XFN     , FT_SINGLEX, NOANG},  //special case where hte function drops one register
      { ITM_DEG2_XFN   , FT_MONADIC, NOANG},
      { ITM_RAD2_XFN   , FT_MONADIC, NOANG},
      { ITM_sin_XFN    , FT_MONADIC, FORCEANG},
      { ITM_cos_XFN    , FT_MONADIC, FORCEANG},
      { ITM_tan_XFN    , FT_MONADIC, FORCEANG},
      { ITM_arcsin_XFN , FT_MONADIC, NOANG},
      { ITM_arccos_XFN , FT_MONADIC, NOANG},
      { ITM_arctan_XFN , FT_MONADIC, NOANG},
      { ITM_LN_XFN     , FT_MONADIC, NOANG},
      { ITM_LOG_XFN    , FT_MONADIC, NOANG},
      { ITM_EXP_XFN    , FT_MONADIC, NOANG},
      { ITM_10X_XFN    , FT_MONADIC, NOANG},
      { ITM_SQRT_XFN   , FT_MONADIC, NOANG},
      { ITM_MODANG_XFN , FT_MONADIC, FORCEANG},
      { ITM_1ONX_XFN   , FT_MONADIC, NOANG},
      { ITM_DRG_XFN    , FT_MONADIC, NOANG},
      { ITM_SQR_XFN    , FT_MONADIC, NOANG},
      { ITM_RDP_XFN    , FT_MONADIC, NOANG},
      { ITM_RSD_XFN    , FT_MONADIC, NOANG},
      { ITM_CHS_XFN    , FT_MONADIC, NOANG},
      { ITM_ABS_XFN    , FT_MONADIC, NOANG},
      { ITM_toREAL_XFN , FT_MONADICOUT1, NOANG},
      { ITM_atan2_XFN  , FT_DYADIC , NOANG},
      { ITM_ADD_XFN    , FT_DYADIC , NOANG},
      { ITM_SUB_XFN    , FT_DYADIC , NOANG},
      { ITM_POWER_XFN  , FT_DYADIC , NOANG},
      { ITM_XTHROOT_XFN, FT_DYADIC , NOANG},
      { ITM_MULT_XFN   , FT_DYADIC , NOANG},
      { ITM_DIV_XFN    , FT_DYADIC , NOANG},
      { ITM_MOD_XFN    , FT_DYADIC , NOANG},
      { 0              , 0         , 0}
  };


  static const FunctionLookup* lookupFunction(int function_id) {
    for(const FunctionLookup* entry = FUNCTION_TABLE; entry->function_id; entry++) {
      if(entry->function_id == function_id) {
        return entry;
      }
    }
    return NULL;
  }


  static int lookupFunctionId(int function_id) {
    const FunctionLookup* entry = lookupFunction(function_id);
    return entry ? entry->function_type : XFN_NOTFOUND;
  }


  static int lookupFunctionAngle(int function_id) {
    const FunctionLookup* entry = lookupFunction(function_id);
    return entry ? entry->function_angle : XFN_NOTFOUND;
  }


  static bool_t getLongintegerRegisterAsReal1071(int registerNo, real_t *result, realContext_t *c) {
    if(getRegisterDataType(registerNo) == dtLongInteger) {
      longInteger_t lint;
      bool_t frac = false;
      if(getRegisterAsLongInt(registerNo, lint, &frac)) { // frac cannot be set; due to longint type check in the first line
        longIntegerToString(lint, 10, tmpString);
        longIntegerFree(lint);
        stringToReal(tmpString, result, c);
        return true;
      }
      longIntegerFree(lint);
    }
    else if(getRegisterDataType(registerNo) == dtReal34) {
      if(getRegisterAsReal(registerNo, result)) {
        return true;
      }
    }
    displayCalcErrorMessage(ERROR_INPUT_DATA_TYPE_NOT_MATCHING, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "Invalid input register");
      moreInfoOnError("In function fnXfn:getLongintegerRegisterAsReal1071:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return false;
  }

  //true only if an angle is tagged; false for longinteger angle; false and error for invalid
  bool_t getAngleModeForRegister3r(calcRegister_t registerNo, angularMode_t *angleMode ) {
    if(isXFNregisterValid3r(registerNo)) {
      if(getRegisterDataType(registerNo) == dtLongInteger) {
        *angleMode = amNone;
        return false;
      }
      if(!inputAngleError3r(registerNo)) {
        *angleMode = inputAngleMode3r(registerNo) == amNone ? currentAngularMode : inputAngleMode3r(registerNo);
        return true;
      }
    }
    else {
      displayCalcErrorMessage(ERROR_INPUT_DATA_TYPE_NOT_MATCHING, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Invalid input angle register");
        moreInfoOnError("In function fnXfn:getAngleModeForRegister3r:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    return false;
  }


  //true only if an angle is tagged; false for longinteger angle; false and error for invalid, anglemode untouched
  static bool_t getAngleModeForArithmetic3r(int registerNo, angularMode_t *angleMode ) {
    if(isXFNregisterValid3r(registerNo)) {
      if(getRegisterDataType(registerNo) == dtLongInteger) {
        *angleMode = amNone;
        return false;
      }
      if(!inputAngleError3r(registerNo)) {
        *angleMode = inputAngleMode3r(registerNo);
        return true;
      }
    }
    else {
      displayCalcErrorMessage(ERROR_INPUT_DATA_TYPE_NOT_MATCHING, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Invalid input angle register");
        moreInfoOnError("In function fnXfn:getAngleModeForArithmetic3r:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    return false;
  }



  static bool_t validateExponent(const real_t* x) {
    if(realGetExponent(x) > maxAllowedDigits) {
      return false;
    }
    return true;
  }


  static bool_t readThreeRegisters(int registerNo, real_t *result, real_t *temporary, realContext_t *c) {
    REAL_T_PTR(addend, 1071);
    realContext_t full = *c;
    full.digits = maxContextDigits;  // the registers are read at the full width, so the fused multiply-add is the one rounding to the digits of c
    full.emax   = 999999;            // the product is exact whatever its exponent; overflow and underflow happen at the fused multiply-add, in c
    full.emin   = -999999;
    if(!getLongintegerRegisterAsReal1071(registerNo+0, temporary, &full)) {                        //ignore anglemode, it is handled elsewhere
      return false;
    }
    if(!getLongintegerRegisterAsReal1071(registerNo+1, result, &full)) {    // check for long integer first, to first have that error message if invalid number
      return false;
    }
    if(!getLongintegerRegisterAsReal1071(registerNo+2, addend, &full)) {                        //ignore anglemode, it is handled elsewhere
      return false;
    }
    realFMA(temporary, result, addend, result, c);
    realSetZero(temporary);
    return true;
  }


  static bool getCombinedParameter (int param, int registerNo, real_t *combined, real_t *temporary, angularMode_t *angleMode, realContext_t *c) {
    if(!getAngleModeForRegister3r(registerNo, angleMode) && getRegisterDataType(registerNo) != dtLongInteger) {
      displayCalcErrorMessage(ERROR_INPUT_DATA_TYPE_NOT_MATCHING, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Invalid input registers: getAngleModeForRegister3r ");
        moreInfoOnError("In function fnXfn:getCombinedParameter:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }
    if(!readThreeRegisters(registerNo, combined, temporary, c)) {
      displayCalcErrorMessage(ERROR_INPUT_DATA_TYPE_NOT_MATCHING, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Invalid input registers: readThreeRegisters");
        moreInfoOnError("In function fnXfn:getCombinedParameter:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }
    #if defined(DEBUG_XFN)
      realToString(combined, tmpString);
      printf("VAR%d: x * y + z: %s; anglemode = %d\n", param, tmpString, *angleMode);
    #endif //DEBUG_XFN
    if(!validateExponent(combined)) {
      displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Total VAR%d = r%d*r%d+r%d exceeds the maximum exponent %d > %d", param, registerNo, registerNo+1, registerNo+2, realGetExponent(combined), maxAllowedDigits);
        moreInfoOnError("In function fnXfn:getCombinedParameter:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }
    return true;
  }

  static bool getSingleParameter (int registerNo, real_t *combined, angularMode_t *angleMode, realContext_t *c) {
    *angleMode = registerIsNoAngle(registerNo) ? amNone : getRegisterAngularMode(registerNo);

    if(!getLongintegerRegisterAsReal1071(registerNo, combined, c)) {                        //ignore anglemode, it is handled elsewhere
      displayCalcErrorMessage(ERROR_INPUT_DATA_TYPE_NOT_MATCHING, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Invalid input registers: getLongintegerRegisterAsReal1071");
        moreInfoOnError("In function fnXfn:getSingleParameter:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }
    #if defined(DEBUG_XFN)
      realToString(combined, tmpString);
      printf("VAR: x * y + z: %s\n", tmpString);
    #endif //DEBUG_XFN
    if(!validateExponent(combined)) {
      displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Total VAR = r%d exceeds the maximum exponent %d > %d", registerNo, realGetExponent(combined), maxAllowedDigits);
        moreInfoOnError("In function fnXfn:getSingleParameter:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }
    return true;
  }


static void replaceSeparatorWithFigureSpace(char *displayString) {                  //to reduce the total string width to display due to wide seps
  int sepLen = (SEPARATOR_RIGHT[0] != 1) ? (SEPARATOR_RIGHT[1] != 1 ? 2 : 1) : 0;
  if(sepLen == 0) {
    return;
  }
  char *tmp = tmpString;
  int s = 0, d = 0;
  while(displayString[s] != 0) {
    if(displayString[s] == SEPARATOR_RIGHT[0] && (sepLen == 1 || displayString[s+1] == SEPARATOR_RIGHT[1])) {
      tmp[d++] = STD_SPACE_FIGURE[0];
      tmp[d++] = STD_SPACE_FIGURE[1];
      s += sepLen;
    }
    else {
      tmp[d++] = displayString[s++];
    }
  }
  tmp[d] = 0;
  xcopy(displayString, tmp, d + 1);
}


  bool_t registerFMAOutputString(calcRegister_t regist, char* prefix, char *displayString) {
    angularMode_t angle;
    REAL_T_PTR(tmp1, 1071);
    REAL_T_PTR(tmp2, 1071);
    realContext_t c = ctxtReal75;
    c.digits = 1000;
    c.round = roundingModeTable[displayRoundingMode];  // the SHOW string is X x Y + Z rounded once to 1000 digits by DRM
    if(getCombinedParameter(1, regist, tmp1, tmp2, &angle, &c)) {   //use the angle of the 1st param only, if set
      // realPlus(tmp1, tmp1, &c);
      strcpy(displayString, prefix);
      realSCIToDisplayString(tmp1, displayString + stringByteLength(displayString), 1000, !FRONTSPACE, (uint8_t *)tmpString, 2560);
      if(realGetExponent(tmp1) > 672 || tmp1->digits > 672) {
        replaceSeparatorWithFigureSpace(displayString);
      }
      return true;
    }
    return false;
  }


  bool_t registerFMAOutputPlainString(calcRegister_t regist, char* prefix, char *displayString) {
    angularMode_t angle;
    REAL_T_PTR(tmp1, 1071);
    REAL_T_PTR(tmp2, 1071);
    realContext_t c = ctxtReal75;
    c.digits = 1034;
    c.round = roundingModeTable[displayRoundingMode];  // the plain string is X x Y + Z rounded once to 1034 digits by DRM
    if(getCombinedParameter(1, regist, tmp1, tmp2, &angle, &c)) {   //use the angle of the 1st param only, if set
      // realPlus(tmp1, tmp1, &c);
      strcpy(displayString, prefix);
      if(realIsNaN(tmp1) || realIsInfinite(tmp1) || realIsZero(tmp1)) {                  // DecNumber leaves an integer as integer and keeps trailing zeros. This method, after many iterations, drop the trailing zeros and forces the mantissa display WITHOUT venturing into the string based SCI creation in the rest of the 47 system.
        realToString(tmp1, displayString + stringByteLength(displayString));             //   zero, infinity and NaN have no coefficient/exponent split, so print them untouched
      }
      else {
        decNumberReduce(tmp1, tmp1, &c);                                                 //   discard trailing zeros: I want the significant digits only, not the stored precision
        int32_t sciExp = tmp1->exponent + tmp1->digits - 1;                              //   decNumber holds a value as coefficient x 10^exponent, so the leading digit sits at exponent + (digitcount - 1), that power we show
        tmp1->exponent = 1 - tmp1->digits;                                               //   move the point so the coefficient becomes one digit, a point, then the rest; with this non-positive exponent decNumber prints it plainly instead of in its own E-form, requiring still the exponent
        realToString(tmp1, displayString + stringByteLength(displayString));             //   mantissa only: "1", "1.2345", "1.0001"
        sprintf(displayString + stringByteLength(displayString), "E%+ld", (long)sciExp); //   exponent emulating decNumber standard style: E, explicit sign, no leading zeros
      }
      return true;
    }
    return false;
  }


  bool_t registerMultiplyAddToReal34(calcRegister_t regist, real34_t *result, realContext_t *c) {
    REAL_T_PTR(tmp1, 1071);
    REAL_T_PTR(tmp2, 1071);
    if(readThreeRegisters(regist, tmp1, tmp2, c)) {                     // X x Y + Z rounded once to the digits of c
      realToReal34(tmp1, result);
      return true;
    }
    return false;
  }



//        case ITM_DROP_XFN: {
  //        fnDrop3();
    //      return;


  void fnDrop3(void) {
    fnDrop(NOPARAM);
    fnDrop(NOPARAM);
    fnDrop(NOPARAM);
    reallocateRegister(REGISTER_T, dtReal34, REAL34_SIZE_IN_BYTES, amNone);
    real34SetZero(REGISTER_REAL34_DATA(REGISTER_T));
    reallocateRegister(REGISTER_A, dtReal34, REAL34_SIZE_IN_BYTES, amNone);
    real34SetZero(REGISTER_REAL34_DATA(REGISTER_A));
    reallocateRegister(REGISTER_B, dtReal34, REAL34_SIZE_IN_BYTES, amNone);
    real34SetZero(REGISTER_REAL34_DATA(REGISTER_B));
  }


//--------//--------//-- MAIN function dispatcher --//--------//--------//--------
  static void doXfn(uint16_t registerNo, int function, int functionType, int functionAngle, int functionParam, int ErrorLocation);

  void fnXXfn(uint16_t function) {                               //--------//--------//-- Known function, X --//--------//--------//--------
    int ErrorLocation = 0;
    int functionType = lookupFunctionId(function);
    int functionAngle = lookupFunctionAngle(function);
    if(functionType == XFN_NOTFOUND) {
      ErrorLocation = 11;
    }
    doXfn(REGISTER_X, function, functionType, functionAngle, 0, ErrorLocation);
  }

  static void fnXfnIndirect(uint16_t registerNo, uint16_t function, uint16_t functionParam) {   //--------//--------//-- Known function, register no  --//--------//--------//--------
    int ErrorLocation = 0;
    int functionType = lookupFunctionId(function);
    int functionAngle = lookupFunctionAngle(function);
    if(functionType == XFN_NOTFOUND) {
      ErrorLocation = 14;
    }
    if((functionType == FT_NILADIC) || (functionType == FT_SINGLEX) ||
       (functionType == FT_MONADIC && (registerNo <= FIRST_LETTERED_REGISTER - 3 || (registerNo >= FIRST_LETTERED_REGISTER && registerNo <= (LAST_SPARE_REGISTER+1) - 3) ))  ||
       (functionType == FT_DYADIC  && (registerNo <= FIRST_LETTERED_REGISTER - 6 || (registerNo >= FIRST_LETTERED_REGISTER && registerNo <= (LAST_SPARE_REGISTER+1) - 6) )))   {
      doXfn(registerNo, function, functionType, functionAngle, functionParam, ErrorLocation);
      return;
    }
    displayCalcErrorMessage(ERROR_UNDEF_SOURCE_VAR, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "Specified register numbers out of range: %d", registerNo);
      moreInfoOnError("In function fnXfnIndirect:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }




  void fnXXfn_ToDEG               (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_DEG2_XFN, 0);
  }
  void fnXXfn_ToRAD               (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_RAD2_XFN, 0);
  }
  void fnXXfn_sin                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_sin_XFN, 0);
  }
  void fnXXfn_cos                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_cos_XFN, 0);
  }
  void fnXXfn_tan                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_tan_XFN, 0);
  }
  void fnXXfn_pi                  (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_pi_XFN, 0);
  }
  void fnXXfn_atan2               (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_atan2_XFN, 0);
  }
  void fnXXfn_arcsin              (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_arcsin_XFN, 0);
  }
  void fnXXfn_arccos              (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_arccos_XFN, 0);
  }
  void fnXXfn_arctan              (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_arctan_XFN, 0);
  }
  void fnXXfn_LN                  (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_LN_XFN, 0);
  }
  void fnXXfn_LOG                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_LOG_XFN, 0);
  }
  void fnXXfn_EXP                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_EXP_XFN, 0);
  }
  void fnXXfn_10X                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_10X_XFN, 0);
  }
  void fnXXfn_POWER               (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_POWER_XFN, 0);
  }
  void fnXXfn_SQRT                (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_SQRT_XFN, 0);
  }
  void fnXXfn_1ONX                (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_1ONX_XFN, 0);
  }
  void fnXXfn_ADD                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_ADD_XFN, 0);
  }
  void fnXXfn_SUB                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_SUB_XFN, 0);
  }
  void fnXXfn_MULT                (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_MULT_XFN, 0);
  }
  void fnXXfn_DIV                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_DIV_XFN, 0);
  }
  void fnXXfn_MOD                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_MOD_XFN, 0);
  }
  void fnXXfn_MODANG              (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_MODANG_XFN, 0);
  }
  void fnXXfn_TO                  (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_TO_XFN, 0);
  }
  void fnXXfn_DRG                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_DRG_XFN, 0);
  }
  void fnXXfn_SQR                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_SQR_XFN, 0);
  }
  void fnXXfn_YRTX                (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_XTHROOT_XFN, 0);
  }
  void fnXXfn_RDP                 (uint16_t digits) {
    fnXfnIndirect(REGISTER_X, ITM_RDP_XFN, digits);
  }
  void fnXXfn_RSD                 (uint16_t digits) {
    fnXfnIndirect(REGISTER_X, ITM_RSD_XFN, digits);
  }
  void fnXXfn_CHS                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_CHS_XFN, 0);
  }
  void fnXXfn_ABS                 (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_ABS_XFN, 0);
  }
  void fnXXfn_toREAL              (uint16_t registerNo) {
    fnXfnIndirect(registerNo, ITM_toREAL_XFN, 0);
  }


  void processResultantLongReal(uint16_t registerNo, int function, int functionType, real_t *paramX, real_t *paramY, real_t *paramTemp, angularMode_t *angleMode, angularMode_t *tmpAngle) {
    real_t tmpR;

    realContext_t c = ctxtReal75;
    c.digits = maxContextDigits;

    //Test code to force a specific output to check
    // real_t aaaa;
    // stringToReal("1E-1200", &aaaa, &c);
    // stringToReal("1E-1000", paramX, &c);
    // realAdd  (paramX, &aaaa, paramX, &c);
    // stringToReal("1E-2030", &aaaa, &c);
    // realAdd  (paramX, &aaaa, paramX, &c);
    //****************

//--------//--------//-- Clip to XSDIGS significant digits (up to 1034 digits) --//--------//--------//--------

    realContext_t cc = ctxtReal75;
    cc.digits = (xSignificantDigits == 0 || xSignificantDigits > 1034 ? 1034 : xSignificantDigits);  // XSDIGS significant digits, 0 means the default 1034
    cc.round = DEC_ROUND_HALF_UP;  // the result is clipped to XSDIGS digits, fixed half up
    realPlus(paramX, paramX, &cc);

    #if defined(DEBUG_XFN)
      printRegisterToConsole(REGISTER_X, "\nX:", "\n");
      realToString(paramX, tmpString);
      tmpString[debugLongNumberLimit]=0;
      printf("Output: %s\n", tmpString);
    #endif //DEBUG_XFN


//--------//--------//-- Processing stack output with paramX as the output --//--------//--------//--------


    //Step 1: Send a 0 addition term to the stack output (Form only, will be rewritten later)
    setSystemFlag(FLAG_ASLIFT);
    liftStack();
    reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
    realSetZero(&tmpR);
    convertRealToReal34ResultRegister(&tmpR, REGISTER_X);
    adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);


    //Step 2: Send integer part to stack output
    setSystemFlag(FLAG_ASLIFT);
    liftStack();
    longInteger_t integerOutput;
    longIntegerInit(integerOutput);
    decomposeReal(paramX, integerOutput, paramY, &c);
    convertLongIntegerToLongIntegerRegister(integerOutput, REGISTER_X);
    longIntegerFree(integerOutput);


    //Step 3: Send real multiplier to the stack output
    setSystemFlag(FLAG_ASLIFT);
    liftStack();
    realPlus(paramY, &tmpR, &ctxtReal75);
    convertRealToResultRegister(&tmpR, REGISTER_X, *angleMode);
    adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);


    //Step 4: update difference term;         re-using paramY
    if(functionType == FT_NILADIC || functionType == FT_MONADIC || functionType == FT_DYADIC || functionType == FT_EXTERNAL) {
      if(!getCombinedParameter(1, REGISTER_X, paramY, paramTemp, tmpAngle, &c)) {   //ignore angle
        ; //should be errored already in getCombinedParameter
        return;
      }
      realSubtract(paramX, paramY, paramY, &c);
      realPlus(paramY, &tmpR, &ctxtReal75);
      convertRealToResultRegister(&tmpR, REGISTER_Z, amNone);
    }


    //Step 5: debug stack output
    #if defined(DEBUG_XFN)
      printRegisterToConsole(REGISTER_Z, "\nZ:", "\n");
      printRegisterToConsole(REGISTER_Y, "\nY:", "\n");
      printRegisterToConsole(REGISTER_X, "\nX:", "\n");
    #endif //DEBUG_XFN


    //Step 6: drop T, A, B for a successful dyadic function
    if(lastErrorCode == 0 && functionType == FT_DYADIC) {
      fnDropT(NOPARAM);
      fnDropT(NOPARAM);
      fnDropT(NOPARAM);
    }


    #if defined(DEBUG_XFN) || defined(DEBUGRESULT_ONLY_XFN)
      REAL_T_PTR(aa, 1071);
      REAL_T_PTR(tt, 1071);
      readThreeRegisters(registerNo, aa, tt, &c);
      realToString(aa, tmpString);
      printf("\nAfter Step4, combined register: =%s|...%d\n", tmpString, aa->digits);
    #endif //DEBUG_XFN

  }


  void processResultantReal(uint16_t registerNo, int function, int functionType, real_t *paramX, real_t *paramY, real_t *paramTemp, angularMode_t *angleMode, angularMode_t *tmpAngle) {
    realContext_t c = ctxtReal34;
    c.round = roundingModeTable[displayRoundingMode];  // the SHOW string is X x Y + Z rounded once to 34 digits by DRM

    realPlus(paramX, paramX, &c);

    #if defined(DEBUG_XFN)
      printRegisterToConsole(REGISTER_X, "\nX:", "\n");
      realToString(paramX, tmpString);
      tmpString[debugLongNumberLimit]=0;
      printf("Output: %s\n", tmpString);
    #endif //DEBUG_XFN


//--------//--------//-- Processing stack output with paramX as the output --//--------//--------//--------

    setSystemFlag(FLAG_ASLIFT);
    liftStack();
    reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
    convertRealToResultRegister(paramX, REGISTER_X, *angleMode);
    adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);

    //debug stack output
    #if defined(DEBUG_XFN)
      printRegisterToConsole(REGISTER_Z, "\nZ:", "\n");
      printRegisterToConsole(REGISTER_Y, "\nY:", "\n");
      printRegisterToConsole(REGISTER_X, "\nX:", "\n");
    #endif //DEBUG_XFN


    //Step 6: drop T, A, B for a successful dyadic function
    if(lastErrorCode == 0) {
      fnDropY(NOPARAM);
      fnDropY(NOPARAM);
    }

    #if defined(DEBUG_XFN) || defined(DEBUGRESULT_ONLY_XFN)
      REAL_T_PTR(aa, 1071);
      REAL_T_PTR(tt, 1071);
      readThreeRegisters(registerNo, aa, tt, &c);
      realToString(aa, tmpString);
      printf("\nAfter Step4, combined register: =%s|...%d\n", tmpString, aa->digits);
    #endif //DEBUG_XFN

  }


  static void doXfn(uint16_t registerNo, int function, int functionType, int functionAngle, int functionParam, int ErrorLocation) {
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      int location = 0;
    #endif //EXTRA_INFO_ON_CALC_ERROR

    if(ErrorLocation != 0 || function == XFN_NOTFOUND || functionType == XFN_NOTFOUND) {
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        location = ErrorLocation;
      #endif //EXTRA_INFO_ON_CALC_ERROR
      goto noFunction;
      }

    if(!saveLastX()) {
      return;
    }

    REAL_T_PTR(paramX, 1071);
    REAL_T_PTR(paramY, 1071);
    REAL_T_PTR(paramTemp, 1071);
    realSetZero(paramX);

    realContext_t c = ctxtReal75;
    c.digits = xfnWorkingDigits();  // the XSDIGS working width, so exp, log and the other decNumber ops stop at XSDIGS plus the guard
    realContext_t cWide = ctxtReal75;
    cWide.digits = maxContextDigits;  // routes trig and arctrig to the XFN 1071 engine; their precision comes from xfnWorkingDigits inside it

    angularMode_t angleMode = currentAngularMode;
    angularMode_t tmpAngle;

    if(functionType == FT_NILADIC) {
      ; //no input needed, continue
    }
    else if(functionType == FT_SINGLEX) {
      if(!getSingleParameter(registerNo, paramX, &angleMode, &c)) {
        return;
      }
    }
    else if(functionType == FT_MONADIC || functionType == FT_DYADIC || functionType == FT_MONADICOUT1) {
      if(!getCombinedParameter(1, registerNo, paramX, paramTemp, &angleMode, &c)) {   //use the angle of the 1st param only, if set
        return;
      }
      if(functionType == FT_DYADIC) {
        if(!getCombinedParameter(2, registerNo + 3, paramY, paramTemp, &tmpAngle, &c)) { // ignore angle
          return;
        }
      }
      if(functionAngle == FORCEANG && angleMode == amNone) {
        angleMode = currentAngularMode;
      }
    }
    else {
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        location = 3;
      #endif //EXTRA_INFO_ON_CALC_ERROR
      goto noFunction;
    }

    #if defined(DEBUG_XFN)
      printf("Angle mode = %d;  function number = %d\n", angleMode, function);
    #endif //DEBUG_XFN


    if(realIsSpecial(paramX)) {
      #if defined(DEBUG_XFN)
        printf("Real is Special, forcing NaN output, bypassing calculations\n");
        realToString(paramX, tmpString);
        tmpString[debugLongNumberLimit] = 0;
        printf("ParamX is Special = %s\n", tmpString);
      #endif //DEBUG_XFN
      realSetNaN(paramX);
    }
    else {
      switch(function) {
  //--------//--------//-- Executing function --//--------//--------//--------

  //--------//NILADIC FUNCTIONS
        case ITM_pi_XFN: {
          realCopy(const1071_pi, paramX);
//          realMultiply(const2139_2pi, const_1on2, paramX, &c);
          break;
        }
  //--------//MONADIC FUNCTIONS
        case ITM_RAD2_XFN: {
          if(inputIsNoAngle3r(registerNo)) {
            angleMode = amRadian;
            break;
          }
          else if(!inputAngleError3r(registerNo) && angleMode != amRadian) {                                                                       // if either or both is/are set to am
            realDivide(paramX, modulus(angleMode), paramX, &c);
            realMultiply(paramX, modulus(amRadian), paramX, &c);
          }
          angleMode = amRadian;
          break;
        }

        case ITM_DEG2_XFN: {
          if(inputIsNoAngle3r(registerNo)) {
            angleMode = amDegree;
            break;
          }
          else if(!inputAngleError3r(registerNo) && angleMode != amDegree) {                                                                       // if either or both is/are set to am
            realDivide(paramX, modulus(angleMode), paramX, &c);
            realMultiply(paramX, modulus(amDegree), paramX, &c);
          }
          angleMode = amDegree;
          break;
        }

        case ITM_DRG_XFN: {
          if(registerIsNoAngle(registerNo)) {  // a value with no unit takes ADM, or DEG for D.MS, and keeps its number
            angleMode = (currentAngularMode == amDMS ? amDegree : currentAngularMode);
            #if defined(OPTION_DRG_CFG)
              drgAutoAdm(angleMode);
            #endif // OPTION_DRG_CFG
            break;
          }
        #if defined(OPTION_DRG_CFG)
          angularMode_t nextAngleMode = drgXfnUnit(angleMode);
        #else // !OPTION_DRG_CFG
          angularMode_t nextAngleMode = angleMode == amDegree ? amRadian : angleMode == amRadian ? amGrad : angleMode == amGrad ? amMultPi : angleMode == amMultPi ? amDegree : amDegree;
        #endif // OPTION_DRG_CFG
          if(angleMode != nextAngleMode) {                                                                       // if either or both is/are set to am
            realDivide(paramX, modulus(angleMode), paramX, &c);
            realMultiply(paramX, modulus(nextAngleMode), paramX, &c);
          }
          angleMode = nextAngleMode;
          break;
        }


        case ITM_sin_XFN:
        case ITM_cos_XFN:
        case ITM_tan_XFN: {
            #if defined(DEBUG_XFN)
              realToString(paramX, tmpString);
              tmpString[debugLongNumberLimit]=0;
              printf("ParamX = %s\n", tmpString);
              realToString(modulus(angleMode), tmpString);
              tmpString[debugLongNumberLimit]=0;
              printf("Modulus= %s\n", tmpString);
              printf("angleMode %d\n", angleMode);
            #endif //DEBUG_XFN

            //WP34S_BigMod(paramX, modulus(angleMode), paramX, &c);

            #if defined(DEBUG_XFN)
              realToString(paramX, tmpString);
              //tmpString[debugLongNumberLimit]=0;
              printf(" ParamX reduced angle: %s\n", tmpString);
            #endif //DEBUG_XFN

            REAL_T_PTR(aa, 1071);
            REAL_T_PTR(bb, 1071);
            realSetZero(aa);
            realSetZero(bb);
                 if(function == ITM_sin_XFN) { C47Cvt2RadSinCosTan1071(paramX, angleMode, paramX, NULL,   NULL,   &cWide); }
            else if(function == ITM_cos_XFN) { C47Cvt2RadSinCosTan1071(paramX, angleMode, NULL,   paramX, NULL,   &cWide); }
            else if(function == ITM_tan_XFN) { C47Cvt2RadSinCosTan1071(paramX, angleMode, aa,     bb,     paramX, &cWide); }
            }
            break;

        case ITM_arcsin_XFN: {
          C47_WP34S_Asin1071(paramX, paramX, &cWide);
          convertAngleFromTo(paramX, amRadian, currentAngularMode, &c);
          break;
        }
        case ITM_arccos_XFN: {
          C47_WP34S_Acos1071(paramX, paramX, &cWide);
          convertAngleFromTo(paramX, amRadian, currentAngularMode, &c);
          break;
        }
        case ITM_arctan_XFN: {
          C47_WP34S_Atan1071(paramX, paramX, &cWide);
          convertAngleFromTo(paramX, amRadian, currentAngularMode, &c);
          break;
        }

        case ITM_LN_XFN: {
          realLn(paramX, paramX, &c);
          break;
        }
        case ITM_LOG_XFN: {
          realLog10Dec(paramX, paramX, &c);
          break;
        }
        case ITM_EXP_XFN: {
          realExp(paramX, paramX, &c);
          break;
        }
        case ITM_10X_XFN: {
          realPower(const_10, paramX, paramX, &c);
          break;
        }
        case ITM_SQRT_XFN: {
          realSquareRoot(paramX, paramX, &c);
          break;
        }
        case ITM_SQR_XFN : {
          realMultiply(paramX, paramX, paramX, &c);
          break;
        }
        case ITM_1ONX_XFN: {
          realDivide(const_1, paramX, paramX, &c);
          break;
        }
        case ITM_MODANG_XFN: {
          if(angleMode == amRadian) {
//            WP34S_BigMod(paramX, modulus(angleMode), paramX, &c);
            mod2Pi(paramX, paramX, &c);
          }
          else {
            WP34S_Mod(paramX, modulus(angleMode), paramX, &c);
          }
          break;
        }
        case ITM_RDP_XFN: {
          roundToDecimalPlace(paramX, paramX, functionParam, &c);
          break;
        }
        case ITM_RSD_XFN: {
          roundToSignificantDigits(paramX, paramX, functionParam, &c);
          break;
        }
        case ITM_CHS_XFN: {
          if(!realIsNaN(paramX)) {
            realChangeSign(paramX);
          }
          break;
        }
        case ITM_ABS_XFN: {
          if(!realIsNaN(paramX)) {
            realSetPositiveSign(paramX);
          }
          break;
        }
  //--------//SINGLE REG FUNCTIONS
        case ITM_toREAL_XFN:
        case ITM_TO_XFN: {
            //paramX input ->> output
          break;
        }
  //--------//DYADIC FUNCTIONS
        case ITM_ADD_XFN: {
          realAdd       (paramY, paramX, paramX, &c);
          break;
        }
        case ITM_SUB_XFN: {
          realSubtract  (paramY, paramX, paramX, &c);
          break;
        }
        case ITM_POWER_XFN: {
          realPower     (paramY, paramX, paramX, &c);
          break;
        }
        case ITM_XTHROOT_XFN: {
          realDivide    (const_1, paramX, paramX, &c);
//ADD ERROR FOR 0
          realPower     (paramY, paramX, paramX, &c);
          break;
        }
        case ITM_MULT_XFN: {
          realMultiply  (paramY, paramX, paramX, &c);
          break;
        }
        case ITM_DIV_XFN: {
          realDivide    (paramY, paramX, paramX, &c);
          break;
        }
        case ITM_MOD_XFN: {
          WP34S_BigMod  (paramY, paramX, paramX, &c);
          break;
        }
        case ITM_atan2_XFN: {
          C47_WP34S_Atan2_1071(paramY, paramX, paramX, &cWide);
          convertAngleFromTo(paramX, amRadian, currentAngularMode, &c);
          break;
        }

  //--------//No function
        default: {
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            location = 5;
          #endif //EXTRA_INFO_ON_CALC_ERROR
          goto noFunction;
        }
      }
    }


    //Step 00: Handle the angle
    switch(function) {      //will always be the deemed angle
      case ITM_arcsin_XFN:
      case ITM_arccos_XFN:
      case ITM_arctan_XFN:
      case ITM_atan2_XFN: {
            angleMode = currentAngularMode;
        break;
      }
      case ITM_RAD2_XFN:    //leave angleMode, it is set in the function
      case ITM_DEG2_XFN:
      case ITM_DRG_XFN:  {
        break;
      }
      case ITM_ADD_XFN:
      case ITM_SUB_XFN:
      case ITM_MULT_XFN: {  // Y's angle mode dominates if it is an angle. If it is not an angle, use that of X
        if(!getAngleModeForArithmetic3r(registerNo+3, &angleMode)) {  // if Y is tagged angle, take it
          if(!getAngleModeForArithmetic3r(registerNo, &angleMode)) {  // otherwise if X is tagged angle or no angle, take that,
            angleMode = amNone;                                       // otherwise it becomes a non-angle
          }
        }
        break;
      }
      case ITM_TO_XFN: {
        angleMode = amNone;
        break;
      }
      default: {
        angleMode = amNone;
        break;
      }
    }

    //Step 0: Prep the stack
    if((functionType == FT_MONADIC || functionType == FT_DYADIC || functionType == FT_MONADICOUT1)  && registerNo == REGISTER_X && lastErrorCode == 0) {       // If the base input register is X for XYZ bzw. TAB, then drop the stack input
      fnDrop3();
    }
    else if(functionType == FT_SINGLEX) {
      fnDrop(NOPARAM);
    }

    //output processing
    if(functionType == FT_MONADICOUT1) {
      processResultantReal(registerNo, function, functionType, paramX, paramY, paramTemp, &angleMode, &tmpAngle);
    }
    else {
      processResultantLongReal(registerNo, function, functionType, paramX, paramY, paramTemp, &angleMode, &tmpAngle);
    }


    return;


noFunction:
    displayCalcErrorMessage(ERROR_UNDEFINED_OPCODE, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "Incorrect function code %d (location %d)", function, location);
      moreInfoOnError("In function doXfn:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
}

#endif //OPTION_XFN_1000
