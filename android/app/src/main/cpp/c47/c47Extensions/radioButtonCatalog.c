// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors


/********************************************//**
 * \file radioButtonCatalog.c
 ***********************************************/

#include "c47.h"

TO_QSPI const radiocb_t indexOfRadioCbEepromItems[] = {
  //item                 parameter               function
  {ITM_DEG,              amDegree,               RB_AM},  //fnAngularMode
  {ITM_DMS,              amDMS,                  RB_AM},  //fnAngularMode
  {ITM_GRAD,             amGrad,                 RB_AM},  //fnAngularMode
  {ITM_MULPI,            amMultPi,               RB_AM},  //fnAngularMode
  {ITM_RAD,              amRadian,               RB_AM},  //fnAngularMode

  {ITM_DMY,              DF_DMY,                 RB_DF},  //fnSetDateFormat
  {ITM_MDY,              DF_MDY,                 RB_DF},  //fnSetDateFormat
  {ITM_YMD,              DF_YMD,                 RB_DF},  //fnSetDateFormat
  {ITM_ALL,              DF_ALL,                 RB_DI},  //fnDisplayFormatAll
  {ITM_ENG,              DF_ENG,                 RB_DI},  //fnDisplayFormatEng
  {ITM_FIX,              DF_FIX,                 RB_DI},  //fnDisplayFormatFix
  {ITM_SCI,              DF_SCI,                 RB_DI},  //fnDisplayFormatSci
  {ITM_SIGFIG,           DF_SF,                  RB_DI},  //fnDisplayFormatSigFig
  {ITM_UNIT,             DF_UN,                  RB_DI},  //fnDisplayFormatUnit
  {ITM_INP_DEF_43S,      ID_43S,                 RB_ID},  //fnInDefault
  {ITM_INP_DEF_CPXDP,    ID_CPXDP,               RB_ID},  //fnInDefault
  {ITM_INP_DEF_DP,       ID_DP,                  RB_ID},  //fnInDefault
  {ITM_INP_DEF_LI,       ID_LI,                  RB_ID},  //fnInDefault

  {ITM_1COMPL,           SIM_1COMPL,             RB_IM},  //fnIntegerMode
  {ITM_2COMPL,           SIM_2COMPL,             RB_IM},  //fnIntegerMode
  {ITM_SIGNMT,           SIM_SIGNMT,             RB_IM},  //fnIntegerMode
  {ITM_UNSIGN,           SIM_UNSIGN,             RB_IM},  //fnIntegerMode
  {ITM_WS8,              8,                      RB_WS},  //fnSetWordSize
  {ITM_WS16,             16,                     RB_WS},  //fnSetWordSize
  {ITM_WS32,             32,                     RB_WS},  //fnSetWordSize
  {ITM_WS64,             64,                     RB_WS},  //fnSetWordSize

  {ITM_N_KEY_ALPHA,      16384+ITM_AIM,          RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_FSH,        16384+ITM_SHIFTf,       RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_GSH,        16384+ITM_SHIFTg,       RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_FGSH,       16384+KEY_fg,           RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_USER,       16384+ITM_USERMODE,     RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_SIGMA,      16384+ITM_SIGMAPLUS,    RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_NIL,        16384+ITM_NULL,         RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_XFACT   ,   16384+ITM_XFACT,        RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_DRG     ,   16384+ITM_DRG,          RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_Rup     ,   16384+ITM_Rup,          RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_op_j_pol,   16384+ITM_op_j_pol,     RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_SNAP    ,   16384+ITM_SNAP,         RB_SA},  //fnSigmaAssign
  {ITM_N_KEY_STOPW   ,   16384+ITM_TIMER,        RB_SA},  //fnSigmaAssign

  {ITM_F1234,            RBX_F1234,              RB_F },   //
  {ITM_M1234,            RBX_M1234,              RB_M },   //
  {ITM_F14,              RBX_F14,                RB_F },   //
  {ITM_M14,              RBX_M14,                RB_M },   //
  {ITM_F124,             RBX_F124,               RB_F },   //
  {ITM_M124,             RBX_M124,               RB_M },   //

  {ITM_BCDU,             BCDu,                   RB_BCD}, //
  {ITM_BCD9,             BCD9c,                  RB_BCD}, //
  {ITM_BCD10,            BCD10c,                 RB_BCD}, //

  {ITM_M_GROW,           ITM_M_GROW,             RB_GW},  // SFL_PRTACT
  {ITM_M_WRAP,           ITM_M_WRAP,             RB_GW},  // SFL_PRTACT

  {ITM_T_LINF,           JC_LINEAR_FITTING,      CB_JC},  //fnCurveFitting
  {ITM_T_EXPF,           JC_EXPONENTIAL_FITTING, CB_JC},  //fnCurveFitting
  {ITM_T_LOGF,           JC_LOGARITHMIC_FITTING, CB_JC},  //fnCurveFitting
  {ITM_T_POWERF,         JC_POWER_FITTING,       CB_JC},  //fnCurveFitting
  {ITM_T_ROOTF,          JC_ROOT_FITTING,        CB_JC},  //fnCurveFitting
  {ITM_T_HYPF,           JC_HYPERBOLIC_FITTING,  CB_JC},  //fnCurveFitting
  {ITM_T_PARABF,         JC_PARABOLIC_FITTING,   CB_JC},  //fnCurveFitting
  {ITM_T_CAUCHF,         JC_CAUCHY_FITTING,      CB_JC},  //fnCurveFitting
  {ITM_T_GAUSSF,         JC_GAUSS_FITTING,       CB_JC},  //fnCurveFitting
  {ITM_T_ORTHOF,         JC_ORTHOGONAL_FITTING,  CB_JC},  //fnCurveFitting

  {ITM_POLAR,            CM_POLAR,               RB_CM},  //SetSetting          /*  464 */ //fnComplexMode
  {ITM_RECT,             CM_RECTANGULAR,         RB_CM},  //SetSetting          /*  507 */ //fnComplexMode
  {ITM_CPXI,             CU_I,                   RB_CU},  //SetSetting          /*   96 */ //fnComplexUnit
  {ITM_CPXJ,             CU_J,                   RB_CU},  //SetSetting          /*   97 */ //fnComplexUnit
  {ITM_ENGOVR,           DO_ENG,                 RB_DO},  //SetSetting          /*  146 */ //fnDisplayOvr
  {ITM_SCIOVR,           DO_SCI,                 RB_DO},  //SetSetting          /*  547 */ //fnDisplayOvr
  {ITM_MULTCR,           PS_CROSS,               RB_PS},  //SetSetting          /*  373 */ //fnProductSign
  {ITM_MULTDOT,          PS_DOT,                 RB_PS},  //SetSetting          /*  374 */ //fnProductSign
  {ITM_SSIZE4,           SS_4,                   RB_SS},  //SetSetting          /*  583 */ //fnStackSize
  {ITM_SSIZE8,           SS_8,                   RB_SS},  //SetSetting          /*  584 */ //fnStackSize
  {ITM_CLK12,            TF_H12,                 RB_TF},  //SetSetting          /*   75 */ //fnTimeFormat
  {ITM_CLK24,            TF_H24,                 RB_TF},  //SetSetting          /*   76 */ //fnTimeFormat
  {ITM_BEGINP,           FN_BEG,                 RB_TV},  //SetSetting
  {ITM_ENDP,             FN_END,                 RB_TV},  //SetSetting
  {ITM_PMT_Beg,          FLAG_ENDPMT,            CB_JC},  //SetSetting

  {ITM_USER_C47,         USER_C47,               RB_KY},  //SetSetting
  {ITM_USER_DM42,        USER_DM42,              RB_KY},  //SetSetting
  {ITM_USER_R47,         USER_R47,               RB_KY},  //SetSetting

  {ITM_USER_R47f_g,      USER_R47f_g,            CB_JC},  //SetSetting
  {ITM_USER_R47bk_fg,    USER_R47bk_fg,          CB_JC},  //SetSetting
  {ITM_USER_R47fg_bk,    USER_R47fg_bk,          CB_JC},  //SetSetting
  {ITM_USER_R47fg_g,     USER_R47fg_g,           CB_JC},  //SetSetting

  {ITM_3DPHYS,           FLAG_3DPHYS,            CB_JC},  //SetSetting
  {ITM_3DXYZ,            FLAG_3DXYZ,             CB_JC},  //SetSetting
  {ITM_G_DOUBLETAP,      FLAG_G_DOUBLETAP,       CB_JC},  //SetSetting
  {ITM_SHTIM,            FLAG_SHFT_4s,           CB_JC},  //SetSetting

  {ITM_TEST,             JC_ITM_TST,             CB_JC},  //fnSetInlineTest

  {ITM_CB_CPXRES,        FLAG_CPXRES ,           CB_JC},  //SetSetting
  {ITM_CB_SPCRES,        FLAG_SPCRES ,           CB_JC},  //SetSetting
  {ITM_CB_LEADING_ZERO,  FLAG_LEAD0  ,           CB_JC},  //SetSetting
  {ITM_HPRP,             FLAG_HPRP   ,           CB_JC},
  {ITM_MNUp1 ,           FLAG_MNUp1  ,           CB_JC},
  {ITM_HPBASE,           FLAG_HPBASE ,           CB_JC},
  {ITM_AMORT_HP12C,      FLAG_AMORT_HP12C,       CB_JC},
  {ITM_BOLD,             FLAG_BOLD,              CB_JC},
  {ITM_SIGZEROS,         FLAG_SIGZEROS,          CB_JC},
  {ITM_2TO10,            FLAG_2TO10  ,           CB_JC},
  {ITM_DENANY,           FLAG_DENANY ,           CB_JC},
  {ITM_DENFIX,           FLAG_DENFIX ,           CB_JC},
  {ITM_PROPFR,           FLAG_PROPFR ,           CB_JC},
  {ITM_FRACT,            FLAG_FRACT  ,           CB_JC},
  {ITM_PRTACT,           FLAG_PRTACT ,           CB_JC},  // SFL_PRTACT
//  {ITM_TRACE,            FLAG_TRACE ,            CB_JC},  // SFL_TRACE
  {ITM_ERPN,             FLAG_ERPN   ,           CB_JC},  //SetSetting
  {ITM_TOPFX,            FLAG_TOPFX  ,           CB_JC},  //SetSetting
  {ITM_SERCON,           FLAG_SERCON ,           CB_JC},  //SetSetting
  #if defined(OPTION_T47REMOTE)
    {ITM_T47,              FLAG_T47    ,           CB_JC},  //SetSetting
  #endif // OPTION_T47REMOTE
  #if defined(OPTION_SERCON)
    {ITM_SNDSCR,           USBMOD_LCD,             CB_USB}, //fnUsbModeBit
    {ITM_SNDKEY,           USBMOD_KEYS,            CB_USB}, //fnUsbModeBit
    {ITM_SNDPRF,           USBMOD_PRINTF,          CB_USB}, //fnUsbModeBit
    {ITM_SNDIR,            USBMOD_IR,              CB_USB}, //fnUsbModeBit
  #endif // OPTION_SERCON
  {ITM_M_ALL,            FLAG_M_ALL  ,           CB_JC},  //SetSetting
  {ITM_CARRY,            FLAG_CARRY  ,           CB_JC},  //SetSetting
  {ITM_OVERFLOW,         FLAG_OVERFLOW,          CB_JC},  //SetSetting
  {ITM_FRCYC,            FLAG_FRCYC  ,           CB_JC},
  {ITM_LARGELI,          FLAG_LARGELI,           CB_JC},  //SetSetting
  {ITM_IRFRAC,           FLAG_IRFRAC ,           CB_JC},  //SetSetting
  {ITM_CPXPLOT,          FLAG_CPXPLOT,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_IMPLOT,           FLAG_IMPLOT,            CB_JC},  // graph EQN & PLSTAT options
  {ITM_SHOWX,            FLAG_SHOWX  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_SHOWY,            FLAG_SHOWY  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_PBOX,             FLAG_PBOX   ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_PCURVE,           FLAG_PCURVE   ,         CB_JC},  // graph EQN & PLSTAT options
  {ITM_PCROS,            FLAG_PCROS  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_PPLUS,            FLAG_PPLUS  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_PLINE,            FLAG_PLINE  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_SCALE,            FLAG_SCALE  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_VECT,             FLAG_VECT   ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_NVECT,            FLAG_NVECT  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_RMS,              FLAG_PRMS   ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_INTG,             FLAG_PINTG  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_DIFF,             FLAG_PDIFF  ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_SHADE,            FLAG_PSHADE ,           CB_JC},  // graph EQN & PLSTAT options
  {ITM_PL_2L,            FLAG_PL_2L  ,           CB_JC},  // graph PLSTAT option
  {CHR_num,              FLAG_NUMLOCK     ,      CB_JC},  //
  {ITM_USERMODE,         FLAG_USER        ,      CB_JC},  //
  {ITM_SH_LONGPRESS,     FLAG_SH_LONGPRESS,      CB_JC},  //
  {ITM_DREAL,            FLAG_DREAL       ,      CB_JC},  //
  {ITM_CPXMULT,          FLAG_CPXMULT,           CB_JC},  //
  {ITM_AUTOVALID,        FLAG_AUTOVALID,         CB_JC},  //SetSetting
  {ITM_GRFRHS,           FLAG_GRFRHS,            CB_JC},  //SetSetting


  {CHR_case,             JC_UC,                  CB_JC},  //
  {ITM_SCR,              JC_SS,                  CB_JC},  //
  {ITM_BCD,              FLAG_BCD,               CB_JC},  //
  {ITM_TOPHEX,           FLAG_TOPHEX,            CB_JC},  //

  {ITM_2BIN,             2,                      RB_HX},  //fnChangeBaseJM
  {ITM_2OCT,             8,                      RB_HX},  //fnChangeBaseJM
  {ITM_2DEC,             10,                     RB_HX},  //fnChangeBaseJM
  {ITM_2HEX,             16,                     RB_HX},  //fnChangeBaseJM

  {ITM_HOMEx3,           FLAG_HOME_TRIPLE,       CB_JC},  //SetSetting
  {ITM_MYMx3,            FLAG_MYM_TRIPLE,        CB_JC},  //SetSetting

  {ITM_BASE_HOME,        FLAG_BASE_HOME,         CB_JC},  //SetSetting
  {ITM_BASE_MYM,         FLAG_BASE_MYM,          CB_JC},  //SetSetting

  {ITM_FGLNLIM,          FLAG_FGLNLIM,           CB_JC},  //SetSetting
  {ITM_FGLNFUL,          FLAG_FGLNFUL,           CB_JC},  //SetSetting

  {ITM_FGGR,             FLAG_FGGR,              CB_JC},


  {ITM_GAPDOT_L,         ITM_DOT,                RB_IP},
  {ITM_GAPWIDDOT_L,      ITM_WDOT,               RB_IP},
  {ITM_GAPPER_L,         ITM_PERIOD,             RB_IP},
  {ITM_GAPWIDPER_L,      ITM_WPERIOD,            RB_IP},
  {ITM_GAPCOM_L,         ITM_COMMA,              RB_IP},
  {ITM_GAPWIDCOM_L,      ITM_WCOMMA,             RB_IP},
  {ITM_GAPAPO_L,         ITM_QUOTE,              RB_IP},
  {ITM_GAPNARAPO_L,      ITM_NQUOTE,             RB_IP},
  {ITM_GAPSPC_L,         ITM_SPACE_PUNCTUATION,  RB_IP},
  {ITM_GAPNARSPC_L,      ITM_SPACE_4_PER_EM,     RB_IP},
  {ITM_GAPDBLSPC_L,      ITM_SPACE_EM,           RB_IP},
  {ITM_GAPUND_L,         ITM_UNDERSCORE,         RB_IP},
  {ITM_GAPNIL_L,         ITM_NULL,               RB_IP},
  {ITM_GAPDOT_R,         ITM_DOT,                RB_FP},
  {ITM_GAPWIDDOT_R,      ITM_WDOT,               RB_FP},
  {ITM_GAPPER_R,         ITM_PERIOD,             RB_FP},
  {ITM_GAPWIDPER_R,      ITM_WPERIOD,            RB_FP},
  {ITM_GAPCOM_R,         ITM_COMMA,              RB_FP},
  {ITM_GAPWIDCOM_R,      ITM_WCOMMA,             RB_FP},
  {ITM_GAPAPO_R,         ITM_QUOTE,              RB_FP},
  {ITM_GAPNARAPO_R,      ITM_NQUOTE,             RB_FP},
  {ITM_GAPSPC_R,         ITM_SPACE_PUNCTUATION,  RB_FP},
  {ITM_GAPNARSPC_R,      ITM_SPACE_4_PER_EM,     RB_FP},
  {ITM_GAPDBLSPC_R,      ITM_SPACE_EM,           RB_FP},
  {ITM_GAPUND_R,         ITM_UNDERSCORE,         RB_FP},
  {ITM_GAPNIL_R,         ITM_NULL,               RB_FP},
  {ITM_GAPDOT_RX,        ITM_DOT,                RB_RX},
  {ITM_GAPWIDDOT_RX,     ITM_WDOT,               RB_RX},
  {ITM_GAPPER_RX,        ITM_PERIOD,             RB_RX},
  {ITM_GAPWIDPER_RX,     ITM_WPERIOD,            RB_RX},
  {ITM_GAPCOM_RX,        ITM_COMMA,              RB_RX},
  {ITM_GAPWIDCOM_RX,     ITM_WCOMMA,             RB_RX},
  {ITM_RM_HALF_EVEN,     0,                      RB_RM},
  {ITM_RM_HALF_UP,       1,                      RB_RM},
  {ITM_RM_HALF_DOWN,     2,                      RB_RM},
  {ITM_RM_UP,            3,                      RB_RM},
  {ITM_RM_DOWN,          4,                      RB_RM},
  {ITM_RM_CEILING,       5,                      RB_RM},
  {ITM_RM_FLOOR,         6,                      RB_RM},
  #if defined(OPTION_DRG_CFG)
    {ITM_DRG_DEG,          amDegree,               CB_DRG},
    {ITM_DRG_RAD,          amRadian,               CB_DRG},
    {ITM_DRG_GRAD,         amGrad,                 CB_DRG},
    {ITM_DRG_DMS,          amDMS,                  CB_DRG},
    {ITM_DRG_MULPI,        amMultPi,               CB_DRG},
    {ITM_DRG_NIM,          DRG_NIM_BIT,            CB_DRG},
    {ITM_DRG_AUTADM,       DRG_AUTO_ADM_BIT,       CB_DRG},
  #endif // OPTION_DRG_CFG

  {ITM_S08,              ITM_S08,                MB_MAC},
  {ITM_U08,              ITM_U08,                MB_MAC},
  {ITM_S16,              ITM_S16,                MB_MAC},
  {ITM_U16,              ITM_U16,                MB_MAC},
  {ITM_S32,              ITM_S32,                MB_MAC},
  {ITM_U32,              ITM_U32,                MB_MAC},
  {ITM_S64,              ITM_S64,                MB_MAC},
  {ITM_U64,              ITM_U64,                MB_MAC},
  {ITM_SETCHN,           ITM_SETCHN,             MB_MAC},
  {ITM_SETEUR,           ITM_SETEUR,             MB_MAC},
  {ITM_SETIND,           ITM_SETIND,             MB_MAC},
  {ITM_SETJPN,           ITM_SETJPN,             MB_MAC},
  {ITM_SETUK,            ITM_SETUK,              MB_MAC},
  {ITM_SETUSA,           ITM_SETUSA,             MB_MAC},
  {ITM_SETDFLT,          ITM_SETDFLT,            MB_MAC},

  {ITM_PRINTERHP,        PRINTER_HP,             RB_PRM},
  {ITM_PRINTERMARTEL,    PRINTER_MARTEL,         RB_PRM},
  {ITM_PRINTERON,        true,                   RB_PRON},
  {ITM_PRINTEROFF,       false,                  RB_PRON},
  {ITM_MAN,              MAN,                    RB_PM},
  {ITM_NORM,             NORM,                   RB_PM},
  {ITM_TRACE,            TRACE,                  RB_PM},
  {ITM_STRACE,           STRACE,                 RB_PM},

  {ITM_UCNST,            FLAG_UCNST,             CB_JC},  //Attach units to constants
  {ITM_UCOMB,            FLAG_UCOMB,             CB_JC},  //Combine a unit result onto its named SI unit
};


TO_QSPI const struct {                         // CB_JC: CHECK BOX Curve fitting parameters: {JC_param, CF_flag}
  uint16_t jcParam;
  uint16_t cfFlag;
} fittingParams[] = {
  {JC_LINEAR_FITTING,      CF_LINEAR_FITTING},
  {JC_EXPONENTIAL_FITTING, CF_EXPONENTIAL_FITTING},
  {JC_LOGARITHMIC_FITTING, CF_LOGARITHMIC_FITTING},
  {JC_POWER_FITTING,       CF_POWER_FITTING},
  {JC_ROOT_FITTING,        CF_ROOT_FITTING},
  {JC_HYPERBOLIC_FITTING,  CF_HYPERBOLIC_FITTING},
  {JC_PARABOLIC_FITTING,   CF_PARABOLIC_FITTING},
  {JC_CAUCHY_FITTING,      CF_CAUCHY_FITTING},
  {JC_GAUSS_FITTING,       CF_GAUSS_FITTING}
};

TO_QSPI const uint16_t systemFlagParams[] = {  // CB_JC CHECK BOX System flags checked with getSystemFlag()
  FLAG_CPXRES,
  FLAG_SPCRES,
  FLAG_LEAD0,
  FLAG_HPRP,
  FLAG_MNUp1,
  FLAG_HPBASE,
  FLAG_AMORT_HP12C,
  FLAG_BOLD,
  FLAG_SIGZEROS,
  FLAG_2TO10,
  FLAG_DENANY,
  FLAG_DENFIX,
  FLAG_PROPFR,
  FLAG_FRACT,
  FLAG_PRTACT,
  FLAG_ERPN,
  FLAG_TOPFX,
  FLAG_SERCON,
  FLAG_T47,
  FLAG_M_ALL,
  FLAG_CARRY,
  FLAG_OVERFLOW,
  FLAG_FRCYC,
  FLAG_LARGELI,
  FLAG_IRFRAC,
  FLAG_CPXPLOT,
  FLAG_IMPLOT,
  FLAG_SHOWX,
  FLAG_SHOWY,
  FLAG_PBOX,
  FLAG_PCURVE,
  FLAG_PCROS,
  FLAG_PPLUS,
  FLAG_PLINE,
  FLAG_SCALE,
  FLAG_VECT,
  FLAG_NVECT,
  FLAG_PRMS,
  FLAG_PINTG,
  FLAG_PDIFF,
  FLAG_PSHADE,
  FLAG_PL_2L,
  FLAG_NUMLOCK,
  FLAG_USER,
  FLAG_SH_LONGPRESS,
  FLAG_DREAL,
  FLAG_CPXMULT,
  FLAG_TOPHEX,
  FLAG_BCD,
  FLAG_G_DOUBLETAP,
  FLAG_SHFT_4s,
  FLAG_FGGR,
  FLAG_3DPHYS,
  FLAG_3DXYZ,
  FLAG_TRACE,
  FLAG_AUTOVALID,
  FLAG_GRFRHS,
  FLAG_UCNST,
  FLAG_UCOMB
};



int8_t fnCbIsSet(int16_t item) {
  int8_t result = NOVAL;
  int16_t itemNr = max(item, -item);

  if(itemNotAvail(item)) {
    return result;
  }

  size_t n = nbrOfElements(indexOfRadioCbEepromItems);
  for(uint_fast8_t i = 0; i < n; i++) {
    if(indexOfRadioCbEepromItems[i].itemNr == itemNr) {
      //printf("^^^^**** item found %d\n", itemNr);
      bool_t is_cb = false;
      bool_t is_mb = false;
      int32_t rb_param = 0;
      bool_t cb_param = false;
      uint16_t param = indexOfRadioCbEepromItems[i].param;

      switch(indexOfRadioCbEepromItems[i].radioButton) {
        case RB_AM:  rb_param = currentAngularMode;
                     break;

        case RB_CM:  if(getSystemFlag(FLAG_POLAR)) rb_param = CM_POLAR;
                     else                          rb_param = CM_RECTANGULAR;
                     break;

        case RB_CU:  if(getSystemFlag(FLAG_CPXj)) rb_param = CU_J;
                     else                         rb_param = CU_I;
                     break;

        case RB_DF:  if(getSystemFlag(FLAG_YMD))      rb_param = DF_YMD;
                     else if(getSystemFlag(FLAG_DMY)) rb_param = DF_DMY;
                     else                             rb_param = DF_MDY;
                     break;

        case RB_DI:  rb_param = displayFormat;
                     break;

        case RB_DO:  if(getSystemFlag(FLAG_ENGOVR)) rb_param = DO_ENG;
                     else                           rb_param = DO_SCI;
                     break;

        case RB_ID:  rb_param = Input_Default;
                     break;

        case RB_IM:  rb_param = shortIntegerMode;
                     break;

        case RB_PS:  if(getSystemFlag(FLAG_MULTx)) rb_param = PS_CROSS;
                     else                          rb_param = PS_DOT;
                     break;

        case RB_WS:  rb_param = shortIntegerWordSize;
                     break;

        case RB_SS:  if(getSystemFlag(FLAG_SSIZE8)) rb_param = SS_8;
                     else                           rb_param = SS_4;
                     break;

        case RB_TF:  if(getSystemFlag(FLAG_TDM24)) rb_param = TF_H24;
                     else                          rb_param = TF_H12;
                     break;

        case RB_TV:  if(getSystemFlag(FLAG_ENDPMT)) rb_param = FN_END;
                     else                           rb_param = FN_BEG;
                     break;

        case RB_GW:  if(getSystemFlag(FLAG_GROW))   rb_param = ITM_M_GROW;
                     else                           rb_param = ITM_M_WRAP;
                     break;

        case RB_F:   rb_param = LongPressF;
                     break;

        case RB_M:   rb_param = LongPressM;
                     break;

        case RB_BCD: rb_param = bcdDisplaySign;
                     break;

        case RB_SA:  rb_param = 16384 + Norm_Key_00.func;
                     //printf("^^^^*** activated %d\n", rb_param);
                     break;

        case RB_HX:  if(lastIntegerBase != 0) {
                       rb_param = lastIntegerBase;
                     }
                     else {
                      return result;
                     }
                     break;

        case RB_FP:  rb_param = gapItemRight;
                     break;

        case RB_IP:  rb_param = gapItemLeft;
                     break;

        case RB_RX:  rb_param = gapItemRadix;
                     break;

        case RB_RM:  rb_param = displayRoundActive() ? displayRoundingMode : roundingMode;
                     break;

        #if defined(OPTION_DRG_CFG)
          case CB_DRG: is_cb = true;
                       cb_param = (drgConfig >> param) & 1;
                       break;
        #endif // OPTION_DRG_CFG

        #if defined(OPTION_SERCON)
          case CB_USB: is_cb = true;
                       cb_param = (usbMode & param) != 0;
                       break;
        #endif // OPTION_SERCON

        case RB_KY:  rb_param = calcModel;
                     if(itemNr == ITM_USER_R47) {
                       switch(calcModel) {
                         case USER_R47f_g   :
                         case USER_R47bk_fg :
                         case USER_R47fg_bk :
                         case USER_R47fg_g  : rb_param = USER_R47; break;
                         default:;
                       }
                     }
                     break;

        case MB_MAC: is_mb = true;
                     switch(param){
                       case ITM_S08     :  cb_param = shortIntegerWordSize == 8  && shortIntegerMode==SIM_2COMPL; break;
                       case ITM_U08     :  cb_param = shortIntegerWordSize == 8  && shortIntegerMode==SIM_UNSIGN; break;
                       case ITM_S16     :  cb_param = shortIntegerWordSize == 16 && shortIntegerMode==SIM_2COMPL; break;
                       case ITM_U16     :  cb_param = shortIntegerWordSize == 16 && shortIntegerMode==SIM_UNSIGN; break;
                       case ITM_S32     :  cb_param = shortIntegerWordSize == 32 && shortIntegerMode==SIM_2COMPL; break;
                       case ITM_U32     :  cb_param = shortIntegerWordSize == 32 && shortIntegerMode==SIM_UNSIGN; break;
                       case ITM_S64     :  cb_param = shortIntegerWordSize == 64 && shortIntegerMode==SIM_2COMPL; break;
                       case ITM_U64     :  cb_param = shortIntegerWordSize == 64 && shortIntegerMode==SIM_UNSIGN; break;
                       case ITM_SETCHN  :
                       case ITM_SETEUR  :
                       case ITM_SETIND  :
                       case ITM_SETJPN  :
                       case ITM_SETUK   :
                       case ITM_SETUSA  :
                       case ITM_SETDFLT :  cb_param = isConfigCommon(param); break;
                       default:;
                     }
                     break;

        case RB_PRM: rb_param = printerState.printer_model;
                     break;

        case RB_PRON: rb_param = printerState.print_on;
                     break;

        case RB_PM:  rb_param = (getSystemFlag(FLAG_TRACE) ? getSystemFlag(FLAG_NORM) ? STRACE : TRACE : getSystemFlag(FLAG_NORM) ? NORM : MAN);
                     break;

        case CB_JC:  is_cb = true;


                      uint16_t param = indexOfRadioCbEepromItems[i].param;
                      bool_t param_found = false;


                      for(uint_fast16_t j = 0; j < nbrOfElements(fittingParams); j++) {                                         // Check fitting parameters
                        if(param == fittingParams[j].jcParam) {
                          cb_param = ((lrSelection & fittingParams[j].cfFlag) == fittingParams[j].cfFlag);
                          param_found = true;
                          break;
                        }
                      }

                      if(!param_found) {
                        for(uint_fast16_t j = 0; j < nbrOfElements(systemFlagParams); j++) {                                    // Check system flag parameters only if not found yet
                          if(param == systemFlagParams[j]) {
                            cb_param = getSystemFlag(param);
                            param_found = true;
                            break;
                          }
                        }
                      }


                      if(!param_found) {
                        switch(param) {                                                                                         // Handle remaining cases only if not found yet
                          case USER_R47f_g:
                          case USER_R47bk_fg:
                          case USER_R47fg_bk:
                          case USER_R47fg_g:       cb_param = calcModel == param;                     break;

                          case JC_ORTHOGONAL_FITTING: cb_param = (orOrtho(lrSelection) == CF_ORTHOGONAL_FITTING); break;

                          case JC_UC:              cb_param = !alphaCase;                             break;
                          case JC_SS:              cb_param = scrLock != NC_NORMAL;                   break;

                          case FLAG_MYM_TRIPLE:
                          case FLAG_HOME_TRIPLE:
                            cb_param = getSystemFlag(param);
                            if(getSystemFlag(FLAG_HOME_TRIPLE) && getSystemFlag(FLAG_MYM_TRIPLE)) {
                              clearSystemFlag(FLAG_MYM_TRIPLE);
                            }
                            break;

                          case FLAG_BASE_HOME:
                          case FLAG_BASE_MYM:
                            cb_param = getSystemFlag(param);
                            if(getSystemFlag(FLAG_BASE_HOME) && getSystemFlag(FLAG_BASE_MYM)) {
                              clearSystemFlag(FLAG_BASE_HOME);
                            }
                            break;

                          case FLAG_FGLNLIM:
                          case FLAG_FGLNFUL:
                            cb_param = getSystemFlag(param);
                            if(getSystemFlag(FLAG_FGLNLIM) && getSystemFlag(FLAG_FGLNFUL)) {
                              clearSystemFlag(FLAG_FGLNLIM);
                            }
                            break;

                          case FLAG_ENDPMT:       cb_param = !getSystemFlag(FLAG_ENDPMT);             break;

                          #if defined(INLINE_TEST)
                            case JC_ITM_TST:       cb_param = testEnabled;                            break;
                          #endif

                          default: ;
                        }
                      }

          default: ;
      }

      if(is_mb) {
        //printf("^^^^*** %d %d\n", indexOfRadioCbEepromItems[i].param, cb_param);
        result = cb_param ? MB_TRUE : MB_FALSE;
      }
      else if(is_cb) {
        //printf("^^^^*** %d %d\n", indexOfRadioCbEepromItems[i].param, cb_param);
        result = cb_param ? CB_TRUE : CB_FALSE;
      }
      else {
        //printf("^^^^*** %d %d\n", indexOfRadioCbEepromItems[i].param, rb_param);
        result = (indexOfRadioCbEepromItems[i].param == rb_param ? RB_TRUE : RB_FALSE);
      }
    }
  }
  return result;
}


void fnRefreshState(void) {                      // 2023-07-18 This seems antiquated. If it has no effect, all calls to fnRefreshState can be removed. Leaving commented for a while.
  doRefreshSoftMenu = true;
}


int16_t fnItemShowValue(int16_t item) {
  int16_t result = NOVAL;
  uint16_t itemNr = max(item, -item);
  switch(itemNr) {
    case ITM_DSTACK:    result = displayStack;                                      break; //  132
    case ITM_TDISP:     result = timeDisplayFormatDigits;                           break;
    case ITM_SHOIREP:   result = displayStackSHOIDISP;                              break;
    case ITM_FIX:       if(displayFormat == DF_FIX) result = displayFormatDigits;   break; //  185
    case ITM_SIGFIG:    if(displayFormat == DF_SF)  result = displayFormatDigits;   break; // 1682
    case ITM_ENG:       if(displayFormat == DF_ENG) result = displayFormatDigits;   break; //  145
    case ITM_UNIT:      if(displayFormat == DF_UN)  result = displayFormatDigits;   break; // 1693
    case ITM_SCI:       if(displayFormat == DF_SCI) result = displayFormatDigits;   break; //  545
    case ITM_ALL:       if(displayFormat == DF_ALL) result = displayFormatDigits;   break; //   20
    case ITM_MZOOMY:
    case ITM_PZOOMY:    result = calcMode == CM_PLOT_STAT ? PLOT_ZOOM : PLOT_ZMY;   break;
    case ITM_WSIZE:     result = shortIntegerWordSize;                              break; //  664
    case ITM_RNG:       result = exponentLimit;                                     break;
    case ITM_BASENR:    result = dispBase;                                          break;
    case ITM_SETSIG2:   result = (significantDigits == 0 ? 34 : significantDigits); break;
    case ITM_XSDIGS:    result = (xSignificantDigits == 0 ? 1034 : xSignificantDigits); break;
    case ITM_SETFDIGS:  result = (fractionDigits == 0 ? 34 : fractionDigits);       break;
    case ITM_DSPCYCLE:  result = 32700 + displayFormat;                             break;
    case ITM_SCR:       result = (scrLock & 0x03) | (nextChar & 0x03);              break;
    case ITM_DSP:       result = displayFormatDigits;                               break;
//    case ITM_GET_ADM:
    case ITM_SET_ADM:   result = admValue();                                        break;
    case ITM_SET_GRAMOD: result = graMod;                                          break;
  #if defined(OPTION_ATEXT_FONTS)
    case ITM_SET_GRFNT: result = graFont;                                         break;
  #endif // OPTION_ATEXT_FONTS
  #if defined(OPTION_SERCON)
    case ITM_SET_USBMOD:result = usbMode;                                           break;
  #endif // OPTION_SERCON
  #if defined(OPTION_LP_DP_TIMING)
    case ITM_SET_LPFCT: result = (10000 + longPressFactor) / 100;                   break;  // factor in percent: 3 digits fit beside the label
    case ITM_SET_DPFCT: result = (10000 + doublePressFactor) / 100;                 break;
  #endif // OPTION_LP_DP_TIMING
//    case ITM_GET_ISM:
    case ITM_SET_ISM:   result = shortIntegerModeValue();                           break;
//    case ITM_GET_REALDF:
    case ITM_SET_REALDF:result = displayFormat;                                     break;
//    case ITM_GETDMX:
    case ITM_SET_DMX:   result = denMax;                                            break;
//    case ITM_GET_NDEC:
    case ITM_SET_NDEC:  result = displayFormatDigits;                               break;
    case ITM_HIDE:      result = exponentHideLimit;                                 break;
    case ITM_BESTF:     result = (lrSelection) & 0x1FF;                             break;
    case ITM_SET_DRM:   result = displayRoundingMode;                               break;
    case ITM_RMODE:     result = roundingMode;                                      break;
    case ITM_SET_RM:    result = roundingMode;                                      break;
    case ITM_HASH_JM:   if(lastIntegerBase != 0) {
                          result = (int16_t)lastIntegerBase;
                        }
                        break;
    case ITM_TIMER_SIGMA_L:
    case ITM_TIMER_SIGMA_T: result = statisticalSumsPointer == NULL ? 0 : realToUint32C47(SIGMA_N, NULL); break;
    case ITM_TIMER_R_L:
    case ITM_TIMER_R_T:     result = timerCraAndDeciseconds &0x7F; break;
    case ITM_VOL:
    case ITM_VOLPLUS:
    case ITM_VOLMINUS:  result = getBeepVolume();                                   break; // DL
    case ITM_PRINTERDLAY: result = printerState.delay;                              break; // DL
    case ITM_SET_42ALPHA:
    case ITM_SET_42ALPHAX:
                        result = regCtoKS(alphaRegister);                         break; // DL
    default:            if(indexOfItems[itemNr].func == itemToBeCoded) {
                         result = ITEM_NOT_CODED;
                        }
  }
  return result;
}


char tmp[29];  // figlabel() appends showText when the text before it and showText take 14 bytes or fewer, and writes each of its bytes as up to two: 28 bytes and the NUL
void add_digitglyph_to_tmp2(char* tmp2, int16_t xx) {
  tmp2[0] = 0;

  stringCopy(tmp2, STD_BASE_0);     //can also be STD_SUB_0 for a slightly raised look
  if(1 <= xx && xx <= 16) {
    stringCopy(tmp2, STD_BASE_1);   //can also be STD_SUB_1 for a slightly raised look
    tmp2[1] += (xx-1);
  }
}


void use_base_glyphs(char* tmp1, int16_t xx) {              // Needs non-local variable tmp2
  char tmp2[16];
  tmp1[0] = 0;

  if(xx <= 16) {
    add_digitglyph_to_tmp2(tmp2, xx);                         stringCopy(tmp1, tmp2);
  }
  else if(xx <= 99) {
    add_digitglyph_to_tmp2(tmp2, xx / 10);                    stringCopy(tmp1,                          tmp2);
    add_digitglyph_to_tmp2(tmp2, xx % 10);                    stringCopy(tmp1 + stringByteLength(tmp1), tmp2);
  }
  else if(xx <= 999) {
    add_digitglyph_to_tmp2(tmp2,  xx / 100);                  stringCopy(tmp1,                          tmp2);
    add_digitglyph_to_tmp2(tmp2, (xx % 100) / 10);            stringCopy(tmp1 + stringByteLength(tmp1), tmp2);
    add_digitglyph_to_tmp2(tmp2, (xx % 100) % 10);            stringCopy(tmp1 + stringByteLength(tmp1), tmp2);
  }
  else if(xx <= 9999) {
    add_digitglyph_to_tmp2(tmp2,   xx / 1000);                stringCopy(tmp1,                          tmp2);     //9876 > 9
    add_digitglyph_to_tmp2(tmp2,  (xx % 1000) / 100);         stringCopy(tmp1 + stringByteLength(tmp1), tmp2);     //876  > 8
    add_digitglyph_to_tmp2(tmp2, ((xx % 1000) % 100) / 10);   stringCopy(tmp1 + stringByteLength(tmp1), tmp2);     //76   > 7
    add_digitglyph_to_tmp2(tmp2, ((xx % 1000) % 100) % 10);   stringCopy(tmp1 + stringByteLength(tmp1), tmp2);     //6
  }
  else {
    snprintf(tmp1, 12, "%d", xx);
  }
}


char *stringToSub(const char *showText) {
  static char buf[64];
  buf[0] = 0;
  while(*showText != 0 && stringByteLength(buf) + 2 < (int)sizeof(buf)) {
    if(*showText>='A' && *showText<='Z') {
      stringCopy(buf + stringByteLength(buf), STD_SUB_A);
      buf[stringByteLength(buf)-1] += *showText-'A';
    }
    else if(*showText>='a' && *showText<='z') {
      stringCopy(buf + stringByteLength(buf), STD_SUB_a);
      buf[stringByteLength(buf)-1] += *showText-'a';
    }
    else if(*showText>='0' && *showText<='9') {
      stringCopy(buf + stringByteLength(buf), STD_SUB_0);
      buf[stringByteLength(buf)-1] += *showText-'0';
    }
    else {
      char tt[2];
      tt[0] = *showText;
      tt[1] = 0;
      stringCopy(buf + stringByteLength(buf), tt);
    }
    showText++;
  }
  return buf;
}

char *figlabel(const char *label, const char* showText, int16_t showValue) {      //JM
  //uint16_t ii=0;
  //while(label[ii] != 0) {
  //  printf("(%u)=%c=%u ", ii, label[ii], label[ii]);
  //  ii++;
  //}
  //printf(">>>>> %1u %1u\n", (uint8_t)showText[strlen(showText)-2], (uint8_t)showText[strlen(showText)-1]);
  //printf("\n");

  char tmp1[16];
  tmp[0] = 0;

  if(stringByteLength(label) <= 15) {
    stringCopy(tmp, label);
  }

  if(showValue != NOVAL && showValue != ITEM_NOT_CODED && showValue < 0) {
    stringCopy(tmp + stringByteLength(tmp), STD_SUB_MINUS);
  }

  if(showValue != NOVAL && showValue != ITEM_NOT_CODED && stringByteLength(label) <= 8) {
    showValue = max(showValue, -showValue);
    use_base_glyphs(tmp1, showValue);
    stringCopy(tmp + stringByteLength(tmp), tmp1);
  }

  if(showText[0] != 0 && stringByteLength(tmp)+stringByteLength(showText) + 1 <= 15) {
    //stringCopy(tmp + stringByteLength(tmp), showText);
    uint16_t ii = 0;
    while(showText[ii] != 0) {
      switch(showText[ii]) {
        case '+':  stringCopy(tmp + stringByteLength(tmp), STD_SUB_PLUS);   break;
        case ',':  stringCopy(tmp + stringByteLength(tmp), STD_COMMA);      break;
        case '-':  stringCopy(tmp + stringByteLength(tmp), STD_SUB_MINUS);  break;
        case '.':  stringCopy(tmp + stringByteLength(tmp), STD_PERIOD);     break;
        case '_':  stringCopy(tmp + stringByteLength(tmp), STD_UNDERSCORE); break;
        case ' ':  stringCopy(tmp + stringByteLength(tmp), STD_OPEN_BOX);   break;
        case '\'': stringCopy(tmp + stringByteLength(tmp), STD_QUOTE);      break;
        default: {
          uint16_t tmpi = (uint16_t)((((uint8_t)(showText[ii]) & 0x00FF)) << 8) + (uint16_t)((uint8_t)(showText[ii+1]));
          if(0x0101 == tmpi) {
            stringCopy(tmp + stringByteLength(tmp), STD_o_STROKE);
            ii++;
          }

          //any other characters won't have actual subscript conversions and are returned translated, or as is
          //printf(">>>> %u %u\n", (uint8_t)showText[ii], (uint8_t)showText[ii+1]);
          else if((showText[ii] & 0x80) && (showText[ii+1] != 0)) {
            char tt[3];
            tt[0] = 0;
            tt[1] = 0;
            tt[2] = 0;

            if(((uint16_t)(STD_SPACE_PUNCTUATION[0] & 0x00FF) << 8) + (STD_SPACE_PUNCTUATION[1] & 0x00FF) == tmpi) {
              stringCopy(tmp + stringByteLength(tmp), STD_OPEN_BOX);
              ii++;
            }

            else if(((uint16_t)(STD_SPACE_4_PER_EM[0] & 0x00FF) << 8) + (STD_SPACE_4_PER_EM[1] & 0x00FF) == tmpi) {
              stringCopy(tmp + stringByteLength(tmp), STD_INV_BRIDGE);
              ii++;
            }

            else if(((uint16_t)(STD_SPACE_EM[0] & 0x00FF) << 8) + (STD_SPACE_EM[1] & 0x00FF) == tmpi) {
              stringCopy(tmp + stringByteLength(tmp), STD_OPEN_BOX STD_OPEN_BOX);
              ii++;
            }

            else { //double byte
              //printf(">>>> Double byte in RB\n");
              tt[0] = showText[ii++];
              tt[1] = showText[ii];
              stringCopy(tmp + stringByteLength(tmp), tt);
            }
          }

          else { //single byte
            //printf(">>>> Single byte in RB\n");
            char tt[2];
            tt[0] = showText[ii];
            tt[1] = 0;
            stringCopy(tmp + stringByteLength(tmp), stringToSub(tt));
          }
        }
      }
      ii++;
    }
  }
  #if defined(OPTION_UNIT_ALGEBRA)
  if(strstr(tmp, STD_RIGHT_ARROW) != NULL || strstr(tmp, "kWh") == NULL) {  // E for kWh belongs to a conversion label, which always has the arrow
    compressConversionName(tmp);                                              // here; a UNITS cell keeps its /kWh
  }
  #else // !OPTION_UNIT_ALGEBRA
  compressConversionName(tmp);
  #endif // OPTION_UNIT_ALGEBRA
  return tmp;
}                                                           //JM ^^
