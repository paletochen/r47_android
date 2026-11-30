// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#if !defined(XFN_H)
#define XFN_H

  #define XFN_NOTFOUND 99
  #define FT_NILADIC  100  //this controls the reading and dropping of the stack
  #define FT_MONADIC  101
  #define FT_DYADIC   102
  #define FT_SINGLEX  103
  #define FT_EXTERNAL 104
  #define FT_MONADICOUT1  105

bool_t  exitKeyWaiting(void);
#define DISPLAY_WAIT_FOR_RELEASE true
int     C47PopKeyNoBuffer(bool_t displayWaitForRelease);


void C47Cvt2RadSinCosTan2(real_t *an, angularMode_t angularMode, real_t *sinOut, real_t *cosOut, real_t *tanOut, realContext_t *realContext, int acc);
void C47radSinCosTanTaylor(real_t *an, bool_t swapTemp, real_t *sinOut, real_t *cosOut, real_t *tanOut, realContext_t *realContext, int accNumberDigits);

bool_t registerFMAOutputString(calcRegister_t regist, char* prefix, char *displayString);
bool_t registerFMAOutputPlainString(calcRegister_t regist, char* prefix, char *displayString);
bool_t registerMultiplyAddToReal34(calcRegister_t regist, real34_t *result, realContext_t *c);
bool_t getAngleModeForRegister3r(calcRegister_t registerNo, angularMode_t *angleMode );
void   processResultantLongReal(uint16_t registerNo, int function, int functionType, real_t *paramX, real_t *paramY, real_t *paramTemp, angularMode_t *angleMode, angularMode_t *tmpAngle);

int32_t xfnTargetDigits(void);
int32_t xfnWorkingDigits(void);

void fnXXfn         (uint16_t function);
void fnXXfn_ToDEG   (uint16_t registerNo);
void fnXXfn_ToRAD   (uint16_t registerNo);
void fnXXfn_sin     (uint16_t registerNo);
void fnXXfn_cos     (uint16_t registerNo);
void fnXXfn_tan     (uint16_t registerNo);
void fnXXfn_pi      (uint16_t registerNo);
void fnXXfn_atan2   (uint16_t registerNo);
void fnXXfn_arcsin  (uint16_t registerNo);
void fnXXfn_arccos  (uint16_t registerNo);
void fnXXfn_arctan  (uint16_t registerNo);
void fnXXfn_LN      (uint16_t registerNo);
void fnXXfn_LOG     (uint16_t registerNo);
void fnXXfn_EXP     (uint16_t registerNo);
void fnXXfn_10X     (uint16_t registerNo);
void fnXXfn_POWER   (uint16_t registerNo);
void fnXXfn_SQRT    (uint16_t registerNo);
void fnXXfn_1ONX    (uint16_t registerNo);
void fnXXfn_ADD     (uint16_t registerNo);
void fnXXfn_SUB     (uint16_t registerNo);
void fnXXfn_MULT    (uint16_t registerNo);
void fnXXfn_DIV     (uint16_t registerNo);
void fnXXfn_MOD     (uint16_t registerNo);
void fnXXfn_MODANG  (uint16_t registerNo);
void fnXXfn_TO      (uint16_t registerNo);
void fnXXfn_DRG     (uint16_t registerNo);
void fnXXfn_SQR     (uint16_t registerNo);
void fnXXfn_YRTX    (uint16_t registerNo);
void fnXXfn_RDP     (uint16_t digits);
void fnXXfn_RSD     (uint16_t digits);
void fnXXfn_CHS     (uint16_t registerNo);
void fnXXfn_ABS     (uint16_t registerNo);
void fnXXfn_toREAL  (uint16_t registerNo);
void fnXShow        (uint16_t unusedButMandatoryParameter);

#endif // !XFN_H
