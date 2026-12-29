// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#include "c47.h"
#include "version.h"

TO_QSPI static const char bugScreenIdMustNotBe0[] = "In function showSoftmenu: id must not be 0!";


/* The numbers refer to the index of items in items.c
 *         item <     0  ==>  sub menu
 *     0 < item <  9999  ==>  item
 */

/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */
TO_QSPI const int16_t menu_42[]          = { ITM_42STRING,                  ITM_42APPEND,               ITM_42ARCL,               ITM_42ASTO,            ITM_42AVIEW,                 ITM_42CLA,
                                             ITM_42ALENG,                   ITM_42POSA,                 ITM_42AROT,               ITM_42ASHF,            ITM_42PROMPT,                ITM_42AIP,
                                             ITM_42KEYG,                    ITM_42KEYX,                 ITM_42VRMNU,              ITM_42PRA,             ITM_42ATOX,                  ITM_42XTOA,

                                             ITM_42HMSPLUS,                 ITM_42HMSSUB,               ITM_42DATEPLUS,           ITM_42DDAYS,           ITM_42DOW,                   ITM_NULL,
                                             ITM_M_DIMQ,                    ITM_NULL,                   ITM_NULL,                 ITM_RTNSTP,            ITM_SET_42ALPHA,             ITM_GET_42ALPHA                };


TO_QSPI const int16_t menu_BITS[]        = { ITM_LOGICALAND,                ITM_LOGICALOR,              ITM_LOGICALXOR,           ITM_LOGICALNOT,        ITM_MASKL,                   ITM_MASKR,
                                             ITM_LOGICALNAND,               ITM_LOGICALNOR,             ITM_LOGICALXNOR,          ITM_NUMB,              ITM_ZIP,                     ITM_UNZIP,
                                             ITM_SB,                        ITM_BS,                     ITM_BC,                   ITM_CB,                ITM_FF,                      ITM_FB,

                                             ITM_SL1,                       ITM_SR1,                    ITM_RL1,                  ITM_RR1,               ITM_RLC1,                    ITM_RRC1,
                                             ITM_SL,                        ITM_SR,                     ITM_RL,                   ITM_RR,                ITM_RLC,                     ITM_RRC,
                                             ITM_MIRROR,                    ITM_ASR,                    ITM_LJ,                   ITM_RJ,                ITM_FF,                      -MNU_BITSET                    };

TO_QSPI const int16_t menu_CLK[]         = { ITM_DATE,                      ITM_DtoJ,                   ITM_TIME,                 ITM_DTtoJ,             ITM_JtoDT,                   ITM_TIMER,
                                             ITM_DATEto,                    ITM_ymdTo,                  ITM_TIMEto,               ITM_msTo,              ITM_dotD,                    ITM_LEAPQ,
                                             ITM_toDATE,                    ITM_XtoDATE,                ITM_toTIME,               ITM_HMStoTM,           ITM_HRtoTM,                  ITM_YY_DFLT,

                                             ITM_CLK12,                     ITM_CLK24,                  ITM_TDISP,                ITM_DMY,               ITM_MDY,                     ITM_YMD,
                                             ITM_SETDAT,                    ITM_SETTIM,                 ITM_WDAY,                 ITM_DAY,               ITM_MONTH,                   ITM_YEAR,
                                             ITM_DATE,                      ITM_TIME,                   ITM_WOY,                  ITM_SECOND,            ITM_MINUTE,                  ITM_HR_DEG,

                                             ITM_GET_JUL_GREG,              ITM_JUL_GREG,               ITM_JUL_GREG_1582,        ITM_JUL_GREG_1752,     ITM_JUL_GREG_1873,           ITM_JUL_GREG_1949,
                                             ITM_GET_WOY,                   ITM_NULL,                   ITM_NULL,                 ITM_WOY_ISO,           ITM_WOY_US,                  ITM_WOY_ME                    };


TO_QSPI const int16_t menu_CLR[]         = { ITM_CLSIGMA,                   ITM_CLMENU,                 ITM_CLCVAR,               ITM_CLALPHA,            ITM_CLX,                     ITM_CLSTK,
                                             ITM_CLFALL,                    ITM_CLMALL,                 ITM_CLVALL,               ITM_CLD,                ITM_CLLCD,                   ITM_CLREGS,
                                             ITM_RESET,                     ITM_CLRMOD,                 ITM_CLFIN,                ITM_CLGRF,              ITM_CLSTRUC,                   -MNU_DELETE                   };

/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */
TO_QSPI const int16_t menu_CPX[]         = { ITM_RE,                        ITM_IM,                     ITM_CONJ,                 ITM_REexIM,            ITM_op_j,                    ITM_op_j_pol,                       //JM re-arranged menu. CPX menu
                                             KEY_COMPLEX,                   ITM_UNITV,                  ITM_MAGNITUDE,            ITM_ARG,               ITM_DOT_PROD,                ITM_CROSS_PROD,                     //JM re-arranged menu. CPX menu
                                             ITM_toREC2,                    ITM_toPOL2,                 ITM_CXtoRE,               ITM_REtoCX,            ITM_RECT,                    ITM_POLAR                     };    //JM re-arranged menu

TO_QSPI const int16_t menu_DISP[]        = { ITM_FIX,                       ITM_SCI,                    ITM_ENG,                  ITM_UNIT,              ITM_SIGFIG,                  ITM_ALL,
                                             ITM_FRACT,                     ITM_IRFRAC,                 ITM_PROPFR,               ITM_DENMAX2,           ITM_DENANY,                  ITM_DENFIX,
                                             ITM_ENGL,                      ITM_ENGR,                   ITM_ENGCL,                ITM_SETFDIGS,          ITM_FRCYC,                   ITM_SIGZEROS,

                                             ITM_LARGELI,                   ITM_DREAL,                  ITM_DSTACK,               ITM_SHOIREP,           ITM_BASENR,                  ITM_CLKp2,
                                             ITM_CPXI,                      ITM_CPXJ,                   ITM_NULL,                 ITM_CPXMULT,           ITM_MULTCR,                  ITM_MULTDOT,
                                             ITM_SCIOVR,                    ITM_ENGOVR,                 ITM_NULL,                 ITM_TDISP,             ITM_RNG,                     ITM_HIDE,

                                             ITM_SETCHN,                    ITM_SETEUR,                 ITM_SETIND,               ITM_SETJPN,            ITM_SETUK,                   ITM_SETUSA,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_SETDFLT,
                                             ITM_GAP_L,                     ITM_GAP_RX,                 ITM_GAP_R,                ITM_NULL,              ITM_NULL,                    ITM_NULL                        };

#if defined(OPTION_DEVPROFILES)
  #if defined(OPTION_HP35)
    TO_QSPI const int16_t menu_Dev[]     = { ITM_SetHP35,                   ITM_SetC47,                 ITM_SetJM,                ITM_SetRJ,             ITM_NULL,                    ITM_NULL                        };
  #else
    TO_QSPI const int16_t menu_Dev[]     = { ITM_NULL,                      ITM_SetC47,                 ITM_SetJM,                ITM_SetRJ,             ITM_NULL,                    ITM_NULL                        };
  #endif
#else
  TO_QSPI const int16_t menu_Dev[]       = { ITM_NULL,                      ITM_SetC47,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                        };
#endif

TO_QSPI const int16_t menu_EXP[]         = { ITM_CUBE,                      ITM_YX,                     ITM_SQRT1PX2,             ITM_LOG2,              ITM_LN1X,                    ITM_LOGXY,                          //JM re-arranged menu. logxy and square to follow DM42 keyboard. Re-aligned with 42S keys.
                                             ITM_CUBEROOT,                  ITM_XTHROOT,                ITM_SQUAREROOTX,          ITM_2X,                ITM_EX1,                     ITM_EXP,                           //JM re-arranged menu. Added YˆX to follow DM42 keyboard. Swapped YˆX and Yˆ(1/X). Re-aligned with 42S keys.
                                             ITM_sinh,                      ITM_cosh,                   ITM_tanh,                 ITM_arsinh,            ITM_arcosh,                  ITM_artanh                    };

TO_QSPI const int16_t menu_TRI[]         = { ITM_DEG2,                      ITM_RAD2,                   ITM_GRAD2,                ITM_sin,               ITM_cos,                     ITM_tan,
                                             ITM_sinc,                      ITM_sincpi,                 ITM_atan2,                ITM_arcsin,            ITM_arccos,                  ITM_arctan,                         //JM re-arranged menu TRIG menu
                                             ITM_sinh,                      ITM_cosh,                   ITM_tanh,                 ITM_arsinh,            ITM_arcosh,                  ITM_artanh                    };    //JM re-arranged menu TRIG menu

TO_QSPI const int16_t menu_TRG_C47[]     = { ITM_DEG2,                      ITM_RAD2,                   ITM_GRAD2,                ITM_DMS2,              ITM_MULPI2,                  ITM_DRG,
                                             ITM_sinc,                      ITM_sincpi,                 ITM_ms,                   ITM_msTo,              ITM_toREC2,                  ITM_toPOL2,
                                             ITM_DEG,                       ITM_RAD,                    ITM_GRAD,                 ITM_DMS,               ITM_MULPI,                   ITM_atan2,                    };

TO_QSPI const int16_t menu_TRG_C47_MORE[]= { ITM_DEG2,                      ITM_RAD2,                   ITM_GRAD2,                ITM_sin,               ITM_cos,                     ITM_tan,
                                             ITM_sinc,                      ITM_sincpi,                 ITM_atan2,                ITM_arcsin,            ITM_arccos,                  ITM_arctan,                         //JM re-arranged menu TRIG menu
                                             ITM_sinh,                      ITM_cosh,                   ITM_tanh,                 ITM_arsinh,            ITM_arcosh,                  ITM_artanh                    };    //JM re-arranged menu TRIG menu
//R47 vv
TO_QSPI const int16_t menu_TRG[]         = { ITM_DEG,                       ITM_RAD,                    ITM_GRAD,                 ITM_DMS,               ITM_MULPI,                   ITM_atan2,
                                             ITM_DEG2,                      ITM_RAD2,                   ITM_GRAD2,                ITM_DMS2,              ITM_MULPI2,                  ITM_NULL,
                                             ITM_toREC2,                    ITM_toPOL2,                 ITM_ms,                   ITM_msTo,              ITM_sinc,                    ITM_sincpi,                   };
//D47 ^^

TO_QSPI const int16_t menu_FIN[]         = { ITM_SIGMAPLUS ,                ITM_PCT    ,                ITM_PC         ,          ITM_DELTAPC,            ITM_PCMG,                    ITM_PCPMG,
                                             ITM_SIGMAMINUS,                ITM_SIGMAx ,                ITM_NSIGMA     ,          ITM_XMEAN,              ITM_PCHPR,                   ITM_PCAER,
                                             ITM_CLSIGMA   ,                ITM_PCSIGMA,                ITM_PCSGM_DPCMN,          ITM_DPCMEAN,            ITM_PCMRR,                   -MNU_TVM                     };

/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */

TO_QSPI const int16_t menu_TVM[]         = { VAR_NPPER,                     VAR_IPonA,                  VAR_PV,                   VAR_PMT,               VAR_FV,                      ITM_CLRTVM,
                                             ITM_SETSIG2,                   VAR_Ip,                     ITM_PMT_Beg,              VAR_PPERonA,           VAR_CPERonA,                 ITM_RSTTVM,
                                             ITM_EFFTOI,                    ITM_ITOEFF,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    -MNU_AMORT                    };
//NEW
//TO_QSPI const int16_t menu_TVM[]         = { VAR_NPPER,                     VAR_IPonA,                  VAR_PV,                   VAR_PMT,               VAR_FV,                      ITM_CLRTVM,
//                                             ITM_SETSIG2,                   VAR_Ip,                     ITM_PMT_Beg,              VAR_PPERonA,           VAR_CPERonA,                 ITM_RSTTVM,
//                                             ITM_EFFTOI,                    ITM_ITOEFF,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    -MNU_AMORT                    };
//OLD
//TO_QSPI const int16_t menu_TVM[]         = { VAR_NPPER,                     VAR_IPonA,                  VAR_PV,                   VAR_PMT,               VAR_FV,                      VAR_PPERonA,
//                                             ITM_CLFIN,                     ITM_EFFTOI,                 ITM_ITOEFF,               ITM_NULL,              ITM_NULL,                    VAR_CPERonA,
//                                             ITM_BEGINP,                    ITM_ENDP,                   ITM_SETSIG2,              ITM_NULL,              ITM_NULL,                    -MNU_AMORT                    };


TO_QSPI const int16_t menu_AMORT[]       = { ITM_AMORT_P1,                  ITM_AMORT_P2,               ITM_AMORT_INT,            ITM_AMORT_PRN,         ITM_AMORT_BAL,               ITM_AMORT_NXT,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_AMORT_HP12C               };

TO_QSPI const int16_t menu_FLAGS[]       = { ITM_SF,                        ITM_FS,                     ITM_FF,                   ITM_STATUS,            ITM_FC,                      ITM_CF,
                                             ITM_FSS,                       ITM_FSC,                    ITM_FSF,                  ITM_FCF,               ITM_FCS,                     ITM_FCC,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_CLFALL                    };

TO_QSPI const int16_t menu_INFO[]        = { ITM_VERS,                      ITM_LASTERR,                ITM_LASTT,                ITM_TICKS,             ITM_PRINTERDLAYQ,            ITM_MEM,
                                             ITM_WHO,                       ITM_BATT,                   ITM_DISK,                 ITM_VOLQ,              ITM_LocRQ,                   ITM_LOADEDFILE,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_KTYP,                    ITM_MENUQ,

                                             ITM_TYPEQ,                     ITM_M_DIMNQ,                ITM_NEIGHB,               ITM_ULP,               ITM_SSIZE,                   ITM_WSIZEQ,
                                             ITM_GETRANGE,                  ITM_GETHIDE,                ITM_GETSDIGS,             ITM_GETFDIGS,          ITM_BESTFQ,                  ITM_NULL,
                                             ITM_GET_JUL_GREG,              ITM_GET_WOY,                ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                             ITM_GET_ADM,                   ITM_GET_ISM,                ITM_GET_REALDF,           ITM_GET_NDEC,          ITM_GET_DMX,                 ITM_GET_42ALPHA,
                                             ITM_SET_ADM,                   ITM_SET_ISM,                ITM_SET_REALDF,           ITM_SET_NDEC,          ITM_SET_DMX,                 ITM_SET_42ALPHAX,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                             ITM_GET_LPFCT,                 ITM_GET_DPFCT,              ITM_GET_GRAMOD,           ITM_GET_GRFNT,         ITM_GET_DRM,                 ITM_GET_RM,
                                             ITM_SET_LPFCT,                 ITM_SET_DPFCT,              ITM_SET_GRAMOD,           ITM_SET_GRFNT,         ITM_SET_DRM,                 ITM_SET_RM                    };

TO_QSPI const int16_t menu_RMODE[]       = { ITM_RM_HALF_EVEN,              ITM_RM_HALF_UP,             ITM_RM_HALF_DOWN,         ITM_RM_UP,             ITM_RM_DOWN,                  ITM_RM_FLOOR,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                     ITM_RM_CEILING               };

TO_QSPI const int16_t menu_DRM[]         = { ITM_RM_HALF_EVEN,              ITM_RM_HALF_UP,             ITM_RM_HALF_DOWN,         ITM_RM_UP,             ITM_RM_DOWN,                  ITM_RM_FLOOR,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                     ITM_RM_CEILING               };

TO_QSPI const int16_t menu_RNDMODES[]    = { ITM_DRM,                       ITM_ROUNDMM,                ITM_NULL,                 ITM_NULL,              ITM_NULL,                     ITM_NULL                     };

#if defined(OPTION_DRG_CFG)
#if (CALCMODEL != USER_R47)
TO_QSPI const int16_t menu_DRG[]         = { ITM_DRG_DEG,                   ITM_DRG_RAD,                ITM_DRG_GRAD,             ITM_DRG_DMS,           ITM_DRG_MULPI,               ITM_DRG,
#else
TO_QSPI const int16_t menu_DRG[]         = { ITM_DRG_DEG,                   ITM_DRG_RAD,                ITM_DRG_GRAD,             ITM_DRG_DMS,           ITM_DRG_MULPI,               ITM_NULL,
#endif
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_DRG_NIM,                   ITM_DRG_AUTADM,             ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };
  #define DRC_M -MNU_DRG
#else // !OPTION_DRG_CFG
  #define DRC_M ITM_NULL
#endif // OPTION_DRG_CFG


TO_QSPI const int16_t menu_INTS[]        = { ITM_A,                         ITM_B,                      ITM_C,                    ITM_D,                 ITM_E,                       ITM_F,
                                             ITM_IDIV,                      ITM_RMD,                    ITM_MOD,                  ITM_XMOD,              ITM_LINT,                    ITM_LCM,
                                             ITM_DBLDIV,                    ITM_DBLR,                   ITM_DBLMULT,              ITM_PMOD,              ITM_SINT,                    ITM_GCD                       };


TO_QSPI const int16_t menu_LOOP[]        = { ITM_DSE,                       ITM_DSZ,                    ITM_DSL,                  ITM_ISE,               ITM_ISZ,                     ITM_ISG,
                                             ITM_DECR,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_INC                       };

TO_QSPI const int16_t menu_STRUCTPGM[]   = { ITM_IF,                        ITM_ELSE,                   ITM_ENDIF,                ITM_DO,                ITM_WHILE,                   ITM_ENDDO,
                                             ITM_FOR,                       ITM_FORYX,                  ITM_FORTOP,               ITM_NEXT,              ITM_REPEAT,                  ITM_UNTIL,
                                             ITM_CLSTRUC,                   -MNU_LOOP,                  -MNU_TEST,                ITM_NULL,              ITM_AUTOVALID,               ITM_VALID                     };

/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */

#if (defined(OPTION_VECTOR) && (CALCMODEL == USER_R47))
  #define VF5      -MNU_VECCONV
  #define VF6      ITM_CLSTK
#elif (!defined(OPTION_VECTOR) && (CALCMODEL == USER_R47))
  #define VF5      ITM_NULL
  #define VF6      ITM_CLSTK
#elif (defined(OPTION_VECTOR) && (CALCMODEL != USER_R47))
  #define VF5      -MNU_VECCONV
  #define VF6      ITM_DRG
#elif (!defined(OPTION_VECTOR) && (CALCMODEL != USER_R47))
  #define VF5      ITM_NULL
  #define VF6      ITM_DRG
#endif // (OPTION_VECTOR && (CALCMODEL == USER_R47))


#if defined(OPTION_EIGEN)
  #define EIG_SQRT ITM_M_SQRT
  #define EIG_VEC  ITM_EIGVEC
  #define EIG_VAL  ITM_EIGVAL
  #define EIG_QR   ITM_M_QR
#else // OPTION_EIGEN: blank EIGVEC EIGVAL M.QR MSQRT (LU stays)
  #define EIG_SQRT ITM_NULL
  #define EIG_VEC  ITM_NULL
  #define EIG_VAL  ITM_NULL
  #define EIG_QR   ITM_NULL
#endif // OPTION_EIGEN

#if defined(OPTION_SLVP_POLY)
  #define ADV_SLVP ITM_SLVP
#else // OPTION_SLVP_POLY: blank SLVP (SLVQ SLVC stay)
  #define ADV_SLVP ITM_NULL
#endif // OPTION_SLVP_POLY

#if defined(OPTION_SLVQ_SLVC)
  #define ADV_SLVQ ITM_SLVQ
  #define ADV_SLVC ITM_SLVC
#else // OPTION_SLVQ_SLVC: blank SLVQ and SLVC
  #define ADV_SLVQ ITM_NULL
  #define ADV_SLVC ITM_NULL
#endif // OPTION_SLVQ_SLVC

#if defined(OPTION_ALGDEP)
  #define ALG_DEP  ITM_XtoPOLY
  #define ALG_LIN  ITM_VtoSUM0
#else // OPTION_ALGDEP: blank x->POLY V->SUM=0 so the packages without the option render POLY with those keys empty; the menu itself stays, it carries SLVQ SLVC
  #define ALG_DEP  ITM_NULL
  #define ALG_LIN  ITM_NULL
#endif // OPTION_ALGDEP
TO_QSPI const int16_t menu_MATX[]        = {
                                             ITM_M_NEW,                     ITM_M_TRANSP,               ITM_M_EDI,                ITM_M_EDIN,            ITM_SIM_EQ,                  -MNU_VECT,
                                             ITM_MIDENT,                    ITM_M_DIM,                  ITM_M_DIM_GR,             ITM_M_DIMNQ,           ITM_M_CONCATB,               ITM_M_CONCATR,
                                             ITM_REGtoVEC,                  ITM_VECtoREG,               ITM_STOVEL,               ITM_RCLVEL,            ITM_RXtoVEC,                 ITM_M_ALL,

                                             ITM_M_INV,                     EIG_SQRT,                   ITM_RSUM,                 ITM_CSUM,              ITM_M_DET,                   -MNU_VECT,
                                             ITM_PNORM,                     ITM_UNITV,                  ITM_M_TRANSP,             ITM_VANGLE,            ITM_DOT_PROD,                ITM_CROSS_PROD,
                                             ITM_NULL,                      ITM_NULL,                   EIG_VEC,                  EIG_VAL,               ITM_M_LU,                    EIG_QR,

                                             ITM_IPLUS,                     ITM_IMINUS,                 ITM_STOIJ,                ITM_RCLIJ,             ITM_JMINUS,                  ITM_JPLUS,
                                             ITM_M_CMIN,                    ITM_M_CMAX,                 ITM_M_RR,                 ITM_M_CC,              ITM_M_FIND,                  ITM_INDEX,
                                             ITM_M_PUT,                     ITM_M_GET,                  ITM_STOEL,                ITM_RCLEL,             ITM_STOELPLUS,               ITM_RCLELPLUS                 };


TO_QSPI const int16_t menu_VECT[]        = {
                                             ITM_toREC2,                    ITM_V3toSPH,                ITM_V3toCYL,              ITM_stkexV3,           VF5,                         VF6,
                                             ITM_PNORM,                     ITM_UNITV,                  ITM_VVDIST,               ITM_VANGLE,            ITM_DOT_PROD,                ITM_CROSS_PROD,
                                             ITM_DEG2,                      ITM_RAD2,                   ITM_MULPI2,               ITM_V100,              ITM_V010,                    ITM_V001,

                                             ITM_toREC2,                    ITM_toPOL2,                 ITM_CPXexV,               ITM_stkexV2,           VF5,                         VF6,
                                             ITM_PNORM,                     ITM_UNITV,                  ITM_VVDIST,               ITM_VANGLE,            ITM_DOT_PROD,                ITM_CROSS_PROD,
                                             ITM_DEG2,                      ITM_RAD2,                   ITM_MULPI2,               ITM_NULL,              ITM_V10,                     ITM_V01
                                          };


TO_QSPI const int16_t menu_VECCONV[]     = {
                                             ITM_STKtoV2,                   ITM_V2toSTK,                ITM_STKtoV3,              ITM_V3toSTK,           ITM_STKtoV4,                 ITM_V4toSTK,
                                             ITM_stkexV2,                   ITM_NULL,                   ITM_stkexV3,              ITM_NULL,              ITM_stkexV4,                 ITM_NULL,
                                             ITM_CPXtoV,                    ITM_VtoCPX,                 ITM_VECtoREG,             ITM_REGtoVEC,          ITM_3DPHYS,                  ITM_3DXYZ
                                           };


TO_QSPI const int16_t menu_M_SIM_Q[]     = { VAR_MATA,                      VAR_MATB,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_MATX                      }; // Should VAR_MATA and VAR_MATB be reclaced by ITM_MATA (to be created) and ITM_MATB (to be created) here?


TO_QSPI const int16_t menu_M_EDIT[]      = { ITM_M_ADDR,                    ITM_M_ADDC,                 ITM_op_j,                 ITM_M_GOTO,            ITM_LEFT_ARROW,              ITM_RIGHT_ARROW,                  //DL
                                             ITM_M_INSR,                    ITM_M_INSC,                 ITM_op_j_pol,             ITM_M_OLD,             ITM_UP_ARROW,                ITM_DOWN_ARROW,
                                             ITM_M_DELR,                    ITM_M_DELC,                 ITM_NULL,                 ITM_NULL,              ITM_M_WRAP,                  ITM_M_GROW                    };


#if defined(INLINE_TEST) && defined(DMCP_BUILD)
  #define ITM_TST -MNU_INL_TST
#else
  #define ITM_TST ITM_RESERVE2
#endif



TO_QSPI const int16_t menu_MODE[]        = { ITM_DEG,                       ITM_RAD,                    ITM_GRAD,                 ITM_SETSIG2,           ITM_RECT,                    ITM_POLAR,
                                             ITM_SYSTEM2,                   ITM_ACTUSB,                 ITM_NULL,                 ITM_ERPN,              ITM_HPRP,                    ITM_CFG,              //JM
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,                                       //JM

                                             ITM_SSIZE4,                    ITM_SSIZE8,                 ITM_CB_CPXRES,            ITM_CB_SPCRES,         ITM_RECT,                    ITM_POLAR,
                                             ITM_INP_DEF_43S,               ITM_INP_DEF_DP,             ITM_INP_DEF_CPXDP,        ITM_INP_DEF_LI,        -MNU_RNDMODES,               ITM_CFG,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                             ITM_SAFERESET,                 ITM_G_DOUBLETAP,            ITM_SHTIM,                ITM_FGGR,              ITM_FGLNLIM,                 ITM_FGLNFUL,
                                             ITM_M14,                       ITM_M124,                   ITM_M1234,                ITM_MNUp1,             ITM_BASE_MYM,                ITM_BASE_HOME,
                                             ITM_F14,                       ITM_F124,                   ITM_F1234,                ITM_SH_LONGPRESS,      ITM_MYMx3,                   ITM_HOMEx3         };

// D47 vv
TO_QSPI const int16_t menu_PREF[]       = {  ITM_SYSTEM2,                   ITM_ACTUSB,                 ITM_SETSIG2,              ITM_ERPN,              ITM_HPRP,                    ITM_CFG,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                             ITM_SSIZE4,                    ITM_SSIZE8,                 ITM_CB_CPXRES,            ITM_CB_SPCRES,         -MNU_RNDMODES,               ITM_CFG,
                                             ITM_INP_DEF_43S,               ITM_INP_DEF_DP,             ITM_INP_DEF_CPXDP,        ITM_INP_DEF_LI,        ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

//exp
////                                             ITM_SYSTEM2,                   ITM_ACTUSB,                 ITM_SETSIG2,              ITM_ERPN,              ITM_HPRP,                    ITM_CFG,
////                                             ITM_SSIZE4,                    ITM_SSIZE8,                 ITM_CB_CPXRES,            ITM_CB_SPCRES,         ITM_RMODE,                   ITM_NULL,
////                                             ITM_INP_DEF_43S,               ITM_INP_DEF_DP,             ITM_INP_DEF_CPXDP,        ITM_INP_DEF_LI,        ITM_NULL,                    ITM_NULL,



                                             ITM_SAFERESET,                 ITM_G_DOUBLETAP,            ITM_SHTIM,                ITM_FGGR,              ITM_FGLNLIM,                 ITM_FGLNFUL,
                                             ITM_M14,                       ITM_M124,                   ITM_M1234,                ITM_MNUp1,             ITM_BASE_MYM,                ITM_BASE_HOME,
                                             ITM_F14,                       ITM_F124,                   ITM_F1234,                ITM_SH_LONGPRESS,      ITM_MYMx3,                   ITM_HOMEx3         };
// D47 ^^


TO_QSPI const int16_t menu_PARTS[]       = { ITM_IP,                        ITM_FP,                     ITM_MANT,                 ITM_EXPT,              ITM_SIGN,                    ITM_DECOMP,
                                             ITM_SDL,                       ITM_SDR,                    ITM_ROUND2,               ITM_ROUNDI2,           ITM_RDP,                     ITM_RSD,                            //JM
                                             ITM_FLOOR,                     ITM_CEIL,                   ITM_MAGNITUDE,            ITM_ARG,               ITM_RE,                      ITM_IM                        };

/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */

#if defined(OPTION_DISTRIBUTIONS)
  #define DDMENU    -MNU_DISTR
#else
  #define DDMENU     ITM_NULL
#endif

TO_QSPI const int16_t menu_PROB[]        = {
                                             ITM_RAN,                       ITM_RANI,                   ITM_COMB,                 ITM_PERM,              ITM_XFACT,                   DDMENU,
                                             ITM_SEED,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL       };

TO_QSPI const int16_t menu_DISTR[]       = {
                                             -MNU_NORML,                    -MNU_CHI2,                  -MNU_T,                   -MNU_F,                -MNU_EXPON,                  -MNU_WEIBL,
                                             -MNU_STDNORML,                 -MNU_UNIFORM,               -MNU_CAUCH,               -MNU_PARETO,           -MNU_LOGIS,                  -MNU_GEV,
                                             ITM_NULL,                      -MNU_DISUNIFORM,            -MNU_GEOM,                -MNU_HYPER,            -MNU_POISS,                  -MNU_BINOM
                                           };


#define DISTNMENU2(name, pdf1, lcdf1, ucdf1, qf1, pdf2, lcdf2, ucdf2, qf2, p1, p2, p3)              \
  TO_QSPI const int16_t name[] = { pdf1,     ITM_NULL, lcdf1,      ucdf1,     ITM_NULL, qf1,        \
                                   pdf2,     ITM_NULL, lcdf2,      ucdf2,     ITM_NULL, qf2,        \
                                   p1,       p2,       p3,         ITM_NULL,  ITM_NULL, ITM_NULL }

#define DISTNMENU(name, pdf, lcdf, ucdf, qf, p1, p2, p3)                                            \
  DISTNMENU2(name, pdf, lcdf, ucdf, qf, ITM_NULL, ITM_NULL, ITM_NULL, ITM_NULL, p1, p2, p3)

//        global name       PDF              LCDF             UCDF             QF                  Param 1           Param 2           Param 3
DISTNMENU(menu_t,           ITM_TPX,         ITM_TX,          ITM_TUX,         ITM_TM1P,           ITM_STO_M_nu,     ITM_NULL,         ITM_NULL);
DISTNMENU(menu_F,           ITM_FPX,         ITM_FX,          ITM_FUX,         ITM_FM1P,           ITM_STO_M_d1,     ITM_STO_N_d2,     ITM_NULL);
DISTNMENU(menu_chi2,        ITM_chi2Px,      ITM_chi2x,       ITM_chi2ux,      ITM_chi2M1,         ITM_STO_M_nu,     ITM_NULL,         ITM_NULL);
DISTNMENU(menu_StdNorml,    ITM_STDNORMLP,   ITM_STDNORML,    ITM_STDNORMLU,   ITM_STDNORMLM1,     ITM_NULL,         ITM_NULL,         ITM_NULL);
DISTNMENU(menu_Cauch,       ITM_CAUCHP,      ITM_CAUCH,       ITM_CAUCHU,      ITM_CAUCHM1,        ITM_STO_M_x0,     ITM_STO_S_gamma,  ITM_NULL);
DISTNMENU(menu_Expon,       ITM_EXPONP,      ITM_EXPON,       ITM_EXPONU,      ITM_EXPONM1,        ITM_STO_R_lambda, ITM_NULL,         ITM_NULL);
DISTNMENU(menu_Logis,       ITM_LOGISP,      ITM_LOGIS,       ITM_LOGISU,      ITM_LOGISM1,        ITM_STO_M_mu,     ITM_STO_S_s,      ITM_NULL);
DISTNMENU(menu_Weibl,       ITM_WEIBLP,      ITM_WEIBL,       ITM_WEIBLU,      ITM_WEIBLM1,        ITM_STO_Q_k,      ITM_STO_S_lambda, ITM_NULL);
DISTNMENU(menu_Geom,        ITM_GEOMP,       ITM_GEOM,        ITM_GEOMU,       ITM_GEOMM1,         ITM_STO_P_p,      ITM_NULL,         ITM_NULL);
DISTNMENU(menu_Hyper,       ITM_HYPERP,      ITM_HYPER,       ITM_HYPERU,      ITM_HYPERM1,        ITM_STO_M_N,      ITM_STO_N1,       ITM_STO_Q_K);
DISTNMENU(menu_Poiss,       ITM_POISSP,      ITM_POISS,       ITM_POISSU,      ITM_POISSM1,        ITM_STO_R_lambda, ITM_NULL,         ITM_NULL);
DISTNMENU(menu_GEV,         ITM_GEVP,        ITM_GEV,         ITM_GEVU,        ITM_GEVM1,          ITM_STO_M_mu,     ITM_STO_S_sigma,  ITM_STO_Q_xi);
DISTNMENU(menu_Uniform,     ITM_UNIFORMP,    ITM_UNIFORML,    ITM_UNIFORMU,    ITM_UNIFORMI,       ITM_STO_M_a,      ITM_STO_N_b,      ITM_NULL);
DISTNMENU(menu_DisUniform,  ITM_DISUNIFORMP, ITM_DISUNIFORML, ITM_DISUNIFORMU, ITM_DISUNIFORMI,    ITM_STO_M_a,      ITM_STO_N_b,      ITM_NULL);

DISTNMENU2(menu_Pareto,     ITM_PARETOP,     ITM_PARETOL,     ITM_PARETOU,     ITM_PARETOM1,
                            ITM_PARETO2P,    ITM_PARETO2L,    ITM_PARETO2U,    ITM_PARETO2M1,      ITM_STO_M_mu,     ITM_STO_S_sigma,  ITM_STO_Q_alpha);
DISTNMENU2(menu_Binom,      ITM_BINOMP,      ITM_BINOM,       ITM_BINOMU,      ITM_BINOMM1,
                            ITM_NBINP,       ITM_NBIN,        ITM_NBINU,       ITM_NBINM1,         ITM_STO_P_p,      ITM_STO_N1,       ITM_NULL);
DISTNMENU2(menu_Norml,      ITM_NORMLP,      ITM_NORML,       ITM_NORMLU,      ITM_NORMLM1,
                            ITM_LGNRMP,      ITM_LGNRM,       ITM_LGNRMU,      ITM_LGNRMM1,        ITM_STO_M_mu,     ITM_STO_S_sigma,  ITM_NULL);

/*      Menu name                  <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                 <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                 <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */

TO_QSPI const int16_t menu_MyPFN[]       = { ITM_LBL,                   ITM_GTO,                   ITM_XEQ,                   ITM_RTN,                   ITM_END,                   -MNU_PFN_1,
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  -MNU_STRUCTPGM,            -MNU_LOOP,                 -MNU_TEST,
                                             ITM_EDIT,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  -MNU_PFN_3,                -MNU_PFN_2                     };

TO_QSPI const int16_t menu_PFN_1[]       = { ITM_INPUT,                 ITM_PROMPT,                ITM_KEYQ,                  ITM_KTYP,                  ITM_PUTK,                  -MNU_PFN_2,
                                             ITM_PAUSE,                 ITM_MSG,                   ITM_ERR,                   ITM_FINISH,                ITM_PLOTRST,               ITM_PLTFCNS,
                                             ITM_AVIEW,                 ITM_ATEXT,                 ITM_AGRAPH,                ITM_PIXEL,                 ITM_POINT,                 ITM_PLOTZOOM                   };

TO_QSPI const int16_t menu_PFN_2[]       = { ITM_KEYG,                  ITM_KEYX,                  ITM_MENU,                  ITM_MVAR,                  ITM_VARMNU,                -MNU_PFN_3,
                                             ITM_LocR,                  ITM_POPLR,                 ITM_CLMENU,                ITM_OPEN_MENU,             ITM_EXITALL,               -MNU_42,
                                             ITM_R_COPY,                ITM_R_SORT,                ITM_R_SWAP,                ITM_R_CLR,                 ITM_PLTFCNS,               ITM_NULL                       };

TO_QSPI const int16_t menu_PFN_3[]       = { ITM_LBL,                   ITM_GTO,                   ITM_XEQ,                   ITM_RTN,                   ITM_END,                   -MNU_PFN,
                                             ITM_REM,                   ITM_CASE,                  ITM_XEQP1,                 ITM_RTNP1,                 -MNU_LOOP,                 -MNU_TEST,
                                             ITM_EDIT,                  ITM_BACK,                  ITM_SKIP,                  ITM_RCLP1,                 -MNU_STRUCTPGM,            ITM_USER_PRESET                };


TO_QSPI const int16_t menu_STAT[]        = { ITM_SIGMAPLUS,                 ITM_XBAR,                   ITM_STDDEVWEIGHTED,       ITM_STDDEV,            ITM_SM,                      ITM_XRMS,
                                             ITM_SIGMAMINUS,                ITM_XW,                     ITM_SW,                   ITM_STDDEVPOP,         ITM_SMW,                     ITM_XH,
                                             ITM_NSIGMA,                    ITM_XG,                     ITM_SCATTFACT,            ITM_SCATTFACTp,        ITM_SCATTFACTm,             -MNU_REGR,

                                             ITM_XMIN,                      ITM_LOWER_QUARTILE,         ITM_MEDIAN,               ITM_UPPER_QUARTILE,    ITM_XMAX,                    ITM_SUM,
                                             ITM_NULL,                      ITM_PERCENTILE,             ITM_MAD,                  ITM_IQR,               ITM_NULL,                    ITM_SIGMARANGE,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_CLSIGMA                   };


TO_QSPI const int16_t menu_REGR[]        = { ITM_LR,                        ITM_CORR,                   ITM_SXY,                  ITM_COV,               ITM_XCIRC,                   ITM_YCIRC,
                                             ITM_SA,                        ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_LR_A0,                     ITM_LR_A1,                  ITM_LR_A2,                -MNU_MODEL,            ITM_PLOT_ASSESS,             ITM_PLOT_SCATR                      };

TO_QSPI const int16_t menu_MODEL[]       = { ITM_T_LINF,                    ITM_T_EXPF,                ITM_T_LOGF,                ITM_T_POWERF,          ITM_LR,                      ITM_PLOT_ASSESS,
                                             ITM_T_ROOTF,                   ITM_T_HYPF,                ITM_T_PARABF,              ITM_T_CAUCHF,          ITM_T_GAUSSF,                ITM_NULL,
                                             ITM_RSTF,                      ITM_SETALLF,               ITM_BESTF,                 ITM_BESTFQ,            ITM_NULL,                    ITM_T_ORTHOF                  };


TO_QSPI const int16_t menu_PLOTTING[]    = { ITM_SIGMAPLUS,                 ITM_SIGMAx,                ITM_SIGMAx2,               ITM_SIGMAy,            ITM_SIGMAy2,                 ITM_SIGMAxy,
                                             ITM_SIGMAMINUS,                ITM_SIGMA1onx,             ITM_SIGMA1onx2,            ITM_SIGMA1ony,         ITM_SIGMA1ony2,              ITM_SIGMAxony,
                                             ITM_NSIGMA,                    ITM_SIGMAx3,               ITM_SIGMAx4,               ITM_PLOT_STAT,        -MNU_HIST,                   -MNU_REGR,

                                             ITM_SIGMAPLUS,                 ITM_SIGMAlnx,              ITM_SIGMAln2x,             ITM_SIGMAlny,          ITM_SIGMAln2y,               ITM_SIGMAx2y,
                                             ITM_SIGMAMINUS,                ITM_SIGMAylnx,             ITM_SIGMAlnxy,             ITM_SIGMAxlny,         ITM_SIGMAx2lny,              ITM_SIGMAx2ony,
                                             ITM_NSIGMA,                    ITM_NULL,                  ITM_NULL,                  ITM_SIGMAlnyonx,       ITM_NULL,                    ITM_CLSIGMA                   };

TO_QSPI const int16_t menu_GRAPHS[]      = { VAR_LX,                        VAR_UX,                    VAR_LY,                    VAR_UY,                ITM_DRAW_LU,                 ITM_DRAW,
                                             ITM_NULL,                      ITM_NULL,                  ITM_NULL,                  ITM_NULL,              ITM_GRFRHS,                  ITM_NULL                      };


TO_QSPI const int16_t menu_PLOT_SCATR[]  = {
                                             ITM_PLOT_CENTRL,               ITM_SMI,                    ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_PLOT_LR[]   = {
                                             ITM_PLOT_NXT,                  ITM_MZOOMY,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_HIST[]   = {
                                             ITM_HISTOX,                    ITM_HISTOY,                 ITM_LOBIN,                ITM_nBINS,             ITM_HIBIN,                   ITM_HPLOT,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_HPLOT[]   = {
                                             ITM_HNORM,                     ITM_MZOOMY,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_STK[]         = { ITM_DROP,                      ITM_Rdown,                  ITM_Rup,                  ITM_LASTX,             ITM_FILL,                    ITM_CLSTK,
                                             ITM_DROPY,                     ITM_Xex,                    ITM_Yex,                  ITM_Zex,               ITM_Tex,                     ITM_SHUFFLE,
                                             ITM_4SWAP,                     ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                   -MNU_MULTSTK                   };

TO_QSPI const int16_t menu_MULTSTK[]     = { ITM_3STO,                      ITM_3RCL,                   ITM_3DROP,                ITM_3DUP,              ITM_3SWAP,                   ITM_4SWAP,
                                             ITM_2STO,                      ITM_2RCL,                   ITM_NDROP,                ITM_NDUP,              ITM_NSWAP,                   ITM_NULL                      };



/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */

TO_QSPI const int16_t menu_TEST[]        = { ITM_XLT,                       ITM_XLE,                    ITM_XEQU,                 ITM_XNE,               ITM_XGE,                     ITM_XGT,
                                             ITM_XEQUM0,                    ITM_XEQUP0,                 ITM_XAEQU,                ITM_PRIME,             ITM_XLEM0,                   ITM_XGEP0,
                                             ITM_ENTRY,                     ITM_KEYQ,                   ITM_LBLQ,                 ITM_TOP,               ITM_LEAPQ,                   ITM_CONVG,

                                             ITM_SINTQ,                     ITM_LINTQ,                  ITM_REALQ,                ITM_CPXQ,              ITM_DATEQ,                   ITM_TIMEQ,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_STRINGQ,                   ITM_NULL,                   ITM_REALMATQ,             ITM_COMPLEXMATQ,       ITM_NULL,                    ITM_CONFIGQ,

                                             ITM_FPQ,                       ITM_INTQ,                   ITM_ISREZQ,               ITM_ISIMZQ,            ITM_MATRIXQ,                 ITM_M_SQRQ,
                                             ITM_EVEN,                      ITM_ODD,                    ITM_ISRENZQ,              ITM_ISIMNZQ,           ITM_ISVECT2DQ,               ITM_ISVECT3DQ,
                                             ITM_NUMBRQ,                    ITM_ANGLEQ,                 ITM_NANQ,                 ITM_INFQ,              ITM_SPECQ,                                                  };

#if defined(OPTION_XFN_1000)
  #define XFN_M -MNU_XXFCNS
#else //OPTION_XFN_1000
  #define XFN_M ITM_NULL
#endif //OPTION_XFN_1000

TO_QSPI const int16_t menu_XFN[]         = { ITM_NEXTP,                     ITM_PRIME,                  ITM_FACTORS,              ITM_FIB,               ITM_AGM,                     ITM_LINPOL,
                                             ITM_zetaX,                     ITM_PARALLEL,               ITM_PFACTORSMULT,         ITM_EE_EXP_TH,         ITM_M1X,                     ITM_EML,
                                             ITM_GD,                        ITM_GDM1,                  -MNU_NUMTHEORY,            XFN_M,                 ITM_BN,                      ITM_BNS,

                                             ITM_gammaXY,                   ITM_GAMMAXY,                ITM_IGAMMAP,              ITM_IGAMMAQ,           ITM_GAMMAX,                  ITM_LNGAMMA,
                                             ITM_WM,                        ITM_WP,                     ITM_WM1,                  ITM_IXYZ,              ITM_BETAXY,                  ITM_LNBETA,
                                            -MNU_ELLIPT,                   -MNU_ORTHOG,                 ITM_JYX,                  ITM_YYX,               ITM_ERF,                     ITM_ERFC,

                                             ITM_MIN,                       ITM_MAX,                    ITM_XFACT,                ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_NUMTHEORY[]   = { ITM_FACTORS,                   ITM_SIGMA0,                 ITM_SIGMA1,               ITM_SIGMAk,            ITM_SIGMAp1,                 ITM_SIGMApk,
                                             ITM_PFACTORSMULT,              ITM_EULPHI,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_Orthog[]      = { ITM_HN,                        ITM_Lm,                     ITM_LmALPHA,              ITM_Pn,                ITM_Tn,                      ITM_Un,
                                             ITM_HNP,                       ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_Ellipt[]      = { ITM_sn,                        ITM_cn,                     ITM_dn,                   ITM_Kk,                ITM_Ek,                      ITM_PInk,
                                             ITM_KtoM,                      ITM_MtoK,                   ITM_am,                   ITM_Fphik,             ITM_Ephik,                   ITM_ZETAphik,
                                             ITM_THtoM,                     ITM_MtoTH,                  ITM_ELLIPSE,              ITM_DEG2,              ITM_DMS2,                    ITM_RAD2                      };


//XFCNS is different for C47hw, R47hw. Sim is not R47, therefore the C47 layout
TO_QSPI const int16_t menu_XXFCNS[]    =   { ITM_DEG2_XFN,                  ITM_RAD2_XFN,               ITM_ADD_XFN,              ITM_SUB_XFN,           ITM_MULT_XFN,                ITM_DIV_XFN,
                                             ITM_DEG,                       ITM_RAD,                    ITM_pi_XFN,               ITM_sin_XFN,           ITM_cos_XFN,                 ITM_tan_XFN,
                                             ITM_TO_XFN,                    ITM_DRG_XFN,                ITM_atan2_XFN,            ITM_arcsin_XFN,        ITM_arccos_XFN,              ITM_arctan_XFN,
#if (CALCMODEL != USER_R47)
                                             ITM_MOD_XFN,                   ITM_1ONX_XFN,               ITM_SQRT_XFN,             ITM_LOG_XFN,           ITM_LN_XFN,                  ITM_RDP_XFN,
                                             ITM_MODANG_XFN,                ITM_POWER_XFN,              ITM_SQR_XFN,              ITM_10X_XFN,           ITM_EXP_XFN,                 ITM_RSD_XFN,
                                             ITM_TO_XFN,                    ITM_XTHROOT_XFN,            ITM_ABS_XFN,              ITM_toREAL_XFN,        ITM_NULL,                    ITM_CHS_XFN,
#else
                                             ITM_SQR_XFN,                   ITM_SQRT_XFN,               ITM_1ONX_XFN,             ITM_POWER_XFN,         ITM_LOG_XFN,                 ITM_LN_XFN,
                                             ITM_CHS_XFN,                   ITM_MOD_XFN,                ITM_MODANG_XFN,           ITM_XTHROOT_XFN,       ITM_10X_XFN,                 ITM_EXP_XFN,
                                             ITM_TO_XFN,                    ITM_NULL,                   ITM_ABS_XFN,              ITM_toREAL_XFN,        ITM_RDP_XFN,                 ITM_RSD_XFN,
#endif

                                             ITM_3STO,                      ITM_3RCL,                   ITM_3DROP,                ITM_3SWAP,             ITM_3DUP,                    ITM_XSDIGS,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_GETXSDIGS,
#if (CALCMODEL != USER_R47)
                                             ITM_LARGELI,                   ITM_DREAL,                  ITM_XSHOW,                ITM_NULL,              ITM_NULL,                    ITM_USER_XFN_C47           };
#else
                                             ITM_LARGELI,                   ITM_DREAL,                  ITM_XSHOW,                ITM_NULL,              ITM_NULL,                    ITM_USER_XFN_R47           };
#endif



/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */
TO_QSPI const int16_t menu_CATALOG[]     = { -MNU_FCNS,                    -MNU_CONST,                  -MNU_CHARS,               -MNU_PROGS,            -MNU_VARS,                   -MNU_MENUS,
                                              ITM_NULL,                    ITM_UCNST,                   ITM_NULL,                 ITM_NULL,              ITM_KEYMAP,                  -MNU_USRMENUS,              };

TO_QSPI const int16_t menu_AIMCATALOG[]  = { -MNU_MyAlpha,                 -MNU_ALPHA_OMEGA,            -MNU_ALPHAMATH,           -MNU_ALPHAMISC,        -MNU_ALPHAINTL,              ITM_KEYMAP                    };

TO_QSPI const int16_t menu_EIMCATALOG[]  = { -MNU_FCNS_EIM,                -MNU_CONST,                  -MNU_CHARS,                ITM_NULL,              ITM_NULL,                    ITM_KEYMAP                   };

TO_QSPI const int16_t menu_CHARS[]       = { -MNU_MyAlpha,                 -MNU_ALPHA_OMEGA,            -MNU_ALPHAMATH,           -MNU_ALPHAMISC,        -MNU_ALPHAINTL,               ITM_NULL                     };

TO_QSPI const int16_t menu_VARS[]        = { -MNU_NUMBRS,                  -MNU_CPXS,                  -MNU_REALS,                -MNU_ANGLES,           -MNU_LINTS,                  -MNU_ALLVARS,
                                             -MNU_CONFIGS,                 -MNU_MATRS,                 -MNU_DATES,                -MNU_TIMES,            -MNU_SINTS,                  -MNU_STRINGS                  };

TO_QSPI const int16_t menu_DELETE[]      = {  ITM_DELALL,                   ITM_DELMALL,                ITM_DELVALL,               ITM_DELPALL,           ITM_DELP,                    ITM_DELBKUP,
                                              ITM_NULL,                     ITM_NULL,                   ITM_NULL,                  ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                              ITM_NULL,                     ITM_NULL,                   ITM_NULL,                  ITM_NULL,              ITM_NULL,                    ITM_DELITM,                  };

TO_QSPI const int16_t menu_DELITM[]      = {  ITM_NULL,                     ITM_NULL,                   ITM_NULL,                 -MNU_PROGS,            -MNU_VARS,                   -MNU_USRMENUS               };

TO_QSPI const int16_t menu_YESNO[]       = {  ITM_NULL,                     ITM_YES,                    ITM_NULL,                  ITM_NULL,              ITM_NO,                      ITM_NULL                     };

/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */
// Following menu is UPPER CASE for lower case: +(ITM_alpha - ITM_ALPHA)
TO_QSPI const int16_t menu_ALPHA_OMEGA[] = { ITM_ALPHA,                     ITM_BETA,                   ITM_GAMMA,                ITM_DELTA,             ITM_EPSILON,                 ITM_DIGAMMA,
                                             ITM_ZETA,                      ITM_ETA,                    ITM_THETA,                ITM_IOTA,              ITM_KAPPA,                   ITM_LAMBDA,
                                             ITM_MU,                        ITM_NU,                     ITM_XI,                   ITM_OMICRON,           ITM_PI,                      ITM_QOPPA,

                                             ITM_RHO,                       ITM_SIGMA,                  ITM_SIGMA,                ITM_TAU,               ITM_UPSILON,                 ITM_PHI,
                                             ITM_CHI,                       ITM_PSI,                    ITM_OMEGA,                ITM_SAMPI,             ITM_NULL,                    ITM_NULL,                           //JM modified greek sequence
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                             ITM_IOTA_DIALYTIKA,            ITM_NULL,                   ITM_NULL,                 ITM_UPSILON_DIALYTIKA, ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_alpha_omega[] = { ITM_alpha,                     ITM_beta,                   ITM_gamma,                ITM_delta,             ITM_epsilon,                 ITM_digamma,
                                             ITM_zeta,                      ITM_eta,                    ITM_theta,                ITM_iota,              ITM_kappa,                   ITM_lambda,
                                             ITM_mu,                        ITM_nu,                     ITM_xi,                   ITM_omicron,           ITM_pi,                      ITM_qoppa,

                                             ITM_rho,                       ITM_sigma,                  ITM_sigma_end,            ITM_tau,               ITM_upsilon,                 ITM_phi,
                                             ITM_chi,                       ITM_psi,                    ITM_omega,                ITM_sampi,             ITM_NULL,                    ITM_NULL,
                                             ITM_alpha_TONOS,               ITM_epsilon_TONOS,          ITM_eta_TONOS,            ITM_iotaTON,           ITM_iota_DIALYTIKA_TONOS,    ITM_NULL,                           //JM modified greek sequence

                                             ITM_iota_DIALYTIKA,            ITM_omicron_TONOS,          ITM_upsilon_TONOS,        ITM_upsilon_DIALYTIKA, ITM_upsilon_DIALYTIKA_TONOS, ITM_omega_TONOS               };

TO_QSPI const int16_t menu_AngleConv_43S[]= {ITM_DEG2,                      ITM_RAD2,                   ITM_GRAD2,                ITM_DMS2,              ITM_MULPI2,                 -MNU_TRI,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_dotD,                    ITM_msTo,
                                             ITM_DEG,                       ITM_RAD,                    ITM_GRAD,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };



/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */




//This Section is generated by UNIT and Submenu Changes documenb  0
TO_QSPI const int16_t menu_UnitConv[]        = {
                                                    -MNU_CONVTIME,            -MNU_CONVM,               -MNU_CONVTEMP,            -MNU_CONVX,               -MNU_CONVA,               -MNU_CONVV,
                                                    -MNU_CONVE,               -MNU_STRUCT,              -MNU_CONVANG,             -MNU_CONVS,               -MNU_CONVFORCE,           -MNU_CONVPRESS,
                                                    -MNU_CONVP,               -MNU_CONVYMMV,            -MNU_MISC,                ITM_NULL,                 -MNU_CONVHUM,             -MNU_CONVCHEF,
                                                    -MNU_U_TIME,              -MNU_U_MASS,              -MNU_U_TEMPERATURE,       -MNU_U_LENGTH,            -MNU_U_AREA,              -MNU_U_VOLUME,  // page 2: the unit groups
                                                    -MNU_U_ENERGY,            -MNU_U_STRUCT,            -MNU_U_ANGLE,             -MNU_U_SPEED,             -MNU_U_FORCE,             -MNU_U_PRESSURE,
                                                    -MNU_U_POWER,             -MNU_U_ELEC,              -MNU_U_RADIATION,         ITM_NULL,                 -MNU_U_LIGHT,             -MNU_U_VISCOSITY,
                                                    ITM_UNITCONV,             ITM_TOUNIT,               ITM_UBASE,                ITM_UBASE_FROM,           ITM_UVAL,                 ITM_UFACT,           // page 3: the unit commands
                                                    ITM_UENTRY,               -MNU_U_PREFIX,            ITM_NULL,                 ITM_NULL,                 ITM_UCNST,                ITM_UCOMB};

// The UNITS menu tree. The cells are uniform ITM_UNITOP placeholders: keyboard.c maps the pressed
// cell onto the unit and operation and softmenus.c renders the labels from masterUnits[]; the
// arrays only set the page count. On builds without OPTION_UNIT_ALGEBRA the items strike through.
// menu_UNITS is the second page of menu_UnitConv cell for cell and menu_U_FCNS is its third page;
// check_menu_copies() in unitsCheck.py fails the build on a difference.
TO_QSPI const int16_t menu_UNITS[]       = { -MNU_U_TIME,                  -MNU_U_MASS,                 -MNU_U_TEMPERATURE,       -MNU_U_LENGTH,         -MNU_U_AREA,                 -MNU_U_VOLUME,
                                             -MNU_U_ENERGY,                -MNU_U_STRUCT,               -MNU_U_ANGLE,             -MNU_U_SPEED,          -MNU_U_FORCE,                -MNU_U_PRESSURE,
                                             -MNU_U_POWER,                 -MNU_U_ELEC,                 -MNU_U_RADIATION,         ITM_NULL,              -MNU_U_LIGHT,                -MNU_U_VISCOSITY};
TO_QSPI const int16_t menu_U_LENGTH[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_AREA[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_VOLUME[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_MASS[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_TIME[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_TEMPERATURE[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_PRESSURE[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_FORCE[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_ENERGY[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_POWER[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_SPEED[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_ANGLE[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_ELEC[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_STRUCT[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_LIGHT[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_RADIATION[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_VISCOSITY[] = {
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP,
                                             ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP, ITM_UNITOP};
TO_QSPI const int16_t menu_U_PREFIX[] = {
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX,
                                             ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX, ITM_UNITPFX};

// The unit commands gathered as one assignable menu: a user puts UNITS and U.FCNS side by side
// in MyMenu and has the whole system two keys deep. The prefix menu is on U.FCNS beside UENTRY, as it
// is on the CONV page U.FCNS copies.
TO_QSPI const int16_t menu_U_FCNS[]      = { ITM_UNITCONV,                 ITM_TOUNIT,                  ITM_UBASE,                ITM_UBASE_FROM,        ITM_UVAL,                    ITM_UFACT,
                                             ITM_UENTRY,                   -MNU_U_PREFIX,               ITM_NULL,                 ITM_NULL,              ITM_UCNST,                   ITM_UCOMB         };

TO_QSPI const int16_t menu_ConvA[]        = {
                                                    ITM_ACtoHA,               ITM_HAtoAC,               ITM_HECTAREtoM2,          ITM_M2toHECTARE,          ITM_MI2toKM2,             ITM_KM2toMI2,
                                                    ITM_ACUStoHA,             ITM_HAtoACUS,             ITM_MUtoM2,               ITM_M2toMU,               ITM_NMI2toKM2,            ITM_KM2toNMI2,
                                                    ITM_FT2toHA,              ITM_HAtoFT2,              ITM_FT2toM2,              ITM_M2toFT2,              ITM_HAtoKM2,              ITM_KM2toHA};
TO_QSPI const int16_t menu_ConvE[]        = {
                                                    ITM_WHtoJ,                ITM_JtoWH,                ITM_CALtoJ,               ITM_JtoCAL,               ITM_BTUtoJ,               ITM_JtoBTU,
                                                    ITM_EVtoJ,                ITM_JtoEV,                ITM_ERGtoJ,               ITM_JtoERG,               ITM_FoetoJ,               ITM_JtoFoe,
                                                    ITM_KWHtoJ,               ITM_JtoKWH,               ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvFP[]        = {
                                                    ITM_MMHGtoPA,             ITM_PAtoMMHG,             ITM_INCHHGtoPA,           ITM_PAtoINCHHG,           ITM_LBFtoN,               ITM_NtoLBF,
                                                    ITM_ATMtoPA,              ITM_PAtoATM,              ITM_PSItoPA,              ITM_PAtoPSI,              ITM_KPAtoPA,              ITM_PAtoKPA,
                                                    ITM_BARtoPA,              ITM_PAtoBAR,              ITM_TORtoPA,              ITM_PAtoTOR,              ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvM[]        = {
                                                    ITM_LBStoKG,              ITM_KGtoLBS,              ITM_CWTtoKG,              ITM_KGtoCWT,              ITM_OZtoG,                ITM_GtoOZ,
                                                    ITM_STOtoKG,              ITM_KGtoSTO,              ITM_SCWtoKG,              ITM_KGtoSCW,              ITM_TRZtoG,               ITM_GtoTRZ,
                                                    ITM_SLUGtoKG,             ITM_KGtoSLUG,             ITM_SLINCHtoKG,           ITM_KGtoSLINCH,           ITM_BLOBtoKG,             ITM_KGtoBLOB,
                                                    ITM_LTtoKG,               ITM_KGtoLT,               ITM_STtoKG,               ITM_KGtoST,               ITM_TONNEtoKG,            ITM_KGtoTONNE,
                                                    ITM_CARATtoG,             ITM_GtoCARAT,             ITM_JINtoKG,              ITM_KGtoJIN,              ITM_LIANGtoKG,            ITM_KGtoLIANG,
                                                    ITM_UNSLUGtoKG,           ITM_KGtoUNSLUG,           ITM_UNSLINCHtoKG,         ITM_KGtoUNSLINCH,         ITM_UNSLINCHtoKG,         ITM_KGtoUNSLINCH};
TO_QSPI const int16_t menu_Misc[]        = {
                                                    ITM_NMtoLBFFT,            ITM_LBFFTtoNM,            ITM_VtoDBV,               ITM_DBVtoV,               ITM_FRtoDB,               ITM_DBtoFR,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_WtoDBW,               ITM_DBWtoW,               ITM_PRtoDB,               ITM_DBtoPR,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_MWtoDBM,              ITM_DBMtoMW,              ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvTime[]        = {
                                                    ITM_YEARtoS,              ITM_StoYEAR,              ITM_NULL,                 ITM_NULL,                 ITM_HMStoHR,              ITM_HRtoHMS,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvForce[]        = {
                                                    ITM_LBFtoN,               ITM_NtoLBF,               ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvPress[]        = {
                                                    ITM_MMHGtoPA,             ITM_PAtoMMHG,             ITM_INCHHGtoPA,           ITM_PAtoINCHHG,           ITM_KPAtoPA,              ITM_PAtoKPA,
                                                    ITM_ATMtoPA,              ITM_PAtoATM,              ITM_PSItoPA,              ITM_PAtoPSI,              ITM_NULL,                 ITM_NULL,
                                                    ITM_BARtoPA,              ITM_PAtoBAR,              ITM_TORtoPA,              ITM_PAtoTOR,              ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvP[]        = {
                                                    ITM_HPEtoW,               ITM_WtoHPE,               ITM_HPUKtoW,              ITM_WtoHPUK,              ITM_HPMtoW,               ITM_WtoHPM,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvX[]        = {
                                                    ITM_MItoKM,               ITM_KMtoMI,               ITM_YDtoM,                ITM_MtoYD,                ITM_PCtoM,                ITM_MtoPC,
                                                    ITM_NMItoKM,              ITM_KMtoNMI,              ITM_FTtoM,                ITM_MtoFT,                ITM_LYtoM,                ITM_MtoLY,
                                                    ITM_NMItoMI,              ITM_MItoNMI,              ITM_INCHtoMM,             ITM_MMtoINCH,             ITM_AUtoM,                ITM_MtoAU,

                                                    ITM_LItoM,                ITM_MtoLI,                ITM_YINtoM,               ITM_MtoYIN,               ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_ZHANGtoM,             ITM_MtoZHANG,             ITM_CUNtoM,               ITM_MtoCUN,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_CHItoM,               ITM_MtoCHI,               ITM_FENtoM,               ITM_MtoFEN,

                                                    ITM_MILEtoM,              ITM_MtoMILE,              ITM_FTUStoM,              ITM_MtoFTUS,              ITM_POINTtoMM,            ITM_MMtoPOINT,
                                                    ITM_NMItoM,               ITM_MtoNMI,               ITM_FATHOMtoM,            ITM_MtoFATHOM,            ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_INCHtoCM,             ITM_CMtoINCH,             ITM_NULL,                 ITM_NULL};
TO_QSPI const int16_t menu_ConvV[]        = {
                                                   ITM_IN3toML,               ITM_MLtoIN3,              ITM_FZUKtoIN3,            ITM_IN3toFZUK,            ITM_FT3toL,               ITM_LtoFT3,
                                                   ITM_FZUKtoML,              ITM_MLtoFZUK,             ITM_GLUKtoFT3,            ITM_FT3toGLUK,            ITM_GLUKtoL,              ITM_LtoGLUK,
                                                   ITM_FZUKtoGLUK,            ITM_GLUKtoFZUK,           ITM_BARRELtoM3,           ITM_M3toBARREL,           ITM_QTtoL,                ITM_LtoQT,
                                                   ITM_IN3toML,               ITM_MLtoIN3,              ITM_FZUStoIN3,            ITM_IN3toFZUS,            ITM_FT3toL,               ITM_LtoFT3,
                                                   ITM_FZUStoML,              ITM_MLtoFZUS,             ITM_GalUStoFT3,           ITM_FT3toGalUS,           ITM_GLUStoL,              ITM_LtoGLUS,
                                                   ITM_FZUStoGLUS,            ITM_GLUStoFZUS,           ITM_BARRELtoM3,           ITM_M3toBARREL,           ITM_QTUStoL,              ITM_LtoQTUS               };

//==============================================================================
         // CONV step 6/6 of ADDING to CONV    [grep for "add conversion items to CONV menu"]
         // =================================================================================
         // Add both new items adjacent in the matching menu_Conv* array (6 softkeys per row, ITM_NULL fills unused slots, always odd/even).
         // The "do not add menus here, add at the end" rule in the softmenu registry applies to new MENUS only, not to items within a menu.
         // The testSuite build creates conversions.txt and conversionsSI.txt their git diff must show ONLY the new tests.
         // The same build also runs the constants audit (constantsCheck.py): a new constant without an independent-source REF entry fails the build as UNREFERENCED (see CONV step 1/6).
//==============================================================================

TO_QSPI const int16_t menu_ConvS[]        = {
                                                    ITM_MPStoKMH,             ITM_KMHtoMPS,             ITM_KMHtoMPH,             ITM_MPHtoKMH,             ITM_MPHtoMPS,             ITM_MPStoMPH,
                                                    ITM_FPStoKMH,             ITM_KMHtoFPS,             ITM_FPStoMPH,             ITM_MPHtoFPS,             ITM_FPStoMPS,             ITM_MPStoFPS,
                                                    ITM_KNOTtoKMH,            ITM_KMHtoKNOT,            ITM_KNOTtoMPH,            ITM_MPHtoKNOT,            ITM_KNOTtoMPS,            ITM_MPStoKNOT};

TO_QSPI const int16_t menu_ConvAng[]        = {
                                                    ITM_DEGtoRAD,             ITM_RADtoDEG,             ITM_DEGtoGRAD,            ITM_GRADtoDEG,            ITM_GRADtoRAD,            ITM_RADtoGRAD,
                                                    ITM_DEGtoMRAD,            ITM_MRADtoDEG,            ITM_DEGtoARCSEC,          ITM_ARCSECtoDEG,          ITM_DEGtoMIL,             ITM_MILtoDEG,
                                                    ITM_RPMtoDEGPS,           ITM_DEGPStoRPM,           ITM_RPMtoRADPS,           ITM_RADPStoRPM,           ITM_DEGPStoRADPS,         ITM_RADPStoDEGPS};

TO_QSPI const int16_t menu_ConvHum[]        = {
                                                    ITM_FURtoM,               ITM_MtoFUR,               ITM_FTNtoS,               ITM_StoFTN,               ITM_FPFtoMPS,             ITM_MPStoFPF,
                                                    ITM_BANANAtoMM,           ITM_MMtoBANANA,           ITM_FIRtoKG,              ITM_KGtoFIR,              ITM_FPFtoKPH,             ITM_KPHtoFPF,
                                                    ITM_BANANAtoINCH,         ITM_INCHtoBANANA,         ITM_FIRtoLB,              ITM_LBtoFIR,              ITM_FPFtoMPH,             ITM_MPHtoFPF,
                                                    ITM_BRDStoM,              ITM_MtoBRDS,              ITM_BRDStoIN,             ITM_INtoBRDS,             ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL};

TO_QSPI const int16_t menu_ConvYmmv[]       = {
                                                    ITM_L100toKML,            ITM_KMLtoL100,            ITM_L100toMGUS,           ITM_MGUStoL100,           ITM_L100toMGUK,           ITM_MGUKtoL100,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,

                                                    ITM_MIKtoK100K,           ITM_K100KtoMIK,           ITM_MIKtoK100M,           ITM_K100MtoMIK,           ITM_KMKtoK100K,           ITM_K100KtoKMK,
                                                    ITM_MGEUStoK100K,         ITM_K100KtoMGEUS,         ITM_MGEUStoK100M,         ITM_K100MtoMGEUS,         ITM_KMLEtoK100K,          ITM_K100KtoKMLE,
                                                    ITM_MGEUKtoK100K,         ITM_K100KtoMGEUK,         ITM_MGEUKtoK100M,         ITM_K100MtoMGEUK,         ITM_K100MtoK100K,         ITM_K100KtoK100M};

TO_QSPI const int16_t menu_ConvChef[]       = {

                                                    ITM_MLtoTSPUK,            ITM_TSPUKtoML,            ITM_MLtoTBSPUK,           ITM_TBSPUKtoML,           ITM_MLtoCUPUK,            ITM_CUPUKtoML,
                                                    ITM_FZUKtoTSPUK,          ITM_TSPUKtoFZUK,          ITM_FZUKtoTBSPUK,         ITM_TBSPUKtoFZUK,         ITM_FZUKtoCUPUK,          ITM_CUPUKtoFZUK,
                                                    ITM_FZUKtoML,             ITM_MLtoFZUK,             ITM_PINTUKtoML,           ITM_MLtoPINTUK,           ITM_QTtoML,               ITM_MLtoQT,
                                                    ITM_MLtoTSPC,             ITM_TSPCtoML,             ITM_MLtoTBSPC,            ITM_TBSPCtoML,            ITM_MLtoCUPC,             ITM_CUPCtoML,
                                                    ITM_FZUStoTSPC,           ITM_TSPCtoFZUS,           ITM_FZUStoTBSPC,          ITM_TBSPCtoFZUS,          ITM_FZUStoCUPC,           ITM_CUPCtoFZUS,
                                                    ITM_FZUStoML,             ITM_MLtoFZUS,             ITM_PINTLQtoML,           ITM_MLtoPINTLQ,           ITM_QTUStoML,             ITM_MLtoQTUS                    };

TO_QSPI const int16_t menu_ConvTemp[]       = {
                                                    ITM_CtoF,                 ITM_FtoC,                 ITM_CtoK,                 ITM_KtoC,                 ITM_FtoK,                 ITM_KtoF,
                                                    ITM_RAtoF,                ITM_FtoRA,                ITM_RAtoK,                ITM_KtoRA,                ITM_EVKBtoK,              ITM_KtoEVKB,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL                        };

TO_QSPI const int16_t menu_ConvStruct[]     = {
                                                    // Screen 1 — Navigation index
                                                    -MNU_CONV_SECTION,        -MNU_CONV_MATERL,         -MNU_CONV_F_LOAD,         -MNU_CONV_M_LOAD,         -MNU_CONV_P_LOAD,         -MNU_CONVM,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    ITM_FIX,                  ITM_SCI,                  ITM_ENG,                  ITM_UNIT,                 ITM_SIGFIG,               ITM_ALL};

TO_QSPI const int16_t menu_ConvSection[]     = {
                                                    // Screen 2 — SECTION (bottom row first)
                                                    ITM_LBFTtoKGM,            ITM_KGMtoLBFT,            ITM_INCHtoMM,             ITM_MMtoINCH,             ITM_SI_m,                 ITM_SI_k,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_IN2toMM2,             ITM_MM2toIN2,             ITM_IN4toMM4,             ITM_MM4toIN4,
                                                    -MNU_STRUCT,              -MNU_CONV_SECTION,        ITM_IN3toMM3,             ITM_MM3toIN3,             ITM_IN6toMM6,             ITM_MM6toIN6};

TO_QSPI const int16_t menu_ConvMaterial[]     = {
                                                    // Screen 3 — MATERL
                                                    ITM_PSItoPA,              ITM_PAtoPSI,              ITM_LBSIN3toKGM3,         ITM_KGM3toLBSIN3,         ITM_SI_m,                 ITM_SI_k,
                                                    ITM_KSItoMPA,             ITM_MPAtoKSI,             ITM_LBSIN3toTMM3,         ITM_TMM3toLBSIN3,         ITM_KGM3toTMM3,           ITM_TMM3toKGM3,
                                                    -MNU_STRUCT,              -MNU_CONV_MATERL,         ITM_LBSIN3toBLOBIN3,      ITM_BLOBIN3toLBSIN3,      ITM_KGM3toBLOBIN3,        ITM_BLOBIN3toKGM3};

TO_QSPI const int16_t menu_CONV_FLoad[]     = {
                                                    // Screen 4 — F LOAD
                                                    ITM_LBSFTtoNPM,           ITM_NPMtoLBSFT,           ITM_LBFtoN,               ITM_NtoLBF,               ITM_SI_m,                 ITM_SI_k,
                                                    ITM_KGFPMtoNPM,           ITM_NPMtoKGFPM,           ITM_LBFtoKGF,             ITM_KGFtoLBF,             ITM_MS2toINS2,            ITM_INS2toMS2,
                                                    -MNU_STRUCT,              -MNU_CONV_F_LOAD,         ITM_KGFtoN,               ITM_NtoKGF,               ITM_MS2toFTS2,            ITM_FTS2toMS2};

TO_QSPI const int16_t menu_CONV_MLoad[]     = {
                                                    // Screen 5 — M LOAD
                                                    ITM_LBFFTtoNM,            ITM_NMtoLBFFT,            ITM_INLBStoNM,            ITM_NMtoINLBS,            ITM_SI_m,                 ITM_SI_k,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    -MNU_STRUCT,              -MNU_CONV_M_LOAD,         ITM_FIX,                  ITM_SCI,                  ITM_ENG,                  ITM_UNIT};

TO_QSPI const int16_t menu_CONV_PLoad[]     = {
                                                    // Screen 6 — P LOAD
                                                    ITM_LBSFT2toPA,           ITM_PAtoLBSFT2,           ITM_PSItoPA,              ITM_PAtoPSI,              ITM_SI_m,                 ITM_SI_k,
                                                    ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,                 ITM_NULL,
                                                    -MNU_STRUCT,              -MNU_CONV_P_LOAD,         ITM_FIX,                  ITM_SCI,                  ITM_ENG,                  ITM_UNIT};


//---------//---------//---------//---------//---------


TO_QSPI const int16_t menu_NimUnits[]    = { ITM_n,                         ITM_mu,                     ITM_m,                    ITM_k,                  ITM_M,                      ITM_G,             //DL
                                             -MNU_ALPHA_OMEGA,             -MNU_ALPHAMATH,             -MNU_ALPHAMISC,           -MNU_MyAlpha,            ITM_A_RING,                 ITM_OMEGA,
                                             CHR_case,                      CHR_num,                    ITM_SCR,                  ITM_USERMODE,           ITM_LEFT_PARENTHESIS,       ITM_RIGHT_PARENTHESIS,        };   //DL


TO_QSPI const int16_t menu_alphaFN[]     = { ITM_FBR,                       ITM_ALPHAtoX,                 ITM_XtoALPHA,                 ITM_ALPHALENG,                ITM_ALPHAPOS,                ITM_XPARSE,
                                             ITM_ALPHASL,                   ITM_ALPHASR,                  ITM_ALPHARL,                  ITM_ALPHARR,                  ITM_ALPHALOWER,              ITM_ALPHAUPPER,
                                             ITM_ALPHATRIM,                 ITM_ALPHAREV,                 ITM_ALPHAIP,                  ITM_ALPHAMID,                 ITM_ALPHALEFT,               ITM_ALPHARIGHT                };


/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */


TO_QSPI const int16_t menu_alphaMATH[]   = { ITM_LESS_THAN,                 ITM_LESS_EQUAL,               ITM_EQUAL,                    ITM_NOT_EQUAL,                ITM_GREATER_EQUAL,            ITM_GREATER_THAN,
                                             ITM_LEFT_CURLY_BRACKET,        ITM_LEFT_SQUARE_BRACKET,      ITM_LEFT_PARENTHESIS,         ITM_RIGHT_PARENTHESIS,        ITM_RIGHT_SQUARE_BRACKET,     ITM_RIGHT_CURLY_BRACKET,
                                             ITM_BACK_SLASH,                ITM_SLASH,                    ITM_OBELUS,                   ITM_CROSS,                    ITM_MINUS,                    ITM_PLUS,

                                             ITM_CIRCUMFLEX,                ITM_SQUARE_ROOT,              ITM_CUBEROOT_SIGN,            ITM_xTH_ROOT,                 ITM_x_UNDER_ROOT,             ITM_y_UNDER_ROOT,
                                             ITM_NOT,                       ITM_AND,                      ITM_OR,                       ITM_XOR,                      ITM_NAND,                     ITM_NOR,
                                             ITM_TILDE,                     ITM_ALMOST_EQUAL,             ITM_ASYMPOTICALLY_EQUAL,      ITM_IDENTICAL_TO,             ITM_COLON_EQUALS,             ITM_PLUS_MINUS,

                                             ITM_POLAR_char,                ITM_RIGHT_ANGLE,              ITM_ANGLE,                    ITM_MEASURED_ANGLE,           ITM_SPHERICAL_ANGLE,          ITM_AMPERSAND,
                                             ITM_PIPE,                      ITM_DEGREE,                   ITM_RIGHT_SINGLE_QUOTE,       ITM_RIGHT_DOUBLE_QUOTE,       ITM_RIGHT_TACK,               ITM_PERPENDICULAR,
                                             ITM_PARALLEL_SIGN,             ITM_BULLET,                   ITM_RING,                     ITM_EulerE,                   ITM_pi,                       ITM_op_i_char,

                                             ITM_op_j_char,                 ITM_PLANCK_2PI,               ITM_EEXCHR,                   ITM_SUM_char,                 ITM_PRODUCT,                  ITM_MICRO,
                                             ITM_INTEGRAL_SIGN,             ITM_CONTOUR_INTEGRAL,         ITM_DOUBLE_INTEGRAL,          ITM_SURFACE_INTEGRAL,         ITM_TRIPLE_INTEGRAL,          ITM_VOLUME_INTEGRAL,
                                             ITM_OMEGA,                     ITM_PARTIAL_DIFF,             ITM_INCREMENT,                ITM_NABLA,                    ITM_phi_m,                    ITM_theta_m,

                                             ITM_THERE_EXISTS,              ITM_THERE_DOES_NOT_EXIST,     ITM_ELEMENT_OF,               ITM_NOT_ELEMENT_OF,           ITM_CONTAINS,                 ITM_DOES_NOT_CONTAIN,
                                             ITM_EMPTY_SET,                 ITM_UNION,                    ITM_INTERSECTION,             ITM_SUBSET_OF,                ITM_NOT_SUBSET_OF,            ITM_COMPLEMENT,
                                             ITM_COMPLEX_C,                 ITM_IRRATIONAL_I,             ITM_NATURAL_N,                ITM_RATIONAL_Q,               ITM_REAL_R,                   ITM_INTEGER_Z,

                                             ITM_MAT_BL,                    ITM_MAT_BR,                   ITM_ONE_QUARTER,              ITM_ONE_HALF,                 ITM_PROPORTIONAL,             ITM_INFINITY,
                                             ITM_MAT_ML,                    ITM_MAT_MR,                   ITM_SUP_BOLD_T,               ITM_SUB_MINUS,                ITM_SUB_PLUS,                 ITM_SUB_INFINITY,
                                             ITM_MAT_TL,                    ITM_MAT_TR,                   ITM_FOR_ALL,                  ITM_SUP_MINUS,                ITM_SUP_PLUS,                 ITM_SUP_INFINITY,

                                             ITM_u_BAR,                     ITM_v_BAR,                    ITM_w_BAR,                    ITM_x_BAR,                    ITM_y_BAR,                    ITM_z_BAR,
                                             ITM_u_CIRC2,                   ITM_v_CIRC,                   ITM_w_CIRC,                   ITM_x_CIRC,                   ITM_y_CIRC,                   ITM_z_CIRC,
                                             ITM_NULL,                      ITM_NULL,                     ITM_NULL,                     ITM_i_CIRC,                   ITM_j_CIRC,                   ITM_k_CIRC };

/*      Menu name                           <----------------------------------------------------------------------------- 6 functions ---------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 f shifted functions ------------------------------------------------------------------------->  */
/*                                          <---------------------------------------------------------------------- 6 g shifted functions ------------------------------------------------------------------------->  */

TO_QSPI const int16_t menu_alphaMisc[]    ={ ITM_CR,                        ITM_NUMBER_SIGN,              ITM_AT,                       ITM_AMPERSAND,                ITM_PERCENT,                  ITM_QUOTE,
                                             ITM_DOUBLE_QUOTE,              ITM_DOLLAR,                   ITM_CENT,                     ITM_EURO,                     ITM_POUND,                    ITM_YEN,
                                             ITM_INVERTED_EXCLAMATION_MARK, ITM_INVERTED_QUESTION_MARK,   ITM_PERIOD,                   ITM_COMMA,                    ITM_SEMICOLON,                ITM_COLON,

                                             ITM_EXCLAMATION_MARK,          ITM_QUESTION_MARK,            ITM_UP_ARROW,                 ITM_DOWN_ARROW,               ITM_LEFT_ARROW,               ITM_RIGHT_ARROW,
                                             ITM_RIGHT_SHORT_ARROW,         ITM_RIGHT_DOUBLE_ARROW,       ITM_UP_BLOCKARROW,            ITM_DOWN_BLOCKARROW,          ITM_LEFT_BLOCKARROW,          ITM_RIGHT_BLOCKARROW,
                                             ITM_LEFT_RIGHT_ARROWS,         ITM_LEFT_RIGHT_DOUBLE_ARROW,  ITM_UP_DASHARROW,             ITM_DOWN_DASHARROW,           ITM_LEFT_DASHARROW,           ITM_RIGHT_DASHARROW,

                                             ITM_ex,                        ITM_SERIAL_IO,                ITM_HOLLOW_UP_ARROW,          ITM_HOLLOW_DOWN_ARROW,        ITM_LEFT_DOUBLE_ANGLE,        ITM_RIGHT_DOUBLE_ANGLE,
                                             ITM_DATE_D,                    ITM_TIME_T,                   ITM_SECTION,                  ITM_CHECK_MARK,               ITM_BULLET,                   ITM_ASTERISK,
                                             ITM_SUP_ASTERISK,              ITM_TILDE,                    ITM_HOURGLASS,                ITM_WATCH,                    ITM_TIMER_SYMBOL,             ITM_NEG_EXCLAMATION_MARK,

                                             ITM_USER_MODE,                 ITM_BATTERY,                  ITM_PRINTER,                  ITM_HAMBURGER,                ITM_BST_SIGN,                 ITM_SST_SIGN,              
                                             ITM_CYCLIC,                    ITM_USB_SYMBOL,               ITM_SUB_SUN,                  ITM_SUB_EARTH,                ITM_US,                       ITM_UK,                    
                                             ITM_litre,                     ITM_LEFT_DOUBLE_QUOTE,        ITM_RIGHT_DOUBLE_QUOTE,       ITM_DIRECT_CURRENT,           ITM_ALTERN_CURRENT,           ITM_POWER_SYMBOL,          

                                             ITM_CB_OFF,                    ITM_CB_ON,                    ITM_RB_OFF,                   ITM_RB_ON,                    ITM_DIA_OFF,                  ITM_DIA_ON,                
                                             ITM_LF_PIC,                    ITM_SMALL_SQUARE,             ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                  
                                             ITM_FULLY_DARK_MOON,           ITM_ENCRESCENT_MOON,          ITM_MOON_FIRST_WEEK,          ITM_WAXING_GIBBOUS_MOON,      ITM_MOON,                     ITM_WANING_GIBBOUS_MOON,   

                                             ITM_MOON_LAST_WEEK,            ITM_DECRESCENT_MOON,          ITM_WAXING_MOON,              ITM_WANING_MOON,              ITM_MERCURY,                  ITM_VENUS,                 
                                             ITM_EARTH,                     ITM_MARS,                     ITM_JUPITER,                  ITM_SATURN,                   ITM_NEPTUNE,                  ITM_PLUTO,                 
                                             ITM_CERES,                     ITM_URANUS,                   ITM_ARIES,                    ITM_TAURUS,                   ITM_GEMINI,                   ITM_CANCER,                

                                             ITM_LEO,                       ITM_VIRGO,                    ITM_LIBRA,                    ITM_SCORPIO,                  ITM_SAGITARIUS,               ITM_CAPRICORN,             
                                             ITM_ACQUARIUS,                 ITM_PISCES,                   ITM_OPHIUCHUS,                ITM_QUADRATURE,               ITM_COMET,                    ITM_STAR,                  
                                             ITM_VARIABLE_STAR,             ITM_ASCENDING_NODE,           ITM_DESCENDING_NODE,          ITM_CONJUNCTION,              ITM_OPPOSITION,               ITM_OCCULTATION,           

                                             ITM_PLANETARY_RINGS,           ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                  
                                             ITM_KING_WHITE,                ITM_QUEEN_WHITE,              ITM_ROOK_WHITE,               ITM_BISHOP_WHITE,             ITM_KNIGHT_WHITE,             ITM_PAWN_WHITE,            
                                             ITM_KING_BLACK,                ITM_QUEEN_BLACK,              ITM_ROOK_BLACK,               ITM_BISHOP_BLACK,             ITM_KNIGHT_BLACK,             ITM_PAWN_BLACK,            

                                             ITM_CLUB_WHITE,                ITM_DIAMOND_WHITE,            ITM_HEART_WHITE,              ITM_SPADE_WHITE,              ITM_DRAUGHTS_MAN_WHITE,       ITM_DRAUGHTS_KING_WHITE,   
                                             ITM_CLUB_BLACK,                ITM_DIAMOND_BLACK,            ITM_HEART_BLACK,              ITM_SPADE_BLACK,              ITM_DRAUGHTS_MAN_BLACK,       ITM_DRAUGHTS_KING_BLACK,   
                                             ITM_DIE_FACE_1,                ITM_DIE_FACE_2,               ITM_DIE_FACE_3,               ITM_DIE_FACE_4,               ITM_DIE_FACE_5,               ITM_DIE_FACE_6,            

                                             ITM_MEDIUM_WHITE_CIRCLE,       ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                  
                                             ITM_MEDIUM_BLACK_CIRCLE,       ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL                  };


TO_QSPI const int16_t menu_EQN[]         = { ITM_EQ_NEW,                    ITM_EQ_EDI,                  -MNU_2NDDERIV,                -MNU_1STDERIV,                -MNU_Sf,                      -MNU_Solver,
                                             ITM_EQ_DEL,                    ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_GRFRHS,                  -MNU_Grapher               };

TO_QSPI const int16_t menu_ADV[]         = { ITM_SIGMAn,                    ITM_PIn,                       ITM_PLTf,                   -MNU_Sfdx,                     ITM_SOLVE,                    ITM_F1DRV,
                                             ITM_iSIGMAn,                   ITM_iPIn,                      ITM_PGMPLT,                  ITM_PGMINT,                   ITM_PGMSLV,                   ITM_PGMDRV,
                                             ITM_SIGMAnINF,                 ADV_SLVQ,                      ADV_SLVC,                   -MNU_POLY,                     ITM_CSOLVE,                   ITM_F2DRV                 };

// x->POLY and V->SUM=0, the identification pair, take the f row; fF3 stays reserved for the EQ->V inverse.
TO_QSPI const int16_t menu_POLY[]        = { ADV_SLVQ,                      ADV_SLVC,                     ADV_SLVP,                     ITM_VtoEQ,                    ITM_stkexV3,                  ITM_stkexV4,
                                             ALG_DEP,                       ALG_LIN,                      ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,
                                             ITM_STKtoV3,                   ITM_V3toSTK,                  ITM_STKtoV4,                  ITM_V4toSTK,                  ITM_RXtoVEC,                  ITM_VECtoREG              };

TO_QSPI const int16_t menu_1stDeriv[]    = { ITM_NULL,                      ITM_NULL,                     ITM_NULL,                     ITM_NULL,                    -MNU_GRAPHS,                   ITM_FPHERE                };
//note: the items in here are dynamically assigned, including the static ones

TO_QSPI const int16_t menu_2ndDeriv[]    = { ITM_NULL,                      ITM_NULL,                     ITM_NULL,                     ITM_NULL,                    -MNU_GRAPHS,                   ITM_FPPHERE               };
//note: the items in here are dynamically assigned, including the static ones

TO_QSPI const int16_t menu_Sf[]          = { ITM_NULL,                      ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL                  };
//note: the items in here are dynamically assigned, including the static ones (original population was NULL)

TO_QSPI const int16_t menu_Solver[]      = { ITM_NULL,                      ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL                  };
//note: the items in here are dynamically assigned, including the static ones (original population was NULL)

TO_QSPI const int16_t menu_Grapher[]     = { ITM_NULL,                      ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL,                     ITM_NULL                  };
//note: the items in here are dynamically assigned, including the static ones (original population was NULL)




TO_QSPI const int16_t menu_Sfdx[]        = { VAR_ACC,                       ITM_INTEGRAL_YX,              ITM_INTEGRAL,                VAR_LLIM,                      VAR_ULIM,                     ITM_NULL,
 /*same*/                                    ITM_NULL,                      CST_77,                       CST_78,                      ITM_NULL,                      ITM_NULL,                     ITM_NULL                  };

// Tool∫ (intgral tools)
TO_QSPI const int16_t menu_Sf_TOOL[]     = { VAR_ACC,                       ITM_INTEGRAL_YX,              ITM_INTEGRAL,                VAR_LLIM,                      VAR_ULIM,                    -MNU_GRAPHS,
 /*same*/                                    ITM_NULL,                      CST_77,                       CST_78,                      ITM_NULL,                      ITM_NULL,                     ITM_NULL                  };

// ToolS (solver tools)
TO_QSPI const int16_t menu_Solver_TOOL[] = { ITM_SETSIG2,                   ITM_CPXSLV,                   ITM_CPXSLV_LU,               VAR_LEST,                      VAR_UEST,                    -MNU_GRAPHS,
                                             ITM_NULL,                      ITM_REALSLV,                  ITM_REALSLV_LU,              ITM_NULL,                      ITM_NULL,                     ITM_NULL                  };


TO_QSPI const int16_t menu_AUDIO[]       = { ITM_BEEP,                      ITM_TONE,                     ITM_BUZZ,                    ITM_PLAY,                      ITM_VOLPLUS,                  ITM_VOLMINUS,
                                             ITM_NULL,                      ITM_NULL,                     ITM_NULL,                    ITM_NULL,                      ITM_NULL,                     ITM_VOL                   };

#if defined(OPTION_SERCON)
TO_QSPI const int16_t menu_USB[]         = { ITM_SERCON,                    ITM_USBSND,                   ITM_USBRCV,                  ITM_USBSND_P,                  ITM_USBRCV_P,                 ITM_USBSND_B,
                                             ITM_GET_USBMOD,                ITM_NULL,                     ITM_NULL,                    ITM_NULL,                      ITM_NULL,                     ITM_NULL,
                                             ITM_SET_USBMOD,                ITM_T47,                      ITM_SNDIR,                   ITM_SNDPRF,                    ITM_SNDKEY,                   ITM_SNDSCR                 };
  #define USB_M -MNU_USB
#else // !OPTION_SERCON
  #define USB_M ITM_NULL
#endif // OPTION_SERCON

TO_QSPI const int16_t menu_IO[]          = { ITM_WRITEP,                    ITM_SAVEST,                   ITM_SAVE,                    ITM_LOADP,                     ITM_LOADR,                    ITM_LOADV,
                                             ITM_READP,                     ITM_LOADST,                   ITM_LOAD,                    ITM_LOADSIGMA,                 ITM_LOADSS,                   USB_M,
                                             ITM_EXPORTP,                   ITM_WRXPALL,                  ITM_SAVEAUT,                 ITM_SNAP,                     -MNU_AUDIO,                   -MNU_PRINT,
                                             ITM_EXPX,                      ITM_EXPSTK,                   ITM_EXPATOW,                 ITM_EXPNREG,                   ITM_XEXPORT,                  ITM_IMPREGS,
                                             ITM_EXPFLN,                    ITM_EXPLFLN,                  ITM_EXPSFL,                  ITM_NULL,                      ITM_NULL,                     ITM_NULL                  };

#if defined(PC_BUILD)
  #define PAT  ITM_PRINT_ALL_ITEMS
#else
  #define PAT  ITM_NULL
#endif //PC_BUILD

TO_QSPI const int16_t menu_PRINT[]       = { ITM_PRINTERADV,                ITM_PRINTERSTK,             ITM_PRINTERX,             ITM_PRINTERR,          ITM_PRINTERALPHA,            ITM_PRINTERPROG,
                                             ITM_PRINTERON,                 ITM_PRINTEROFF,             ITM_PRINTERHASH,          ITM_NULL,              ITM_PRINTERCHAR,             ITM_PRINTERLIST,
                                            -MNU_PRINTER,                   ITM_NULL,                   ITM_MAN,                  ITM_NORM,              ITM_TRACE,                   ITM_STRACE,

                                             ITM_PRINTERADV,                ITM_PRINTERSIGMA,           ITM_PRINTERXY,            ITM_PRINTERREGS,       ITM_PRINTERTAB,              ITM_PRINTERUSER,
                                             ITM_PRINTERON,                 ITM_PRINTEROFF,             ITM_PRINTERXFN,           ITM_P_ALLREGS,         ITM_PRINTERWIDTH,            ITM_PRINTERLCD,
                                            -MNU_PRINTER,                   PAT,                        ITM_MAN,                  ITM_NORM,              ITM_TRACE,                   ITM_STRACE                    };

TO_QSPI const int16_t menu_Printer[]     = { ITM_PRINTERHP,                 ITM_PRINTERMARTEL,          ITM_NULL,                 ITM_NULL,              ITM_PRINTERMODE,             ITM_PRINTERDLAY               };

TO_QSPI const int16_t menu_Tam[]         = { ITM_INDIRECTION,               -MNU_VAR,                   ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    -MNU_REG                      };

TO_QSPI const int16_t menu_TamVarOnly[]  = { ITM_INDIRECTION,               -MNU_VAR,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };


TO_QSPI const int16_t menu_TamAlpha[]    = { -MNU_ALPHA_OMEGA,             -MNU_ALPHAMATH,             -MNU_ALPHAMISC,           -MNU_ALPHAINTL,         ITM_T_LEFT_ARROW,            ITM_T_RIGHT_ARROW,            //DL
                                             -MNU_MyAlpha,                  ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             CHR_case,                      CHR_num,                    ITM_SCR,                  ITM_USERMODE,          ITM_NULL,                    ITM_NULL,                     };   //DL

TO_QSPI const int16_t menu_TamCmp[]      = { ITM_INDIRECTION,               -MNU_VAR,                   ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,
                                             ITM_0P,                        ITM_1P,                     ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    -MNU_REG                      };

TO_QSPI const int16_t menu_TamFlag[]     = { ITM_INDIRECTION,               -MNU_SYSFL,                 ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             SFL_BCD,                       SFL_TOPHEX,                 SFL_LEAD0,                SFL_OVERFLOW,          SFL_CARRY,                   -MNU_FLG                      };

TO_QSPI const int16_t menu_TamNorm[]     = { ITM_INDIRECTION,               ITM_INFINITY,               ITM_INDIRECT_X,           ITM_INDIRECT_Y,        ITM_INDIRECT_Z,              ITM_INDIRECT_T,
                                             ITM_NULL,                      ITM_NNZ,                    ITM_RNORM,                ITM_CNORM,             ITM_ENORM,                   ITM_NULL                      };

TO_QSPI const int16_t menu_TamNonRegMax[]= { ITM_INDIRECTION,               ITM_TAMMAX,                 ITM_INDIRECT_X,           ITM_INDIRECT_Y,        ITM_INDIRECT_Z,              ITM_INDIRECT_T                };
TO_QSPI const int16_t menu_TamNonRegTrk[]= { ITM_INDIRECTION,               ITM_YY_TRACK,               ITM_INDIRECT_X,           ITM_INDIRECT_Y,        ITM_INDIRECT_Z,              ITM_INDIRECT_T,
                                             ITM_NULL,                      ITM_YY_OFF,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_TamNonReg[]   = { ITM_INDIRECTION,               ITM_NULL,                   ITM_INDIRECT_X,           ITM_INDIRECT_Y,        ITM_INDIRECT_Z,              ITM_INDIRECT_T                };
TO_QSPI const int16_t menu_TamIndirect[] = { ITM_NULL,                      -MNU_VAR,                   ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                             ITM_NULL,                      ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    -MNU_REG                      };

TO_QSPI const int16_t menu_Reg[]         = { ITM_REG_M,                     ITM_REG_N,                  ITM_REG_P,                ITM_REG_Q,             ITM_REG_R,                   ITM_REG_S,
                                             ITM_REG_K,                     ITM_REG_L,                  ITM_REG_A,                ITM_REG_B,             ITM_REG_C,                   ITM_REG_D,
                                             ITM_REG_I,                     ITM_REG_J,                  ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,

                                             ITM_REG_E,                     ITM_REG_F,                  ITM_REG_G,                ITM_REG_H,             ITM_REG_O,                   ITM_REG_U,
                                             ITM_REG_V,                     ITM_REG_W,                  ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_Flg[]         = { ITM_REG_M,                     ITM_REG_N,                  ITM_REG_P,                ITM_REG_Q,             ITM_REG_R,                   ITM_REG_S,
                                             ITM_REG_K,                     ITM_REG_L,                  ITM_REG_A,                ITM_REG_B,             ITM_REG_C,                   ITM_REG_D,
                                             ITM_REG_I,                     ITM_REG_J,                  ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,

                                             ITM_REG_E,                     ITM_REG_F,                  ITM_REG_G,                ITM_REG_H,             ITM_REG_O,                   ITM_REG_U,
                                             ITM_REG_V,                     ITM_REG_W,                  ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };


TO_QSPI const int16_t menu_TamSto[]      = { ITM_INDIRECTION,               -MNU_VAR,                   ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,
                                             ITM_Config,                    ITM_Stack,                  ITM_dddVEL,               ITM_dddIX,             ITM_Min,                     ITM_Max,
                                             ITM_dddEL,                     ITM_dddIJ,                  ITM_dddVEL1,              ITM_dddVEL2,           ITM_dddVEL3,                 -MNU_REG                      };

TO_QSPI const int16_t menu_TamRcl[]      = { ITM_INDIRECTION,               -MNU_VAR,                   ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T,
                                             ITM_Config,                    ITM_Stack,                  ITM_dddVEL,               ITM_NULL,              ITM_Min,                     ITM_Max,
                                             ITM_dddEL,                     ITM_dddIJ,                  ITM_dddVEL1,              ITM_dddVEL2,           ITM_dddVEL3,                 -MNU_REG                      };

TO_QSPI const int16_t menu_TamStoTVM[]   = { ITM_STORCL_NPPER,              ITM_STORCL_IPonA,           ITM_STORCL_PV,            ITM_STORCL_PMT,        ITM_STORCL_FV,               ITM_NULL,
                                             ITM_NULL,                      ITM_STORCL_IP,              ITM_NULL,                 VAR_PPERonA,           VAR_CPERonA,                 ITM_NULL,
                                             ITM_INDIRECTION,               -MNU_VAR,                   ITM_Min,                  ITM_Max,               ITM_NULL,                    -MNU_REG                     };

TO_QSPI const int16_t menu_TamRclTVM[]   = { ITM_STORCL_NPPER,              ITM_STORCL_IPonA,           ITM_STORCL_PV,            ITM_STORCL_PMT,        ITM_STORCL_FV,               ITM_NULL,
                                             ITM_NULL,                      ITM_STORCL_IP,              ITM_NULL,                 VAR_PPERonA,           VAR_CPERonA,                 ITM_NULL,
                                             ITM_INDIRECTION,               -MNU_VAR,                   ITM_Min,                  ITM_Max,               ITM_NULL,                    -MNU_REG                     };

TO_QSPI const int16_t menu_TamShuffle[]  = { ITM_NULL,                      ITM_NULL,                   ITM_REG_X,                ITM_REG_Y,             ITM_REG_Z,                   ITM_REG_T                     };

TO_QSPI const int16_t menu_TamLabel[]    = { ITM_INDIRECTION,               -MNU_PROG,                  ITM_COLON,                ITM_REG_D,             ITM_REG_E,                   ITM_REG_F,
                                             ITM_a,                         ITM_b,                      ITM_c,                    ITM_d,                 ITM_e,                       ITM_f,
                                             ITM_g,                         ITM_h,                      ITM_i,                    ITM_j,                 ITM_k,                       ITM_l                         };

TO_QSPI const int16_t menu_TamLocalLabel[]= { ITM_NULL,                     -MNU_PROG,                  ITM_alpha,                ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_TamMenu []    = { ITM_INDIRECTION,               -MNU_MENU,                  ITM_INDIRECT_X,           ITM_INDIRECT_Y,        ITM_INDIRECT_Z,              ITM_INDIRECT_T,
                                             ITM_NULL,                      -MNU_USRMENU,             ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL                      };

TO_QSPI const int16_t menu_TamLabelOnly[]= { ITM_INDIRECTION,               -MNU_PROG,                  ITM_COLON,                ITM_NULL,              ITM_NULL,                    ITM_NULL                      };


TO_QSPI const int16_t menu_Eim[]         = {
                                             ITM_ALOG_SIGN,                 ITM_x_SIGN,                ITM_CIRCUMFLEX,            ITM_ROOT_SIGN,         ITM_EQ_LEFT,                 ITM_EQ_RIGHT,                     //DL
                                             CHR_case,                      CHR_num,                   ITM_SCR,                   ITM_COLON,             ITM_LEFT_PARENTHESIS,        ITM_RIGHT_PARENTHESIS,
                                             ITM_NULL,                      ITM_NULL,                  ITM_NULL,                  ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                             ITM_sin,                       ITM_cos,                   ITM_tan,                   ITM_pi,                ITM_EQ_LEFT,                 ITM_EQ_RIGHT,
                                             ITM_arcsin,                    ITM_arccos,                ITM_arctan,                ITM_op_j_SIGN,         ITM_VERTICAL_BAR,            ITM_ARG,
                                             ITM_NULL,                      ITM_NULL,                  ITM_NULL,                  ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                             ITM_EXCLAMATION_MARK,          ITM_poly_SIGN,             ITM_XEDIT,                 ITM_XSWAP,             ITM_EQ_LEFT,                 ITM_EQ_RIGHT,
                                             ITM_EQUAL,                     ITM_NULL,                  ITM_NULL,                  ITM_NULL,              ITM_NULL,                    ITM_NULL

                                            };



TO_QSPI const int16_t menu_Timer[]       = { ITM_TIMER_SIGMA_T,             ITM_TIMER_SIGMA_L,          ITM_TIMER_R_T,            ITM_TIMER_R_L,         ITM_TIMER_R_S,               ITM_TIMER_RESET,
                                             ITM_PLOT_STAT,                 ITM_RBR,                    ITM_TIMER_RCL,            ITM_COUNTDN_RCL,       ITM_TIMER_0_1S,              ITM_CLSIGMA };



TO_QSPI const int16_t menu_BASE[]        = { ITM_2HEX,                      ITM_2DEC,                   ITM_2OCT,                 ITM_2BIN,              ITM_HASH_JM,                 ITM_LINT,
                                             ITM_LOGICALAND,                ITM_LOGICALOR,              ITM_LOGICALXOR,           ITM_LOGICALNOT,        ITM_NULL,                    ITM_BITSp2,
                                             ITM_WS64,                      ITM_WS32,                   ITM_WS16,                 ITM_WS8,               ITM_FF,                      -MNU_BITSET,

                                             ITM_A,                         ITM_B,                      ITM_C,                    ITM_D,                 ITM_E,                       ITM_F,
                                             ITM_S64,                       ITM_S32,                    ITM_S16,                  ITM_S08,               ITM_FBYTE,                   ITM_FWORD,
                                             ITM_U64,                       ITM_U32,                    ITM_U16,                  ITM_U08,               ITM_FF,                      -MNU_BITSET,                        };

TO_QSPI const int16_t menu_Base2[]       = { ITM_A,                         ITM_B,                      ITM_C,                    ITM_D,                 ITM_E,                       ITM_F,
                                             ITM_LOGICALAND,                ITM_LOGICALOR,              ITM_LOGICALXOR,           ITM_LOGICALNOT,        ITM_IDIV,                    ITM_MOD,
                                             -MNU_BASE,                     ITM_SL,                     ITM_SR,                   ITM_2BIN,              ITM_2DEC,                    ITM_2HEX,

                                             ITM_A,                         ITM_B,                      ITM_C,                    ITM_D,                 ITM_E,                       ITM_F,
                                             ITM_CB_LEADING_ZERO,           ITM_OVERFLOW,               ITM_CARRY,                ITM_NULL,              ITM_NULL,                    ITM_BITSp2,
                                             -MNU_BASE,                     ITM_NUMB,                   ITM_SB,                   ITM_CB,                ITM_BS,                      -MNU_BITSET                   };


TO_QSPI const int16_t menu_BITSET[]      = { ITM_A,                         ITM_B,                      ITM_C,                    ITM_D,                 ITM_E,                       ITM_F,
                                             ITM_1COMPL,                    ITM_2COMPL,                 ITM_UNSIGN,               ITM_SIGNMT,            ITM_NULL,                    ITM_WSIZE,
                                             ITM_BCD9,                      ITM_BCD10,                  ITM_BCDU,                 ITM_BCD,               ITM_FF,                      ITM_HPBASE                    };


TO_QSPI const int16_t menu_EE[]          = {
  #if (CALCMODEL != USER_R47)
                                             ITM_op_j,                      ITM_op_j_pol,               ITM_SQUARE,               ITM_M_INV,             ITM_PARALLEL,                ITM_CLSTK,
                                             ITM_DEG2,                      ITM_RAD2,                   ITM_op_a,                 ITM_op_a2,             ITM_MATX_A,                  ITM_MATX_A_1,
                                             ITM_DEG,                       ITM_RAD,                    ITM_STKTO3x1,             ITM_3x1TOSTK,          ITM_RECT,                    ITM_POLAR,
  #else
                                             ITM_op_j,                      ITM_op_j_pol,               KEY_COMPLEX,              ITM_M_INV,             ITM_PARALLEL,                ITM_CLSTK,
                                             ITM_DEG2,                      ITM_RAD2,                   ITM_op_a,                 ITM_op_a2,             ITM_MATX_A,                  ITM_MATX_A_1,
                                             ITM_DEG,                       ITM_RAD,                    ITM_STKTO3x1,             ITM_3x1TOSTK,          ITM_RECT,                    ITM_POLAR,
#endif

                                             ITM_EE_STO_IR,                ITM_EE_STO_V_Z,              ITM_EE_STO_V_I,           ITM_EE_X2BAL,          ITM_3SWAP,                   ITM_3DROP,
                                             ITM_EE_RCL_V,                 ITM_EE_RCL_I,                ITM_EE_RCL_Z,             ITM_EE_Y2D,            ITM_EE_D2Y,                  -MNU_MULTSTK,
                                             ITM_EE_STO_V,                 ITM_EE_STO_I,                ITM_EE_STO_Z,             ITM_EE_A2S,            ITM_EE_S2A,                  ITM_3R3P                      };

//#if defined(INLINE_TEST)
TO_QSPI const int16_t menu_Inl_Tst[]     = { ITM_TEST,                      ITM_NULL,                   ITM_NULL,                 ITM_SYS_FREE_RAM,      ITM_GET_TEST_BS,             ITM_SET_TEST_BS               };    //dr
//#endif // INLINE_TEST


//ASN_N menu different for C47, R47
#if (CALCMODEL != USER_R47)
TO_QSPI const int16_t menu_ASN_N[]       = { ITM_N_KEY_SIGMA,               ITM_N_KEY_USER,             ITM_N_KEY_ALPHA,          ITM_N_KEY_FGSH,        ITM_N_KEY_GSH,               ITM_FROM_USER,
                                             ITM_N_KEY_DRG,                 ITM_N_KEY_op_j_pol,         ITM_N_KEY_Rup,            ITM_N_KEY_XFACT,       ITM_NULL,                    ITM_TO_USER    };
#else
TO_QSPI const int16_t menu_ASN_N[]       = { ITM_N_KEY_SIGMA,               ITM_N_KEY_USER,             ITM_N_KEY_ALPHA,          ITM_N_KEY_SNAP,        ITM_N_KEY_STOPW,             ITM_FROM_USER,
                                             ITM_N_KEY_NIL,                 ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_TO_USER    };
#endif


//KEYS menu different for C47, R47
TO_QSPI const int16_t menu_KEYS[]      =  {  -MNU_ASN_N,                -MNU_RIBBONS,              -MNU_RESETS,               ITM_ASSIGN,                ITM_USERMODE,              ITM_KEYMAP,
#if (CALCMODEL != USER_R47)
                                             ITM_USER_C47,              ITM_USER_DM42,             ITM_NULL,                  ITM_NULL,                  -MNU_KEYSETS,              DRC_M            };
#else
                                             ITM_USER_R47f_g,           ITM_USER_R47fg_bk,         ITM_USER_R47fg_g,          ITM_USER_R47bk_fg,         -MNU_KEYSETS,              DRC_M            };
#endif


TO_QSPI const int16_t menu_RESETS[]    =  {  ITM_USER_ARESET,           ITM_USER_MRESET,           ITM_USER_HRESET,           ITM_USER_PRESET,           ITM_NULL,                  ITM_USER_KRESET,
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL };

TO_QSPI const int16_t menu_RIBBONS[]   =  {  ITM_RIBBON_CPX,            ITM_RIBBON_ENG,            ITM_RIBBON_FIN,            ITM_RIBBON_SAV,            ITM_RIBBON_C47,            ITM_RIBBON_R47,
                                             ITM_NULL,                  ITM_NULL,                  ITM_RIBBON_FIN2,           ITM_RIBBON_SAV2,           ITM_RIBBON_C47PL,          ITM_RIBBON_R47PL,
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL };

TO_QSPI const int16_t menu_BLUE_C47[]    = { ITM_MAGNITUDE,       -MNU_CPX,         -MNU_STK,         -MNU_TRG_C47,     -MNU_EXP,         ITM_UNDO,
                                             ITM_ARG,             ITM_DELTAPC,      ITM_XTHROOT,      ITM_op_j,         ITM_toREC2,       ITM_toPOL2,
                                             ITM_TGLFRT,          ITM_HASH_JM,      ITM_ms,           ITM_dotD,         ITM_LBL,          ITM_RTN,

                                             ITM_RI,              ITM_VIEW,         ITM_USERMODE,     ITM_NULL,         ITM_NULL,         ITM_NULL,
                                             ITM_SNAP,            ITM_TIMER,       -MNU_INFO,        -MNU_TEST,        -MNU_CONST,        ITM_NULL,
                                             ITM_NULL,            ITM_NULL,         ITM_NULL,         ITM_NULL,         ITM_NULL,         ITM_NULL,

                                             ITM_NULL,            -MNU_KEYS,        -MNU_ALPHAFN,     -MNU_LOOP,        -MNU_IO,          ITM_NULL,
                                             ITM_FLGSV,           -MNU_BITS,        -MNU_CLK,         -MNU_PARTS,       -MNU_INTS,        ITM_NULL,
                                             ITM_RBR,             -MNU_HOME,        -MNU_FIN,         -MNU_XFN,         -MNU_PLOTTING,    ITM_NULL };


#if (CALCMODEL != USER_R47)
TO_QSPI const int16_t menu_HOME[]        = { ITM_DRG,                       ITM_YX,                     ITM_SQUARE,               ITM_10x,               ITM_EXP,                     ITM_op_j_pol,
                                             ITM_ROUND2,                    ITM_RMD,                    ITM_XFACT,                ITM_PARALLEL,          ITM_EE_EXP_TH,               ITM_LINPOL,
                                             ITM_FP,                        ITM_IP,                    -MNU_PREFIX,              -MNU_EE,                ITM_RECT,                    ITM_POLAR             };
#else
TO_QSPI const int16_t menu_HOME[]        = { ITM_op_j,                      ITM_op_j_pol,               ITM_XFACT,                ITM_XTHROOT,           ITM_10x,                     ITM_EXP,
                                             ITM_ROUND2,                    ITM_RMD,                    ITM_SNAP,                 ITM_PARALLEL,          ITM_LINPOL,                  ITM_EE_EXP_TH,
                                             ITM_FP,                        ITM_IP,                     ITM_TIMER,               -MNU_EE,                ITM_RECT,                    ITM_POLAR,            };
#endif //C47/R47
/*HOME MENU IS NOT USED ANYMORE*/
/*INSTEAD THIS IS USED TO POPULATE THE HOME DYNAMIC MENU (USER MENU)*/

TO_QSPI const int16_t menu_PREFIX[]      = { ITM_SI_k,                      ITM_SI_M,                   ITM_SI_G,                 ITM_SI_T,              ITM_SI_P,                    ITM_TOPFX,
                                             ITM_SI_Ki,                     ITM_SI_Mi,                  ITM_SI_Gi,                ITM_SI_Ti,             ITM_SI_Pi,                   ITM_2TO10,
                                             ITM_SI_m,                      ITM_SI_u,                   ITM_SI_n,                 ITM_SI_p,              ITM_DSPCYCLE,                ITM_DSP               };            //JM HOME

TO_QSPI const int16_t menu_EEXPFX[]      = { ITM_SI_k,                      ITM_SI_M,                   ITM_SI_G,                 ITM_SI_T,              ITM_SI_P,                    -MNU_PREFIX,                          //JM EEX SI
                                             ITM_SI_Ki,                     ITM_SI_Mi,                  ITM_SI_Gi,                ITM_SI_Ti,             ITM_SI_da,                   ITM_SI_h,
                                             ITM_SI_m,                      ITM_SI_u,                   ITM_SI_n,                 ITM_SI_p,              ITM_SI_d,                    ITM_SI_c              };

TO_QSPI const int16_t menu_PLOTFUNC[]    = {  VAR_LX,                       VAR_UX,                     ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                              ITM_SCALE,                    ITM_PLOTRST,                ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,                           //JM GRAPH
                                              ITM_MZOOMY,                   ITM_PZOOMY,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                              ITM_SHOWY,                    ITM_SHOWX,                  ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,                           //JM GRAPH
                                              ITM_CPXPLOT,                  ITM_IMPLOT,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,                           //JM GRAPH
                                             -MNU_GRAPHS,                   ITM_SNAP,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,                           //JM GRAPH

                                              ITM_PCROS,                    ITM_PPLUS,                  ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,                           //JM GRAPH
                                              ITM_PLINE,                    ITM_PBOX,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,                           //JM GRAPH
                                              ITM_PCURVE,                   ITM_LISTXY,                 ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,

                                              ITM_DIFF,                     ITM_INTG,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                              ITM_RMS,                      ITM_SHADE,                  ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL,
                                              ITM_NVECT,                    ITM_VECT,                   ITM_NULL,                 ITM_NULL,              ITM_NULL,                    ITM_NULL};


TO_QSPI const int16_t menu_PLOT_STAT[]    = {
                                             ITM_SHOWX,                 ITM_SHOWY,                 ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_SCALE,                 ITM_PLOTRST,               ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_MZOOMY,                ITM_PZOOMY,                ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,

                                             ITM_PCROS,                 ITM_PPLUS,                 ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_PLINE,                 ITM_PBOX,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_PCURVE,                ITM_SNAP,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,

                                             ITM_DIFF,                  ITM_INTG,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_RMS,                   ITM_SHADE,                 ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_NVECT,                 ITM_VECT,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,

                                             ITM_PL_2L,                 ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL                  };


TO_QSPI const int16_t menu_ALPHA[]       = { -MNU_ALPHA_OMEGA,             -MNU_ALPHAMATH,             -MNU_ALPHAMISC,           -MNU_ALPHAINTL,         ITM_T_LEFT_ARROW,            ITM_T_RIGHT_ARROW,
                                             -MNU_MyAlpha,                  ITM_XEDIT,                  ITM_XSWAP,                ITM_ASSIGN,            ITM_T_LLEFT_ARROW,           ITM_T_RRIGHT_ARROW,
                                             CHR_case,                      CHR_num,                    ITM_SCR,                  ITM_USERMODE,          ITM_T_UP_ARROW,              ITM_T_DOWN_ARROW                 };   //DL


TO_QSPI const int16_t menu_GAP_L[]       = { ITM_GAPPER_L,                  ITM_GAPCOM_L,               ITM_GAPDOT_L,             ITM_GAPNARAPO_L,       ITM_GAPNIL_L,                ITM_GAPSPC_L,
                                             ITM_GAPWIDPER_L,               ITM_GAPWIDCOM_L,            ITM_GAPWIDDOT_L,          ITM_GAPAPO_L,          ITM_GAPUND_L,                ITM_GAPDBLSPC_L,
                                             ITM_GRP_L,                     ITM_GRP1_L,                 ITM_GRP1_L_OF,            ITM_GRP_HEX,           ITM_GRP_BIN,                 ITM_GAPNARSPC_L                  };

TO_QSPI const int16_t menu_GAP_RX[]      = { ITM_GAPPER_RX,                 ITM_GAPCOM_RX,              ITM_GAPDOT_RX,            ITM_GAPWIDPER_RX,      ITM_GAPWIDCOM_RX,            ITM_GAPWIDDOT_RX };


TO_QSPI const int16_t menu_GAP_R[]       = { ITM_GAPPER_R,                  ITM_GAPCOM_R,               ITM_GAPDOT_R,             ITM_GAPNARAPO_R,       ITM_GAPSPC_R,                ITM_GAPNIL_R,
                                             ITM_GAPWIDPER_R,               ITM_GAPWIDCOM_R,            ITM_GAPWIDDOT_R,          ITM_GAPAPO_R,          ITM_GAPDBLSPC_R,             ITM_GAPUND_R,
                                             ITM_GRP_R,                     ITM_NULL,                   ITM_NULL,                 ITM_NULL,              ITM_GAPNARSPC_R,             ITM_NULL                         };

TO_QSPI const int16_t menu_SHOW[]        = {  };

#if defined(OPTION_XFN_1000) || defined(OPTION_FIN12C)
//KEYSETS menu: XFN copies a full key layout template to the user profile and sets USER. The outer guard admits OPTION_FIN12C too, where a FIN key is added. Different items for C47, R47
#if (CALCMODEL != USER_R47)
TO_QSPI const int16_t menu_KEYSETS[]     = {
#if defined(OPTION_XFN_1000)
                                             ITM_USER_XFN_C47,
#endif // OPTION_XFN_1000
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                     ITM_USER_KRESET };
#else
TO_QSPI const int16_t menu_KEYSETS[]     = {
#if defined(OPTION_XFN_1000)
                                             ITM_USER_XFN_R47,
#endif // OPTION_XFN_1000
                                             ITM_NULL,                  ITM_NULL,                  ITM_NULL,                  ITM_NULL,                     ITM_USER_KRESET };
#endif
#endif // OPTION_XFN_1000 || OPTION_FIN12C
TO_QSPI const int16_t menu_CASHFL[]      = {  };


#include "softmenuCatalogs.h"


TO_QSPI const softmenu_t softmenu[] = {
/* 000 */  {.menuItem = -MNU_MyMenu,        .numItems = 0,                                        .softkeyItem = NULL             }, // MyMenu must be the 1st
/* 001 */  {.menuItem = -MNU_MyAlpha,       .numItems = 0,                                        .softkeyItem = NULL             }, // Myalpha must be the 2nd
/* 002 */  {.menuItem = -MNU_PROGS,         .numItems = 0,                                        .softkeyItem = NULL             },
/* 003 */  {.menuItem = -MNU_VAR,           .numItems = 0,                                        .softkeyItem = NULL             }, // variable softmenus and
/* 004 */  {.menuItem = -MNU_PROG,          .numItems = 0,                                        .softkeyItem = NULL             }, // MUST be in the same
/* 005 */  {.menuItem = -MNU_MATRS,         .numItems = 0,                                        .softkeyItem = NULL             }, // order as the
/* 006 */  {.menuItem = -MNU_STRINGS,       .numItems = 0,                                        .softkeyItem = NULL             }, // dynamicSoftmenu area.
/* 007 */  {.menuItem = -MNU_DATES,         .numItems = 0,                                        .softkeyItem = NULL             }, //
/* 008 */  {.menuItem = -MNU_TIMES,         .numItems = 0,                                        .softkeyItem = NULL             }, // If you add or remove one:
/* 009 */  {.menuItem = -MNU_ANGLES,        .numItems = 0,                                        .softkeyItem = NULL             }, // don't forget to adjust
/* 010 */  {.menuItem = -MNU_SINTS,         .numItems = 0,                                        .softkeyItem = NULL             }, // NUMBER_OF_DYNAMIC_SOFTMENUS
/* 011 */  {.menuItem = -MNU_LINTS,         .numItems = 0,                                        .softkeyItem = NULL             }, // in defines.h
/* 012 */  {.menuItem = -MNU_REALS,         .numItems = 0,                                        .softkeyItem = NULL             },
/* 013 */  {.menuItem = -MNU_CPXS,          .numItems = 0,                                        .softkeyItem = NULL             },
/* 014 */  {.menuItem = -MNU_NUMBRS,        .numItems = 0,                                        .softkeyItem = NULL             },
/* 015 */  {.menuItem = -MNU_CONFIGS,       .numItems = 0,                                        .softkeyItem = NULL             },
/* 016 */  {.menuItem = -MNU_ALLVARS,       .numItems = 0,                                        .softkeyItem = NULL             },
/* 017 */  {.menuItem = -MNU_MVAR,          .numItems = 0,                                        .softkeyItem = NULL             },
/* 018 */  {.menuItem = -MNU_USRMENUS,      .numItems = 0,                                        .softkeyItem = NULL             },
/* 019 */  {.menuItem = -MNU_DYNAMIC,       .numItems = 0,                                        .softkeyItem = NULL             },
/* 020 */  {.menuItem = -ITM_MENU,          .numItems = 0,                                        .softkeyItem = NULL             },
/* 021 */  {.menuItem = -MNU_USRMENU,       .numItems = 0,                                        .softkeyItem = NULL             },
/* 022 */  {.menuItem = -MNU_TAMFLAG,       .numItems = sizeof(menu_TamFlag       )/sizeof(int16_t), .softkeyItem = menu_TamFlag        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 023 */  {.menuItem = -MNU_SYSFL,         .numItems = sizeof(menu_SYSFL         )/sizeof(int16_t), .softkeyItem = menu_SYSFL          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 024 */  {.menuItem = -MNU_ALPHAINTL,     .numItems = sizeof(menu_alpha_INTL    )/sizeof(int16_t), .softkeyItem = menu_alpha_INTL     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 025 */  {.menuItem = -MNU_ALPHAintl,     .numItems = sizeof(menu_alpha_intl    )/sizeof(int16_t), .softkeyItem = menu_alpha_intl     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 026 */  {.menuItem = -MNU_ADV,           .numItems = sizeof(menu_ADV           )/sizeof(int16_t), .softkeyItem = menu_ADV            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 027 */  {.menuItem = -MNU_Sfdx,          .numItems = sizeof(menu_Sfdx          )/sizeof(int16_t), .softkeyItem = menu_Sfdx           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 028 */  {.menuItem = -MNU_BITS,          .numItems = sizeof(menu_BITS          )/sizeof(int16_t), .softkeyItem = menu_BITS           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 029 */  {.menuItem = -MNU_CLK,           .numItems = sizeof(menu_CLK           )/sizeof(int16_t), .softkeyItem = menu_CLK            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 030 */  {.menuItem = -MNU_CLR,           .numItems = sizeof(menu_CLR           )/sizeof(int16_t), .softkeyItem = menu_CLR            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 031 */  {.menuItem = -MNU_CPX,           .numItems = sizeof(menu_CPX           )/sizeof(int16_t), .softkeyItem = menu_CPX            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 032 */  {.menuItem = -MNU_DISP,          .numItems = sizeof(menu_DISP          )/sizeof(int16_t), .softkeyItem = menu_DISP           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 033 */  {.menuItem = -MNU_EQN,           .numItems = sizeof(menu_EQN           )/sizeof(int16_t), .softkeyItem = menu_EQN            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 034 */  {.menuItem = -MNU_1STDERIV,      .numItems = sizeof(menu_1stDeriv      )/sizeof(int16_t), .softkeyItem = menu_1stDeriv       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 035 */  {.menuItem = -MNU_2NDDERIV,      .numItems = sizeof(menu_2ndDeriv      )/sizeof(int16_t), .softkeyItem = menu_2ndDeriv       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 036 */  {.menuItem = -MNU_Sf,            .numItems = sizeof(menu_Sf            )/sizeof(int16_t), .softkeyItem = menu_Sf             },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 037 */  {.menuItem = -MNU_Solver,        .numItems = sizeof(menu_Solver        )/sizeof(int16_t), .softkeyItem = menu_Solver         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 038 */  {.menuItem = -MNU_EXP,           .numItems = sizeof(menu_EXP           )/sizeof(int16_t), .softkeyItem = menu_EXP            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 039 */  {.menuItem = -MNU_TRI,           .numItems = sizeof(menu_TRI           )/sizeof(int16_t), .softkeyItem = menu_TRI            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 040 */  {.menuItem = -MNU_FIN,           .numItems = sizeof(menu_FIN           )/sizeof(int16_t), .softkeyItem = menu_FIN            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 041 */  {.menuItem = -MNU_TVM,           .numItems = sizeof(menu_TVM           )/sizeof(int16_t), .softkeyItem = menu_TVM            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 042 */  {.menuItem = -MNU_FLAGS,         .numItems = sizeof(menu_FLAGS         )/sizeof(int16_t), .softkeyItem = menu_FLAGS          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 043 */  {.menuItem = -MNU_INFO,          .numItems = sizeof(menu_INFO          )/sizeof(int16_t), .softkeyItem = menu_INFO           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 044 */  {.menuItem = -MNU_INTS,          .numItems = sizeof(menu_INTS          )/sizeof(int16_t), .softkeyItem = menu_INTS           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 045 */  {.menuItem = -MNU_LOOP,          .numItems = sizeof(menu_LOOP          )/sizeof(int16_t), .softkeyItem = menu_LOOP           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 046 */  {.menuItem = -MNU_MATX,          .numItems = sizeof(menu_MATX          )/sizeof(int16_t), .softkeyItem = menu_MATX           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 047 */  {.menuItem = -MNU_SIMQ,          .numItems = sizeof(menu_M_SIM_Q       )/sizeof(int16_t), .softkeyItem = menu_M_SIM_Q        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 048 */  {.menuItem = -MNU_M_EDIT,        .numItems = sizeof(menu_M_EDIT        )/sizeof(int16_t), .softkeyItem = menu_M_EDIT         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 049 */  {.menuItem = -MNU_MODE,          .numItems = sizeof(menu_MODE          )/sizeof(int16_t), .softkeyItem = menu_MODE           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 050 */  {.menuItem = -MNU_PARTS,         .numItems = sizeof(menu_PARTS         )/sizeof(int16_t), .softkeyItem = menu_PARTS          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 051 */  {.menuItem = -MNU_PROB,          .numItems = sizeof(menu_PROB          )/sizeof(int16_t), .softkeyItem = menu_PROB           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 052 */  {.menuItem = -MNU_T,             .numItems = sizeof(menu_t             )/sizeof(int16_t), .softkeyItem = menu_t              },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 053 */  {.menuItem = -MNU_F,             .numItems = sizeof(menu_F             )/sizeof(int16_t), .softkeyItem = menu_F              },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 054 */  {.menuItem = -MNU_CHI2,          .numItems = sizeof(menu_chi2          )/sizeof(int16_t), .softkeyItem = menu_chi2           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 055 */  {.menuItem = -MNU_NORML,         .numItems = sizeof(menu_Norml         )/sizeof(int16_t), .softkeyItem = menu_Norml          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 056 */  {.menuItem = -ITM_MENU,          .numItems = 0,                                           .softkeyItem = NULL                },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 057 */  {.menuItem = -MNU_CAUCH,         .numItems = sizeof(menu_Cauch         )/sizeof(int16_t), .softkeyItem = menu_Cauch          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 058 */  {.menuItem = -MNU_EXPON,         .numItems = sizeof(menu_Expon         )/sizeof(int16_t), .softkeyItem = menu_Expon          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 059 */  {.menuItem = -MNU_LOGIS,         .numItems = sizeof(menu_Logis         )/sizeof(int16_t), .softkeyItem = menu_Logis          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 060 */  {.menuItem = -MNU_WEIBL,         .numItems = sizeof(menu_Weibl         )/sizeof(int16_t), .softkeyItem = menu_Weibl          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 061 */  {.menuItem = -MNU_BINOM,         .numItems = sizeof(menu_Binom         )/sizeof(int16_t), .softkeyItem = menu_Binom          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 062 */  {.menuItem = -MNU_GEOM,          .numItems = sizeof(menu_Geom          )/sizeof(int16_t), .softkeyItem = menu_Geom           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 063 */  {.menuItem = -MNU_HYPER,         .numItems = sizeof(menu_Hyper         )/sizeof(int16_t), .softkeyItem = menu_Hyper          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 064 */  {.menuItem = -MNU_GEV,           .numItems = sizeof(menu_GEV           )/sizeof(int16_t), .softkeyItem = menu_GEV            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 065 */  {.menuItem = -MNU_POISS,         .numItems = sizeof(menu_Poiss         )/sizeof(int16_t), .softkeyItem = menu_Poiss          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 066 */  {.menuItem = -MNU_PFN_1,         .numItems = sizeof(menu_PFN_1         )/sizeof(int16_t), .softkeyItem = menu_PFN_1          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 067 */  {.menuItem = -MNU_PFN_2,         .numItems = sizeof(menu_PFN_2         )/sizeof(int16_t), .softkeyItem = menu_PFN_2          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 068 */  {.menuItem = -MNU_STAT,          .numItems = sizeof(menu_STAT          )/sizeof(int16_t), .softkeyItem = menu_STAT           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 069 */  {.menuItem = -MNU_PLOTTING,      .numItems = sizeof(menu_PLOTTING      )/sizeof(int16_t), .softkeyItem = menu_PLOTTING       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 070 */  {.menuItem = -MNU_GRAPHS,        .numItems = sizeof(menu_GRAPHS        )/sizeof(int16_t), .softkeyItem = menu_GRAPHS         },       //Changed!
/* 071 */  {.menuItem = -MNU_PLOT_SCATR,    .numItems = sizeof(menu_PLOT_SCATR    )/sizeof(int16_t), .softkeyItem = menu_PLOT_SCATR     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 072 */  {.menuItem = -MNU_PLOT_ASSESS,   .numItems = sizeof(menu_PLOT_LR       )/sizeof(int16_t), .softkeyItem = menu_PLOT_LR        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 073 */  {.menuItem = -MNU_HPLOT,         .numItems = sizeof(menu_HPLOT         )/sizeof(int16_t), .softkeyItem = menu_HPLOT          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 074 */  {.menuItem = -MNU_HIST,          .numItems = sizeof(menu_HIST          )/sizeof(int16_t), .softkeyItem = menu_HIST           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 075 */  {.menuItem = -MNU_STK,           .numItems = sizeof(menu_STK           )/sizeof(int16_t), .softkeyItem = menu_STK            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 076 */  {.menuItem = -MNU_TEST,          .numItems = sizeof(menu_TEST          )/sizeof(int16_t), .softkeyItem = menu_TEST           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 077 */  {.menuItem = -MNU_XFN,           .numItems = sizeof(menu_XFN           )/sizeof(int16_t), .softkeyItem = menu_XFN            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 078 */  {.menuItem = -MNU_ORTHOG,        .numItems = sizeof(menu_Orthog        )/sizeof(int16_t), .softkeyItem = menu_Orthog         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 079 */  {.menuItem = -MNU_ELLIPT,        .numItems = sizeof(menu_Ellipt        )/sizeof(int16_t), .softkeyItem = menu_Ellipt         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 080 */  {.menuItem = -MNU_CATALOG,       .numItems = sizeof(menu_CATALOG       )/sizeof(int16_t), .softkeyItem = menu_CATALOG        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 081 */  {.menuItem = -MNU_CHARS,         .numItems = sizeof(menu_CHARS         )/sizeof(int16_t), .softkeyItem = menu_CHARS          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 082 */  {.menuItem = -MNU_VARS,          .numItems = sizeof(menu_VARS          )/sizeof(int16_t), .softkeyItem = menu_VARS           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 083 */  {.menuItem = -MNU_ALPHA_OMEGA,   .numItems = sizeof(menu_ALPHA_OMEGA   )/sizeof(int16_t), .softkeyItem = menu_ALPHA_OMEGA    },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 084 */  {.menuItem = -MNU_alpha_omega,   .numItems = sizeof(menu_alpha_omega   )/sizeof(int16_t), .softkeyItem = menu_alpha_omega    },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 085 */  {.menuItem = -MNU_FCNS,          .numItems = sizeof(menu_FCNS          )/sizeof(int16_t), .softkeyItem = menu_FCNS           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 086 */  {.menuItem = -MNU_ALPHAMATH,     .numItems = sizeof(menu_alphaMATH     )/sizeof(int16_t), .softkeyItem = menu_alphaMATH      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 087 */  {.menuItem = -MNU_ALPHAMISC,     .numItems = sizeof(menu_alphaMisc     )/sizeof(int16_t), .softkeyItem = menu_alphaMisc      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 088 */  {.menuItem = -MNU_ALPHAFN,       .numItems = sizeof(menu_alphaFN       )/sizeof(int16_t), .softkeyItem = menu_alphaFN        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 089 */  {.menuItem = -MNU_ANGLECONV_43S, .numItems = sizeof(menu_AngleConv_43S )/sizeof(int16_t), .softkeyItem = menu_AngleConv_43S  },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 090 */  {.menuItem = -MNU_UNITCONV,      .numItems = sizeof(menu_UnitConv      )/sizeof(int16_t), .softkeyItem = menu_UnitConv       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 091 */  {.menuItem = -MNU_CONVE,         .numItems = sizeof(menu_ConvE         )/sizeof(int16_t), .softkeyItem = menu_ConvE          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 092 */  {.menuItem = -MNU_CONVP,         .numItems = sizeof(menu_ConvP         )/sizeof(int16_t), .softkeyItem = menu_ConvP          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 093 */  {.menuItem = -MNU_CONVFP,        .numItems = sizeof(menu_ConvFP        )/sizeof(int16_t), .softkeyItem = menu_ConvFP         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 094 */  {.menuItem = -MNU_CONVM,         .numItems = sizeof(menu_ConvM         )/sizeof(int16_t), .softkeyItem = menu_ConvM          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 095 */  {.menuItem = -MNU_CONVX,         .numItems = sizeof(menu_ConvX         )/sizeof(int16_t), .softkeyItem = menu_ConvX          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 096 */  {.menuItem = -MNU_CONVV,         .numItems = sizeof(menu_ConvV         )/sizeof(int16_t), .softkeyItem = menu_ConvV          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 097 */  {.menuItem = -MNU_CONVA,         .numItems = sizeof(menu_ConvA         )/sizeof(int16_t), .softkeyItem = menu_ConvA          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 098 */  {.menuItem = -MNU_CONVS,         .numItems = sizeof(menu_ConvS         )/sizeof(int16_t), .softkeyItem = menu_ConvS          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 099 */  {.menuItem = -MNU_CONVANG,       .numItems = sizeof(menu_ConvAng       )/sizeof(int16_t), .softkeyItem = menu_ConvAng        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 100 */  {.menuItem = -MNU_CONVHUM,       .numItems = sizeof(menu_ConvHum       )/sizeof(int16_t), .softkeyItem = menu_ConvHum        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 101 */  {.menuItem = -MNU_CONVYMMV,      .numItems = sizeof(menu_ConvYmmv      )/sizeof(int16_t), .softkeyItem = menu_ConvYmmv       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 102 */  {.menuItem = -MNU_CONST,         .numItems = sizeof(menu_CONST         )/sizeof(int16_t), .softkeyItem = menu_CONST          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 103 */  {.menuItem = -MNU_IO,            .numItems = sizeof(menu_IO            )/sizeof(int16_t), .softkeyItem = menu_IO             },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 104 */  {.menuItem = -MNU_PRINT,         .numItems = sizeof(menu_PRINT         )/sizeof(int16_t), .softkeyItem = menu_PRINT          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 105 */  {.menuItem = -MNU_TAM,           .numItems = sizeof(menu_Tam           )/sizeof(int16_t), .softkeyItem = menu_Tam            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 106 */  {.menuItem = -MNU_TAMCMP,        .numItems = sizeof(menu_TamCmp        )/sizeof(int16_t), .softkeyItem = menu_TamCmp         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 107 */  {.menuItem = -MNU_TAMSTO,        .numItems = sizeof(menu_TamSto        )/sizeof(int16_t), .softkeyItem = menu_TamSto         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 108 */  {.menuItem = -MNU_REG,           .numItems = sizeof(menu_Reg           )/sizeof(int16_t), .softkeyItem = menu_Reg            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 109 */  {.menuItem = -MNU_TAMSHUFFLE,    .numItems = sizeof(menu_TamShuffle    )/sizeof(int16_t), .softkeyItem = menu_TamShuffle     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 110 */  {.menuItem = -MNU_TAMLABEL,      .numItems = sizeof(menu_TamLabel      )/sizeof(int16_t), .softkeyItem = menu_TamLabel       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 111 */  {.menuItem = -MNU_EQ_EDIT,       .numItems = sizeof(menu_Eim           )/sizeof(int16_t), .softkeyItem = menu_Eim            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 112 */  {.menuItem = -MNU_TIMERF,        .numItems = sizeof(menu_Timer         )/sizeof(int16_t), .softkeyItem = menu_Timer          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 113 */  {.menuItem = -ITM_DELITM,        .numItems = sizeof(menu_DELITM        )/sizeof(int16_t), .softkeyItem = menu_DELITM         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 114 */  {.menuItem = -MNU_ASN_N,         .numItems = sizeof(menu_ASN_N         )/sizeof(int16_t), .softkeyItem = menu_ASN_N          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 115 */  {.menuItem = -MNU_KEYS,          .numItems = sizeof(menu_KEYS          )/sizeof(int16_t), .softkeyItem = menu_KEYS           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 116 */  {.menuItem = -MNU_CONVCHEF,      .numItems = sizeof(menu_ConvChef      )/sizeof(int16_t), .softkeyItem = menu_ConvChef       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 117 */  {.menuItem = -MNU_PLOT_FUNC,     .numItems = sizeof(menu_PLOTFUNC      )/sizeof(int16_t), .softkeyItem = menu_PLOTFUNC       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 118 */  {.menuItem = -MNU_ALPHA,         .numItems = sizeof(menu_ALPHA         )/sizeof(int16_t), .softkeyItem = menu_ALPHA          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 119 */  {.menuItem = -MNU_BASE,          .numItems = sizeof(menu_BASE          )/sizeof(int16_t), .softkeyItem = menu_BASE           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 120 */  {.menuItem = -MNU_EE,            .numItems = sizeof(menu_EE            )/sizeof(int16_t), .softkeyItem = menu_EE             },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 121 */  {.menuItem = -MNU_TAMRCL,        .numItems = sizeof(menu_TamRcl        )/sizeof(int16_t), .softkeyItem = menu_TamRcl         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 122 */  {.menuItem = -MNU_TRG_R47,       .numItems = sizeof(menu_TRG           )/sizeof(int16_t), .softkeyItem = menu_TRG            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 123 */  {.menuItem = -MNU_PREF,          .numItems = sizeof(menu_PREF          )/sizeof(int16_t), .softkeyItem = menu_PREF           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 124 */  {.menuItem = -MNU_REGR,          .numItems = sizeof(menu_REGR          )/sizeof(int16_t), .softkeyItem = menu_REGR           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 125 */  {.menuItem = -MNU_MODEL,         .numItems = sizeof(menu_MODEL         )/sizeof(int16_t), .softkeyItem = menu_MODEL          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 126 */  {.menuItem = -MNU_MISC,          .numItems = sizeof(menu_Misc          )/sizeof(int16_t), .softkeyItem = menu_Misc           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 127 */  {.menuItem = -MNU_STDNORML,      .numItems = sizeof(menu_StdNorml      )/sizeof(int16_t), .softkeyItem = menu_StdNorml       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 128 */  {.menuItem = -MNU_TAMALPHA,      .numItems = sizeof(menu_TamAlpha      )/sizeof(int16_t), .softkeyItem = menu_TamAlpha       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 129 */  {.menuItem = -MNU_TRG_C47,       .numItems = sizeof(menu_TRG_C47       )/sizeof(int16_t), .softkeyItem = menu_TRG_C47        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 130 */  {.menuItem = -MNU_TRG_C47_MORE,  .numItems = sizeof(menu_TRG_C47_MORE  )/sizeof(int16_t), .softkeyItem = menu_TRG_C47_MORE   },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 131 */  {.menuItem = -MNU_TAMNONREG,     .numItems = sizeof(menu_TamNonReg     )/sizeof(int16_t), .softkeyItem = menu_TamNonReg      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 132 */  {.menuItem = -MNU_TAMINDIRECT,   .numItems = sizeof(menu_TamIndirect   )/sizeof(int16_t), .softkeyItem = menu_TamIndirect    },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 133 */  {.menuItem = -MNU_BLUE_C47,      .numItems = sizeof(menu_BLUE_C47      )/sizeof(int16_t), .softkeyItem = menu_BLUE_C47       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 134 */  {.menuItem = -MNU_GAP_L,         .numItems = sizeof(menu_GAP_L         )/sizeof(int16_t), .softkeyItem = menu_GAP_L          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 135 */  {.menuItem = -MNU_GAP_RX,        .numItems = sizeof(menu_GAP_RX        )/sizeof(int16_t), .softkeyItem = menu_GAP_RX         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 136 */  {.menuItem = -MNU_GAP_R,         .numItems = sizeof(menu_GAP_R         )/sizeof(int16_t), .softkeyItem = menu_GAP_R          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 137 */  {.menuItem = -MNU_PREFIX,        .numItems = sizeof(menu_PREFIX        )/sizeof(int16_t), .softkeyItem = menu_PREFIX         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 138 */  {.menuItem = -MNU_STRUCT,        .numItems = sizeof(menu_ConvStruct    )/sizeof(int16_t), .softkeyItem = menu_ConvStruct     },
/* 139 */  {.menuItem = -MNU_RESETS,        .numItems = sizeof(menu_RESETS        )/sizeof(int16_t), .softkeyItem = menu_RESETS         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 140 */  {.menuItem = -MNU_RIBBONS,       .numItems = sizeof(menu_RIBBONS       )/sizeof(int16_t), .softkeyItem = menu_RIBBONS        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 141 */  {.menuItem = -MNU_INL_TST,       .numItems = sizeof(menu_Inl_Tst       )/sizeof(int16_t), .softkeyItem = menu_Inl_Tst        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 142 */  {.menuItem = -MNU_DELETE,        .numItems = sizeof(menu_DELETE        )/sizeof(int16_t), .softkeyItem = menu_DELETE         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 143 */  {.menuItem = -MNU_YESNO,         .numItems = sizeof(menu_YESNO         )/sizeof(int16_t), .softkeyItem = menu_YESNO          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 144 */  {.menuItem = -MNU_DISTR,         .numItems = sizeof(menu_DISTR         )/sizeof(int16_t), .softkeyItem = menu_DISTR          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 145 */  {.menuItem = -MNU_FLG,           .numItems = sizeof(menu_Flg           )/sizeof(int16_t), .softkeyItem = menu_Flg            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 146 */  {.menuItem = -MNU_SHOW,          .numItems = sizeof(menu_SHOW          )/sizeof(int16_t), .softkeyItem = menu_SHOW           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 147 */  {.menuItem = -MNU_Solver_TOOL,   .numItems = sizeof(menu_Solver_TOOL   )/sizeof(int16_t), .softkeyItem = menu_Solver_TOOL    },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 148 */  {.menuItem = -MNU_Sf_TOOL,       .numItems = sizeof(menu_Sf_TOOL       )/sizeof(int16_t), .softkeyItem = menu_Sf_TOOL        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 149 */  {.menuItem = -MNU_CASHFL,        .numItems = sizeof(menu_CASHFL        )/sizeof(int16_t), .softkeyItem = menu_CASHFL         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 150 */  {.menuItem = -MNU_AMORT,         .numItems = sizeof(menu_AMORT         )/sizeof(int16_t), .softkeyItem = menu_AMORT          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 151 */  {.menuItem = -MNU_Grapher,       .numItems = sizeof(menu_Grapher       )/sizeof(int16_t), .softkeyItem = menu_Grapher        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 152 */  {.menuItem = -MNU_AUDIO,         .numItems = sizeof(menu_AUDIO         )/sizeof(int16_t), .softkeyItem = menu_AUDIO          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-06-16 jm
/* 153 */  {.menuItem = -MNU_TAMNONREGMAX,  .numItems = sizeof(menu_TamNonRegMax  )/sizeof(int16_t), .softkeyItem = menu_TamNonRegMax   },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 154 */  {.menuItem = -MNU_PFN_3,         .numItems = sizeof(menu_PFN_3         )/sizeof(int16_t), .softkeyItem = menu_PFN_3          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 155 */  {.menuItem = -MNU_TAMMENU,       .numItems = sizeof(menu_TamMenu       )/sizeof(int16_t), .softkeyItem = menu_TamMenu        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 156 */  {.menuItem = -MNU_NUMTHEORY,     .numItems = sizeof(menu_NUMTHEORY     )/sizeof(int16_t), .softkeyItem = menu_NUMTHEORY      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 157 */  {.menuItem = -MNU_PLOT_STAT,     .numItems = sizeof(menu_PLOT_STAT     )/sizeof(int16_t), .softkeyItem = menu_PLOT_STAT      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 158 */  {.menuItem = -MNU_TAMNONREGTRK,  .numItems = sizeof(menu_TamNonRegTrk  )/sizeof(int16_t), .softkeyItem = menu_TamNonRegTrk   },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 159 */  {.menuItem = -MNU_PARETO,        .numItems = sizeof(menu_Pareto        )/sizeof(int16_t), .softkeyItem = menu_Pareto         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 160 */  {.menuItem = -MNU_VECCONV,       .numItems = sizeof(menu_VECCONV       )/sizeof(int16_t), .softkeyItem = menu_VECCONV        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 161 */  {.menuItem = -MNU_BITSET,        .numItems = sizeof(menu_BITSET        )/sizeof(int16_t), .softkeyItem = menu_BITSET         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 162 */  {.menuItem = -MNU_AIMCATALOG,    .numItems = sizeof(menu_AIMCATALOG    )/sizeof(int16_t), .softkeyItem = menu_AIMCATALOG     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 163 */  {.menuItem = -MNU_EIMCATALOG,    .numItems = sizeof(menu_EIMCATALOG    )/sizeof(int16_t), .softkeyItem = menu_EIMCATALOG     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 164 */  {.menuItem = -MNU_FCNS_EIM,      .numItems = sizeof(menu_FCNS_EIM      )/sizeof(int16_t), .softkeyItem = menu_FCNS_EIM       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 165 */  {.menuItem = -MNU_XXFCNS,        .numItems = sizeof(menu_XXFCNS        )/sizeof(int16_t), .softkeyItem = menu_XXFCNS         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 166 */  {.menuItem = -MNU_MULTSTK,       .numItems = sizeof(menu_MULTSTK       )/sizeof(int16_t), .softkeyItem = menu_MULTSTK        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 167 */  {.menuItem = -MNU_TAMLBLONLY,    .numItems = sizeof(menu_TamLabelOnly  )/sizeof(int16_t), .softkeyItem = menu_TamLabelOnly   },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 168 */  {.menuItem = -MNU_TAMVARONLY,    .numItems = sizeof(menu_TamVarOnly    )/sizeof(int16_t), .softkeyItem = menu_TamVarOnly     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 169 */  {.menuItem = -MNU_UNIFORM,       .numItems = sizeof(menu_Uniform       )/sizeof(int16_t), .softkeyItem = menu_Uniform        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 170 */  {.menuItem = -MNU_DISUNIFORM,    .numItems = sizeof(menu_DisUniform    )/sizeof(int16_t), .softkeyItem = menu_DisUniform     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 171 */  {.menuItem = -MNU_DEV,           .numItems = sizeof(menu_Dev           )/sizeof(int16_t), .softkeyItem = menu_Dev            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 172 */  {.menuItem = -MNU_TAMSTO_TVM,    .numItems = sizeof(menu_TamStoTVM     )/sizeof(int16_t), .softkeyItem = menu_TamStoTVM      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 173 */  {.menuItem = -MNU_TAMRCL_TVM,    .numItems = sizeof(menu_TamRclTVM     )/sizeof(int16_t), .softkeyItem = menu_TamRclTVM      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 174 */  {.menuItem = -MNU_CONVTEMP,      .numItems = sizeof(menu_ConvTemp      )/sizeof(int16_t), .softkeyItem = menu_ConvTemp       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 175 */  {.menuItem = -MNU_PRINTER,       .numItems = sizeof(menu_Printer       )/sizeof(int16_t), .softkeyItem = menu_Printer        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 176 */  {.menuItem = -MNU_VECT,          .numItems = sizeof(menu_VECT          )/sizeof(int16_t), .softkeyItem = menu_VECT           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 177 */  {.menuItem = -MNU_TAMNORM,       .numItems = sizeof(menu_TamNorm       )/sizeof(int16_t), .softkeyItem = menu_TamNorm        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 178 */  {.menuItem = -MNU_BASE2,         .numItems = sizeof(menu_Base2         )/sizeof(int16_t), .softkeyItem = menu_Base2          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 179 */  {.menuItem = -MNU_42,            .numItems = sizeof(menu_42            )/sizeof(int16_t), .softkeyItem = menu_42             },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 180 */  {.menuItem = -MNU_CONV_SECTION,  .numItems = sizeof(menu_ConvSection   )/sizeof(int16_t), .softkeyItem = menu_ConvSection    },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 181 */  {.menuItem = -MNU_CONV_MATERL,   .numItems = sizeof(menu_ConvMaterial  )/sizeof(int16_t), .softkeyItem = menu_ConvMaterial   },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 182 */  {.menuItem = -MNU_CONV_F_LOAD,   .numItems = sizeof(menu_CONV_FLoad    )/sizeof(int16_t), .softkeyItem = menu_CONV_FLoad     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 183 */  {.menuItem = -MNU_CONV_M_LOAD,   .numItems = sizeof(menu_CONV_MLoad    )/sizeof(int16_t), .softkeyItem = menu_CONV_MLoad     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 184 */  {.menuItem = -MNU_CONV_P_LOAD,   .numItems = sizeof(menu_CONV_PLoad    )/sizeof(int16_t), .softkeyItem = menu_CONV_PLoad     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 185 */  {.menuItem = -MNU_TAMLOCALLABEL, .numItems = sizeof(menu_TamLocalLabel )/sizeof(int16_t), .softkeyItem = menu_TamLocalLabel  },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 186 */  {.menuItem = -MNU_POLY,          .numItems = sizeof(menu_POLY          )/sizeof(int16_t), .softkeyItem = menu_POLY           },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 187 */  {.menuItem = -MNU_MENU,          .numItems = sizeof(menu_MENUS         )/sizeof(int16_t), .softkeyItem = menu_MENUS          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 188 */  {.menuItem = -MNU_MENUS,         .numItems = sizeof(menu_MENUS         )/sizeof(int16_t), .softkeyItem = menu_MENUS          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 189 */  {.menuItem = -MNU_STRUCTPGM,     .numItems = sizeof(menu_STRUCTPGM     )/sizeof(int16_t), .softkeyItem = menu_STRUCTPGM      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm

/* 216 */  {.menuItem = -MNU_RMODE,         .numItems = sizeof(menu_RMODE         )/sizeof(int16_t), .softkeyItem = menu_RMODE          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 218 */  {.menuItem = -MNU_DRM,           .numItems = sizeof(menu_DRM           )/sizeof(int16_t), .softkeyItem = menu_DRM            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 219 */  {.menuItem = -MNU_RNDMODES,      .numItems = sizeof(menu_RNDMODES      )/sizeof(int16_t), .softkeyItem = menu_RNDMODES       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
/* 220 */  {.menuItem = -MNU_EEXPFX,        .numItems = sizeof(menu_EEXPFX        )/sizeof(int16_t), .softkeyItem = menu_EEXPFX         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
#if defined(OPTION_DRG_CFG)
/* 221 */  {.menuItem = -MNU_DRG,           .numItems = sizeof(menu_DRG           )/sizeof(int16_t), .softkeyItem = menu_DRG            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
#endif // OPTION_DRG_CFG
#if defined(OPTION_SERCON)
/* 222 */  {.menuItem = -MNU_USB,           .numItems = sizeof(menu_USB           )/sizeof(int16_t), .softkeyItem = menu_USB            },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references.
#endif // OPTION_SERCON

#if defined(OPTION_XFN_1000) || defined(OPTION_FIN12C)
/* 223 */  {.menuItem = -MNU_KEYSETS,       .numItems = sizeof(menu_KEYSETS       )/sizeof(int16_t), .softkeyItem = menu_KEYSETS        },       // KEYSETS submenu, added at the end per the Wiki-reference numbering rule
#endif // OPTION_XFN_1000 || OPTION_FIN12C
/* 223 */  {.menuItem = -MNU_UNITS,         .numItems = sizeof(menu_UNITS         )/sizeof(int16_t), .softkeyItem = menu_UNITS          },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 224 */  {.menuItem = -MNU_U_LENGTH,      .numItems = sizeof(menu_U_LENGTH      )/sizeof(int16_t), .softkeyItem = menu_U_LENGTH       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 225 */  {.menuItem = -MNU_U_AREA,     .numItems = sizeof(menu_U_AREA     )/sizeof(int16_t), .softkeyItem = menu_U_AREA      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 226 */  {.menuItem = -MNU_U_MASS,        .numItems = sizeof(menu_U_MASS        )/sizeof(int16_t), .softkeyItem = menu_U_MASS         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 227 */  {.menuItem = -MNU_U_TIME,    .numItems = sizeof(menu_U_TIME    )/sizeof(int16_t), .softkeyItem = menu_U_TIME     },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 228 */  {.menuItem = -MNU_U_PRESSURE,  .numItems = sizeof(menu_U_PRESSURE  )/sizeof(int16_t), .softkeyItem = menu_U_PRESSURE   },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 229 */  {.menuItem = -MNU_U_ENERGY, .numItems = sizeof(menu_U_ENERGY )/sizeof(int16_t), .softkeyItem = menu_U_ENERGY  },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 230 */  {.menuItem = -MNU_U_SPEED,       .numItems = sizeof(menu_U_SPEED       )/sizeof(int16_t), .softkeyItem = menu_U_SPEED        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 231 */  {.menuItem = -MNU_U_STRUCT, .numItems = sizeof(menu_U_STRUCT )/sizeof(int16_t), .softkeyItem = menu_U_STRUCT  },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 232 */  {.menuItem = -MNU_U_ELEC,        .numItems = sizeof(menu_U_ELEC        )/sizeof(int16_t), .softkeyItem = menu_U_ELEC         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 233 */  {.menuItem = -MNU_U_PREFIX,      .numItems = sizeof(menu_U_PREFIX      )/sizeof(int16_t), .softkeyItem = menu_U_PREFIX       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 234 */  {.menuItem = -MNU_U_VOLUME,      .numItems = sizeof(menu_U_VOLUME      )/sizeof(int16_t), .softkeyItem = menu_U_VOLUME       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 235 */  {.menuItem = -MNU_U_TEMPERATURE, .numItems = sizeof(menu_U_TEMPERATURE )/sizeof(int16_t), .softkeyItem = menu_U_TEMPERATURE  },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 236 */  {.menuItem = -MNU_U_FORCE,       .numItems = sizeof(menu_U_FORCE       )/sizeof(int16_t), .softkeyItem = menu_U_FORCE        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 237 */  {.menuItem = -MNU_U_POWER,       .numItems = sizeof(menu_U_POWER       )/sizeof(int16_t), .softkeyItem = menu_U_POWER        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 238 */  {.menuItem = -MNU_U_ANGLE,       .numItems = sizeof(menu_U_ANGLE       )/sizeof(int16_t), .softkeyItem = menu_U_ANGLE        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 239 */  {.menuItem = -MNU_U_LIGHT,       .numItems = sizeof(menu_U_LIGHT       )/sizeof(int16_t), .softkeyItem = menu_U_LIGHT        },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 240 */  {.menuItem = -MNU_U_RADIATION,   .numItems = sizeof(menu_U_RADIATION   )/sizeof(int16_t), .softkeyItem = menu_U_RADIATION    },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 241 */  {.menuItem = -MNU_U_VISCOSITY,   .numItems = sizeof(menu_U_VISCOSITY   )/sizeof(int16_t), .softkeyItem = menu_U_VISCOSITY    },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 242 */  {.menuItem = -MNU_U_FCNS,        .numItems = sizeof(menu_U_FCNS        )/sizeof(int16_t), .softkeyItem = menu_U_FCNS         },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 243 */  {.menuItem = -MNU_NIM_UNITS,     .numItems = sizeof(menu_NimUnits      )/sizeof(int16_t), .softkeyItem = menu_NimUnits       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 244 */  {.menuItem = -MNU_CONVTIME,      .numItems = sizeof(menu_ConvTime      )/sizeof(int16_t), .softkeyItem = menu_ConvTime       },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 245 */  {.menuItem = -MNU_CONVFORCE,     .numItems = sizeof(menu_ConvForce     )/sizeof(int16_t), .softkeyItem = menu_ConvForce      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 246 */  {.menuItem = -MNU_CONVPRESS,     .numItems = sizeof(menu_ConvPress     )/sizeof(int16_t), .softkeyItem = menu_ConvPress      },       // NOTE !! do not add menus here, add them at the end. The menu numbers are fixed for the Wiki references. 2024-02-21 jm
/* 189 */  {.menuItem =  0,                 .numItems = 0,                                           .softkeyItem = NULL                }

};


dynamicSoftmenu_t dynamicSoftmenu[NUMBER_OF_DYNAMIC_SOFTMENUS] = {
/*   0 */  {.menuItem = -MNU_MyMenu,  .numItems = 0, .menuContent = NULL},
/*   1 */  {.menuItem = -MNU_MyAlpha, .numItems = 0, .menuContent = NULL},
/*   2 */  {.menuItem = -MNU_PROGS,   .numItems = 0, .menuContent = NULL},
/*   3 */  {.menuItem = -MNU_VAR,     .numItems = 0, .menuContent = NULL},
/*   4 */  {.menuItem = -MNU_PROG,    .numItems = 0, .menuContent = NULL},
/*   5 */  {.menuItem = -MNU_MATRS,   .numItems = 0, .menuContent = NULL},
/*   6 */  {.menuItem = -MNU_STRINGS, .numItems = 0, .menuContent = NULL},
/*   7 */  {.menuItem = -MNU_DATES,   .numItems = 0, .menuContent = NULL},
/*   8 */  {.menuItem = -MNU_TIMES,   .numItems = 0, .menuContent = NULL},
/*   9 */  {.menuItem = -MNU_ANGLES,  .numItems = 0, .menuContent = NULL},
/*  10 */  {.menuItem = -MNU_SINTS,   .numItems = 0, .menuContent = NULL},
/*  11 */  {.menuItem = -MNU_LINTS,   .numItems = 0, .menuContent = NULL},
/*  12 */  {.menuItem = -MNU_REALS,   .numItems = 0, .menuContent = NULL},
/*  13 */  {.menuItem = -MNU_CPXS,    .numItems = 0, .menuContent = NULL},
/*  14 */  {.menuItem = -MNU_NUMBRS,  .numItems = 0, .menuContent = NULL},
/*  15 */  {.menuItem = -MNU_CONFIGS, .numItems = 0, .menuContent = NULL},
/*  16 */  {.menuItem = -MNU_ALLVARS, .numItems = 0, .menuContent = NULL},
/*  17 */  {.menuItem = -MNU_MVAR,    .numItems = 0, .menuContent = NULL},
/*  18 */  {.menuItem = -MNU_USRMENUS,.numItems = 0, .menuContent = NULL},
/*  19 */  {.menuItem = -MNU_DYNAMIC, .numItems = 0, .menuContent = NULL},
/*  20 */  {.menuItem = -ITM_MENU,    .numItems = 0, .menuContent = NULL},
/*  20 */  {.menuItem = -MNU_USRMENU, .numItems = 0, .menuContent = NULL},
};


uint8_t *getNthString(uint8_t *ptr, int16_t n) { // Starting with string 0 (the 1st string is returned for n=0)
  while(n) {
    ptr += stringByteLength((char *)ptr) + 1;
    n--;
  }

  return ptr;
}



void fnDynamicMenu(uint16_t unusedButMandatoryParameter) {
  #if defined(PC_BUILD)
    printf("fnDynamicMenu:\n       softmenuId = %d\n  dynamicMenuItem = %d\n", softmenuStack[0].softmenuId, dynamicMenuItem);
  #endif //PC_BUILD
}



static void changeToHOME (void);
static void changeToPFN  (void);
static void initVariableSoftmenu(int16_t menu);


// Softmenus that reopen on the page last shown, regarless FLAG_MNUp1. cfg and state files write retainedPageFirstItem[]. A new softmenu is added at the end.
TO_QSPI const int16_t retainedPageMenu[NUMBER_OF_RETAINED_PAGE_MENUS] = { -MNU_TVM, -MNU_UNITCONV };

static int16_t *retainedPageSlot(int16_t menuItem) {
  for(size_t i=0; i<sizeof(retainedPageMenu)/sizeof(int16_t); i++) {
    if(retainedPageMenu[i] == menuItem) {
      return retainedPageFirstItem + i;
    }
  }
  return NULL;
}



void fnOpenMenu(uint16_t menu) {
  int16_t i, numItems;
  i=0;
  while(softmenu[i].menuItem != 0) {
    if(softmenu[i].menuItem == -menu) {
      if(i < NUMBER_OF_DYNAMIC_SOFTMENUS) {
        initVariableSoftmenu(i);
        numItems = dynamicSoftmenu[i].numItems;
      }
      else {
        numItems = softmenu[i].numItems;
      }
      break;
    }
    i++;
  }

  if(softmenu[i].menuItem == 0) {                                              // Should never happen as menu is checked before the call fnOpenMenu
    displayCalcErrorMessage(ERROR_UNDEF_MENU, ERR_REGISTER_LINE);  // No check for FLAG_IGN1ER to ensure this error case is reported if it happens anyway
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "menu '%d' is not a valid menu item", menu);
      moreInfoOnError("In function fnOpenMenu:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    menuPageNumber = 1;                                            // Restore default menu page number
    return;
  }

  if((menuPageNumber > 0) && (menuPageNumber <= 9) && (((numItems > 18 * (menuPageNumber-1))) || ((numItems == 0) && (menuPageNumber == 1)))) {    // Check if menuPageNumber is within the menu
    if(menu == MNU_DYNAMIC) {
      for(i=0; i<numberOfUserMenus; i++) {
        if(compareString(tmpString, userMenus[i].menuName, CMP_NAME) == 0) {
          currentUserMenu = i;
          break;
        }
      }
    }
    enterAsmModeIfMenuIsACatalog(-menu, false);                             // Set catalog
    if(menu == MNU_CONVCHEF || menu == MNU_CONVV) {
      lastCatalogPosition[catalog] = getSystemFlag(FLAG_US) ? 18 : 0;
    }
    else {
      lastCatalogPosition[catalog] = 18 * (menuPageNumber-1);          // To open the menu at the right page
    }
    int16_t *retainedPage = retainedPageSlot(-menu);
    if(retainedPage != NULL) {
      *retainedPage = lastCatalogPosition[catalog];                    // MENU sets the page a retained-page softmenu reopens on
    }
    showSoftmenu(-menu);
    lastCatalogPosition[CATALOG_NONE] = 0;                           // Return to default page for non catalog menus
  }
  else {
    if(getSystemFlag(FLAG_IGN1ER)) {
      clearSystemFlag(FLAG_IGN1ER);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "Page Number %" PRIu16 " is not a valid page for the menu %" PRIu16 "", menuPageNumber, menu);
        moreInfoOnError("In function fnOpenMenu:", errorMessage, "ignored since IGN1ER system flag was set", NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
    else {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "Page Number %" PRIu16 " is not a valid page for the menu %" PRIu16 "", menuPageNumber, menu);
        moreInfoOnError("In function fnOpenMenu:", errorMessage, NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    }
  }
  menuPageNumber = 1;                                                // Restore default menu page number
}

void _stripMenuName(char *buffer, char *name) {
  int16_t i = 0;

  menuPageNumber = 1;                              // Default menu page number is 1

  while(buffer[i] !=0) {
    if((buffer[i] == (char)(STD_CR[0])) && (buffer[i+1] == (char)(STD_CR[1]))) {
      if((buffer[i+3] == 0) && (buffer[i+2] > STD_0[0]) && (buffer[i+2] <= STD_9[0])) {
        name[i] = 0;
        menuPageNumber = buffer[i+2] - STD_0[0];   // Get menu page number from the menu name string if it's there
      }
      else {
        menuPageNumber = 0;                        // If not a 1-9 single digit, menuPageNumber is invalid
      }
      break;
    }
    else {
      name[i] = buffer[i];
      i++;
    }
  }
  name[i] = 0;
}


int16_t findMenu(char *buffer) {
  int16_t menu_id = INVALID_MENU;
  char name[16];
  int16_t i, menuItem;
  bool found = false;

  _stripMenuName(buffer, name);

  i = 0;
  menuItem = MNU_MyMenu;

  while(menuItem != 0) {      // Search in predefined menus
    if((indexOfItems[menuItem].status & CAT_STATUS) == CAT_MENU) {
      if(compareString(name, indexOfItems[menuItem].itemCatalogName, CMP_CLEANED_STRING_ONLY) == 0) {
        found = true;
        menu_id = menuItem;
        break;
      }
    }
    i++;
    menuItem = -softmenu[i].menuItem;
  }

  if(!found) {                // If not found in predefined menus, search in user menus
    for(i=0; i<numberOfUserMenus; i++) {
      if(compareString(name, userMenus[i].menuName, CMP_NAME) == 0) {
        int16_t len = stringByteLength(name)+1;
        found = true;
        menu_id = MNU_DYNAMIC;
        xcopy(tmpString, name, len);
        break;
      }
    }
  }

  if(!found) {                // If still not found search in predefined hidden menus. Placed after the user menus, so that a user menu DEV will override a hidden menu.
    i = 0;
    menuItem = MNU_MyMenu;
    while(menuItem != 0) {      // Search in predefined menus for hidden menus
      if((indexOfItems[menuItem].status & CAT_STATUS) == CAT_MNUH) {
        if(compareString(name, indexOfItems[menuItem].itemCatalogName, CMP_CLEANED_STRING_ONLY) == 0) {
          found = true;
          menu_id = menuItem;
          break;
        }
      }
      i++;
      menuItem = -softmenu[i].menuItem;
    }
  }


  if(menu_id == INVALID_MENU) {
    menuPageNumber = 1;       // Restore default menu page number
  }
  return menu_id;
}

void _add_digitglyph(char* tmp, int16_t xx) {
  tmp[0] = 0;

  stringCopy(tmp, STD_0);
  if(xx >= 1 && xx <= 9) {
    tmp[0] += xx;
  }
}

void fnGetMenu(uint16_t funusedButMandatoryParameter) {
  int16_t lenInBytes;
  int16_t menuItem   = -softmenu[softmenuStack[0].softmenuId].menuItem;
  int16_t userMenuId = softmenuStack[0].userMenuId;
  char    menuName[12];
  int16_t firstItem;

  liftStack();
  setSystemFlag(FLAG_ASLIFT);

  if(menuItem != MNU_DYNAMIC) {
    lenInBytes = stringByteLength(indexOfItems[menuItem].itemCatalogName) + 1;
    xcopy(menuName, indexOfItems[menuItem].itemCatalogName, lenInBytes);
    firstItem = softmenuStack[0].firstItem;
    if(firstItem >= 18) {
      char tmp[16];
      lenInBytes--;
      menuName[lenInBytes++] = (uint8_t)(STD_CR[0]);
      menuName[lenInBytes++] = (uint8_t)(STD_CR[1]);
      menuName[lenInBytes] = 0;
      _add_digitglyph(tmp, (firstItem / 18)+1);
      stringCopy(menuName + stringByteLength(menuName), tmp);
      //_add_digitglyph(tmp, firstItem % 10);
      //stringCopy(menuName + stringByteLength(menuName), tmp);
      lenInBytes = stringByteLength(menuName) + 1;
    }
    reallocateRegister(REGISTER_X, dtString, TO_BLOCKS(lenInBytes), amNone);
    if(lastErrorCode == ERROR_RAM_FULL) {
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      fnUndo(NOPARAM);
      return;
    }
    xcopy(REGISTER_STRING_DATA(REGISTER_X), menuName, lenInBytes);
    //xcopy(REGISTER_STRING_DATA(REGISTER_X), indexOfItems[menuItem].itemCatalogName, lenInBytes);
  }
  else {
    lenInBytes = stringByteLength(userMenus[userMenuId].menuName) + 1;

    reallocateRegister(REGISTER_X, dtString, TO_BLOCKS(lenInBytes), amNone);
    if(lastErrorCode == ERROR_RAM_FULL) {
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      fnUndo(NOPARAM);
      return;
    }
    xcopy(REGISTER_STRING_DATA(REGISTER_X), userMenus[userMenuId].menuName, lenInBytes);
  }
}


  static int sortMenu(void const *a, void const *b) {
    return compareString(a, b, CMP_EXTENSIVE);
  }



  static bool_t _filterDataType(calcRegister_t regist, dataType_t typeFilter, bool_t isAngular) {
    dataType_t dt = getRegisterDataType(regist);
    if(dt != dtReal34 && dt == typeFilter) {
      return true;
    }
    if(typeFilter == dtReal34Matrix && dt == dtComplex34Matrix) {
      return true;
    }
    if(typeFilter == dtReal34 && dt == dtReal34) {
      if(isAngular) {
        return getRegisterAngularMode(regist) != amNone;
      }
      if(!isAngular) {
        return getRegisterAngularMode(regist) == amNone;
      }
    }
    if(typeFilter == dtNumbers && (dt == dtLongInteger || dt == dtReal34 || dt == dtComplex34)) {
      return true;
    }
    #if defined(OPTION_UNIT_ALGEBRA)
    if(dt == dtUnitReal34 && ((typeFilter == dtReal34 && !isAngular) || typeFilter == dtNumbers)) {  // a unit value files with the plain reals
      return true;
    }
    #endif // OPTION_UNIT_ALGEBRA
    return false;
  }



  static void _dynmenuConstructVars(int16_t menu, bool_t applyFilter, dataType_t typeFilter, bool_t isAngular) {
    uint16_t numberOfBytes, numberOfVars;
    uint8_t *ptr;
    numberOfBytes = 1;
    numberOfVars = 0;
    memset(tmpString, 0, TMP_STR_LENGTH);
    for(int i=0; i<numberOfNamedVariables && numberOfVars<MAX_DYNMENU_SLOTS; i++) {
      calcRegister_t regist = i+FIRST_NAMED_VARIABLE;
      if(!applyFilter || _filterDataType(regist, typeFilter, isAngular)) {
        xcopy(tmpString + 15 * numberOfVars, allNamedVariables[i].variableName + 1, allNamedVariables[i].variableName[0]);
        if((softmenu[softmenuStack[2].softmenuId].menuItem == -ITM_DELITM) &&       // Don't include "STATS", "HISTO", "Mat_A", "Mat_B" and "Mat_X" for DELITM
           ((compareString(tmpString + 15 * numberOfVars, "STATS", CMP_NAME) == 0) || (compareString(tmpString + 15 * numberOfVars, "HISTO", CMP_NAME) == 0) ||
            (compareString(tmpString + 15 * numberOfVars, "Mat_A", CMP_NAME) == 0) || (compareString(tmpString + 15 * numberOfVars, "Mat_B", CMP_NAME) == 0) ||
            (compareString(tmpString + 15 * numberOfVars, "Mat_X", CMP_NAME) == 0))) {
          memset(tmpString + 15 * numberOfVars, 0, 15);
        }
        else {
          numberOfVars++;
          numberOfBytes += 1 + allNamedVariables[i].variableName[0];
        }
      }
    }
    if(softmenu[softmenuStack[2].softmenuId].menuItem != -ITM_DELITM) {            // Don't include reserved variables for DELITM
      for(int i=FIRST_NAMED_RESERVED_VARIABLE-FIRST_RESERVED_VARIABLE; i<NUMBER_OF_RESERVED_VARIABLES && numberOfVars<MAX_DYNMENU_SLOTS; i++) {
        calcRegister_t regist = i+FIRST_RESERVED_VARIABLE;
        if(allReservedVariables[i].header.notUsed) {
          continue;
        }
        if((!applyFilter || _filterDataType(regist, typeFilter, isAngular))) {
          xcopy(tmpString + 15 * numberOfVars, allReservedVariables[i].reservedVariableName + 1, allReservedVariables[i].reservedVariableName[0]);
          numberOfVars++;
          numberOfBytes += 1 + allReservedVariables[i].reservedVariableName[0];
        }
      }
    }

    if(numberOfVars != 0) {
      qsort(tmpString, numberOfVars, 15, sortMenu);
    }

    ptr = malloc(numberOfBytes);
    dynamicSoftmenu[menu].menuContent = ptr;
    for(int i=0; i<numberOfVars; i++) {
      int16_t len = stringByteLength(tmpString + 15*i) + 1;
      xcopy(ptr, tmpString + 15*i, len);
      ptr += len;
    }

    dynamicSoftmenu[menu].numItems = numberOfVars;
  }



static void _dynmenuConstructMVarsFromPgm(uint16_t label, uint16_t *numberOfBytes, uint16_t *numberOfVars) {
    uint8_t *step;
    if(label >= numberOfLabels) {                              // no PGMSLV parks currentSolverProgram at 0xffff, and a deleted program leaves currentMvarLabel stale
      return;
    }
    step = labelList[label].instructionPointer;
    while(*numberOfVars < MAX_MVAR_DECLARATIONS) {
      // Skip any user REM to not stop the MVAR count. REM before an MVAR is transparent. Otherwise REM and all others still quite the MVAR count. Also before an .END.
      while(checkOpCodeOfStep(step, ITM_REM)) {
        step = findNextStep(step);
      }
      if(!(checkOpCodeOfStep(step, ITM_MVAR) && *(step + 2) == STRING_LABEL_VARIABLE)) {
        break;
      }
      uint8_t varNameLen = boundProgramNameLength(step + 4, *(step + 3));
      xcopy(tmpString + *numberOfBytes, step + 4, varNameLen);
      (void)findOrAllocateNamedVariable(tmpString + *numberOfBytes);
      *numberOfBytes += varNameLen + 1;
      (*numberOfVars)++;
      step = findNextStep(step);
    }
  }



  static void _dynmenuConstructMVars(int16_t menu) {
    uint16_t numberOfBytes = 0;
    uint16_t numberOfVars = 0;
    memset(tmpString, 0, TMP_STR_LENGTH);

    if(currentMvarLabel != INVALID_VARIABLE) {
      _dynmenuConstructMVarsFromPgm(currentMvarLabel - FIRST_LABEL, &numberOfBytes, &numberOfVars);
    }
    else if(currentSolverStatus & SOLVER_STATUS_USES_FORMULA) {
      char *bufPtr = tmpString;
      uint8_t errorCode = lastErrorCode;
      lastErrorCode = ERROR_NONE;
      parseEquation(currentFormula, EQUATION_PARSER_MVAR, tmpString + TMP_STR_LENGTH - AIM_BUFFER_LENGTH, tmpString);
      while(*bufPtr != 0 || numberOfVars < 6) {
        numberOfVars += 1;
        numberOfBytes += stringByteLength(bufPtr) + 1;
        bufPtr += stringByteLength(bufPtr) + 1;
      }
      lastErrorCode = errorCode;
    }
    else {
      _dynmenuConstructMVarsFromPgm(currentSolverProgram, &numberOfBytes, &numberOfVars);
    }

    dynamicSoftmenu[menu].menuContent = malloc(numberOfBytes + 1);          // +1 for the terminator showSoftmenu writes after the last name; avoids malloc(0)
    xcopy(dynamicSoftmenu[menu].menuContent, tmpString, numberOfBytes);
    dynamicSoftmenu[menu].menuContent[numberOfBytes] = 0;
    dynamicSoftmenu[menu].numItems = numberOfVars;
  }


  static inline const char * _dynmenuLbl(userMenuItem_t *menuData) {
    const char* lbl;
    int16_t itemId = menuData->item;
    if(menuData->argumentName[0] != 0) {
      lbl = menuData->argumentName;
    }
    else if(itemId == ITM_NULL) { //do not include clearing NOP
      lbl = "";
    }
    else {
      const item_t *item = &indexOfItems[abs(itemId)];
      if(item->itemCatalogName[0] == 0 || (itemId == ITM_op_j || itemId == ITM_op_j_pol || itemId == ITM_op_a || itemId == ITM_op_a2)) {
        lbl = item->itemSoftmenuName;
      }
      else {
        lbl = item->itemCatalogName;
      }
    }
    return lbl;
  }


  static void _dynmenuConstructUser(int16_t menu) {
    userMenuItem_t *menuData = (dynamicSoftmenu[menu].menuItem == -MNU_DYNAMIC) ? userMenus[currentUserMenu].menuItem : (dynamicSoftmenu[menu].menuItem == -MNU_MyAlpha) ? userAlphaItems : userMenuItems;
    int16_t i, numberOfBytes = 1;
    uint8_t *ptr;

    for(i = 0; i < 18; i++) {
      const char* lbl = _dynmenuLbl(&menuData[i]);
      numberOfBytes += stringByteLength(lbl) + 1;
    }
    ptr = malloc(numberOfBytes);
    dynamicSoftmenu[menu].menuContent = ptr;
    for(i = 0; i < 18; i++) {
      const char *lbl = _dynmenuLbl(&menuData[i]);
      int16_t len = stringByteLength(lbl) + 1;
      xcopy(ptr, lbl, len);
      ptr += len;
    }
    dynamicSoftmenu[menu].numItems = (numberOfBytes <= 19) ? 0 : 18;
  }

  static int16_t _removeDuplicateLabels(int16_t n) {
    if (n == 0) return 0;

    int16_t j = 0;
    for (int16_t i = 1; i < n; i++) {
      if(strcmp(tmpString + 15 * i, tmpString + 15 * j) != 0) {
        xcopy(tmpString + 15 * ++j, tmpString + 15 * i, 15);
      }
    }
    return j + 1;
  }

  static void initVariableSoftmenu(int16_t menu) {
    int16_t i, numberOfBytes, numberOfGlobalLabels;
    uint8_t *ptr;
    free(dynamicSoftmenu[menu].menuContent);

    switch(-dynamicSoftmenu[menu].menuItem) {
      case MNU_MyAlpha: {
        _dynmenuConstructUser(menu);
                        break;
      }

      case MNU_MyMenu: {
        _dynmenuConstructUser(menu);
        break;
      }

      case MNU_VAR: {
        _dynmenuConstructVars(menu, false, 0, false);
        break;
      }

      case MNU_PROG:
      case MNU_PROGS: {
        numberOfBytes = 1;
        numberOfGlobalLabels = 0;
        memset(tmpString, 0, TMP_STR_LENGTH);
        for(i=0; i<numberOfLabels && numberOfGlobalLabels<MAX_DYNMENU_SLOTS; i++) {
          if((!tam.colon && (labelList[i].step > 0)) || (tam.colon && labelList[i].program == currentProgramNumber && (*(labelList[i].labelPointer-1) == LOCAL_LABEL_VARIABLE))) { // Global label or local named label
           uint8_t lblNameLen = labelList[i].labelPointer[0];
            if(lblNameLen > 14) { // this menu lays each name out in a fixed 15-byte slot
              lblNameLen = 14;
            }
            xcopy(tmpString + 15 * numberOfGlobalLabels, labelList[i].labelPointer + 1, lblNameLen);
            numberOfGlobalLabels++;
            numberOfBytes += 1 + lblNameLen;
          }
        }

        if(numberOfGlobalLabels != 0) {
          qsort(tmpString, numberOfGlobalLabels, 15, sortMenu);
          if (tam.colon) {  // Don't show duplicates for local named labels which use the scan forward search method
            numberOfGlobalLabels = _removeDuplicateLabels(numberOfGlobalLabels);
          }
        }

        ptr = malloc(numberOfBytes);
        dynamicSoftmenu[menu].menuContent = ptr;
        for(i=0; i<numberOfGlobalLabels; i++) {
          int16_t len = stringByteLength(tmpString + 15*i) + 1;
          xcopy(ptr, tmpString + 15*i, len);
          ptr += len;
        }

        dynamicSoftmenu[menu].numItems = numberOfGlobalLabels;
        break;
      }

      case MNU_MATRS: {
        _dynmenuConstructVars(menu, true, dtReal34Matrix, false);
        break;
      }

      case MNU_STRINGS: {
        _dynmenuConstructVars(menu, true, dtString, false);
        break;
      }

      case MNU_DATES: {
        _dynmenuConstructVars(menu, true, dtDate, false);
        break;
      }

      case MNU_TIMES: {
        _dynmenuConstructVars(menu, true, dtTime, false);
        break;
      }

      case MNU_ANGLES: {
        _dynmenuConstructVars(menu, true, dtReal34, true);
        break;
      }

      case MNU_SINTS: {
        _dynmenuConstructVars(menu, true, dtShortInteger, false);
        break;
      }

      case MNU_LINTS: {
        _dynmenuConstructVars(menu, true, dtLongInteger, false);
        break;
      }

      case MNU_REALS: {
        _dynmenuConstructVars(menu, true, dtReal34, false);
        break;
      }

      case MNU_CPXS: {
        _dynmenuConstructVars(menu, true, dtComplex34, false);
        break;
      }

      case MNU_NUMBRS: {
        _dynmenuConstructVars(menu, true, dtNumbers, false);
        break;
      }

      case MNU_CONFIGS: {
        _dynmenuConstructVars(menu, true, dtConfig, false);
        break;
      }

      case MNU_ALLVARS: {
        _dynmenuConstructVars(menu, false, 0, false);
        break;
      }

      case MNU_MVAR: {
        _dynmenuConstructMVars(menu);
        break;
      }

      case MNU_USRMENU:
      case MNU_USRMENUS: {
        numberOfBytes = 1;
        numberOfGlobalLabels = 0;
        memset(tmpString, 0, TMP_STR_LENGTH);
        for(i=0; i<numberOfUserMenus && numberOfGlobalLabels<MAX_DYNMENU_SLOTS; i++) {       // The user's own menus take slots first, so a full buffer costs a predefined name the catalog still reaches
          int16_t len = stringByteLength(userMenus[i].menuName);
          if((softmenu[softmenuStack[1].softmenuId].menuItem != -ITM_DELITM) ||              // Don't show HOME & P.FN in the menus to delete
             ((compareString("HOME", userMenus[i].menuName, CMP_NAME) != 0) && (compareString("P.FN", userMenus[i].menuName, CMP_NAME) != 0))) {
            xcopy(tmpString + 15 * numberOfGlobalLabels, userMenus[i].menuName, len);
            numberOfGlobalLabels++;
            numberOfBytes += 1 + len;
          }
        }

        if(numberOfGlobalLabels != 0) {
          qsort(tmpString, numberOfGlobalLabels, 15, sortMenu);
        }

        ptr = malloc(numberOfBytes);
        dynamicSoftmenu[menu].menuContent = ptr;
        for(i=0; i<numberOfGlobalLabels; i++) {
          int16_t len = stringByteLength(tmpString + 15*i) + 1;
          xcopy(ptr, tmpString + 15*i, len);
          ptr += len;
        }

        dynamicSoftmenu[menu].numItems = numberOfGlobalLabels;
        break;
      }

      case MNU_DYNAMIC: {
        _dynmenuConstructUser(menu);
        break;
      }

      case ITM_MENU: {
        numberOfBytes = 0;
        numberOfGlobalLabels = 0;
        memset(tmpString, 0, TMP_STR_LENGTH);
        for(i=0; i<18; i++) {
          xcopy(tmpString + numberOfBytes, programmableMenu.itemName[i], stringByteLength(programmableMenu.itemName[i]) + 1);
          numberOfBytes += stringByteLength(programmableMenu.itemName[i]) + 1;
        }

        ptr = malloc(numberOfBytes);
        dynamicSoftmenu[menu].menuContent = ptr;
        xcopy(ptr, tmpString, numberOfBytes);

        dynamicSoftmenu[menu].numItems = 18;
        break;
      }

      default: {
        sprintf(errorMessage, "In function initVariableSoftmenu: unexpected variable softmenu %" PRId16 "!", (int16_t)(-dynamicSoftmenu[menu].menuItem));
        displayBugScreen(errorMessage);
      }
    }
  }


static void showKey2(const char *label0, const char *label1, int16_t x1, int16_t x2, int16_t y1, int16_t y2, videoMode_t videoMode, int8_t showCb, int16_t showValue, const char *showText, bool_t doubleMidLine);
static uint32_t trimSoftKeyName(uint16_t lim, char *l, int mode, int comp, bool_t withLeadingEmptyRows, bool_t withEndingEmptyRows);
char label0[30];
int16_t xx1;

int8_t maxfLines = 0;
int8_t maxgLines = 0;

bool_t maxfgLines(int16_t y) {
  if(((maxfLines & 1) == 1) && ((maxgLines & 1) == 1)) {
    return (2 == y) || (1 == y);  //if any bit set in the f and g-line, allow fgline on f and g
  }
  else if(((maxfLines & 1) == 1) && ((maxgLines & 1) == 0)) {
    return (1 == y);              //if any bit set in the f-line, allow fgline on f
  }
  else {
    return false;
  }
}


  /********************************************//**
   * \brief Displays one softkey: helpers
   ***********************************************/
  static bool_t initSoftkeyCoordinates(const char *label, int16_t xSoftkey, int16_t ySoftKey, int16_t *x1, int16_t *x2, int16_t *y1, int16_t *y2) {
    if(label[0] !=0 ) {
      if(ySoftKey==1) {
        maxfLines |= 1; //set bit 0 for any non-blank softkey in f
      }
      if(ySoftKey == 2) {
        maxgLines |= 1; //set bit 0 for any non-blank softkey in g
        maxfLines |= 1; //set bit 0 for any non-blank softkey in g (add f, for a g softkey otherwise g
      }
    }
    if(GRAPHMODE && xSoftkey >= 2) {           //prevent softkeys columns 3-6 from displaying over the graph
      return false;
    }
    if(0 <= xSoftkey && xSoftkey <= 5) {
      *x1 = KEY_X[xSoftkey];
      *x2 = KEY_X[xSoftkey+1];
    }
    else {
      sprintf(errorMessage, "In function initSoftkeyCoordinates: xSoftkey=%" PRId16 " must be from 0 to 5" , xSoftkey);
      displayBugScreen(errorMessage);
      return false;
    }
    if(0 <= ySoftKey && ySoftKey <= 2) {
      *y1 = 217 - SOFTMENU_HEIGHT * ySoftKey;
      *y2 = *y1 + SOFTMENU_HEIGHT;
    }
    else {
      sprintf(errorMessage, "In function initSoftkeyCoordinates: ySoftKey=%" PRId16 " but must be from 0 to 2!" , ySoftKey);
      displayBugScreen(errorMessage);
      return false;
    }
    return true;
  }


  static void buildConversionLabel(char *dst, const char *src) {
    dst[0] = 0;
    stringCopy(dst, src);
    compressConversionName(dst);
  }



  /********************************************//**
   * \brief Displays one softkey
   *
   * \param[in] l const char*         Text to display
   * \param[in] xSoftkey int16_t      x location of softkey: from 0 (left) to 5 (right)
   * \param[in] ySoftKey int16_t      y location of softkey: from 0 (bottom) to 2 (top)
   * \param[in] videoMode videoMode_t Video mode normal or reverse
   * \return void
   ***********************************************/
  static void showSoftkey(const char *label, int16_t xSoftkey, int16_t ySoftKey, videoMode_t videoMode, int8_t showCb, int16_t showValue, const char *showText) {
    int16_t x1, y1, x2, y2;
    if(!initSoftkeyCoordinates(label, xSoftkey, ySoftKey, &x1, &x2, &y1, &y2)) {
      return;
    }
    showKey(label, x1, x2, y1, y2, videoMode, true, showCb, showValue, showText);
  }


  /********************************************//**
   * \brief showSoftkey2 displays a combined softkey, and needs two passed, first the left even nmber 0 2 4, then the right odd number 1 3 5)
   ***********************************************/
  static void showSoftkey2(bool_t valid, const char *labelSM1, int16_t xSoftkey, int16_t ySoftKey, videoMode_t videoMode, int8_t showCb, int16_t showValue, const char *showText, bool_t doubleMidLine) {
    //printC47ShortStringToConsole(labelSM1,"A:","\n");
    int16_t x1, y1, x2, y2;
    if(!initSoftkeyCoordinates(labelSM1, xSoftkey, ySoftKey, &x1, &x2, &y1, &y2)) {
      return;
    }
    char label1[30];
    if((xSoftkey & 1) == 0) { // softKey even 0, 2, 4
      xx1 = x1;
      buildConversionLabel(label0, labelSM1);
    }
    truncateAtArrow(label0); //cut off to prevent label overrun to next slot

    if((xSoftkey & 1) != 0 && valid) { // softKey odd 1, 3, 5
      buildConversionLabel(label1, labelSM1);
      truncateAtArrow(label1);
      showKey2(label0, label1, xx1, x2, y1, y2, videoMode, showCb, showValue, showText, doubleMidLine);
      //printC47ShortStringToConsole(label0,"    ","  ");
      //printC47ShortStringToConsole(label1,"","\n");

    //}
    //else {
    //  showKey(labelSM1, x1, x2, y1, y2, videoMode, true, showCb, showValue, showText);
    }
  }



static inline void drawKeyFrame(int16_t x1, int16_t x2, int16_t y1, int16_t y2, videoMode_t videoMode, bool_t topLine) {
  // Draw the frame
  int16_t grx1 = max(0, x1), gry1 = y1;
  int16_t grx2 = min(x2+1, SCREEN_WIDTH), gry2 = min(y2 + topLine, SCREEN_HEIGHT);
  for(int16_t col = grx1; col < grx2; col += 24) {
    int16_t w = min(24, grx2 - col);
    uint32_t inside = (0xFFFFFFu >> max(0, x1 + 1 - col)) & ~(0xFFFFFFu >> min(24, x2 - col));  // columns x1+1 to x2-1
    for(int16_t row = gry1; row < gry2; row++) {
      uint32_t bits = 0xAAAAAAu >> ((col + row) & 1);
      if(row != y1 && row != y2) {
        bits = (bits & ~inside) | (videoMode == vmNormal ? 0u : inside);
      }
      bitblt24(col, w, row, bits >> (24 - w), BLT_OR, BLT_SET);
    }
  }
}



//Show a 'panelled' view of softkeys if a menu is assignable
static void showPanelledView(int16_t x1, int16_t x2, int16_t y1, videoMode_t videoMode) {
  //printf("currentMenu()=%d\n",currentMenu());
  #define _off 1 // function parameter: +1 is favoured
  if(calcMode == CM_ASSIGN && itemToBeAssigned != 0 &&
     (currentMenu() == -MNU_HOME ||
      currentMenu() == -MNU_MyMenu ||
      currentMenu() == -MNU_MyAlpha ||
      currentMenu() == -MNU_PFN ||
      currentMenu() == -MNU_DYNAMIC)) {
    int16_t xs[4], ys[4], ws[4], hs[4];
    if(_off == 2) { //inner doubling of softkey box
      xs[0] = max(0, x1)+1;         ys[0] = y1;                         ws[0] = 1; hs[0] = SOFTMENU_HEIGHT;
      xs[1] = x2-1;                 ys[1] = y1;                         ws[1] = 1; hs[1] = SOFTMENU_HEIGHT;
      xs[2] = max(0, x1)+1;         ys[2] = y1+1;                       ws[2] = min(x2, SCREEN_WIDTH)-max(0, x1)-2; hs[2] = 1;
      xs[3] = max(0, x1)+1;         ys[3] = y1+SOFTMENU_HEIGHT-1;       ws[3] = min(x2, SCREEN_WIDTH)-max(0, x1)-2; hs[3] = 1;
    }
    else { //positioning of nails or rivets
      xs[0] = max(0, x1)+2+_off;    ys[0] = y1+1+_off;                  ws[0] = 3; hs[0] = 2;
      xs[1] = max(0, x1)+2+_off;    ys[1] = y1+SOFTMENU_HEIGHT-2-_off;  ws[1] = 3; hs[1] = 2;
      xs[2] = x2-1-3-_off;          ys[2] = y1+1+_off;                  ws[2] = 3; hs[2] = 2;
      xs[3] = x2-1-3-_off;          ys[3] = y1+SOFTMENU_HEIGHT-2-_off;  ws[3] = 3; hs[3] = 2;
    }
    for(int i=0; i<4; i++) {
      lcd_fill_rect(xs[i], ys[i], ws[i], hs[i], (videoMode == vmNormal ? LCD_EMPTY_VALUE : LCD_SET_VALUE));
    }
  }
}


static void showKey2(const char *label0, const char *label1, int16_t x1, int16_t x2, int16_t y1, int16_t y2, videoMode_t videoMode, int8_t showCb, int16_t showValue, const char *showText, bool_t doubleMidLine) {
  #define YY -100
  int16_t Text0   ;
  int16_t Arr0    ;
  int16_t midpoint;
  int16_t Arr1    ;
  int16_t Text1   ;
  float   space   ;
  float   space0=0;
  float   space1=0;

  // Compute widths and strings once based on HPCONV, without changing math
  const char *t[4];
  int16_t widths[4];
  int16_t arrowSpace;
  const char *w[4];

  // Combined key = two slots with a floating mid-divider; the two names share the width the arrows leave behind. Only clip
  // when the pair together overflows, and let a short partner donate its slack so a long name opposite it is kept whole.
  char lab0[50], lab1[50];
  xcopy(lab0, label0, stringByteLength(label0) + 1);
  xcopy(lab1, label1, stringByteLength(label1) + 1);
  int16_t arrowR = showStringEnhanced(STD_RIGHT_ARROW, &standardFont, 0, y1 + YY, videoMode, false, false, DO_compress, NO_raise, NO_Show, NO_Bold, NO_LF);
  int16_t arrowL = showStringEnhanced(STD_LEFT_ARROW,  &standardFont, 0, y1 + YY, videoMode, false, false, DO_compress, NO_raise, NO_Show, NO_Bold, NO_LF);
  int16_t w0     = stringWidthC47(lab0, stdNoEnlarge, DO_compress, false, false);
  int16_t w1     = stringWidthC47(lab1, stdNoEnlarge, DO_compress, false, false);
  int16_t avail  = max(16, (x2 - x1) - arrowR - arrowL - 7);          // px for both names once both arrows and minimal gaps are reserved
  if(w0 + w1 > avail) {                                               // only intervene when the pair really overflows
    int16_t  half = avail / 2;
    uint16_t b0   = (w1 < half) ? (avail - w1) : half;               // short partner donates its slack to the long side
    uint16_t b1   = (w0 < half) ? (avail - w0) : half;
    trimSoftKeyName(b0, lab0, stdNoEnlarge, DO_compress, false, false);
    trimSoftKeyName(b1, lab1, stdNoEnlarge, DO_compress, false, false);
  }
  label0 = lab0;
  label1 = lab1;

  if(getSystemFlag(FLAG_HPCONV) /*&& calcMode != CM_ASSIGN*/) { //select this to auto-swap to CF CONV_hp, for the duration of an assign
    t[0] = label1;
    t[1] = STD_LEFT_ARROW;
    t[2] = label0;
    t[3] = STD_RIGHT_ARROW;
    w[0] = label1;
    w[1] = STD_LEFT_ARROW;
    w[2] = STD_RIGHT_ARROW;
    w[3] = label0;
    arrowSpace = 2;
  }
  else {
    t[0] = label0;
    t[1] = STD_RIGHT_ARROW;
    t[2] = label1;
    t[3] = STD_LEFT_ARROW;
    w[0] = label0;
    w[1] = STD_RIGHT_ARROW;
    w[2] = STD_LEFT_ARROW;
    w[3] = label1;
    arrowSpace = 4;
  }
  for(int i=0; i<4; i++) {
    widths[i] = showStringEnhanced(w[i], &standardFont, 0, y1+YY, videoMode, false, false, DO_compress, NO_raise, NO_Show, NO_Bold, NO_LF);
  }

  midpoint = (x2 - x1) / 2;
  space0   = ((x2 - x1)/2.0f - widths[0] - widths[1] - arrowSpace) / 2.0f;
  Text0    = x1 + midpoint - arrowSpace - widths[1] - space0 - widths[0];
  Arr0     = x1 + midpoint - arrowSpace - widths[1];
  space1   = ((x2 - x1)/2.0f - widths[2] - widths[3] - arrowSpace) / 2.0f;
  Arr1     = x1 + midpoint + arrowSpace;
  Text1    = x1 + midpoint + arrowSpace + widths[2] + space1;
  // s widths[0] s widths[1] arrowSpace | arrowSpace widths[2] s widths[3] s

  //printf("@@@@ %f %f\n",space0, space1);

  if(space0 < arrowSpace || space1 < arrowSpace) {
    space    = ((x2 - x1) - widths[0] - widths[1] - widths[2] - widths[3]) / 7.0f;
    Text0    = x1 + space;
    midpoint = 3.5 * space + widths[0] + widths[1];
    if(getSystemFlag(FLAG_HPCONV) /*&& calcMode != CM_ASSIGN*/) {  //select this to auto-swap to CF CONV_hp, for the duration of an assign
      Arr0     = x1 + midpoint - arrowSpace - widths[1];
      Arr1   = x1 + midpoint + arrowSpace;
    }
    else {
      Arr0     = x1 + space + widths[0] + space;
      Arr1     = x2 - space - widths[2] - widths[3] - space;
    }
    Text1    = x2 - space - widths[3];
    // s widths[0] s widths[1] s | s widths[2] s widths[3] s

  }
  //printf(">>>> |%s|%s| Space %f, w1 %d, w2 %d, w3 %d, w4 %d\n", label0, label1, space, w1, w2, w3, w4);

  // Clear inside the frame
  drawKeyFrame(x1, x2, y1, y2, videoMode, true);

  // Display strings once using the precomputed positions and sequence
  int16_t x[4] = {Text0, Arr0, Text1, Arr1};
  for(int i=0; i<4; i++) {
    showStringEnhanced(t[i], &standardFont, x[i], y1 + 1, videoMode, false, false, DO_compress, NO_raise, DO_Show, NO_Bold, NO_LF);
  }

  // Mid vertical line, unchanged
  if(!doubleMidLine) {
    lcd_fill_rect(x1 + midpoint, y1 + 5, 1, min(y2, SCREEN_HEIGHT - 1) + 1 - y1 - 2*5, (videoMode == vmNormal ? LCD_EMPTY_VALUE : LCD_SET_VALUE));
  }
  else {
    lcd_fill_rect(x1 + midpoint-1, y1 + 5, 1, min(y2, SCREEN_HEIGHT - 1) + 1 - y1 - 2*5, (videoMode == vmNormal ? LCD_EMPTY_VALUE : LCD_SET_VALUE));
    lcd_fill_rect(x1 + midpoint+1, y1 + 5, 1, min(y2, SCREEN_HEIGHT - 1) + 1 - y1 - 2*5, (videoMode == vmNormal ? LCD_EMPTY_VALUE : LCD_SET_VALUE));
  }

  showPanelledView(x1, x2, y1, videoMode);
}


// // Trim the soft-key label from the right, one glyph at a time, until its width fits the soft-key slot (<=67 px) or only 1 len
// static uint32_t trimSoftKeyName(uint16_t lim, char *l, int mode, int comp, bool_t withLeadingEmptyRows, bool_t withEndingEmptyRows) {
//   uint32_t w = stringWidthC47(l, mode, comp, withLeadingEmptyRows, withEndingEmptyRows);
//   if(w > lim) {                                                                   // fits already? leave alone
//     char *cut = stringAfterPixelsC47(l, mode, comp, lim, withLeadingEmptyRows, withEndingEmptyRows);
//     if(cut == l) {                                                               // first glyph alone too wide
//       cut = l + stringNextGlyph(l, 0);                                           // keep one glyph anyway
//     }
//     *cut = 0;                                                                    // truncate in place
//     w = stringWidthC47(l, mode, comp, withLeadingEmptyRows, withEndingEmptyRows);// remeasure for return
//   }
//   return w;
// }


// Trim the soft-key label from the right, one glyph at a time, until its width fits the soft-key slot (<=lim px) or only 1 len.
//   If the natural cut would consume an arrow, the cut is moved to just past the arrow so it is preserved (same trade-off as the left-trim).
static uint32_t trimSoftKeyName(uint16_t lim, char *l, int mode, int comp, bool_t withLeadingEmptyRows, bool_t withEndingEmptyRows) {
  uint32_t w = stringWidthC47(l, mode, comp, withLeadingEmptyRows, withEndingEmptyRows);
  if(w >= lim) {                                                                   // fits already? leave alone
    int16_t arrowEnd = -1;                                                        // byte index just past first arrow, or -1 if none
    for(int16_t i = 0; l[i] != 0 && l[i+1] != 0; i++) {
      if((STD_RIGHT_ARROW[0]       == l[i] && STD_RIGHT_ARROW[1]       == l[i+1]) ||
         (STD_RIGHT_SHORT_ARROW[0] == l[i] && STD_RIGHT_SHORT_ARROW[1] == l[i+1]) ||
         (STD_LEFT_ARROW[0]        == l[i] && STD_LEFT_ARROW[1]        == l[i+1])) {
        arrowEnd = i + 2;
        break;
      }
    }
    char *cut = stringAfterPixelsC47(l, mode, comp, lim, withLeadingEmptyRows, withEndingEmptyRows);
    if(cut == l) {                                                                // first glyph alone too wide
      cut = l + stringNextGlyph(l, 0);                                            // keep one glyph anyway
    }
    if(arrowEnd > 0 && cut < l + arrowEnd) {                                      // would the cut eat the arrow?
      cut = l + arrowEnd;                                                         // push cut to just past the arrow
    }
    *cut = 0;                                                                     // truncate in place
    w = stringWidthC47(l, mode, comp, withLeadingEmptyRows, withEndingEmptyRows); // remeasure for return
  }
  return w;
}



// Trim the soft-key label from the left, one glyph at a time, by shifting the remaining text down in place, until the width fits the slot or the arrow is
// reached. The arrow itself is preserved.
static uint32_t trimSoftKeyNameFromLeft(uint16_t lim, char *l, int mode, int comp, bool_t withLeadingEmptyRows, bool_t withEndingEmptyRows) {
  uint32_t w = stringWidthC47(l, mode, comp, withLeadingEmptyRows, withEndingEmptyRows);
  while(w >= lim && l[0] != 0 && l[1] != 0) {
    if((STD_RIGHT_ARROW[0]       == l[0] && STD_RIGHT_ARROW[1]       == l[1]) ||
       (STD_RIGHT_SHORT_ARROW[0] == l[0] && STD_RIGHT_SHORT_ARROW[1] == l[1]) ||
       (STD_LEFT_ARROW[0]        == l[0] && STD_LEFT_ARROW[1]        == l[1])) {
      break;
    }
    int16_t step = stringNextGlyph(l, 0);
    if(step == 0) {
      break;
    }
    int16_t k = 0;
    while(l[step + k] != 0) {
      l[k] = l[step + k];
      k++;
    }
    l[k] = 0;
    w = stringWidthC47(l, mode, comp, withLeadingEmptyRows, withEndingEmptyRows);
  }
  return w;
}


// Swap every long right arrow in a label for the short one, in place (both are two bytes). Returns whether anything changed.
static bool_t shortenRightArrows(char *l) {
  bool_t changed = false;
  for(int16_t i = 0; l[i] != 0 && l[i+1] != 0; i++) {
    if(STD_RIGHT_ARROW[0] == l[i] && STD_RIGHT_ARROW[1] == l[i+1]) {
      l[i]   = STD_RIGHT_SHORT_ARROW[0];
      l[i+1] = STD_RIGHT_SHORT_ARROW[1];
      changed = true;
      i++;
    }
  }
  return changed;
}


// Trim the correct side, depending if an odd or even softkey. A label too wide for the slot first trades its long right arrow for the short one
// (4 px each in the compressed standard font) and is kept whole if that is enough; otherwise trim to the arrow, and if still too wide, trim from the other side as well.
static uint32_t trimKey(char* itemName, int x) {
  uint16_t lim = (x == 5) ? 65 : 66;
  uint32_t w = stringWidthC47(itemName, stdNoEnlarge, 1, false, false);
  if(w < lim) {
    return w;
  }
  if(shortenRightArrows(itemName)) {
    w = stringWidthC47(itemName, stdNoEnlarge, 1, false, false);
    if(w < lim) {
      return w;
    }
  }
  if((x & 1) == 0) { //even
    w = trimSoftKeyName(lim, itemName, stdNoEnlarge, 1, false, false);
    if(w >= lim) {
      trimSoftKeyNameFromLeft(lim, itemName, stdNoEnlarge, 1, false, false);
    }
  }
  else {
    w = trimSoftKeyNameFromLeft(lim, itemName, stdNoEnlarge, 1, false, false);
    if(w >= lim) {
      trimSoftKeyName(lim, itemName, stdNoEnlarge, 1, false, false);
    }
  }
  return w;
}



void showKey(const char *label, int16_t x1, int16_t x2, int16_t y1, int16_t y2, videoMode_t videoMode, bool_t topLine, int8_t showCb, int16_t showValue, const char *showText) {
    int16_t w;
    char l[50];
    char ll[50];

    drawKeyFrame(x1, x2, y1, y2, videoMode, topLine);

    xcopy(l, label, stringByteLength(label) + 1);

    //continue with trimmed label
    strcpy(ll, figlabel(l, showText, showValue));
    trimKey(ll, 0);                                                                          // truncate only if it won't fit even when compressed
    w = stringWidthC47(ll, stdNoEnlarge, 0, false, false);                                   // uncompressed width drives the compress decision (else wide labels print uncompressed)
  //w = trimSoftKeyName(x2-x1-1, l, stdNoEnlarge, 0, false, false);                           // trim label to fit slot, returns final width

    if((showCb >= 0) || (w >= ((min(x2, SCREEN_WIDTH) - max(0, x1))*3)/4 )) {
      w = stringWidthC47(ll, stdNoEnlarge, 1, false, false);
      if(showCb >= 0) {
        w = w + 8;
      }
      compressString = 1;       //JM compressString
      showString(ll, &standardFont, (x1 + x2 - w)/2, y1 + 2, videoMode, false, false);
      compressString = 0;       //JM compressString
    }
    else {
      //clearly short enough so no trimming was needed anyway
      showString(ll, &standardFont, (x1 + x2 - w)/2, y1 + 2, videoMode, false, false);
    }                                                                                              //JM & dr ^^

  //EXTRA DRAWINGS FOR RADIO_BUTTON AND CHECK_BOX
  if(showCb >= 0) {
    if(videoMode == vmNormal) {
      if(showCb == RB_FALSE) {
        RB_UNCHECKED(x2-11, y2-16);
      }
      else if(showCb == RB_TRUE) {
        RB_CHECKED(x2-11, y2-16);
      }
      else if(showCb == CB_TRUE) {
        CB_CHECKED(x2-11, y2-16);
      }
      else if(showCb == CB_FALSE) {
        CB_UNCHECKED(x2-11, y2-16);
      }
      else if(showCb == MB_FALSE) {
        MB_MACRO(x2-11, y2-16);
      }
      else if(showCb == MB_TRUE) {
        MB_MACRO_CHECKED(x2-11, y2-16);
      }
    }
  }
  showPanelledView(x1, x2, y1, videoMode);
}


bool_t isFunctionItemAMenu(int16_t item) { //masquarading
  return item == ITM_PLOT_SCATR  ||
         item == ITM_DRM         ||
         item == ITM_PLOT_ASSESS ||
         item == ITM_HPLOT       ||
         item == ITM_DRAW        ||
         item == ITM_DRAW_LU     ||
         item == ITM_CFG         ||
         item == ITM_GAP_L       ||
         item == ITM_GAP_RX      ||
         item == ITM_GAP_R       ||
         item == ITM_PLOT_STAT   ||
         item == ITM_PLTf        ||
         item == ITM_EQ_NEW      ||
         item == ITM_SIM_EQ      ||
         item == ITM_DELITM      ||
         item == ITM_M_EDI       ||
         item == ITM_M_EDIN      ||
         item == ITM_CLKp2       ||
         item == ITM_PLTFCNS     ||
         item == ITM_BITSp2      ||
         item == ITM_ROUNDMM;
         //item == ITM_PLOT_CENTRL || // CENTRL does not bring up a new menu - it is the same menu therefore not inverted
         //item == ITM_TIMER          // JMvv colour PLOT in reverse font to appear to be menus
}



char FF[16]; //using static char FF
static char *changeDotAndIJ(int16_t item, const char* itemN) {
  if((item == ITM_DREAL || item == SFL_DREAL) && itemN[3] == '.') { //this replaces the 4th byte of dℤ.0 with the ascii ./,
    stringCopy(FF, itemN);
    FF[3] = RADIX34_MARK_CHAR;
    return FF;
  }
  else if(getSystemFlag(FLAG_CPXj)) {
    stringCopy(FF, itemN);
    if((item == ITM_op_j || item == ITM_op_j_pol || item == ITM_op_j_SIGN) && FF[1] == STD_op_i[1]) {
      //printf(">>>> changed: %u %u %u %u %u %s %u %u\n", (uint8_t)(FF[0]), (uint8_t)(FF[1]), (uint8_t)(FF[2]), (uint8_t)(FF[3]), (uint8_t)(FF[4]), FF , (uint8_t)(STD_SUP_i[0]), (uint8_t)(STD_SUP_i[1]));
      FF[1]++;
    }
    if(item == ITM_EE_EXP_TH && FF[3] == STD_SUP_i[1]) {
      FF[3]++;
    }
    return FF;
  }
  return (char*)itemN;
}


typedef struct {
  char     modeName[5];
} mstr;



TO_QSPI static const mstr modeNames[] = {
/*0*/  { "ALL" },
/*1*/  { "FIX" },
/*2*/  { "SCI" },
/*3*/  { "ENG" },
/*4*/  { "SIG" },
/*5*/  { "PFX" },
};

static void placeSubscript(int16_t itemNr, bool_t flt, float tmpF, char *itemName, char *tmpS, char *tmpSS, char *showText) {
  if(flt && tmpF == (int)tmpF && (
     (tmpF >= 0 && tmpF < ((itemNr == VAR_NPPER || itemNr == VAR_PMT) ? 100000 : 1000000)) ||
     (tmpF < 0 && -tmpF < ((itemNr == VAR_NPPER || itemNr == VAR_PMT) ? 10000 : 100000))
     )) {
    //integer smaller than limit
    sprintf(tmpS, "%i", (int)tmpF);
  }
  else {
    //out of range for display
    if(tmpF>0 && tmpF<1.0e-34) {
      strcpy(tmpS, STD_GAUSS_WHITE_R STD_SUB_0);
    }
    else if(tmpF<0 && tmpF>-1.0e-34) {
      strcpy(tmpS, STD_GAUSS_WHITE_L STD_SUB_0);
    }
    else if(tmpF>1.0e34) {
      strcpy(tmpS, STD_GAUSS_WHITE_R STD_GAUSS_WHITE_R );
    }
    else if(tmpF<-1.0e34) {
      strcpy(tmpS, STD_GAUSS_WHITE_L STD_GAUSS_WHITE_L );
    }
    else {
      bool_t convertedRealPerfectly;
      char tmpBuf[100];
      // 400 / 6 is the key. trimKey cuts the right hand side, the value, off any drawn string of 66 px or more, and the narrowest key takes one column of frame inside
      // that, so 65 is the limit. Measured over 576 keys, the subscript form drawn is never wider than the string tested here.
      strcpy(tmpS, formatDoubleWidth((REGISTER_REAL34_DATA(indexOfItems[itemNr].param)), 4, itemName, &convertedRealPerfectly, 400 / 6 - 1, tmpBuf, 60));
      //printReal34ToConsole(REGISTER_REAL34_DATA(indexOfItems[itemNr].param), "formatDoubleWidth1(", ", 4, \"QQ\", convertedRealPerfectly");
      //printf(") => %s and convertedRealPerfectly = %d\n", tmpS, convertedRealPerfectly);
      if(tmpS[0] == '?' ||  strchr(tmpS, 'E') != NULL) {    // ?? if no cenversion too place, cut string length and try again; If E on the first try, try again with wider
        switch(itemNr) {
          case VAR_ULIM    :
          case VAR_LLIM    :
          case VAR_UEST    :
          case VAR_LEST    :
               stringCopy(itemName + 3, STD_SPACE_4_PER_EM);
               break;
          case VAR_IPonA   :
          case VAR_PPERonA :
          case VAR_CPERonA :
               stringCopy(itemName + 1, STD_SUB_a STD_SPACE_4_PER_EM);
               break;
          case VAR_PV      :
               stringCopy(itemName + 1, STD_SUB_v);
               break;
          case VAR_FV      :
               itemName[1] = 0;
               break;
          //case VAR_NPPER   :
          case VAR_PMT     :
               stringCopy(itemName + 1, STD_SUB_m);// STD_SPACE_4_PER_EM);
               break;
          default:;
        }
        strcpy(tmpS, formatDoubleWidth((REGISTER_REAL34_DATA(indexOfItems[itemNr].param)), 4, itemName, &convertedRealPerfectly, 400 / 6 - 1, tmpBuf, 60));
        //printReal34ToConsole(REGISTER_REAL34_DATA(indexOfItems[itemNr].param), "formatDoubleWidth2(", ", 4, \"Q\", convertedRealPerfectly");
        //printf(") => %s and success = %d\n", tmpS, convertedRealPerfectly);
      }
    }
  }

  radixProcess(tmpSS, tmpS);
  //for very short numerics, add one space, and only where the key still holds it: the width tests above were made on the value without this space, and a key already at
  // the limit would lose the value to trimKey.
  char padded[128];
  snprintf(padded, sizeof(padded), "%s" STD_SPACE_3_PER_EM "%s", itemName, tmpSS);
  if(stringByteLength(tmpSS) < 4 && stringWidthC47(padded, stdNoEnlarge, !nocompress, false, false) < (400 / 6 - 1)) {
    sprintf(tmpS, STD_SPACE_3_PER_EM "%s", tmpSS);
  }
  else {
    sprintf(tmpS, "%s", tmpSS);
  }
  stringCopy(showText + stringByteLength(showText), tmpS);
}


//One significant digit like sprintf "%5.G" + eatSpacesMid, for 1e-34 <= x <= 1, using the radix mark setting; eg. 1 -> "1", 0.5 -> "0.5", 0.001235 -> "0.001", 3.4e-5 -> "3E-05"
static void accToString(char *s, float x) {
  int16_t e = 0;
  double m = x;
  while(m && m < 1.0) {
    m *= 10.0;
    e--;
  }
  int16_t d = (int16_t)(m + 0.5);
  if(d >= 10) {
    d = 1;
    e++;
  }
  if(e >= -4 && e <= 0) { //fixed notation "1", "0.5" .. "0.0001", as %G does
    int16_t i = 0;
    if(e == 0) {
      s[i++] = '0' + d;
    }
    else {
      s[i++] = '0';
      s[i++] = RADIX34_MARK_CHAR;
      for(int16_t z = 0; z < -e - 1; z++) {
        s[i++] = '0';
      }
      s[i++] = '0' + d;
    }
    s[i] = 0;
  }
  else {
    sprintf(s, "%dE-%02d", (int)d, (int)-e);
  }
}


void changeSoftKey(int16_t itemNr, char * itemName, videoMode_t * vm, int8_t * showCb, int16_t * showValue, char * showText) {
  float tmpF = 0;
  char tmpS[30], tmpSS[20];
  real_t tmpR;
  *vm = (itemNr < 0) || (isFunctionItemAMenu(itemNr)) ? vmReverse : vmNormal;
  *showCb = NOVAL;
  *showValue = NOVAL;
  showText[0] = 0;
  stringCopy(itemName, NOTEXT);
  showText[0]=0;

  if(itemNr > 0) {
    *showCb = fnCbIsSet(itemNr);
    *showValue = fnItemShowValue(itemNr);

    switch(itemNr) {
      case VAR_ACC: {
                      real34ToReal(REGISTER_REAL34_DATA(RESERVED_VARIABLE_ACC), &tmpR);
                      if(realIsZero(&tmpR)) {
                        strcpy(tmpS, "0");
                      }
                      else {
                        realToFloat(&tmpR, &tmpF);
                        if(tmpF<0) {
                          strcpy(tmpS, "NEG");
                        }
                        else if(tmpF<1.0e-34) {
                          strcpy(tmpS, STD_GAUSS_WHITE_L "1E-34");
                        }
                        else if(tmpF>1) {
                          strcpy(tmpS, STD_GAUSS_WHITE_R "1");
                        }
                        else {
                          accToString(tmpS, tmpF);
                        }
                      }
                      stringCopy(showText + stringByteLength(showText), tmpS);
                      break;
                    }

      case ITM_PZOOMY  :
      case ITM_MZOOMY  :
                      if(PLOT_ZMY == zoomOverride) {
                        strcpy(tmpS, STD_SPACE_6_PER_EM STD_SUB_X);
                        *showValue = NOVAL;
                        stringCopy(showText + stringByteLength(showText), tmpS);
                      }
                      break;

      case ITM_IPLUS   :
      case ITM_IMINUS  :
                      if(isMatrixIndexed() && getRegisterAsRealQuiet(REGISTER_I, &tmpR)) {
                        sprintf(tmpS, STD_SPACE_3_PER_EM STD_SPACE_3_PER_EM "%u", (uint16_t)realToUint32C47(&tmpR, NULL));
                        stringCopy(showText + stringByteLength(showText), tmpS);
                        *showValue = NOVAL;
                      }
                      break;

      case ITM_JPLUS   :
      case ITM_JMINUS  :
                      if(isMatrixIndexed() && getRegisterAsRealQuiet(REGISTER_J, &tmpR)) {
                        sprintf(tmpS, STD_SPACE_3_PER_EM STD_SPACE_3_PER_EM "%u", (uint16_t)realToUint32C47(&tmpR, NULL));
                        stringCopy(showText + stringByteLength(showText), tmpS);
                        *showValue = NOVAL;
                      }
                      break;

      case VAR_ULIM    :
      case VAR_LLIM    :
      case VAR_UX      :
      case VAR_LX      :
      case VAR_UEST    :
      case VAR_LEST    :
      case VAR_UY      :
      case VAR_LY      :

      case ITM_STORCL_FV     :
      case ITM_STORCL_IPonA  :
      case ITM_STORCL_IP     :
      case ITM_STORCL_NPPER  :
      case ITM_STORCL_PPERonA:
      case ITM_STORCL_CPERonA:
      case ITM_STORCL_PMT    :
      case ITM_STORCL_PV     :

      case VAR_IPonA   :
      case VAR_Ip      :
      case VAR_NPPER   :
      case VAR_PPERonA :
      case VAR_CPERonA :

      case VAR_PV      :
      case VAR_FV      :
      case VAR_PMT     :
                      stringCopy(itemName, indexOfItems[itemNr].itemSoftmenuName);
                      //real34ToReal(REGISTER_REAL34_DATA(indexOfItems[itemNr].param), &tmpR);
                      //realToFloat(&tmpR, &tmpF);
                      placeSubscript(itemNr, false, tmpF, itemName, tmpS, tmpSS, showText);
                      return;
                      break;

      case ITM_AMORT_P1:
                      stringCopy(itemName, indexOfItems[itemNr].itemSoftmenuName);
                      tmpF = amortP1;
                      placeSubscript(itemNr, true, tmpF, itemName, tmpS, tmpSS, showText);
                      return;
                      break;

      case ITM_AMORT_P2:
                      stringCopy(itemName, indexOfItems[itemNr].itemSoftmenuName);
                      tmpF = amortP2;
                      placeSubscript(itemNr, true, tmpF, itemName, tmpS, tmpSS, showText);
                      return;

      case ITM_DSP:
      case ITM_UNIT: if(getSystemFlag(FLAG_2TO10) && displayFormat == DF_UN) {
                       stringCopy(showText + stringByteLength(showText), STD_SUB_i);
                     }
                     break;

      case ITM_DSPCYCLE:switch(*showValue) {
                          case 32700 :
                          case 32701 :
                          case 32702 :
                          case 32703 :
                          case 32704 :
                          case 32705 :stringCopy(showText + stringByteLength(showText), modeNames[*showValue - 32700].modeName ); *showValue = NOVAL; break;
                          default: ;
                        }
                        break;

      case ITM_SCR    :switch(*showValue) {
                         case NC_NORMAL      : *showValue = NOVAL; break;
                         case NC_SUBSCRIPT   : stringCopy(showText + stringByteLength(showText), alphaCase == AC_LOWER ? STD_SUB_s STD_SUB_u STD_SUB_b : alphaCase == AC_UPPER ? STD_SUB_S STD_SUB_U STD_SUB_B : ""); *showValue = NOVAL;
                                               stringCopy(itemName, indexOfItems[itemNr].itemSoftmenuName);
                                               itemName[0] = STD_alpha[0];
                                               itemName[1] = STD_alpha[1];
                                               itemName[2] = 0;
                                               return;
                                               break;
                         case NC_SUPERSCRIPT : stringCopy(showText + stringByteLength(showText), alphaCase == AC_LOWER ? STD_SUP_s STD_SUP_u STD_SUP_p : alphaCase == AC_UPPER ? STD_SUP_S STD_SUP_U STD_SUP_P : ""); *showValue = NOVAL;
                                               stringCopy(itemName, indexOfItems[itemNr].itemSoftmenuName);
                                               itemName[0] = STD_alpha[0];
                                               itemName[1] = STD_alpha[1];
                                               itemName[2] = 0;
                                               return;
                                               break;
                         default: ;
                       }
                       break;

      case ITM_DENMAX2: *showValue = denMax;
                        if(denMax == 0) {
                          strcpy(showText, STD_SUB_m STD_SUB_a STD_SUB_x );
                          showText[6] = 0;
                          *showValue = NOVAL;
                        }
                        break;

      case ITM_YY_DFLT: *showValue = lastCenturyHighUsed & (YY_MASK_TRACKING - 1);
                        showText[0] = 0;
                        if(lastCenturyHighUsed & YY_MASK_OFF) {
                          *showValue = NOVAL;
                          strcpy(showText, STD_SUB_o STD_SUB_f STD_SUB_f);
                        }
                        if(lastCenturyHighUsed & YY_MASK_TRACKING) {
                          strcat(showText, STD_SPACE_3_PER_EM STD_SUB_t);
                        }
                        break;

      case ITM_GAP_L  : if(gapItemLeft == ITM_NULL) {
                          stringCopy(showText + stringByteLength(showText), "\1\1");
                        }
                        else {
                          stringCopy(showText + stringByteLength(showText), indexOfItems[gapItemLeft].itemSoftmenuName);  //  gapCharLeft);
                        }
                        *showValue = NOVAL;
                        break;

      case ITM_GAP_RX : stringCopy(showText + stringByteLength(showText), indexOfItems[gapItemRadix].itemSoftmenuName);  //  gapCharRadix);
                        *showValue = NOVAL;
                        break;

      case ITM_GAP_R  : if(gapItemRight == ITM_NULL) {
                          stringCopy(showText + stringByteLength(showText), "\1\1");
                        }
                        else {
                          stringCopy(showText + stringByteLength(showText), indexOfItems[gapItemRight].itemSoftmenuName);  //  gapCharRight);
                        }
                        *showValue = NOVAL;
                        break;

      case ITM_GRP_L  : *showValue = grpGroupingLeft;
                        break;

      case ITM_GRP1_L : *showValue = grpGroupingGr1Left;
                        break;

      case ITM_GRP1_L_OF:*showValue = grpGroupingGr1LeftOverflow;
                        break;

      case ITM_GRP_R  : *showValue = grpGroupingRight;
                        break;

      case ITM_GRP_HEX: *showValue = grpGroupingHex;
                        break;

      case ITM_GRP_BIN: *showValue = grpGroupingBin;
                        break;

      case ITM_DRM    : stringCopy(showText + stringByteLength(showText), STD_SPACE_3_PER_EM);
                        stringCopy(showText + stringByteLength(showText), indexOfItems[displayRoundingMode + ITM_RM_HALF_EVEN].itemSoftmenuName);
                        *showValue = NOVAL;
                        break;

      case ITM_ROUNDMM: stringCopy(showText + stringByteLength(showText), STD_SPACE_3_PER_EM);
                        stringCopy(showText + stringByteLength(showText), indexOfItems[roundingMode + ITM_RM_HALF_EVEN].itemSoftmenuName);
                        *showValue = NOVAL;
                        break;

      case ITM_SET_42ALPHA:
      case ITM_SET_42ALPHAX:
                        if(FIRST_LETTERED_REGISTER  <= alphaRegister && alphaRegister <= REGISTER_W){
                          sprintf(showText + stringByteLength(showText), "%s", stringToSub((const char *)&registerLetter[alphaRegister - FIRST_LETTERED_REGISTER]));
                          *showValue = NOVAL;
                        }
                        else if(FIRST_NAMED_VARIABLE <= alphaRegister && alphaRegister <= LAST_NAMED_VARIABLE) {
                          if(itemNr == ITM_SET_42ALPHA) {
                            sprintf(showText + stringByteLength(showText), "%s", stringToSub("var"));
                          }
                          else {
                            sprintf(showText + stringByteLength(showText), "%s", stringToSub("vr"));
                          }
                          *showValue = NOVAL;
                        }

      default: ;
    }


    if(itemNr == 9999) {
      stringCopy(itemName, indexOfItems[!getSystemFlag(FLAG_MULTx) ? ITM_DOT : ITM_CROSS].itemSoftmenuName);
      //printf("WWW1: itemName=%s, 0:%i 1:%i, ItemNr=%i \n",itemName, (uint8_t) itemName[0], (uint8_t) itemName[1], itemNr);
      return;
    }
    else if((indexOfItems[itemNr].status & CAT_STATUS) == CAT_CNST) {
      stringCopy(itemName, indexOfItems[itemNr].itemCatalogName);
    }
    else {
      stringCopy(itemName, changeDotAndIJ(itemNr, indexOfItems[itemNr].itemSoftmenuName));
      //printf("WWW2: itemName=%s, ItemNr=%i \n",itemName,itemNr);
      return;
    }
  }
  else if(itemNr < 0) { //itemNr >= 0
    if(itemNr == -MNU_PRINTER) {
      switch(printerState.printer_model) {
        case PRINTER_HP:
          sprintf(showText + stringByteLength(showText), STD_SPACE_3_PER_EM "%s", stringToSub(indexOfItems[ITM_PRINTERHP].itemSoftmenuName));
          break;
        case PRINTER_MARTEL:
          sprintf(showText + stringByteLength(showText), "%s", stringToSub(indexOfItems[ITM_PRINTERMARTEL].itemSoftmenuName));
          break;
        case PRINTER_OTHER:
          sprintf(showText + stringByteLength(showText), STD_SPACE_3_PER_EM "%s", stringToSub(indexOfItems[ITM_PRINTEROTHER].itemSoftmenuName));
          break;
      }
    }
    stringCopy(itemName, indexOfItems[-itemNr].itemSoftmenuName);
    //printf("WWW3: itemName=%s, ItemNr=%i \n",itemName,itemNr);
    return;
  }
}


bool_t savedspace(int16_t itemNr) {  //strike out all SAVED_SPACE items
  switch(itemNr) {
    #if !defined(OPTION_TVM_AMORT)
      case -MNU_AMORT:
      case ITM_AMORT_P1:
      case ITM_AMORT_P2:
      case ITM_AMORT_INT:
      case ITM_AMORT_PRN:
      case ITM_AMORT_BAL:
      case ITM_AMORT_NXT:
    #endif // !OPTION_TVM_AMORT

    #if !defined(OPTION_ORTHO)
      case -MNU_ORTHOG:
      case ITM_HN     :
      case ITM_Lm     :
      case ITM_LmALPHA:
      case ITM_Pn     :
      case ITM_Tn     :
      case ITM_Un     :
      case ITM_HNP    :
    #endif // !OPTION_ORTHO

    #if !defined(OPTION_STOPWATCH)
      case ITM_TIMER  :
    #endif // !OPTION_STOPWATCH

    #if !defined(OPTION_BESSEL)
      case ITM_JYX    :
      case ITM_YYX    :
    #endif // !OPTION_BESSEL

    #if !defined(OPTION_PRIME)
      case ITM_NEXTP  :
      case ITM_PRIME  :
    #endif // !OPTION_PRIME

    #if !defined(OPTION_ALGDEP)
      case ITM_XtoPOLY:
      case ITM_VtoSUM0:
    #endif // !OPTION_ALGDEP

    #if !defined(OPTION_FACTOR)
      case -MNU_NUMTHEORY:
      case ITM_FACTORS:
      case ITM_PFACTORSMULT:
      case ITM_EULPHI :
      case ITM_SIGMA0 :
      case ITM_SIGMA1 :
      case ITM_SIGMAk :
      case ITM_SIGMAp1:
      case ITM_SIGMApk:
    #endif // !OPTION_FACTOR

    #if !defined(OPTION_ASTRING)
      case ITM_ALPHAMID  :
      case ITM_ALPHALEFT :
      case ITM_ALPHARIGHT:
      case ITM_ALPHATRIM :
      case ITM_ALPHAREV  :
      case ITM_ALPHALOWER:
      case ITM_ALPHAUPPER:
    #endif // !OPTION_ASTRING

    #if !defined(OPTION_DATAFILE)
      case ITM_EXPX   :
      case ITM_EXPSTK :
      case ITM_EXPATOW:
      case ITM_EXPNREG:
      case ITM_XEXPORT:
      case ITM_IMPREGS:
      case ITM_EXPFLN :
      case ITM_EXPLFLN:
      case ITM_EXPSFL :
    #endif // !OPTION_DATAFILE

    #if !defined(OPTION_EIGEN)
      case ITM_EIGVAL:
      case ITM_EIGVEC:
      case ITM_M_QR  :
      case ITM_M_SQRT:
    #endif // !OPTION_EIGEN

    #if !defined(OPTION_SLVP_POLY)
      case ITM_SLVP:
      case ITM_VtoEQ:
    #endif // !OPTION_SLVP_POLY

    #if !defined(OPTION_ELLIPTIC)
      case -MNU_ELLIPT:
      case ITM_sn:
      case ITM_cn:
      case ITM_dn:
      case ITM_Kk:
      case ITM_Ek:
      case ITM_PInk:
      case ITM_am:
      case ITM_Fphik:
      case ITM_Ephik:
      case ITM_ZETAphik:
      case ITM_KtoM:
      case ITM_MtoK:
      case ITM_THtoM:
      case ITM_MtoTH:
      case ITM_ELLIPSE:
    #endif // !OPTION_ELLIPTIC


    #if !(defined(OPTION_VECTOR) || defined(OPTION_ELEC))
      case ITM_STKTO3x1   :
      case ITM_3x1TOSTK   :
    #endif //!(OPTION_VECTOR || OPTION_ELEC)


    #if !(defined(OPTION_SLVQ_SLVC))
      case ITM_SLVC:
      case ITM_SLVQ:
    #endif //!OPTION_SLVQ_SLVC


    #if !defined(OPTION_ZETA_BETA)
      case ITM_zetaX :
      case ITM_BETAXY:
      case ITM_LNBETA:
    #endif // !OPTION_ZETA_BETA


    #if !defined(OPTION_VECTOR)
      case ITM_stkexV2:
      case ITM_stkexV3:
      case ITM_stkexV4:
      case ITM_STKtoV2:
      case ITM_V2toSTK:
      case ITM_STKtoV3:
      case ITM_V3toSTK:
      case ITM_STKtoV4:
      case ITM_V4toSTK:
    #endif // !OPTION_VECTOR


    #if !defined(OPTION_VECTOR)
      case ITM_CPXtoV :
      case ITM_VtoCPX :
  //    case ITM_VECtoREG: still needed in matrix ops
  //    case ITM_REGtoVEC: still needed in matrix ops
      case ITM_CPXexV :
      case ITM_V10    :
      case ITM_V01    :
      case ITM_V3toSPH:
      case ITM_V3toCYL:
      case ITM_V100   :
      case ITM_V010   :
      case ITM_V001   :
    #endif // !OPTION_VECTOR


    #if !defined(OPTION_ELEC)
      case ITM_EE_STO_IR  :
      case ITM_EE_STO_V_Z :
      case ITM_EE_STO_V_I :
      case ITM_EE_X2BAL   :
      case ITM_EE_Y2D     :
      case ITM_EE_D2Y     :
      case ITM_EE_A2S     :
      case ITM_EE_S2A     :
      case ITM_3R3P       :
  //  ITM_EE_RCL_V/I/Z and ITM_EE_STO_V/I/Z stay live: they run fn3Rcl and fn3Sto, which carry no gate and are needed by the X.FN and stack menus
    #endif // !OPTION_ELEC


    #if !defined(OPTION_XFN_1000)
      case ITM_SQR_XFN    :
      case ITM_SQRT_XFN   :
      case ITM_1ONX_XFN   :
      case ITM_POWER_XFN  :
      case ITM_LOG_XFN    :
      case ITM_LN_XFN     :
      case ITM_CHS_XFN    :
      case ITM_MOD_XFN    :
      case ITM_MODANG_XFN :
      case ITM_XTHROOT_XFN:
      case ITM_10X_XFN    :
      case ITM_EXP_XFN    :
      case ITM_TO_XFN     :
      case ITM_RDP_XFN    :
      case ITM_RSD_XFN    :
    #endif // !OPTION_XFN_1000


    #if !defined(OPTION_DIST_CAUCH)
      case  -MNU_CAUCH   :
      case  ITM_CAUCHP  :
      case  ITM_CAUCH   :
      case  ITM_CAUCHU  :
      case  ITM_CAUCHM1 :
    #endif // !OPTION_DIST_CAUCH
    #if !defined(OPTION_DIST_CHI2)
      case  -MNU_CHI2    :
      case  ITM_chi2Px  :
      case  ITM_chi2x   :
      case  ITM_chi2ux  :
      case  ITM_chi2M1  :
    #endif // !OPTION_DIST_CHI2
    #if !defined(OPTION_DIST_EXPON)
      case  -MNU_EXPON   :
      case  ITM_EXPONP  :
      case  ITM_EXPON   :
      case  ITM_EXPONU  :
      case  ITM_EXPONM1 :
    #endif // !OPTION_DIST_EXPON
    #if !defined(OPTION_DIST_WEIBL)
      case  -MNU_WEIBL   :
      case  ITM_WEIBLP  :
      case  ITM_WEIBL   :
      case  ITM_WEIBLU  :
      case  ITM_WEIBLM1 :
    #endif // !OPTION_DIST_WEIBL
    #if !defined(OPTION_DIST_LOGIS)
      case  -MNU_LOGIS   :
      case  ITM_LOGISP  :
      case  ITM_LOGIS   :
      case  ITM_LOGISU  :
      case  ITM_LOGISM1 :
    #endif // !OPTION_DIST_LOGIS
    #if !defined(OPTION_DIST_T)
      case  -MNU_T       :
      case  ITM_TPX     :
      case  ITM_TX      :
      case  ITM_TUX     :
      case  ITM_TM1P    :
    #endif // !OPTION_DIST_T


    #if !defined(OPTION_DIST_GEV)
      case -MNU_GEV       :
      case ITM_GEVP      :
      case ITM_GEV       :
      case ITM_GEVU      :
      case ITM_GEVM1     :
    #endif // !OPTION_DIST_GEV
    #if !defined(OPTION_DIST_PRTO)
      case -MNU_PARETO    :
      case ITM_PARETOP   :
      case ITM_PARETOL   :
      case ITM_PARETOU   :
      case ITM_PARETOM1  :
      case ITM_PARETO2P  :
      case ITM_PARETO2L  :
      case ITM_PARETO2U  :
      case ITM_PARETO2M1 :
    #endif // !OPTION_DIST_PRTO
    #if !defined(OPTION_DIST_UNFM)
      case -MNU_UNIFORM    :
      case ITM_UNIFORMP   :
      case ITM_UNIFORML   :
      case ITM_UNIFORMU   :
      case ITM_UNIFORMI   :
      case -MNU_DISUNIFORM :
      case ITM_DISUNIFORMP:
      case ITM_DISUNIFORML:
      case ITM_DISUNIFORMU:
      case ITM_DISUNIFORMI:
    #endif // !OPTION_DIST_UNFM

    #if !defined(OPTION_DIST_NORML)
      case -MNU_NORML :
      case ITM_NORMLP :      case ITM_NORML  :      case ITM_NORMLU :      case ITM_NORMLM1:
      case ITM_LGNRMP :      case ITM_LGNRM  :      case ITM_LGNRMU :      case ITM_LGNRMM1:
      case -MNU_STDNORML  :
      case ITM_STDNORMLP :
      case ITM_STDNORML  :
      case ITM_STDNORMLU :
      case ITM_STDNORMLM1:
      case ITM_ERFC      :   // erfc is the normal CDF in disguise, so it goes with this option
    #endif // !OPTION_DIST_NORML

    #if !defined(OPTION_DIST_BINOM)
      case -MNU_F: case -MNU_BINOM: case -MNU_HYPER: case -MNU_POISS: case -MNU_GEOM:
      case ITM_FPX:      case ITM_FX:      case ITM_FUX:      case ITM_FM1P:
      case ITM_BINOMP:   case ITM_BINOM:   case ITM_BINOMU:   case ITM_BINOMM1:
      case ITM_NBINP:    case ITM_NBIN:    case ITM_NBINU:    case ITM_NBINM1 :
      case ITM_HYPERP:   case ITM_HYPER:   case ITM_HYPERU:   case ITM_HYPERM1:
      case ITM_POISSP:   case ITM_POISS:   case ITM_POISSU:   case ITM_POISSM1:
      case ITM_GEOMP:    case ITM_GEOM:    case ITM_GEOMU:    case ITM_GEOMM1 :
    #endif // !OPTION_DIST_BINOM

    #if !defined(OPTION_UNIT_ALGEBRA)
      case -MNU_UNITS:
      case -MNU_U_LENGTH:
      case -MNU_U_AREA:
      case -MNU_U_MASS:
      case -MNU_U_TIME:
      case -MNU_U_PRESSURE:
      case -MNU_U_ENERGY:
      case -MNU_U_SPEED:
      case -MNU_U_STRUCT:
      case -MNU_U_ELEC:
      case -MNU_U_VOLUME:
      case -MNU_U_TEMPERATURE:
      case -MNU_U_FORCE:
      case -MNU_U_POWER:
      case -MNU_U_ANGLE:
      case -MNU_U_LIGHT:
      case -MNU_U_RADIATION:
      case -MNU_U_VISCOSITY:
      case -MNU_U_PREFIX:
      case -MNU_U_FCNS:
      case -MNU_NIM_UNITS:
    #endif // !OPTION_UNIT_ALGEBRA

    case 9999: return true;  break;
    default:   return false; break;
  }
}


#define typeStrikeOut 1
#define typeStrikeThrough 2
static void strokeStrike(uint8_t type_, bool_t condition, int16_t *xStroke, int16_t *yStroke, int16_t x, int16_t y) {
  for(*xStroke = x*67 + 1 +9; *xStroke < x*67 + 66 -10; (*xStroke)++) {
    if(type_ == typeStrikeOut) { //cause diagonal
      if(*xStroke%3 == 0) {
        (*yStroke)--;
      }
    }
    if(condition) {
      setBlackPixel(*xStroke, *yStroke -3);
    }
    else {
      setWhitePixel(*xStroke, *yStroke -3);
    }
  }
}


void fnStrikeOutIfNotCoded(int16_t itemNr, int16_t x, int16_t y) {
  if(itemNr == -MNU_HOME || itemNr == -MNU_PFN) {
    return;
  }
  int16_t strike = 0;
  if(itemNr > 0) {
    if(indexOfItems[itemNr].func == itemToBeCoded || savedspace(itemNr)) {
      strike = 1;
    }
  }
  else if(itemNr < 0) {
    int16_t m = 0;
    while(softmenu[m].menuItem != 0) {
      if(softmenu[m].menuItem == itemNr) {
       break;
      }
      m++;
    }
    if((softmenu[m].numItems == 0 || savedspace(itemNr)) && m >= NUMBER_OF_DYNAMIC_SOFTMENUS) {
      strike = -1;
    }
  }

  if(strike != 0) {
    // Strike out non coded functions
    int16_t xStroke, yStroke = SCREEN_HEIGHT - y*23 - 1;
    strokeStrike(typeStrikeOut, strike == 1, &xStroke, &yStroke, x, y);
  }
}


void fnStrikeThroughIfNA(int16_t itemNr, int16_t x, int16_t y) {
  int16_t xStroke, yStroke = SCREEN_HEIGHT - y*23 - 9;
  if(itemNotAvail(itemNr)) {
    strokeStrike(typeStrikeThrough, itemNr > 0, &xStroke, &yStroke, x, y);
  }
}


void diagonalsOnTop(int16_t x1, int16_t x2, int16_t y1, int16_t y2, videoMode_t vm) {  // diagonals pattern
  for(int16_t line = y1 + 3; line < y2 - 2; line += 1){
    for(int16_t col = x1 + 3 + line%6; col < x2 - 2; col += 6) {
      if(vm == vmNormal) {
        setBlackPixel(col, line);
      }
      else {
        setWhitePixel(col, line);
      }
    }
  }
}



typedef enum {
  openMenu  = 0,
  closeMenu = 1
} menuOps_t;


static void setScreenUpdateFromMenu(int16_t id, menuOps_t op) {
  switch(id) {
    case -MNU_XXFCNS :
    case -MNU_EQN :
    case -MNU_DISTR :
    case -MNU_EQ_EDIT :
    case -MNU_Solver_TOOL : {
      screenUpdatingMode = SCRUPD_AUTO;
      screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
      break;
    }
    case -MNU_MVAR : {
      screenUpdatingMode = SCRUPD_AUTO;
      screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
      break;
    }
    default:;
  }
//printf("setScreenUpdateFromMenu: solverEstimatesUsed = %d: id=%d %s\n",solverEstimatesUsed, id, indexOfItems[-id].itemCatalogName);
}


/* The single point for softmenu close teardown. It is called from every route that removes an entry from the softmenu stack: the normal pop in
 * popSoftmenu(), the overflow eviction where a full stack shifts a menu off the bottom in pushSoftmenu(), and the two stack-removal helpers
 * removeMenuFromStack() and removeUserMenuFromStack(). A close action keyed by menu item is written in its case here, not in setScreenUpdateFromMenu(),
 * which runs only on the visible pop and so is not reached by the other three routes. setScreenUpdateFromMenu() keeps the open actions and the screen
 * repaint. The re-open collapse in pushSoftmenu() lifts an already-open menu to slot 0 without removing it, so it closes nothing and does not call this.
 *
 * \param[in] id Menu item of the softmenu leaving the stack
 */
static void softmenuCloseHandler(int16_t id) {
  switch(id) {
    case -MNU_XXFCNS :
    case -MNU_EQN :
    case -MNU_DISTR :
    case -MNU_EQ_EDIT :
    case -MNU_Solver_TOOL : {
      solverEstimatesUsed = false;                         // leaving a solver menu clears the estimates-used mark, whatever route takes the menu off the stack
      break;
    }
    default:;
  }
}


bool_t BASE_OVERRIDEONCE = false;

static int16_t menuTopLineY     = 0;                                                     // the row the menu top line and its triangles are drawn on
static bool_t  menuTopLineShown = false;                                                 // false while the open menu has no top line
static int16_t menuTopLineMenu  = 0;                                                     // the menu the drawn top line belongs to

void showMenuTopLine(void) {
  int16_t x;

  if(!menuTopLineShown || menuTopLineMenu != currentMenu()) {                            // SHOW and WHO put the blank menu up over the screen, so the recorded line is no longer on it
    return;
  }

  for(x=0; x < (GRAPHMODE ? SCREEN_WIDTH / 3 : SCREEN_WIDTH); x++) {
    if(x%8 < 4) {
      setBlackPixel(x, menuTopLineY);
    }
    else {
      setWhitePixel(x, menuTopLineY);
    }
  }

                                   //JMvv    //triangle centre point  // Triangles indicating more menus
  #define t 5
  #define t_o (1.6*t)                                                        //offset
  #define tt_o 2                                                             //total offset
  lcd_fill_rect(0, (uint32_t)(menuTopLineY-t), 20, t+1, 0);                  // (see screen.c: _selectiveClearScreen)
  uint32_t xx;
  for(xx=0; xx<=t; xx++) {
    if(!catalog) {
      lcd_fill_rect(xx,       (uint32_t)(tt_o-t + menuTopLineY-xx+t),   2*(t-xx), 1, true );
      lcd_fill_rect(xx + t_o, (uint32_t)(tt_o-t + menuTopLineY-t+xx+t), 2*(t-xx), 1, true );
    }
    else {
      if(xx!=t) {
        lcd_fill_rect(xx,                  (uint32_t)(tt_o-t + menuTopLineY-xx+t),   2, 1, true );
        lcd_fill_rect(xx+ 2*(t-xx)-1,      (uint32_t)(tt_o-t + menuTopLineY-xx+t),   2, 1, true );
        lcd_fill_rect(xx+ t_o,             (uint32_t)(tt_o-t + menuTopLineY-t+xx+t), 2, 1, true );
        lcd_fill_rect(xx+ t_o+ 2*(t-xx)-1, (uint32_t)(tt_o-t + menuTopLineY-t+xx+t), 2, 1, true );
      }
    }
                                                                      //JM ^^
  }
}


void showSoftmenuCurrentPart(void) {
  menuTopLineShown = false;
  if(currentMenu() == -MNU_HOME) {
    changeToHOME();
  }
  else if(currentMenu() == -MNU_PFN) {
    changeToPFN();
  }

//JMTOCHECK: Removed exceptions for underline removal.

  maxfLines = 0;
  maxgLines = 0;
  char tmp1[16];
  int16_t x, y, yDotted=0, currentFirstItem, item, numberOfItems, m = softmenuStack[0].softmenuId;
  bool_t dottedTopLine;
  #if defined(PC_BUILD) && ((VERBOSE_LEVEL > -1) || defined(PC_BUILD_TELLTALE))
    char tmp[200];
    sprintf(tmp, "^^^^showSoftmenuCurrentPart: Showing Softmenu id=%d item=%i %s\n", m, currentMenu(), indexOfItems[currentMenu() > 0 ? currentMenu() : -currentMenu()].itemSoftmenuName);
    jm_show_comment(tmp);
    printf("==>%s\n", tmp);
  #endif // PC_BUILD

  screenUpdatingMode &= ~(SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME);
  setScreenUpdateFromMenu(softmenu[m].menuItem, openMenu);

  if((!IS_BASEBLANK_(m) || BASE_OVERRIDEONCE) && calcMode != CM_FLAG_BROWSER && calcMode != CM_ASN_BROWSER && calcMode != CM_FONT_BROWSER && calcMode != CM_REGISTER_BROWSER && calcMode != CM_BUG_ON_SCREEN) {           //JM: Added exclusions, as this procedure is not only called from refreshScreen, but from various places due to underline
    if(currentMenu() != -MNU_SHOW) {                                                                //the blank menu carries no softkeys or underlines, and the screen owner has already painted over the menu area
      clearScreenOld(false, false, true); //JM, added to ensure the f/g underlines are deleted
    }
    // clear_ul();
    BASE_OVERRIDEONCE = false;
    if(tam.mode == TM_KEY && !tam.keyInputFinished) {
      for(y=0; y<=2; y++) {
        for(x=0; x<6; x++) {
          stringCopy(tmp1, " ");
          if(1+x+y*6 > 9) {
            tmp1[0] = '1';
            stringCopy(tmp1 + 1, " ");
            tmp1[1] = (int)(48+(1+x+y*6) % 10);
          }
          else {
            tmp1[0] = (int)((48+1+x+y*6));
          }
          showSoftkey(tmp1, x, y, vmReverse, NOVAL, NOVAL, NOTEXT);
        }
      }
      return;
    }

    if(m < NUMBER_OF_DYNAMIC_SOFTMENUS) { // Dynamic softmenu
      if(softmenu[m].menuItem != cachedDynamicMenu || softmenu[m].menuItem == -MNU_DYNAMIC) {
        initVariableSoftmenu(m);
        cachedDynamicMenu = softmenu[m].menuItem;
      }
      numberOfItems = dynamicSoftmenu[m].numItems;
    }
    else if(softmenu[m].menuItem == -MNU_EQN && numberOfFormulae == 0) {
      numberOfItems = 1;
    }
    else { // Static softmenu
      numberOfItems = softmenu[m].numItems;
    }
    currentFirstItem = softmenuStack[0].firstItem;

/*
    //JMvv Temporary method to ensure AIM is active if the 3 ALPHA menus are shown //JM TOCHECK
    if((softmenuStackPointer > 0) && (calcMode != CM_AIM && (softmenu[m].menuId == -MNU_ALPHA || softmenu[m].menuId == -MNU_T_EDIT || softmenu[m].menuId == -MNU_MyAlpha))) {
      calcMode = CM_AIM;
      cursorFont = &standardFont;
      cursorEnabled = true;
      setSystemFlag(FLAG_ALPHA);
      refreshRegisterLine(AIM_REGISTER_LINE);
    } //JM ^^
*/

    if(numberOfItems <= 18) {
      dottedTopLine = false;
      if(catalog != CATALOG_NONE) {
        currentFirstItem = softmenuStack[0].firstItem = 0;
        setCatalogLastPos();
      }
    }
    else {
      dottedTopLine = true;
      yDotted = min(3, (numberOfItems + modulo(currentFirstItem - numberOfItems, 6))/6 - currentFirstItem/6) - 1;

      if(m >= NUMBER_OF_DYNAMIC_SOFTMENUS) { // Static softmenu
        item = 6 * (currentFirstItem / 6 + yDotted);
        if(                softmenu[m].softkeyItem[item]==0 && softmenu[m].softkeyItem[item+1]==0 && softmenu[m].softkeyItem[item+2]==0 && softmenu[m].softkeyItem[item+3]==0 && softmenu[m].softkeyItem[item+4]==0 && softmenu[m].softkeyItem[item+5]==0) {
          yDotted--;
        }

        item = 6 * (currentFirstItem / 6 + yDotted);
        if(yDotted >= 0 && softmenu[m].softkeyItem[item]==0 && softmenu[m].softkeyItem[item+1]==0 && softmenu[m].softkeyItem[item+2]==0 && softmenu[m].softkeyItem[item+3]==0 && softmenu[m].softkeyItem[item+4]==0 && softmenu[m].softkeyItem[item+5]==0) {
          yDotted--;
        }

        item = 6 * (currentFirstItem / 6 + yDotted);
        if(yDotted >= 0 && softmenu[m].softkeyItem[item]==0 && softmenu[m].softkeyItem[item+1]==0 && softmenu[m].softkeyItem[item+2]==0 && softmenu[m].softkeyItem[item+3]==0 && softmenu[m].softkeyItem[item+4]==0 && softmenu[m].softkeyItem[item+5]==0) {
          yDotted--;
        }
      }
    }

    char itemName[50];
    itemName[0] = 0;
    char showText[16];
    showText[0] = 0;
    videoMode_t vm = vmNormal;
    int8_t showCb = NOVAL;
    int16_t showValue = NOVAL;
    showText[0] = 0;
    int16_t oddNrPartnerForEven = 0;
    bool_t convUserMenu = false;

    if(m < NUMBER_OF_DYNAMIC_SOFTMENUS) { // Dynamic softmenu
      if(numberOfItems == 0) {
        for(x=0; x<6; x++) {
          showSoftkey("", x, 0, vmNormal, NOVAL, NOVAL, NOTEXT);
        }
      }
      else {
        uint8_t *ptr = getNthString(dynamicSoftmenu[m].menuContent, currentFirstItem);
        for(y=0; y<3; y++) {
          for(x=0; x<6; x++) {
            if((x & 1) == 0) {
              oddNrPartnerForEven = 0;
            }
            if(x + 6*y + currentFirstItem < numberOfItems) {
              if(*ptr != 0) {
                vm = vmNormal;
                showText[0] = 0;
                showCb = NOVAL;
                showValue = NOVAL;
                int16_t itemNr = userMenuItems[x + 6*y].item;
                stringCopy(itemName, (char *)ptr);
                //printf(">>>> %u %u %s %s \n", x, y, itemName, userMenuItems[x + 6*y].argumentName);
                switch(-softmenu[m].menuItem) {
                  case MNU_USRMENU:
                  case MNU_USRMENUS: {
                    vm = vmReverse;
                    break;
                  }
                  case MNU_MyMenu: {
                    //printf(">>>> MyMenu: %i %s : %s\n",itemNr, itemName, userMenuItems[x + 6*y].argumentName);
                    if(itemNr < 0) {
                     vm = vmReverse;       //No item name changes available for menu names
                    }
                    else {
                      convUserMenu = true;
                      if(userMenuItems[x + 6*y].argumentName[0] == 0) {
                        changeSoftKey(itemNr, itemName, &vm, &showCb, &showValue, showText);
                      }
                    }
                    break;
                  }
                  case MNU_MyAlpha: {
                    vm = (userAlphaItems[x + 6*y].item < 0) ? vmReverse : vmNormal;
                    itemNr = 0;             // set to 0 to clear the previous itemNr to prevent unrelated strikethroughs
                    break;
                  }
                  case MNU_DYNAMIC: {
                    //printf(">>>> User Menu: %i %s : %s\n",itemNr, itemName, userMenuItems[x + 6*y].argumentName);
                    itemNr = userMenus[currentUserMenu].menuItem[x + 6*y].item;
                    if(itemNr < 0) {
                     vm = vmReverse;       //No item name changes available for menu names
                    }
                    else {
                      convUserMenu = true;
                      if(userMenus[currentUserMenu].menuItem[x + 6*y].argumentName[0] == 0) {
                        changeSoftKey(itemNr, itemName, &vm, &showCb, &showValue, showText);
                      }
                    }
                    break;
                  }
                  case MNU_1STDERIV:
                  case MNU_2NDDERIV:
                  case MNU_MVAR: {
                    if(!compareString((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), indexOfItems[ITM_DRAW].itemSoftmenuName, CMP_NAME)) {
                      vm = vmReverse;
                    }
                    else if(!compareString((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), indexOfItems[ITM_DRAW_LU].itemSoftmenuName, CMP_NAME)) {
                      vm = vmReverse;
                    }
                    else if(!compareString((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), indexOfItems[MNU_GRAPHS].itemSoftmenuName, CMP_NAME)) {
                      vm = vmReverse;
                    }
                    else if(!compareString((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), indexOfItems[MNU_Solver_TOOL].itemSoftmenuName, CMP_NAME)) {
                      vm = vmReverse;
                    }
                    else if(!compareString((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), indexOfItems[MNU_Sf_TOOL].itemSoftmenuName, CMP_NAME)) {
                      vm = vmReverse;
                    }

//CHECKNOW check for the execution keybaord??
//CHECKNOW must be added: MNU_Solver_TOOL and MNU_Sf_TOOL

                    if(!compareString((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), indexOfItems[ITM_SETSIG2].itemSoftmenuName, CMP_NAME)) {
                      strcpy(itemName, figlabel((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), "", fnItemShowValue(ITM_SETSIG2)));
                    }
//CHECKNOW not needed in this place anymore??

                    char tmpC[16];
                    tmpC[0]=0;
                    xcopy(tmpC, allNamedVariables[currentSolverVariable - FIRST_NAMED_VARIABLE].variableName + 1, allNamedVariables[currentSolverVariable - FIRST_NAMED_VARIABLE].variableName[0]);
                    tmpC[ allNamedVariables[currentSolverVariable - FIRST_NAMED_VARIABLE].variableName[0]] = 0;
                    if(!compareString((char *)getNthString(dynamicSoftmenu[m].menuContent, x+6*y), tmpC, CMP_NAME)) {
                      strcpy(itemName, tmpC);
                      strcat(itemName, "*");
                    }
                    itemNr = 0;             // set to 0 to clear the previous itemNr to prevent unrelated strikethroughs
                    break;
                  }
                  case MNU_PROG:
                  case MNU_PROGS: {
                    itemNr = 0;             // set to 0 to clear the previous itemNr to prevent unrelated strikethroughs
                    vm = vmNormal;
                    break;
                  }
                  default: {
                    vm = vmNormal;
                    break;
                  }
                }




                if(convUserMenu) {                                                                 // user menus
                  // Activate the CONVERT magic to swap the arrows and move the midpoint
                  const int16_t softKeyIx  = (x^1) + 6*y;
                  const int16_t curMenu    = -softmenu[m].menuItem;
                  const int16_t itemNrPair = (curMenu == MNU_MyMenu)  ? userMenuItems[softKeyIx].item
                                          : (curMenu == MNU_DYNAMIC) ? userMenus[currentUserMenu].menuItem[softKeyIx].item
                                          : 0;
                  isOneOfAConvertPair(x, itemNr, &oddNrPartnerForEven);                            // side-effect: sets oddNrPartnerForEven
                  const bool_t  bothConfigurable = areBothConvertConfigurable(itemNr, itemNrPair);
                  const bool_t  standardPair     = isStandardPair(itemNr, itemNrPair);             // fixed table pair: direct conversion, plain rendering
                  const bool_t  areBothConv = bothConfigurable || standardPair;                    // draw as a pair: same configurable type, or genuine fixed partner (covers UT_NOT_CONFIGURABLE)
                  const bool_t  flag        = bothConfigurable && !standardPair;                   // configured (non-standard) pair: magic; standard fixed pair: plain
                  const bool_t  cond        = flag || ((x & 1) == 0) || (itemNr == oddNrPartnerForEven);
                  //printf(">>> softkey x=%d y=%d itemNr=%d menu=%d itemNrPair=%d areBothConv=%d flag=%d cond=%d odd=%d\n",x, y, itemNr, curMenu , itemNrPair, areBothConv, flag, cond, oddNrPartnerForEven);

                  if(areBothConv) {                                                                // CONV magic on softkey
                    if(getSystemFlag(FLAG_HPCONV)) { //swapped
                      //printf("SWAPPED DISPLAY\n");
                      changeSoftKey(conversionPartner(itemNrPair, NULL, NULL, NULL), itemName, &vm, &showCb, &showValue, showText);
                    }
                    showSoftkey2(cond, itemName, x, y, vm, showCb, showValue, showText, flag);
                  }

                  else {
                    //This section is for a single softkey on a user menu
                    if(isItemConversion(itemNr)) {                                                 // It is definately a single here
                      char s1[64];
                      strcpy(s1, indexOfItems[conversionPartner(itemNr, NULL, NULL, NULL)].itemSoftmenuName);
                      truncateAtArrow(s1);
                      char s2[64];
                      strcpy(s2, indexOfItems[itemNr].itemSoftmenuName);
                      truncateAtArrow(s2);
                      strcpy(itemName, s2);
                      strcat(itemName, STD_RIGHT_ARROW);
                      strcat(itemName, s1);
                      // expandAbbreviations(itemName); // expand all
                      compressConversionName(itemName); // keep E compressed
                      trimKey(itemName, getSystemFlag(FLAG_HPCONV)); // trim the combined key from the less important side relating to HPCONV, that is let the unit normally on the face of the key dominate
                    }
                    showSoftkey(itemName, x, y, vm, showCb, showValue, showText);
                  }
                }

                else {                                                                            // fall through for non-user menus
                  showSoftkey(itemName, x, y, vm, showCb, showValue, showText);
                }

                fnStrikeOutIfNotCoded(itemNr, x, y);
                fnStrikeThroughIfNA(itemNr, x, y);
              }


              ptr += stringByteLength((char *)ptr) + 1;
            }
          }
        }
      }
      if(softmenu[m].menuItem == -MNU_MVAR && (currentSolverStatus & SOLVER_STATUS_USES_FORMULA) && (currentSolverStatus & SOLVER_STATUS_INTERACTIVE)) {
        showEquation(currentFormula, 0, EQUATION_NO_CURSOR, false, NULL, NULL);
      }
    }
    else {  //normal (not Dynamic) softmenu
      const int16_t *softkeyItem = softmenu[m].softkeyItem + currentFirstItem;
      char itemName[16];
      for(y=currentFirstItem/6; y<=min(currentFirstItem/6+2, numberOfItems/6); y++, softkeyItem+=6) {
        for(x=0; x<6; x++) {
          if(softkeyItem + x >= softmenu[m].softkeyItem + numberOfItems) {
            item = ITM_NULL;
          }
          else {
            item = softkeyItem[x];
          }
          changeSoftKey(item, itemName, &vm, &showCb, &showValue, showText);

          #if defined(OPTION_UNIT_ALGEBRA)
          if(item == ITM_UNITOP) {                                               // a UNITS menu cell: the label is the unit, the row shows the operation
            const unitsMenu_t *unitsHere = unitsMenuOf(-softmenu[m].menuItem);
            if(unitsHere != NULL) {
              const int16_t unitPos = (y / 3) * 6 + x;
              itemName[0] = 0;
              if(unitPos >= unitsHere->count) {
                item = ITM_NULL;
              }
              else {
                if(y % 3 == 1) {
                  stringCopy(itemName, STD_RIGHT_ARROW);                         // f converts to the unit
                }
                else if(y % 3 == 2) {
                  stringCopy(itemName, "/");                                     // g divides by the unit
                }
                stringCopy(itemName + stringByteLength(itemName), masterUnits[unitsHere->units[unitPos]].symbol);
              }
            }
          }
          else if(item == ITM_UNITPFX && softmenu[m].menuItem == -MNU_U_PREFIX) {  // an SI prefix cell: the label is the prefix, the row shows what it does.
            const int16_t cell = (y / 3) * 6 + x;                                // Outside its own menu the cell index means nothing, and the catalogue needs its name
            itemName[0] = 0;
            if(cell >= unitPrefixMenuCount() || y % 3 == 2) {                    // no third row here: a prefix is set or converted to, never divided by
              item = ITM_NULL;
            }
            else {
              if(y % 3 == 1) {
                stringCopy(itemName, STD_RIGHT_ARROW);                           // f re-expresses the same quantity in this prefix
              }
              stringCopy(itemName + stringByteLength(itemName), unitPrefixLabelOfSlot(unitPrefixSlotOfCell((uint8_t)cell)));
            }
          }
          #endif // OPTION_UNIT_ALGEBRA


          if(item < 0) { // item is softmenu name
            int16_t menu = 0;
            while(softmenu[menu].menuItem != 0) {
              if(softmenu[menu].menuItem == item) {
                break;
              }
              menu++;
            }

            if(item == -MNU_ASN_N && calcModel == USER_C47 && !(softmenu[m].menuItem == -MNU_MENU || softmenu[m].menuItem == -MNU_MENUS)) {
              showSoftkey(STD_SIGMA "+ KEY", x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(item == -MNU_ASN_N && isR47FAM  && !(softmenu[m].menuItem == -MNU_MENU || softmenu[m].menuItem == -MNU_MENUS)) {
              showSoftkey(STD_BOX " KEY", x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(item == -MNU_HOME || item == -MNU_PFN ) {  //softmenu[menu].menuItem == 0, or does not exist
              showSoftkey(indexOfItems[-item].itemSoftmenuName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(softmenu[m].menuItem == -MNU_MENU || softmenu[m].menuItem == -MNU_MENUS) {
              showSoftkey(indexOfItems[-item].itemCatalogName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(softmenu[menu].menuItem == 0) {
              sprintf(errorMessage, "In function showSoftmenuCurrentPart: softmenu ID %" PRId16 " not found!", item);
              displayBugScreen(errorMessage);
            }
            else if(softmenu[menu].menuItem == -MNU_ALPHA_OMEGA && alphaCase == AC_UPPER) {
              showSoftkey(indexOfItems[MNU_ALPHA_OMEGA].itemSoftmenuName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(softmenu[menu].menuItem == -MNU_ALPHA_OMEGA && alphaCase == AC_LOWER) {
              showSoftkey(indexOfItems[MNU_alpha_omega].itemSoftmenuName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(softmenu[menu].menuItem == -MNU_ALPHAINTL && alphaCase == AC_UPPER) {
              showSoftkey(indexOfItems[MNU_ALPHAINTL].itemSoftmenuName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(softmenu[menu].menuItem == -MNU_ALPHAINTL && alphaCase == AC_LOWER) {
              showSoftkey(indexOfItems[MNU_ALPHAintl].itemSoftmenuName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);
            }
            else if(softmenu[menu].menuItem == -MNU_PRINTER) {
              showSoftkey(indexOfItems[MNU_PRINTER].itemSoftmenuName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, showText);
            }
            else {
              #if defined(INLINE_TEST)
                if(softmenu[menu].menuItem == -MNU_INL_TST) {
                  showSoftkey(/*STD_omicron*/STD_SPACE_3_PER_EM, x, y-currentFirstItem/6, vmNormal, NOVAL, NOVAL, NOTEXT);
                }
                else {
              #endif // INLINE_TEST
              //MAIN SOFTMENU DISPLAY
              showSoftkey(indexOfItems[-softmenu[menu].menuItem].itemSoftmenuName, x, y-currentFirstItem/6, vmReverse, NOVAL, NOVAL, NOTEXT);

              // Indicate a 'heading' by using a self-referring menu name, i.e. MODE in gG# of MODE will make it greyed out
              //if(currentMenu() == item) {
              //  diagonalsOnTop(KEY_X[x], KEY_X[x+1], 217 - SOFTMENU_HEIGHT * y, 217 - SOFTMENU_HEIGHT * y + SOFTMENU_HEIGHT, vmReverse);
              //}

              #if defined(INLINE_TEST)
                }
              #endif // INLINE_TEST

            }
          } //softmenu


          else if(softmenu[m].menuItem == -MNU_SYSFL) {                                         //JMvv add radiobuttons to standard flags
            if(indexOfItems[item].itemCatalogName[0] != 0) {
              if(isSystemFlagWriteProtected(indexOfItems[item].param)) {
                showSoftkey(changeDotAndIJ(item, indexOfItems[item].itemCatalogName),  x, y-currentFirstItem/6, vmNormal, showCb, getSystemFlag(indexOfItems[item].param), NOTEXT);
              }
              else {
                showSoftkey(changeDotAndIJ(item, indexOfItems[item].itemCatalogName),  x, y-currentFirstItem/6, vmNormal, getSystemFlag(indexOfItems[item].param) ?  CB_TRUE : CB_FALSE, NOVAL, NOTEXT);
              }
            }
          }                                                                      //JM^^

          else if(softmenu[m].menuItem == -MNU_TAMFLAG && indexOfItems[item].itemCatalogName[0] != 0 && indexOfItems[item].func == fnGetSystemFlag) {                                         //JMvv add radiobuttons to standard flags
            showSoftkey(indexOfItems[item].itemCatalogName,  x, y-currentFirstItem/6, vmNormal, getSystemFlag(indexOfItems[item].param) ?  CB_TRUE : CB_FALSE, NOVAL, NOTEXT);
          }                                                                      //JM^^

          else if(softmenu[m].menuItem == -MNU_ALPHA && calcMode == CM_PEM && item == ITM_ASSIGN) {
            // do nothing
          }

          else if(item > 0 && indexOfItems[item].itemSoftmenuName[0] != 0) { // softkey
            if( isItemConversion(item)) {
              char www[64];
              //This section is for the softkey text for fixed menu pairs in the CONV menu including the magic
              fullConvSoftMenuItemNameInclHPCONV(item, www);
              //expandAbbreviations(www); //full expansion
              //showSoftkey2 includes a call to compressConversionName() keep E compressed
              showSoftkey2(true, www, x, y-currentFirstItem/6, vmNormal, showCb, showValue, showText, false);
              //The old system using indexOfItems[] directly, not working anymore since the second text part is removed to save bytes
              //showSoftkey2(true, indexOfItems[/*getSystemFlag(FLAG_HPCONV) ? conversionPartner(item, NULL, NULL, NULL) : */item].itemSoftmenuName, x, y-currentFirstItem/6, vmNormal, showCb, showValue, showText, false);
            }

            else {
              if( (softmenu[m].menuItem == -MNU_FCNS || softmenu[m].menuItem == -MNU_FCNS_EIM || softmenu[m].menuItem  == -MNU_CONST) || //CONST is a normal menu not a catalog, but we expect the catalog to be treated as a catalog. //The same could be a problem with any of the generated catalogs (MNU_SYSFL, MNU_alpha_INTL, MNU_alpha_intl, )
                 ((softmenu[m].menuItem == -MNU_IO   || softmenu[m].menuItem  == -MNU_PFN  ) && (item == ITM_STOCFG || item == ITM_RCLCFG))) { //do not display "Config"
                stringCopy(itemName, changeDotAndIJ(item, indexOfItems[item].itemCatalogName));
              }
              showSoftkey(itemName, x, y-currentFirstItem/6, vm, showCb, showValue, showText);
            }


            //softkey modifications

            if((getSystemFlag(FLAG_G_DOUBLETAP) && (BLOCK_DOUBLEPRESS_MENU(softmenu[m].menuItem, x, y))) ||           // Indicate disabled double tap
               (softmenu[m].menuItem == -MNU_TIMERF && y == 0)) {                           // If stopwatch is open
              int16_t yStrokeA = SCREEN_HEIGHT - (y-currentFirstItem/6)*23 - 1;
              int16_t xStrokeA=x*67 + 66 -12;
              plotline1(xStrokeA +2+4, yStrokeA -16-3-1, xStrokeA +2+4+5-1, yStrokeA -16-3+5);
            }
          }

          if(softmenu[m].menuItem == -MNU_TIMERF && y == 0) {
            char tmpp[16];
            tmpp[0] = 0;
            char tmpq[16];
            tmpq[0] = 0;
            switch(item) {
              case ITM_TIMER_SIGMA_T: sprintf(tmpq, "%s", "[" STD_SIGMA "+]");     break;
              case ITM_TIMER_SIGMA_L: sprintf(tmpq, "%s", "[+]");                  break;
              case ITM_TIMER_R_T    : sprintf(tmpq, "%s", "[ENTER]");              break;
              case ITM_TIMER_R_L    : sprintf(tmpq, "%s", "[.]");                  break;
              case ITM_TIMER_R_S    :
              case ITM_STOP         : sprintf(tmpq, "%s", "[R/S]");                break;
              case ITM_TIMER_RESET  : sprintf(tmpq, "%s", "[" STD_LEFT_ARROW "]"); break;
              default:break;
            }
            int16_t x1, y1, x2, y2;
            if(initSoftkeyCoordinates(tmpq, x, 2, &x1, &x2, &y1, &y2)) {
              showKey(tmpq, x1, x2, y1, y2, vmNormal, false, NOVAL, NOVAL, tmpp);
              diagonalsOnTop(x1, x2, y1, y2, vmNormal);
            }
          }

          fnStrikeOutIfNotCoded(item, x, y - currentFirstItem / 6);
          fnStrikeThroughIfNA(item, x, y - currentFirstItem / 6);
        }
      }


      if(softmenu[m].menuItem == -MNU_EQN) {
        showEquation(currentFormula, 0, EQUATION_NO_CURSOR, false, NULL, NULL);
        dottedTopLine = (numberOfFormulae >= 2);
        yDotted = 2;
      }
      int16_t currentMenu = softmenu[m].menuItem;
      if((currentMenu == -MNU_EQ_EDIT) || ((calcMode == CM_EIM) && ((currentMenu == -MNU_EIMCATALOG) || (currentMenu == -MNU_CHARS)))){
        bool_t cursorShown;
        bool_t rightEllipsis;
        while(1) {
          showEquation(EQUATION_AIM_BUFFER, yCursor, xCursor, true, &cursorShown, &rightEllipsis);
          if(cursorShown) {
            break;
          }
          if(yCursor > xCursor) {
            --yCursor;
          }
          else {
            ++yCursor;
          }
        }
        if(!rightEllipsis && yCursor > 0) {
          do {
            --yCursor;
            showEquation(EQUATION_AIM_BUFFER, yCursor, xCursor, true, &cursorShown, &rightEllipsis);
            if((!cursorShown) || rightEllipsis) {
              ++yCursor;
              break;
            }
          } while(yCursor > 0);
        }
        showEquation(EQUATION_AIM_BUFFER, yCursor, xCursor, false, NULL, NULL);
      }
      if( (softmenu[m].menuItem == -MNU_Sfdx || softmenu[m].menuItem == -MNU_Solver_TOOL || softmenu[m].menuItem == -MNU_Sf_TOOL || softmenu[m].menuItem == -MNU_GRAPHS)
       && (currentSolverStatus & SOLVER_STATUS_USES_FORMULA) && (currentSolverStatus & SOLVER_STATUS_INTERACTIVE)) {
        showEquation(currentFormula, 0, EQUATION_NO_CURSOR, false, NULL, NULL);
      }
    }

    if(0 <= yDotted && yDotted <= 2) {
      yDotted = 217 - SOFTMENU_HEIGHT * yDotted;

      if(dottedTopLine && (!GRAPHMODE || softmenu[m].menuItem == -MNU_PLOT_FUNC)) {
        menuTopLineY     = yDotted;
        menuTopLineShown = true;
        menuTopLineMenu  = currentMenu();
        showMenuTopLine();
      }
    }
    showShiftState(); //JM
  }
}





                                                              //JM ^^



  /* Pushes a new softmenu on the softmenu stack.
   *
   * \param[in] softmenuId Softmenu ID
   */
  static void pushSoftmenu(int16_t softmenuId) {
    int i;
    int16_t userMenuId;

    #if defined(PC_BUILD)
      char tmp[300];
      sprintf(tmp, ">>> ...... pushing id:%d name:%s\n", softmenuId, indexOfItems[-softmenu[softmenuId].menuItem].itemSoftmenuName); jm_show_comment(tmp);
    #endif // PC_BUILD
    if(softmenu[softmenuId].menuItem == -MNU_DYNAMIC) {
      userMenuId = currentUserMenu;
    }
    else {
      userMenuId = 0;
    }
    if((softmenuStack[0].softmenuId == softmenuId) && (softmenuStack[0].userMenuId == userMenuId)) {   // The menu to push on the stack is already displayed
      return;
    }

    for(i=0; i<SOFTMENU_STACK_SIZE; i++) { // Searching the stack for the menu to push on the stack
      if((softmenuStack[i].softmenuId == softmenuId) && (softmenuStack[i].userMenuId == userMenuId)) { // if found, remove it

        if(!catalog) {                                                                                 //remember the page number if the menu you are opening was already open and in the stack
          if(!getSystemFlag(FLAG_MNUp1) && (calcMode == CM_NORMAL || calcMode == CM_NIM)) {
            lastCatalogPosition[CATALOG_NONE] = softmenuStack[i].firstItem;
            calcMode = softmenuStack[i].calcMode;
          } else {
            lastCatalogPosition[CATALOG_NONE] = 0;
          }
        }
        xcopy(softmenuStack + 1, softmenuStack, i * sizeof(softmenuStack_t));                          // Remove it by lifting the stack to cover the existing entry i
        break;
      }
    }

    if(i == SOFTMENU_STACK_SIZE) { // The menu to push was not found on the stack
      softmenuCloseHandler(softmenu[softmenuStack[SOFTMENU_STACK_SIZE - 1].softmenuId].menuItem); // the bottom entry falls off the full stack, so its close handler runs before the shift overwrites it
      xcopy(softmenuStack + 1, softmenuStack, (SOFTMENU_STACK_SIZE - 1) * sizeof(softmenuStack_t)); // shifting the entire stack
    }


    softmenuStack[0].softmenuId = softmenuId;
    softmenuStack[0].firstItem = lastCatalogPosition[catalog];
    lastCatalogPosition[CATALOG_NONE] = 0;                                                             // a page taken from the stack above is for this softmenu only, not for the next one pushed
    softmenuStack[0].userMenuId = userMenuId;
    softmenuStack[0].calcMode = calcMode;


    if((softmenu[softmenuId].menuItem == -MNU_CONVCHEF || softmenu[softmenuId].menuItem == -MNU_CONVV) &&
      ((menu(1) == -MNU_UNITCONV) ||
       ((menu(1) == -MNU_MENUS || menu(1) == -MNU_USRMENUS) && menu(2) == -MNU_CATALOG) )
      ) {
      softmenuStack[0].firstItem = getSystemFlag(FLAG_US) ? 18 : 0;
    }


    const int16_t *retainedPage = retainedPageSlot(softmenu[softmenuId].menuItem);
    const int16_t numItems = (softmenuId < NUMBER_OF_DYNAMIC_SOFTMENUS ? dynamicSoftmenu[softmenuId].numItems : softmenu[softmenuId].numItems);
    if(retainedPage != NULL && *retainedPage >= 0 && *retainedPage < numItems) {   // a retained-page softmenu opens on its own last page, whatever FLAG_MNUp1 is; a page it does not have is ignored
      softmenuStack[0].firstItem = *retainedPage;
    }

    doRefreshSoftMenu = true;     //dr
  }



  void popSoftmenu(void) {
    screenUpdatingMode &= ~(SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME);
    setScreenUpdateFromMenu(currentMenu(), closeMenu);
    const bool_t closesExponentMenu = currentMenu() == -MNU_EEXPFX;   // the EEX key opens this menu during number entry, and the entry continues after it
    softmenuCloseHandler(currentMenu());                 // the top menu is leaving the stack, so its close handler runs before the shift drops it

    xcopy(softmenuStack, softmenuStack + 1, (SOFTMENU_STACK_SIZE - 1) * sizeof(softmenuStack_t)); // shifting the entire stack
    memset(softmenuStack + SOFTMENU_STACK_SIZE - 1, 0, sizeof(softmenuStack_t)); // Put MyMenu in the last stack element

    doRefreshSoftMenu = true;     //dr

    if(softmenuStack[0].softmenuId == 0 && calcMode == CM_AIM) { // MyMenu displayed and in AIM
      softmenuStack[0].softmenuId = 1; // MyAlpha
    }
    else if(softmenuStack[0].softmenuId == 1 && calcMode != CM_AIM) { // MyAlpha displayed and not in AIM
      softmenuStack[0].softmenuId = 0; // MyMenu
    }
    if(softmenuStack[0].softmenuId == 0 && getSystemFlag(FLAG_BASE_HOME) && calcMode != CM_AIM) {
      showSoftmenu(-MNU_HOME); // must PUSH HOME to base here; not changeToHOME() which only re-points
    }
    else if(softmenuStack[0].softmenuId == 0 && getSystemFlag(FLAG_BASE_MYM) && calcMode != CM_AIM) {
      //softmenuStack[0].softmenuId = 0;                                                       //already 0, not needed to change
    }
    else if(softmenuStack[0].softmenuId == 1 && calcMode == CM_AIM) {
      changeToALPHA();
    }

    softmenuStack[0].calcMode = calcMode;


//Completely remove the resetting of menu page numbers when menu items are POPPED. When new menu pages are opened, it still always defaults to p1 though.
//    switch(-currentMenu()) {               //reset menu base point only if not MODE & DISP & Graphs menus, otherwise all menues reset to p1
//      case MNU_MODE   :
//      case MNU_PREF   :                    //(see "do not drop out of SYSFLG" in keyboard.c)
//      case MNU_DISP   :
//      case MNU_PLOT_FUNC   : break;
//      default: {
//        softmenuStack[0].firstItem = 0;
//        break;
//      }
//    }

    enterAsmModeIfMenuIsACatalog(softmenu[softmenuStack[0].softmenuId].menuItem, closesExponentMenu);

    if(softmenu[softmenuStack[0].softmenuId].menuItem == -MNU_MVAR) {
      setSystemFlag(FLAG_VMDISP);
    }
    else {
      clearSystemFlag(FLAG_VMDISP);
    }

    if(softmenu[softmenuStack[0].softmenuId].menuItem == -MNU_DYNAMIC) {
      currentUserMenu = softmenuStack[0].userMenuId;
    }

    #if defined(PC_BUILD)
      jm_show_calc_state("popped");
      char tmp[300]; sprintf(tmp, ">>> ...... popped into [0]: Id:%d Name:%s\n", softmenuStack[0].softmenuId, indexOfItems[-softmenu[softmenuStack[0].softmenuId].menuItem].itemSoftmenuName);
      jm_show_comment(tmp);
    #endif // PC_BUILD
  }


  bool_t setCurrentUserMenu(int16_t item, char* funcParam) {
    if(item == -MNU_DYNAMIC) {
      for(uint32_t i = 0; i < numberOfUserMenus; ++i) {
        if(compareString(funcParam, userMenus[i].menuName, CMP_NAME) == 0) {
            currentUserMenu = i;
            return true;
        }
      }
    }
    return false;
  }


  bool_t createHOME(void) {
    return createUserMenuFromList("HOME", menu_HOME, 170);
  }

  bool_t createPFN(void) {
    return createUserMenuFromList("P.FN", menu_MyPFN, 171);
  }



  static void changeToHOME(void) {
    if(!setCurrentUserMenu(-MNU_DYNAMIC, "HOME")) {
      showSoftmenu(-MNU_HOME);
    }
  }

  static void changeToPFN(void) {
    if(!setCurrentUserMenu(-MNU_DYNAMIC, "P.FN")) {
      showSoftmenu(-MNU_PFN);
    }
  }

  void changeToALPHA(void) {
    showSoftmenu(-MNU_ALPHA);
  }


  int16_t menu(uint8_t n) {
    if(softmenu[softmenuStack[n].softmenuId].menuItem == -MNU_DYNAMIC && compareString("HOME", userMenus[currentUserMenu].menuName, CMP_NAME) == 0) {
       return -MNU_HOME;
    }
    else if(softmenu[softmenuStack[n].softmenuId].menuItem == -MNU_DYNAMIC && compareString("P.FN", userMenus[currentUserMenu].menuName, CMP_NAME) == 0) {
       return -MNU_PFN;
    }
    else {
       return softmenu[softmenuStack[n].softmenuId].menuItem;
    }
  }

  int16_t currentMenu(void) {
    return menu(0);
  }


  bool_t isAlphaSubmenu(uint8_t n) {
    return menu(n) == -MNU_MyAlpha ||
            menu(n) == -MNU_ALPHA_OMEGA ||
            menu(n) == -MNU_alpha_omega ||
            menu(n) == -MNU_ALPHAMATH ||
            menu(n) == -MNU_ALPHAMISC ||
            menu(n) == -MNU_ALPHAINTL ||
            menu(n) == -MNU_ALPHAintl;
  }



  void removeUserMenuFromStack(int16_t userMenuId) {
    int i;
    bool_t all = (userMenuId == numberOfUserMenus ? 1 : 0);

    for(i=0; i<SOFTMENU_STACK_SIZE; i++) { // Searching the stack for the user menu to remove from the stack
      #if defined(PC_BUILD) && (VERBOSE_LEVEL > 0)
        printf("*** Id %d item %d menuItem %d userMenuId %d\n", userMenuId, i, softmenu[softmenuStack[i].softmenuId].menuItem, softmenuStack[i].userMenuId);
      #endif
      if(softmenu[softmenuStack[i].softmenuId].menuItem == -MNU_DYNAMIC) {
        if((softmenuStack[i].userMenuId == userMenuId) || all==true) { // if found, remove it
          #if defined(PC_BUILD) && (VERBOSE_LEVEL > 0)
            printf("*** Remove userMenuId %d\n", softmenuStack[i].userMenuId);
          #endif // PC_BUILD
          softmenuCloseHandler(softmenu[softmenuStack[i].softmenuId].menuItem); // this entry is leaving the stack, so its close handler runs before the shift drops it
          xcopy(softmenuStack + i, softmenuStack + i + 1, (SOFTMENU_STACK_SIZE - i) * sizeof(softmenuStack_t));
          softmenuStack[SOFTMENU_STACK_SIZE - 1].softmenuId = 0;  // Put MyMenu in the last stack element
          softmenuStack[SOFTMENU_STACK_SIZE - 1].firstItem = 0;
          softmenuStack[SOFTMENU_STACK_SIZE - 1].userMenuId = 0;
          softmenuStack[SOFTMENU_STACK_SIZE - 1].calcMode = 0;
          i--;
        }
        else if(softmenuStack[i].userMenuId > userMenuId) { // adjust other menuIDs             //this makes no sense!!
          softmenuStack[i].userMenuId--;
        }
      }
    }
    if(softmenuStack[0].softmenuId == 0 && getSystemFlag(FLAG_BASE_HOME) && calcMode != CM_AIM) {
      showSoftmenu(-MNU_HOME); // must PUSH HOME to base here; not changeToHOME() which only re-points
    }
  }


  void removeMenuFromStack(int16_t userMenuId) {
    for(int i=SOFTMENU_STACK_SIZE-1; i>=0; i--) { // Searching the stack for specified menu (JM: reversed action to prevent a possible endless loop +1, -1, ...)
      //printf("-%1i-",i);
      if(menu(i) == userMenuId) { // if found, remove it
        softmenuCloseHandler(menu(i));                   // this entry is leaving the stack, so its close handler runs before the shift drops it
        xcopy(softmenuStack + i, softmenuStack + i + 1, (SOFTMENU_STACK_SIZE - i - 1) * sizeof(softmenuStack_t));
        memset(softmenuStack + SOFTMENU_STACK_SIZE - 1, 0, sizeof(softmenuStack_t)); // Put MyMenu in the last stack element
        doRefreshSoftMenu = true;
        //printf("Blanking %i: %i %s | %i %s\n",i, softmenu[softmenuStack[i].softmenuId].menuItem, indexOfItems[abs(softmenu[softmenuStack[i].softmenuId].menuItem)].itemCatalogName, menu(i), indexOfItems[abs(menu(i))].itemCatalogName);
      }
    }
  }


  void extractPFNMenus(void) {
    for(int ii=SOFTMENU_STACK_SIZE-1; ii>=0; ii--) { // Searching the stack for specified menu
      //printf("+%1i+",ii);
      if(softmenuStack[ii].calcMode == CM_PEM || menu(ii) == -MNU_PFN) {
        //printf("Removing %i: %i %s | %i %s\n",ii, softmenu[softmenuStack[ii].softmenuId].menuItem, indexOfItems[abs(softmenu[softmenuStack[ii].softmenuId].menuItem)].itemCatalogName, menu(ii), indexOfItems[abs(menu(ii))].itemCatalogName);
        removeMenuFromStack(menu(ii));
      }
    }
  }


  void showSoftmenu(int16_t id) {
    int16_t m;

    #if defined(OPTION_IR_PRINTING)
      if(!tam.mode) {
        printTrace(id, NOPARAM);
      }
    #endif //OPTION_IR_PRINTING

    #if defined(PC_BUILD)
      char tmp[200];
      sprintf(tmp, "ShowSoftmenu: opening Softmenu, item=%i %s\n", currentMenu(), indexOfItems[currentMenu() > 0 ? currentMenu() : -currentMenu()].itemSoftmenuName);
      jm_show_comment(tmp);
    #endif // PC_BUILD

    #if !defined(INLINE_TEST)
      if(id == -MNU_INL_TST) {
        return;
      }
    #endif // !INLINE_TEST

    screenUpdatingMode &= ~(SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME);
    setScreenUpdateFromMenu(id, openMenu);


    //* *** List of exceptions, fixed menu call finds and opens the equivalent underlying dynamic menu (P.fN and HOME are now user populated, in the user menu space)
    if(id == -MNU_HOME) {
      if(!setCurrentUserMenu(-MNU_DYNAMIC, "HOME")) {
        if(!createHOME()) {
          return;
        }
      }
      id = -MNU_DYNAMIC;
    }
    else if(id == -MNU_PFN) {
      if(!setCurrentUserMenu(-MNU_DYNAMIC, "P.FN")) {
        if(!createPFN()) {
          return;
        }
      }
      id = -MNU_DYNAMIC;
    }

    enterAsmModeIfMenuIsACatalog(id, false);

    if(id == 0) {
      displayBugScreen(bugScreenIdMustNotBe0);
      return;
    }
   if((softmenu[softmenuStack[0].softmenuId].menuItem == id) && (softmenuStack[0].softmenuId >= NUMBER_OF_DYNAMIC_SOFTMENUS) && !catalog) {   // The menu to push on the stack is already displayed and current, so just change back to p1
     softmenuStack[0].firstItem = 0;
     return;
   }

    screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;

    if(id == -MNU_ALPHAINTL && alphaCase == AC_LOWER) { // alphaINTL
      id = -MNU_ALPHAintl;
    }
    else if(id == -MNU_ALPHA_OMEGA && alphaCase == AC_LOWER) { // alpha...omega
      id = -MNU_alpha_omega;
    }

    else if( ((id == -MNU_Solver      ||
               id == -MNU_Grapher     ||
               id == -MNU_Sf          ||
               id == -MNU_Sf_TOOL     ||
               id == -MNU_Solver_TOOL ||
               id == -MNU_1STDERIV    ||
               id == -MNU_2NDDERIV) && numberOfFormulae >= 1)
               ||
              (id == -MNU_MVAR && (currentSolverStatus & SOLVER_STATUS_INTERACTIVE) && !(currentSolverStatus & SOLVER_STATUS_USES_FORMULA) && (currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_INTEGRATE)
           ) {

      int32_t numberOfVars = -1;
      uint8_t *varList = NULL;
      if(id != -MNU_MVAR) {
        currentSolverStatus = SOLVER_STATUS_USES_FORMULA | SOLVER_STATUS_INTERACTIVE;
        currentMvarLabel = INVALID_VARIABLE;
      }
      switch(-id) {
        case MNU_Grapher: {
          currentSolverStatus &= ~SOLVER_STATUS_EQUATION_MODE;
          currentSolverStatus |= SOLVER_STATUS_EQUATION_GRAPHER;
          break;
        }
        case MNU_Solver_TOOL:
        case MNU_Solver: {
          currentSolverStatus &= ~SOLVER_STATUS_EQUATION_MODE;
          currentSolverStatus |= SOLVER_STATUS_EQUATION_SOLVER;
          break;
        }
        case MNU_Sf_TOOL:
        case MNU_Sf: {
          currentSolverStatus &= ~SOLVER_STATUS_EQUATION_MODE;
          currentSolverStatus |= SOLVER_STATUS_EQUATION_INTEGRATE;
          break;
        }
        case MNU_1STDERIV: {
          currentSolverStatus &= ~SOLVER_STATUS_EQUATION_MODE;
          currentSolverStatus |= SOLVER_STATUS_EQUATION_1ST_DERIVATIVE;
          break;
        }
        case MNU_2NDDERIV: {
          currentSolverStatus &= ~SOLVER_STATUS_EQUATION_MODE;
          currentSolverStatus |= SOLVER_STATUS_EQUATION_2ND_DERIVATIVE;
          break;
        }
      }
      cachedDynamicMenu = 0;
      if(id == -MNU_MVAR) {
        for(int m = 0; m < NUMBER_OF_DYNAMIC_SOFTMENUS; ++m) {
          if(softmenu[m].menuItem == -MNU_MVAR) {
            initVariableSoftmenu(m);
            varList = dynamicSoftmenu[m].menuContent;
            if(varList != NULL) {
              (getNthString(varList, dynamicSoftmenu[m].numItems))[0] = 0;  // lands in the extra byte _dynmenuConstructMVars allocates
            }
            break;
          }
        }
        if(varList == NULL) {
          displayBugScreen("In function showSoftmenu: MVAR not found!");
          varList = (uint8_t *)"\0";
        }
      }
      else {
        // MVAR: Use the scratch area at the end of tmpString (as per _dynmenuConstructMVars) to leave aimBuffer be, as it interferes with PEM
        //   where it holds the pending step entry, and a leftover aimBuffer token there makes the next insert delete the current step.
        parseEquation(currentFormula, EQUATION_PARSER_MVAR, tmpString + TMP_STR_LENGTH - AIM_BUFFER_LENGTH, tmpString);
        varList = (uint8_t *)tmpString;
      }

      if(id != -MNU_Solver_TOOL && id != -MNU_Sf_TOOL) {
        id = -MNU_MVAR;
      }
      while((getNthString(varList, ++numberOfVars))[0] != 0) {
      }

      if(numberOfVars > 12) {
        displayCalcErrorMessage(ERROR_EQUATION_TOO_COMPLEX, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          moreInfoOnError("In function showSoftmenu:", "there are more than 12 variables in this equation!", NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
      else if( ( ((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_INTEGRATE) ||
                 ((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_SOLVER) ||
                 ((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_GRAPHER)
               ) && numberOfVars == 1) {
        currentSolverVariable = findOrAllocateNamedVariable((char *)getNthString(varList, 0));
      }
      else if((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_1ST_DERIVATIVE || (currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_2ND_DERIVATIVE) {
        if((getNthString(varList, 1))[0] == 0) {
          currentSolverVariable = findOrAllocateNamedVariable((char *)getNthString(varList, 0));
          reallyRunFunction(ITM_STO, currentSolverVariable);
          saveForUndo();
          if((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_1ST_DERIVATIVE) {
            fn1stDerivEq(NOPARAM);
          }
          else {
            fn2ndDerivEq(NOPARAM);
          }
        }
      }

    }
    else if(id == -MNU_ADV || id == -MNU_EQN) {
      currentSolverStatus &= ~SOLVER_STATUS_INTERACTIVE;
      removeMenuFromStack(-MNU_MVAR);
    }

    else if(id == -MNU_GRAPHS) {
      currentSolverStatus &= ~SOLVER_STATUS_EQUATION_MODE;
      currentSolverStatus |= SOLVER_STATUS_EQUATION_GRAPHER;
    }

    else if(currentSolverVariable == INVALID_VARIABLE) {
      if(id == -MNU_Sf_TOOL    ||
         id == -MNU_Sf         ||
         id == -MNU_Solver     ||
         id == -MNU_Grapher    ||
         id == -MNU_Solver_TOOL||
         id == -MNU_1STDERIV   ||
         id == -MNU_2NDDERIV     ) {
        id = -MNU_EQN;
        displayCalcErrorMessage(ERROR_VARIABLE_NOT_SELECTED, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          moreInfoOnError("In function showSoftmenu:", "The solver/integrator variable is not selected. Refusing access to Tools/Solver menu prior to variable selected!", NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
    }

    m = 0;
    while(softmenu[m].menuItem != 0) {
      if(softmenu[m].menuItem == id) {
        if(!tam.mode) {
//Removed, as it it is clearly seems a relic of a previous incarnation! JM 2025-03-07. Originates from Martin in 2020, clearly prior to many many other changes
//          softmenuStack[0].firstItem = lastCatalogPosition[catalog];
        }
        break;
      }
      m++;
    }

    if(softmenu[m].menuItem == 0) {
      sprintf(errorMessage, "In function showSoftmenu: softmenu %" PRId16 " not found!", id);
      displayBugScreen(errorMessage);
    }
    else {
      if(tam.mode || (calcMode == CM_ASSIGN && tam.alpha)) {
        numberOfTamMenusToPop++;
      }
      pushSoftmenu(m);
      if(id == -MNU_MVAR) {
        setSystemFlag(FLAG_VMDISP);
      }
      else {
        clearSystemFlag(FLAG_VMDISP);
      }
    }
  }



  void setCatalogLastPos(void) {
    lastCatalogPosition[catalog] = (catalog ? softmenuStack[0].firstItem : 0);

    if(catalog == CATALOG_AINT) {
      lastCatalogPosition[CATALOG_aint] = softmenuStack[0].firstItem;
    }
    else if(catalog == CATALOG_aint) {
      lastCatalogPosition[CATALOG_AINT] = softmenuStack[0].firstItem;
    }

    int16_t *retainedPage = retainedPageSlot(softmenu[softmenuStack[0].softmenuId].menuItem);
    if(retainedPage != NULL) {                                         // menuUp() and menuDown() call this after every page change
      *retainedPage = softmenuStack[0].firstItem;
    }
  }

  bool_t currentSoftmenuScrolls(void) {
    int16_t menuId = softmenuStack[0].softmenuId;
    return (menuId > 1 &&
      (   (menuId <  NUMBER_OF_DYNAMIC_SOFTMENUS && dynamicSoftmenu[menuId].numItems > 18)
       || (menuId >= NUMBER_OF_DYNAMIC_SOFTMENUS &&        softmenu[menuId].numItems > 18)));
  }

  bool_t isAlphabeticSoftmenu(void) {
    return isAlphaSubmenu(0);
  }

  bool_t isJMAlphaSoftmenu(int16_t menuId) {                   //JM
    int16_t menuItem = softmenu[menuId].menuItem;
    switch(menuItem) {
      case -MNU_MyAlpha:
      case -MNU_ALPHA:   //JM
        return true;
      default:
        return false;
    }
  }

  bool_t isJMAlphaOnlySoftmenu(void) {                    //JM
    return softmenu[softmenuStack[0].softmenuId].menuItem == -MNU_ALPHA;
  }


// input param is (PageNumber << 14) +MenuNumber
void fnPseudoMenu(uint16_t target) {
  uint16_t menu = (int16_t)(target & 0x3fff);
  if(menu == MNU_PLOT_FUNC) {
    if(!(graphToRemainOnScreen || (calcMode == CM_GRAPH) || (calcMode == CM_PLOT_STAT && plotStatMx[0] == 'H'))) {
      return;                              // no graph on screen
    }
    if(plotStatMx[0] == 'S') {
      menu = MNU_PLOT_STAT;
    }
    else if(plotStatMx[0] == 'H') {
      menu = MNU_HPLOT;                    // a histogram is on screen: its menu, HNORM and -ZOOM
    }
    else if(plotStatMx[0] != 'D') {
      return;                              // graph up, tag neither D nor S
    }
  }
  menuPageNumber = target >> 14;
  fnOpenMenu(menu);
}


char *dynmenuGetLabel(int16_t menuitem) {
  return dynmenuGetLabelWithDup(menuitem, NULL);
}



// softmenuStack[].softmenuId ranks in softmenu[] and in dynamicSoftmenu[]; only the first NUMBER_OF_DYNAMIC_SOFTMENUS ranks agree.
dynamicSoftmenu_t *currentDynamicSoftmenu(void) {
  const int16_t id = softmenuStack[0].softmenuId;
  return (0 <= id && id < NUMBER_OF_DYNAMIC_SOFTMENUS) ? &dynamicSoftmenu[id] : NULL;
}


char *dynmenuGetLabelWithDup(int16_t menuitem, int16_t *dupNum) {
  const dynamicSoftmenu_t *dynamic = currentDynamicSoftmenu();
  if(dupNum) {
    *dupNum = 0;
  }
  if(dynamic == NULL || menuitem < 0 || menuitem >= dynamic->numItems) {
    return "";
  }
  char *labelName = (char *)dynamic->menuContent;
  char *prevLabelName = labelName;
  while(menuitem > 0) {
    labelName += stringByteLength(labelName) + 1;
    menuitem--;
    if(dupNum) {
      if(compareString(labelName, prevLabelName, CMP_BINARY) == 0) {
        ++(*dupNum);
      }
      else {
        prevLabelName = labelName;
        *dupNum = 0;
      }
    }
  }
  return labelName;
}


void fnBaseMenu(uint16_t unusedButMandatoryParameter) {
  BASE_OVERRIDEONCE = true;
  showSoftmenu(-MNU_MyMenu);
}


void fnExitAllMenus(uint16_t unusedButMandatoryParameter) {
  uint16_t cnt = SOFTMENU_STACK_SIZE - 1;
  while((softmenu[softmenuStack[0].softmenuId].menuItem != -MNU_MyMenu && softmenu[softmenuStack[0].softmenuId].menuItem != -MNU_MyAlpha) || (softmenu[softmenuStack[1].softmenuId].menuItem != -MNU_MyMenu)) {
    popSoftmenu();
    if(cnt-- == 0) {
      break;
    }
  }
  softmenuStack[1].softmenuId = 0;
  popSoftmenu();

  //fnDumpMenus(0);   //Easy place to access the Dump Menus: PFN / More / ExitAll
}



// distinctQuotes is propagated to stringToFileNameChars(): 0 keeps the legacy `"` -> `'` mapping (--dumpMenus1/2); 1 maps `"` -> `''` so the
// "f'" / "f\"" derivative menus get distinct filenames under --dumpMenusAll.
void fnMenuDump(uint16_t menu, uint16_t item, uint16_t newFilenameformat, const char *pathIn, uint8_t distinctQuotes) {          //JMvv procedure to dump all menus. First page only. To mod todump all pages
#if defined(PC_BUILD)
  char menuDumpPath[512] = "menuDump";  // default; TODO: make definable from command line

  if(pathIn != NULL && pathIn[0] != '\0' && strlen(pathIn) < sizeof(menuDumpPath)) {
    strcpy(menuDumpPath, pathIn);
  }

  doRefreshSoftMenu = true;
  showSoftmenu(softmenu[menu].menuItem);
  softmenuStack[0].firstItem += item;
  showSoftmenuCurrentPart();
  lcd_refresh();                        // the capture is taken from the pushed screen

  FILE *bmp;
  char bmpFileName[1024];
  int32_t x, y;
  uint32_t uint32;
  uint16_t uint16;
  uint8_t  uint8;

  if(create_dir(menuDumpPath) != 0) {
    printf(">>> menuDump: cannot create folder %s\n", menuDumpPath);
    return;
  }
  printf(">>> menuDump: output folder is %s\n", menuDumpPath);

  //printf(">>> %s\n",indexOfItems[-softmenu[menu].menuItem].itemSoftmenuName);
  char asciiString[448];
  char asciiMenuName[448];

  if(newFilenameformat == 2) {
    stringToASCII(indexOfItems[-softmenu[menu].menuItem].itemSoftmenuName, asciiMenuName);
    stringToFileNameChars(asciiMenuName, asciiString, distinctQuotes);
    snprintf(bmpFileName, sizeof(bmpFileName), "%s/%s.%d.bmp", menuDumpPath, asciiString, (int)(item/18)+1);
  } else   if(newFilenameformat == 1) {
    stringToASCII(indexOfItems[-softmenu[menu].menuItem].itemSoftmenuName, asciiMenuName);
    stringToFileNameChars(asciiMenuName, asciiString, distinctQuotes);
    snprintf(bmpFileName, sizeof(bmpFileName), "%s/Menu_%03d_p%d_%s.bmp", menuDumpPath, menu, (int)(item/18)+1, asciiString);
  }

  bmp = fopen(bmpFileName, "wb");
  if(bmp == NULL) {
    printf(">>> menuDump: cannot open %s for writing\n", bmpFileName);
    return;
  }

  fwrite("BM", 1, 2, bmp);        // Offset 0x00  0  BMP header

  uint32 = ((SCREEN_WIDTH/8 + 2) * (SCREEN_HEIGHT-171)) + 0x82;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x02  2  File size

  uint32 = 0;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x06  6  unused

  uint32 = 0x00000082;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x0a 10  Offset where the bitmap data can be found

  uint32 = 0x0000006c;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x0e 14  Number of bytes in DIB header

  uint32 = SCREEN_WIDTH;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x12 18  Bitmap width

  uint32 = SCREEN_HEIGHT-171;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x16 22  Bitmap height

  uint16 = 0x0001;
  fwrite(&uint16, 1, 2, bmp);     // Offset 0x1a 26  Number of planes

  uint16 = 0x0001;
  fwrite(&uint16, 1, 2, bmp);     // Offset 0x1c 28  Number of bits per pixel

  uint32 = 0;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x1e 30  Compression

  uint32 = (SCREEN_WIDTH/8 + 2) * (SCREEN_HEIGHT-171);
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x22 34  Size of bitmap data (including padding)

  uint32 = 0x00000b13; // 2835 pixels/m (72 dpi), same as DMCP standardScreenDump so sim and hardware BMPs compare identical. Was 0x1a7c = 6780 pixels/m, chosen for life-size printing: 400 px / 6780 px/m = 59.0 mm, the physical LCD width
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x26 38  Horizontal print resolution

  uint32 = 0x00000b13; // 2835 pixels/m (72 dpi), same as DMCP standardScreenDump so sim and hardware BMPs compare identical. Was 0x1a7c = 6780 pixels/m, chosen for life-size printing: 400 px / 6780 px/m = 59.0 mm, the physical LCD width
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x2a 42  Vertical print resolution

  uint32 = 0x00000002;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x2e 46  Number of colors in the palette

  uint32 = 0x00000002;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x32 50  Number of important colors

  uint32 = 0x73524742;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x36  ???

  uint32 = 0;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x3a  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x3e  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x42  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x46  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x4a  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x4e  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x52  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x56  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x5a  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x5e  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x62  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x66  ???

  uint32 = 0x00000002;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x6a  ???

  uint32 = 0;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x6e  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x72  ???
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x76  ???

  uint32 = 0x00dff5cc; // light green
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x7a  RGB color for 0

  uint32 = 0;
  fwrite(&uint32, 1, 4, bmp);     // Offset 0x7e  RGB color for 1

  // Offset 0x82  bit map data
  uint16 = 0;
  uint32 = 0;
  for(y=SCREEN_HEIGHT-1; y>=171; y--) {
    for(x=0; x<SCREEN_WIDTH; x++) {
      uint8 <<= 1;
      if(lcd_buffer_pixel_on((uint32_t)x, (uint32_t)y)) {
        uint8 |= 1;
      }

      if((x % 8) == 7) {
        fwrite(&uint8, 1, 1, bmp);
        uint8 = 0;
      }
    }
    fwrite(&uint16, 1, 2, bmp); // Padding
  }


  fclose(bmp);
  printf(">>> menuDump: wrote %s\n", bmpFileName);
  popSoftmenu();
#endif // PC_BUILD
}


void fnDumpMenus(uint16_t newFilenameformat, const char *path) {
#if defined(PC_BUILD)
  int cc = currentSolverStatus;
  currentSolverStatus = currentSolverStatus & (SOLVER_STATUS_USES_FORMULA | SOLVER_STATUS_INTERACTIVE);
  printf("Dumping menus\n");
  int16_t m, n;
  m = 0;
    while(softmenu[m].menuItem != 0) {
      n=0;
      while(n < softmenu[m].numItems && softmenu[m].numItems != 0) {
        printf("m=%d n=%d softmenu[%u].numItems=%u name:%s.%u\n", m, n, m, softmenu[m].numItems, indexOfItems[m].itemCatalogName, n%18);
        switch(-softmenu[m].menuItem) {
          case MNU_1STDERIV :
          case MNU_2NDDERIV :
          case MNU_Sf       :
          case MNU_Solver   :
          case MNU_Grapher  :
          case MNU_SHOW     :
            break;
          default:
           fnMenuDump(m, n, newFilenameformat, path, 0);
         }
        n += 18;
      }
      m++;
    }
  currentSolverStatus = cc;
#endif // PC_BUILD
}


void fnDumpMenusWrapper(uint16_t newFilenameformat) {
  fnDumpMenus(newFilenameformat, NULL);
}


// Superset of fnDumpMenus(). Keeps the six menus fnDumpMenus() drops: 1stDeriv, 2ndDeriv, Sf, Solver, Grapher, SHOW.
// RefDB47 ingest needs a BMP for every static softmenu the engine declares. The five solver-aware menus carry
// NULL-only data arrays. They render as blank softkey rows. That blank state is exactly what RefDB47 wants.
// MNU_SHOW is empty (numItems == 0), so the inner loop skips it. Dynamic softmenus skip too: no static content.
// currentSolverStatus is masked just as fnDumpMenus() masks it. Result: both functions emit byte-identical BMPs.
void fnDumpMenusAll(uint16_t newFilenameformat, const char *path) {
#if defined(PC_BUILD)
  int cc = currentSolverStatus;
  currentSolverStatus = currentSolverStatus & (SOLVER_STATUS_USES_FORMULA | SOLVER_STATUS_INTERACTIVE);
  printf("Dumping all menus (RefDB47 superset, no skip)\n");
  int16_t m, n;
  m = 0;
  while(softmenu[m].menuItem != 0) {
    n = 0;
    while(n < softmenu[m].numItems && softmenu[m].numItems != 0) {
      printf("m=%d n=%d softmenu[%u].numItems=%u name:%s.%u\n", m, n, m, softmenu[m].numItems, indexOfItems[m].itemCatalogName, n%18);
      fnMenuDump(m, n, newFilenameformat, path, 1);
      n += 18;
    }
    m++;
  }
  currentSolverStatus = cc;
#endif // PC_BUILD
}


void fnDumpMenusAllWrapper(uint16_t newFilenameformat) {
  fnDumpMenusAll(newFilenameformat, NULL);
}


#if defined(PC_BUILD)
// Writes one catalog in its on-screen sequence as TSV: item code, catalog name, softmenu name. abs() takes a submenu entry's item code too.
static void writeOneCatSequence(const char *path, const char *header, const char *title, const int16_t *catalog, int nbItems) {
  FILE *f = fopen(path, "w");
  if(f == NULL) {
    printf("Cannot open %s for writing.\n", path);
    return;
  }
  fprintf(f, "%s\n\n", header);
  fprintf(f, "%s\n\n", title);
  fprintf(f, "%s\t%s\t%s\n", "nnnn", "cat", "menu");
  fprintf(f, "%s\t%s\t%s\n", "----", "---", "----");
  for(int i = 0; i < nbItems; ++i) {
    int code = abs(catalog[i]);
    char catName[64];
    char smName[64];
    stringToUtf8(indexOfItems[code].itemCatalogName, (uint8_t *)catName);
    stringToUtf8(indexOfItems[code].itemSoftmenuName, (uint8_t *)smName);
    fprintf(f, "%d\t%s\t%s\n", code, catName, smName);
  }
  fprintf(f, "\n%d entries.\n", nbItems);
  fclose(f);
  printf("CAT sequence written to %s.\n", path);
}
#endif // PC_BUILD


// Writes the CAT FCNS and CAT MENUS catalogs in catalog sequence, one TSV file each. Each file opens with a SHA, version and date header.
void fnWriteCatSequence(const char *fcnsPath, const char *menusPath) {
#if defined(PC_BUILD)
  char header[128];
  char dateStr[11];
  time_t rawTime;
  struct tm *timeInfo;
  time(&rawTime);
  timeInfo = localtime(&rawTime);
  strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", timeInfo);
  sprintf(header, "SHA: %s\nVersion: %s\nDate: %s", VERSION_SHORT, VERSION1, dateStr);
  writeOneCatSequence(fcnsPath,  header, "C47/R47 CAT FCNS in catalog sequence",  menu_FCNS,  sizeof(menu_FCNS )/sizeof(int16_t));
  writeOneCatSequence(menusPath, header, "C47/R47 CAT MENUS in catalog sequence", menu_MENUS, sizeof(menu_MENUS)/sizeof(int16_t));
#endif // PC_BUILD
}
