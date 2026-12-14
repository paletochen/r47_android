// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#if !defined(ADDONS_H)
#define ADDONS_H

void standardScreenDump(void);

void fnEdit         (uint16_t unusedParamButMandatory);
void fnCFGsettings  (uint16_t unusedButMandatoryParameter);
void fnShoiXRepeats (uint16_t numberOfRepeats);
void fnTo_ms        (uint16_t unusedButMandatoryParameter);
void fnFrom_ms      (uint16_t unusedButMandatoryParameter);
void fnFrom_msRegister(calcRegister_t regist, bool_t ignoreTDisp);
void fnMultiplySI   (uint16_t multiplier);
void   convertIntRegisterToReal(calcRegister_t regist);
bool_t convertIntRegisterToRealOrError(calcRegister_t regist);
void fn_cnst_op_j   (uint16_t unusedButMandatoryParameter);
void fn_cnst_op_j_pol(uint16_t unusedButMandatoryParameter);
void fn_cnst_op_aa  (uint16_t unusedButMandatoryParameter);
void fn_cnst_op_a   (uint16_t unusedButMandatoryParameter);
void fn_cnst_0_cpx  (uint16_t unusedButMandatoryParameter);
void fn_cnst_1_cpx  (uint16_t unusedButMandatoryParameter);
void fnJM_2SI       (uint16_t unusedButMandatoryParameter);
void fnAngularModeJM(uint16_t unusedButMandatoryParameter);
void fnDRG          (uint16_t unusedButMandatoryParameter);
void fnDrgToggle    (uint16_t bit);
#if defined(OPTION_DRG_CFG)
  void DRG_cycNim   (uint16_t *dest);
  void drgAutoAdm   (uint16_t unit);
  uint16_t drgXfnUnit(uint16_t unit);
#endif // OPTION_DRG_CFG
void fnChangeBaseMode (uint16_t unusedButMandatoryParameter);
void fnChangeBaseJM (uint16_t unusedButMandatoryParameter);
void fnChangeBaseMNU(uint16_t unusedButMandatoryParameter);
void fnInDefault    (uint16_t inputDefault);
void set_def_Input_Default(void);
void fnMinute       (uint16_t unusedButMandatoryParameter);
void fnSecond       (uint16_t unusedButMandatoryParameter);
void fnHrDeg        (uint16_t unusedButMandatoryParameter);
void fnTimeTo       (uint16_t unusedButMandatoryParameter);
void fnToTime       (uint16_t unusedButMandatoryParameter);
void fnSafeReset    (uint16_t unusedButMandatoryParameter);
void timeToReal34   (uint16_t hms);
void fnFrom_ymd     (uint16_t unusedButMandatoryParameter);
void fn_cnst_op_A    (uint16_t unusedButMandatoryParameter);
void fnConvertStkToMx(uint16_t unusedButMandatoryParameter);
void fnConvertMxToStk(uint16_t unusedButMandatoryParameter);
void fnExchangeStkToMx(uint16_t opType);



void fnRESET_MyM(uint16_t param);
void fnRESET_Mya(void);

void fnByteShortcutsS   (uint16_t size);                    //JM POC BASE2 vv
void fnByteShortcutsU   (uint16_t size);


//for display.c
void exponentToUnitDisplayString(int32_t exponent, bool_t flag2To10, char *displayString, char *displayValueString, bool_t nimMode);



void   fnStrtoX                 (const char buffer[]);      //DONE
void   fnStrtoReg               (const char buffer[], calcRegister_t regist);                            //DONE
void   fnStrInputReal34         (char inp1[]);              // CONVERT STRING to REAL IN X      //DONE
void   fnIntInputLongint        (int32_t inp1);             // CONVERT integer to Longint X     //DONE
void   fnStrInputLongint        (char inp1[]);              // CONVERT STRING to Longint X      //DONE
void   fnRCL                    (int16_t inp);              //DONE


bool_t checkForAndChange        (char *displayString, const real_t *valueReal, const real_t *valueRealAbs, const real_t *constant, const real_t *findingIrrationalTolerance, const char *constantStr,  bool_t frontSpace, bool_t complexMixedNumbers);

void fnDisplayFormatCycle       (uint16_t unusedButMandatoryParameter);


//JM To determine the menu number for a given menuId          //JMvv
int16_t mm(int16_t id);
//vv EXTRA DRAWINGS FOR RADIO_BUTTON AND CHECK_BOX
void RB_CHECKED(uint32_t xx, uint32_t yy);
void RB_UNCHECKED(uint32_t xx, uint32_t yy);
void CB_CHECKED(uint32_t xx, uint32_t yy);
void CB_UNCHECKED(uint32_t xx, uint32_t yy);
void MB_MACRO(uint32_t tt, uint32_t yy);
void MB_MACRO_CHECKED(uint32_t xx, uint32_t yy);


void fnSetBCD (uint16_t bcd);
void fnLongPressSwitches (uint16_t option);

#endif // !ADDONS_H
