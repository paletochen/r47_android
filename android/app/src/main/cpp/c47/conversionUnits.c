// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file conversionUnits.c
 ***********************************************/

#include "c47.h"

#if defined(OPTION_UNIT_ALGEBRA)
  #include "unitTableIndices.h"
#endif // OPTION_UNIT_ALGEBRA

#define inverting true
#define noninverting false
#define ALLOW_CROSS_TAG false  // an angle conversion on a tagged angle whose tag is not the "from" unit of the item: false = data type error, true = converted from the tag


TO_QSPI const fInMim_t MimFunctionsType3Conv[NUM_CONVERT_PAIRS] =
  {   //conversion
    {ITM_CtoF           },
    {ITM_FtoC           },
    {ITM_DBtoPR         },
    {ITM_FT2toHA        },
    {ITM_HAtoFT2        },
    {ITM_DBtoFR         },
    {ITM_FT2toM2        },
    {ITM_M2toFT2        },
    {ITM_PRtoDB         },
    {ITM_HAtoKM2        },
    {ITM_KM2toHA        },
    {ITM_FRtoDB         },
    {ITM_GLUKtoFZUK     },
    {ITM_FZUKtoGLUK     },
    {ITM_ACtoHA         },
    {ITM_MLtoIN3        },
    {ITM_HAtoAC         },
    {ITM_IN3toML        },
    {ITM_ACUStoHA       },
    {ITM_FT3toGLUK      },
    {ITM_HAtoACUS       },
    {ITM_GLUKtoFT3      },
    {ITM_PAtoATM        },
    {ITM_ATMtoPA        },
    {ITM_AUtoM          },
    {ITM_MtoAU          },
    {ITM_BARtoPA        },
    {ITM_PAtoBAR        },
    {ITM_BTUtoJ         },
    {ITM_JtoBTU         },
    {ITM_CALtoJ         },
    {ITM_JtoCAL         },
    {ITM_LBFFTtoNM      },
    {ITM_LtoFT3         },
    {ITM_NMtoLBFFT      },
    {ITM_FT3toL         },
    {ITM_CWTtoKG        },
    {ITM_KGtoCWT        },
    {ITM_FTtoM          },
    {ITM_MtoFT          },
    {ITM_FTUStoM        },
    {ITM_LtoQTUS        },
    {ITM_QTUStoL        },
    {ITM_MtoFTUS        },
    {ITM_IN3toFZUK      },
    {ITM_FZUKtoIN3      },
    {ITM_FZUKtoML       },
    {ITM_IN3toFZUS      },
    {ITM_MLtoFZUK       },
    {ITM_FZUStoIN3      },
    {ITM_FZUStoML       },
    {ITM_FT3toGalUS     },
    {ITM_MLtoFZUS       },
    {ITM_GalUStoFT3     },
    {ITM_GLUKtoL        },
    {ITM_LtoGLUK        },
    {ITM_GLUStoL        },
    {ITM_LtoGLUS        },
    {ITM_HPEtoW         },
    {ITM_WtoHPE         },
    {ITM_HPMtoW         },
    {ITM_WtoHPM         },
    {ITM_HPUKtoW        },
    {ITM_WtoHPUK        },
    {ITM_INCHHGtoPA     },
    {ITM_CUPCtoFZUS     },
    {ITM_PAtoINCHHG     },
    {ITM_CUPCtoML       },
    {ITM_INCHtoMM       },
    {ITM_MMtoINCH       },
    {ITM_WHtoJ          },
    {ITM_JtoWH          },
    {ITM_KGtoLBS        },
    {ITM_LBStoKG        },
    {ITM_GtoOZ          },
    {ITM_OZtoG          },
    {ITM_KGtoSCW        },
    {ITM_CUPUKtoFZUK    },
    {ITM_SCWtoKG        },
    {ITM_CUPUKtoML      },
    {ITM_KGtoSTO        },
    {ITM_FZUKtoCUPUK    },
    {ITM_STOtoKG        },
    {ITM_FZUKtoTBSPUK   },
    {ITM_KGtoST         },
    {ITM_FZUKtoTSPUK    },
    {ITM_FZUStoCUPC     },
    {ITM_STtoKG         },
    {ITM_FZUStoTBSPC    },
    {ITM_FZUStoTSPC     },
    {ITM_KGtoLT         },
    {ITM_KGtoLIANG      },
    {ITM_MLtoCUPC       },
    {ITM_LTtoKG         },
    {ITM_LIANGtoKG      },
    {ITM_MLtoCUPUK      },
    {ITM_GtoTRZ         },
    {ITM_MLtoPINTLQ     },
    {ITM_TRZtoG         },
    {ITM_MLtoPINTUK     },
    {ITM_LBFtoN         },
    {ITM_NtoLBF         },
    {ITM_LYtoM          },
    {ITM_MtoLY          },
    {ITM_MMHGtoPA       },
    {ITM_MLtoQT         },
    {ITM_PAtoMMHG       },
    {ITM_MLtoQTUS       },
    {ITM_MItoKM         },
    {ITM_KMtoMI         },
    {ITM_KMtoNMI        },
    {ITM_NMItoKM        },
    {ITM_MtoPC          },
    {ITM_PCtoM          },
    {ITM_MMtoPOINT      },
    {ITM_MLtoTBSPC      },
    {ITM_MILEtoM        },
    {ITM_POINTtoMM      },
    {ITM_MLtoTBSPUK     },
    {ITM_MtoMILE        },
    {ITM_MtoYD          },
    {ITM_YDtoM          },
    {ITM_PSItoPA        },
    {ITM_PAtoPSI        },
    {ITM_PAtoTOR        },
    {ITM_MLtoTSPC       },
    {ITM_TORtoPA        },
    {ITM_MLtoTSPUK      },
    {ITM_StoYEAR        },
    {ITM_YEARtoS        },
    {ITM_CARATtoG       },
    {ITM_PINTLQtoML     },
    {ITM_JINtoKG        },
    {ITM_GtoCARAT       },
    {ITM_PINTUKtoML     },
    {ITM_KGtoJIN        },
    {ITM_QTtoL          },
    {ITM_LtoQT          },
    {ITM_FATHOMtoM      },
    {ITM_QTtoML         },
    {ITM_NMItoM         },
    {ITM_MtoFATHOM      },
    {ITM_QTUStoML       },
    {ITM_MtoNMI         },
    {ITM_BARRELtoM3     },
    {ITM_TBSPCtoFZUS    },
    {ITM_M3toBARREL     },
    {ITM_HMStoHR        },
    {ITM_HRtoHMS        },
    {ITM_TBSPCtoML      },
    {ITM_HECTAREtoM2    },
    {ITM_M2toHECTARE    },
    {ITM_MUtoM2         },
    {ITM_M2toMU         },
    {ITM_LItoM          },
    {ITM_MtoLI          },
    {ITM_CHItoM         },
    {ITM_MtoCHI         },
    {ITM_YINtoM         },
    {ITM_MtoYIN         },
    {ITM_CUNtoM         },
    {ITM_MtoCUN         },
    {ITM_ZHANGtoM       },
    {ITM_TBSPUKtoFZUK   },
    {ITM_MtoZHANG       },
    {ITM_TBSPUKtoML     },
    {ITM_FENtoM         },
    {ITM_MtoFEN         },
    {ITM_MI2toKM2       },
    {ITM_KM2toMI2       },
    {ITM_NMI2toKM2      },
    {ITM_KM2toNMI2      },
    {ITM_TSPCtoFZUS     },
    {ITM_TSPCtoML       },
    {ITM_TSPUKtoFZUK    },
    {ITM_TSPUKtoML      },
    {ITM_GLUStoFZUS     },
    {ITM_FZUStoGLUS     },
    {ITM_KNOTtoKMH      },
    {ITM_KMHtoKNOT      },
    {ITM_KMHtoMPS       },
    {ITM_MPStoKMH       },
    {ITM_RPMtoDEGPS     },
    {ITM_DEGPStoRPM     },
    {ITM_MPHtoKMH       },
    {ITM_KMHtoMPH       },
    {ITM_MPHtoMPS       },
    {ITM_MPStoMPH       },
    {ITM_RPMtoRADPS     },
    {ITM_RADPStoRPM     },
    {ITM_DEGtoRAD       },
    {ITM_RADtoDEG       },
    {ITM_DEGtoGRAD      },
    {ITM_GRADtoDEG      },
    {ITM_GRADtoRAD      },
    {ITM_RADtoGRAD      },
    {ITM_INCHtoCM       },
    {ITM_CMtoINCH       },
    {ITM_NMItoMI        },
    {ITM_MItoNMI        },
    {ITM_FURtoM         },
    {ITM_MtoFUR         },
    {ITM_FTNtoS         },
    {ITM_StoFTN         },
    {ITM_FPFtoMPS       },
    {ITM_MPStoFPF       },
    {ITM_BRDStoM        },
    {ITM_MtoBRDS        },
    {ITM_FIRtoKG        },
    {ITM_KGtoFIR        },
    {ITM_FPFtoKPH       },
    {ITM_KPHtoFPF       },
    {ITM_BRDStoIN       },
    {ITM_INtoBRDS       },
    {ITM_FIRtoLB        },
    {ITM_LBtoFIR        },
    {ITM_FPFtoMPH       },
    {ITM_MPHtoFPF       },
    {ITM_FPStoKMH       },
    {ITM_KMHtoFPS       },
    {ITM_FPStoMPS       },
    {ITM_MPStoFPS       },
    {ITM_L100toKML      },
    {ITM_KMLtoL100      },
    {ITM_KMLEtoK100K    },
    {ITM_K100KtoKMLE    },
    {ITM_K100KtoKMK     },
    {ITM_KMKtoK100K     },
    {ITM_L100toMGUS     },
    {ITM_MGUStoL100     },
    {ITM_MGEUStoK100M   },
    {ITM_K100MtoMGEUS   },
    {ITM_K100KtoK100M   },
    {ITM_K100MtoK100K   },
    {ITM_L100toMGUK     },
    {ITM_MGUKtoL100     },
    {ITM_MGEUKtoK100M   },
    {ITM_K100MtoMGEUK   },
    {ITM_K100MtoMIK     },
    {ITM_MIKtoK100M     },
    {ITM_EVtoJ          },
    {ITM_JtoEV          },
    {ITM_BANANAtoINCH   },
    {ITM_INCHtoBANANA   },
    {ITM_BANANAtoMM     },
    {ITM_MMtoBANANA     },
    {ITM_ERGtoJ         },
    {ITM_JtoERG         },
    {ITM_FoetoJ         },
    {ITM_JtoFoe         },
    {ITM_CtoK           },
    {ITM_KtoC           },
    {ITM_RAtoK          },
    {ITM_KtoRA          },
    {ITM_RAtoF          },
    {ITM_FtoRA          },
    {ITM_EVKBtoK        },
    {ITM_KtoEVKB        },
    {ITM_FtoK           },
    {ITM_KtoF           },
    {ITM_KNOTtoMPS      },
    {ITM_MPStoKNOT      },
    {ITM_DEGPStoRADPS   },
    {ITM_RADPStoDEGPS   },
    {ITM_SLUGtoKG       },
    {ITM_KGtoSLUG       },
    {ITM_SLINCHtoKG     },
    {ITM_KGtoSLINCH     },
    {ITM_BLOBtoKG       },
    {ITM_KGtoBLOB       },
    {ITM_TONNEtoKG      },
    {ITM_KGtoTONNE      },
    {ITM_LBSFT2toPA     },
    {ITM_PAtoLBSFT2     },
    {ITM_INLBStoNM      },
    {ITM_NMtoINLBS      },
    {ITM_LBSFTtoNPM     },
    {ITM_NPMtoLBSFT     },
    {ITM_KGFtoN         },
    {ITM_NtoKGF         },
    {ITM_MS2toFTS2      },
    {ITM_FTS2toMS2      },
    {ITM_MS2toINS2      },
    {ITM_INS2toMS2      },
    {ITM_KSItoMPA       },
    {ITM_MPAtoKSI       },
    {ITM_LBSIN3toBLOBIN3},
    {ITM_BLOBIN3toLBSIN3},
    {ITM_LBSIN3toTMM3   },
    {ITM_TMM3toLBSIN3   },
    {ITM_LBSIN3toKGM3   },
    {ITM_KGM3toLBSIN3   },
    {ITM_KGM3toBLOBIN3  },
    {ITM_BLOBIN3toKGM3  },
    {ITM_KGM3toTMM3     },
    {ITM_TMM3toKGM3     },
    {ITM_LBFTtoKGM      },
    {ITM_KGMtoLBFT      },
    {ITM_IN3toMM3       },
    {ITM_MM3toIN3       },
    {ITM_IN2toMM2       },
    {ITM_MM2toIN2       },
    {ITM_IN4toMM4       },
    {ITM_MM4toIN4       },
    {ITM_IN6toMM6       },
    {ITM_MM6toIN6       },
    {ITM_KGFPMtoNPM     },
    {ITM_NPMtoKGFPM     },
    {ITM_KGFtoLBF       },
    {ITM_LBFtoKGF       },
    {ITM_UNSLUGtoKG     },
    {ITM_KGtoUNSLUG     },
    {ITM_KGtoUNSLINCH   },
    {ITM_UNSLINCHtoKG   },
    {ITM_MPHtoKNOT      },
    {ITM_KNOTtoMPH      },
    {ITM_MPHtoFPS       },
    {ITM_FPStoMPH       },
    {ITM_MGEUStoK100K   },
    {ITM_K100KtoMGEUS   },
    {ITM_MGEUKtoK100K   },
    {ITM_K100KtoMGEUK   },
    {ITM_MIKtoK100K     },
    {ITM_K100KtoMIK     },
    {ITM_DEGtoMIL       },
    {ITM_MILtoDEG       },
    {ITM_DEGtoARCSEC    },
    {ITM_ARCSECtoDEG    },
    {ITM_DEGtoMRAD      },
    {ITM_MRADtoDEG      },
    {ITM_KPAtoPA        },
    {ITM_PAtoKPA        },
    {ITM_KWHtoJ         },
    {ITM_JtoKWH         },
    {ITM_MWtoDBM        },
    {ITM_DBMtoMW        },
    {ITM_WtoDBW         },
    {ITM_DBWtoW         },
    {ITM_VtoDBV         },
    {ITM_DBVtoV         },
     // do mimRunFunction(item, indexOfItems[item].param);
   };



//==============================================================================
         // CONV step 3/6 of ADDING to CONV    [grep for "add conversion items to CONV menu"]
         // =================================================================================
         // Three tables to extend in this file:
         //   1. conversionFactors[]      one designated entry: [constFactor<Xxx>] = const_<Name>
         //   2. convertPairs[]           two rows, one per direction, six fields each (field semantics in the convPair_t comment below; unity/exponent conventions per type in the unitType_t comments). 
         //                               KEEP THE ARRAY SORTED ASCENDING by the first item code: the binary search in findPair() silently fails on unsorted entries.
         //   3. MimFunctionsType3Conv[]  two entries (catalog lookup)
         // The testSuite build aborts with a per-problem fix message on any table inconsistency (src/generateTests/generateTests.py).
         // Next Step: CONV step 4/6 in src/c47/items.h.
//==============================================================================

// unitType_t is in conversionUnits.h: the unit algebra shares it

typedef struct {
  int16_t  item;                                                                 // sort key. The item number
  int16_t  partner;                                                              // paired item number
  int16_t  unity;                                                                // ITM to run to push result toward SI base; ITM_NULL = already there
  int8_t   exponent;                                                             // value_in_SI = chain_result * 10^exponent
  uint8_t  type;                                                                 // unitType_t
  #if defined(OPTION_UNIT_ALGEBRA)
  uint8_t  unitRow;                                                              // masterUnits[] row U_<name> of the unit converted from; UNIT_TERM_EMPTY = no such unit
  #endif // OPTION_UNIT_ALGEBRA
} convPair_t;

#if defined(OPTION_UNIT_ALGEBRA)
  #define UNIT_ROW(row) row
#else // !OPTION_UNIT_ALGEBRA
  #define UNIT_ROW(row)
#endif // OPTION_UNIT_ALGEBRA


TO_QSPI static const convPair_t convertPairs[NUM_CONVERT_PAIRS] = {              // sorted by item
  //item                  partner                unity                  exp  type                          unitRow
  { ITM_CtoF             /*  220 */, ITM_FtoC             , ITM_FtoK           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_degC         ) },
  { ITM_FtoC             /*  221 */, ITM_CtoF             , ITM_CtoK           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_degF         ) },
  { ITM_DBtoPR           /*  222 */, ITM_PRtoDB           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_FT2toHA          /*  223 */, ITM_HAtoFT2          , ITM_NULL           , +4 , UT_AREA                     , UNIT_ROW(U_ft2          ) },
  { ITM_HAtoFT2          /*  224 */, ITM_FT2toHA          , ITM_FT2toM2        , +0 , UT_AREA                     , UNIT_ROW(U_ha           ) },
  { ITM_DBtoFR           /*  225 */, ITM_FRtoDB           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_FT2toM2          /*  226 */, ITM_M2toFT2          , ITM_NULL           , +0 , UT_AREA                     , UNIT_ROW(U_ft2          ) },
  { ITM_M2toFT2          /*  227 */, ITM_FT2toM2          , ITM_FT2toM2        , +0 , UT_AREA                     , UNIT_ROW(U_m2           ) },
  { ITM_PRtoDB           /*  228 */, ITM_DBtoPR           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_HAtoKM2          /*  229 */, ITM_KM2toHA          , ITM_NULL           , +6 , UT_AREA                     , UNIT_ROW(U_ha           ) },
  { ITM_KM2toHA          /*  230 */, ITM_HAtoKM2          , ITM_NULL           , +4 , UT_AREA                     , UNIT_ROW(U_km2          ) },
  { ITM_FRtoDB           /*  231 */, ITM_DBtoFR           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_GLUKtoFZUK       /*  232 */, ITM_FZUKtoGLUK       , ITM_FZUKtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_galuk        ) },
  { ITM_FZUKtoGLUK       /*  233 */, ITM_GLUKtoFZUK       , ITM_GLUKtoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_flozuk       ) },
  { ITM_ACtoHA           /*  234 */, ITM_HAtoAC           , ITM_NULL           , +4 , UT_AREA                     , UNIT_ROW(U_acre         ) },
  { ITM_MLtoIN3          /*  235 */, ITM_IN3toML          , ITM_IN3toML        , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_HAtoAC           /*  236 */, ITM_ACtoHA           , ITM_ACtoHA         , +4 , UT_AREA                     , UNIT_ROW(U_ha           ) },
  { ITM_IN3toML          /*  237 */, ITM_MLtoIN3          , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_in3          ) },
  { ITM_ACUStoHA         /*  238 */, ITM_HAtoACUS         , ITM_NULL           , +4 , UT_AREA                     , UNIT_ROW(U_acreus       ) },
  { ITM_FT3toGLUK        /*  239 */, ITM_GLUKtoFT3        , ITM_GLUKtoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_ft3          ) },
  { ITM_HAtoACUS         /*  240 */, ITM_ACUStoHA         , ITM_ACUStoHA       , +4 , UT_AREA                     , UNIT_ROW(U_ha           ) },
  { ITM_GLUKtoFT3        /*  241 */, ITM_FT3toGLUK        , ITM_FT3toL         , +0 , UT_VOLUME                   , UNIT_ROW(U_galuk        ) },
  { ITM_PAtoATM          /*  242 */, ITM_ATMtoPA          , ITM_ATMtoPA        , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_ATMtoPA          /*  243 */, ITM_PAtoATM          , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_atm          ) },
  { ITM_AUtoM            /*  244 */, ITM_MtoAU            , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_au           ) },
  { ITM_MtoAU            /*  245 */, ITM_AUtoM            , ITM_AUtoM          , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_BARtoPA          /*  246 */, ITM_PAtoBAR          , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_bar          ) },
  { ITM_PAtoBAR          /*  247 */, ITM_BARtoPA          , ITM_BARtoPA        , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_BTUtoJ           /*  248 */, ITM_JtoBTU           , ITM_NULL           , +0 , UT_ENERGY                   , UNIT_ROW(U_Btu          ) },
  { ITM_JtoBTU           /*  249 */, ITM_BTUtoJ           , ITM_BTUtoJ         , +0 , UT_ENERGY                   , UNIT_ROW(U_J            ) },
  { ITM_CALtoJ           /*  250 */, ITM_JtoCAL           , ITM_NULL           , +0 , UT_ENERGY                   , UNIT_ROW(U_cal          ) },
  { ITM_JtoCAL           /*  251 */, ITM_CALtoJ           , ITM_CALtoJ         , +0 , UT_ENERGY                   , UNIT_ROW(U_J            ) },
  { ITM_LBFFTtoNM        /*  252 */, ITM_NMtoLBFFT        , ITM_NULL           , +0 , UT_TORQUE                   , UNIT_ROW(U_ftlbf        ) },
  { ITM_LtoFT3           /*  253 */, ITM_FT3toL           , ITM_FT3toL         , +0 , UT_VOLUME                   , UNIT_ROW(U_L            ) },
  { ITM_NMtoLBFFT        /*  254 */, ITM_LBFFTtoNM        , ITM_LBFFTtoNM      , +0 , UT_TORQUE                   , UNIT_ROW(U_Nm           ) },
  { ITM_FT3toL           /*  255 */, ITM_LtoFT3           , ITM_NULL           , +0 , UT_VOLUME                   , UNIT_ROW(U_ft3          ) },
  { ITM_CWTtoKG          /*  256 */, ITM_KGtoCWT          , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_cwt          ) },
  { ITM_KGtoCWT          /*  257 */, ITM_CWTtoKG          , ITM_CWTtoKG        , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_FTtoM            /*  258 */, ITM_MtoFT            , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_ft           ) },
  { ITM_MtoFT            /*  259 */, ITM_FTtoM            , ITM_FTtoM          , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_FTUStoM          /*  260 */, ITM_MtoFTUS          , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_sft          ) },
  { ITM_LtoQTUS          /*  261 */, ITM_QTUStoL          , ITM_QTUStoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_L            ) },
  { ITM_QTUStoL          /*  262 */, ITM_LtoQTUS          , ITM_NULL           , +0 , UT_VOLUME                   , UNIT_ROW(U_qtus         ) },
  { ITM_MtoFTUS          /*  263 */, ITM_FTUStoM          , ITM_FTUStoM        , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_IN3toFZUK        /*  264 */, ITM_FZUKtoIN3        , ITM_FZUKtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_in3          ) },
  { ITM_FZUKtoIN3        /*  265 */, ITM_IN3toFZUK        , ITM_IN3toML        , -3 , UT_VOLUME                   , UNIT_ROW(U_flozuk       ) },
  { ITM_FZUKtoML         /*  266 */, ITM_MLtoFZUK         , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_flozuk       ) },
  { ITM_IN3toFZUS        /*  267 */, ITM_FZUStoIN3        , ITM_FZUStoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_in3          ) },
  { ITM_MLtoFZUK         /*  268 */, ITM_FZUKtoML         , ITM_FZUKtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_FZUStoIN3        /*  269 */, ITM_IN3toFZUS        , ITM_IN3toML        , -3 , UT_VOLUME                   , UNIT_ROW(U_flozus       ) },
  { ITM_FZUStoML         /*  270 */, ITM_MLtoFZUS         , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_flozus       ) },
  { ITM_FT3toGalUS       /*  271 */, ITM_GalUStoFT3       , ITM_GLUStoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_ft3          ) },
  { ITM_MLtoFZUS         /*  272 */, ITM_FZUStoML         , ITM_FZUStoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_GalUStoFT3       /*  273 */, ITM_FT3toGalUS       , ITM_FT3toL         , +0 , UT_VOLUME                   , UNIT_ROW(U_galus        ) },
  { ITM_GLUKtoL          /*  274 */, ITM_LtoGLUK          , ITM_NULL           , +0 , UT_VOLUME                   , UNIT_ROW(U_galuk        ) },
  { ITM_LtoGLUK          /*  275 */, ITM_GLUKtoL          , ITM_GLUKtoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_L            ) },
  { ITM_GLUStoL          /*  276 */, ITM_LtoGLUS          , ITM_NULL           , +0 , UT_VOLUME                   , UNIT_ROW(U_galus        ) },
  { ITM_LtoGLUS          /*  277 */, ITM_GLUStoL          , ITM_GLUStoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_L            ) },
  { ITM_HPEtoW           /*  278 */, ITM_WtoHPE           , ITM_NULL           , +0 , UT_POWER                    , UNIT_ROW(U_hpE          ) },
  { ITM_WtoHPE           /*  279 */, ITM_HPEtoW           , ITM_HPEtoW         , +0 , UT_POWER                    , UNIT_ROW(U_W            ) },
  { ITM_HPMtoW           /*  280 */, ITM_WtoHPM           , ITM_NULL           , +0 , UT_POWER                    , UNIT_ROW(U_hpM          ) },
  { ITM_WtoHPM           /*  281 */, ITM_HPMtoW           , ITM_HPMtoW         , +0 , UT_POWER                    , UNIT_ROW(U_W            ) },
  { ITM_HPUKtoW          /*  282 */, ITM_WtoHPUK          , ITM_NULL           , +0 , UT_POWER                    , UNIT_ROW(U_hpUK         ) },
  { ITM_WtoHPUK          /*  283 */, ITM_HPUKtoW          , ITM_HPUKtoW        , +0 , UT_POWER                    , UNIT_ROW(U_W            ) },
  { ITM_INCHHGtoPA       /*  284 */, ITM_PAtoINCHHG       , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_inHg         ) },
  { ITM_CUPCtoFZUS       /*  285 */, ITM_FZUStoCUPC       , ITM_FZUStoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_cupus        ) },
  { ITM_PAtoINCHHG       /*  286 */, ITM_INCHHGtoPA       , ITM_INCHHGtoPA     , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_CUPCtoML         /*  287 */, ITM_MLtoCUPC         , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_cupus        ) },
  { ITM_INCHtoMM         /*  288 */, ITM_MMtoINCH         , ITM_NULL           , -3 , UT_DISTANCE                 , UNIT_ROW(U_in           ) },
  { ITM_MMtoINCH         /*  289 */, ITM_INCHtoMM         , ITM_INCHtoCM       , -2 , UT_DISTANCE                 , UNIT_ROW(U_mm           ) },
  { ITM_WHtoJ            /*  290 */, ITM_JtoWH            , ITM_NULL           , +0 , UT_ENERGY                   , UNIT_ROW(U_Wh           ) },
  { ITM_JtoWH            /*  291 */, ITM_WHtoJ            , ITM_WHtoJ          , +0 , UT_ENERGY                   , UNIT_ROW(U_J            ) },
  { ITM_KGtoLBS          /*  292 */, ITM_LBStoKG          , ITM_LBStoKG        , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_LBStoKG          /*  293 */, ITM_KGtoLBS          , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_lbs          ) },
  { ITM_GtoOZ            /*  294 */, ITM_OZtoG            , ITM_OZtoG          , -3 , UT_MASS                     , UNIT_ROW(U_g            ) },
  { ITM_OZtoG            /*  295 */, ITM_GtoOZ            , ITM_NULL           , -3 , UT_MASS                     , UNIT_ROW(U_oz           ) },
  { ITM_KGtoSCW          /*  296 */, ITM_SCWtoKG          , ITM_SCWtoKG        , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_CUPUKtoFZUK      /*  297 */, ITM_FZUKtoCUPUK      , ITM_FZUKtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_cupuk        ) },
  { ITM_SCWtoKG          /*  298 */, ITM_KGtoSCW          , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_shortcwt     ) },
  { ITM_CUPUKtoML        /*  299 */, ITM_MLtoCUPUK        , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_cupuk        ) },
  { ITM_KGtoSTO          /*  300 */, ITM_STOtoKG          , ITM_STOtoKG        , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_FZUKtoCUPUK      /*  301 */, ITM_CUPUKtoFZUK      , ITM_CUPUKtoML      , -3 , UT_VOLUME                   , UNIT_ROW(U_flozuk       ) },
  { ITM_STOtoKG          /*  302 */, ITM_KGtoSTO          , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_stone        ) },
  { ITM_FZUKtoTBSPUK     /*  303 */, ITM_TBSPUKtoFZUK     , ITM_TBSPUKtoML     , -3 , UT_VOLUME                   , UNIT_ROW(U_flozuk       ) },
  { ITM_KGtoST           /*  304 */, ITM_STtoKG           , ITM_STtoKG         , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_FZUKtoTSPUK      /*  305 */, ITM_TSPUKtoFZUK      , ITM_TSPUKtoML      , -3 , UT_VOLUME                   , UNIT_ROW(U_flozuk       ) },
  { ITM_FZUStoCUPC       /*  306 */, ITM_CUPCtoFZUS       , ITM_CUPCtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_flozus       ) },
  { ITM_STtoKG           /*  307 */, ITM_KGtoST           , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_shortton     ) },
  { ITM_FZUStoTBSPC      /*  308 */, ITM_TBSPCtoFZUS      , ITM_TBSPCtoML      , -3 , UT_VOLUME                   , UNIT_ROW(U_flozus       ) },
  { ITM_FZUStoTSPC       /*  309 */, ITM_TSPCtoFZUS       , ITM_TSPCtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_flozus       ) },
  { ITM_KGtoLT           /*  310 */, ITM_LTtoKG           , ITM_LTtoKG         , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_KGtoLIANG        /*  311 */, ITM_LIANGtoKG        , ITM_LIANGtoKG      , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_MLtoCUPC         /*  312 */, ITM_CUPCtoML         , ITM_CUPCtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_LTtoKG           /*  313 */, ITM_KGtoLT           , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_longton      ) },
  { ITM_LIANGtoKG        /*  314 */, ITM_KGtoLIANG        , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_liang        ) },
  { ITM_MLtoCUPUK        /*  315 */, ITM_CUPUKtoML        , ITM_CUPUKtoML      , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_GtoTRZ           /*  316 */, ITM_TRZtoG           , ITM_TRZtoG         , -3 , UT_MASS                     , UNIT_ROW(U_g            ) },
  { ITM_MLtoPINTLQ       /*  317 */, ITM_PINTLQtoML       , ITM_PINTLQtoML     , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_TRZtoG           /*  318 */, ITM_GtoTRZ           , ITM_NULL           , -3 , UT_MASS                     , UNIT_ROW(U_troz         ) },
  { ITM_MLtoPINTUK       /*  319 */, ITM_PINTUKtoML       , ITM_PINTUKtoML     , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_LBFtoN           /*  320 */, ITM_NtoLBF           , ITM_NULL           , +0 , UT_FORCE                    , UNIT_ROW(U_lbf          ) },
  { ITM_NtoLBF           /*  321 */, ITM_LBFtoN           , ITM_LBFtoN         , +0 , UT_FORCE                    , UNIT_ROW(U_N            ) },
  { ITM_LYtoM            /*  322 */, ITM_MtoLY            , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_ly           ) },
  { ITM_MtoLY            /*  323 */, ITM_LYtoM            , ITM_LYtoM          , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_MMHGtoPA         /*  324 */, ITM_PAtoMMHG         , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_mmHg         ) },
  { ITM_MLtoQT           /*  325 */, ITM_QTtoML           , ITM_QTtoL          , +0 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_PAtoMMHG         /*  326 */, ITM_MMHGtoPA         , ITM_MMHGtoPA       , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_MLtoQTUS         /*  327 */, ITM_QTUStoML         , ITM_QTUStoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_MItoKM           /*  328 */, ITM_KMtoMI           , ITM_NULL           , +3 , UT_DISTANCE                 , UNIT_ROW(U_mi           ) },
  { ITM_KMtoMI           /*  329 */, ITM_MItoKM           , ITM_MILEtoM        , +0 , UT_DISTANCE                 , UNIT_ROW(U_km           ) },
  { ITM_KMtoNMI          /*  330 */, ITM_NMItoKM          , ITM_NMItoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_km           ) },
  { ITM_NMItoKM          /*  331 */, ITM_KMtoNMI          , ITM_NULL           , +3 , UT_DISTANCE                 , UNIT_ROW(U_nmi          ) },
  { ITM_MtoPC            /*  332 */, ITM_PCtoM            , ITM_PCtoM          , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_PCtoM            /*  333 */, ITM_MtoPC            , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_pc           ) },
  { ITM_MMtoPOINT        /*  334 */, ITM_POINTtoMM        , ITM_POINTtoMM      , -3 , UT_DISTANCE                 , UNIT_ROW(U_mm           ) },
  { ITM_MLtoTBSPC        /*  335 */, ITM_TBSPCtoML        , ITM_TBSPCtoML      , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_MILEtoM          /*  336 */, ITM_MtoMILE          , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_mi           ) },
  { ITM_POINTtoMM        /*  337 */, ITM_MMtoPOINT        , ITM_NULL           , -3 , UT_DISTANCE                 , UNIT_ROW(U_point        ) },
  { ITM_MLtoTBSPUK       /*  338 */, ITM_TBSPUKtoML       , ITM_TBSPUKtoML     , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_MtoMILE          /*  339 */, ITM_MILEtoM          , ITM_MILEtoM        , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_MtoYD            /*  340 */, ITM_YDtoM            , ITM_YDtoM          , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_YDtoM            /*  341 */, ITM_MtoYD            , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_yd           ) },
  { ITM_PSItoPA          /*  342 */, ITM_PAtoPSI          , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_psi          ) },
  { ITM_PAtoPSI          /*  343 */, ITM_PSItoPA          , ITM_PSItoPA        , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_PAtoTOR          /*  344 */, ITM_TORtoPA          , ITM_TORtoPA        , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_MLtoTSPC         /*  345 */, ITM_TSPCtoML         , ITM_TSPCtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_TORtoPA          /*  346 */, ITM_PAtoTOR          , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_torr         ) },
  { ITM_MLtoTSPUK        /*  347 */, ITM_TSPUKtoML        , ITM_TSPUKtoML      , -3 , UT_VOLUME                   , UNIT_ROW(U_mL           ) },
  { ITM_StoYEAR          /*  348 */, ITM_YEARtoS          , ITM_YEARtoS        , +0 , UT_TIME                     , UNIT_ROW(U_s            ) },
  { ITM_YEARtoS          /*  349 */, ITM_StoYEAR          , ITM_NULL           , +0 , UT_TIME                     , UNIT_ROW(U_year         ) },
  { ITM_CARATtoG         /*  350 */, ITM_GtoCARAT         , ITM_NULL           , -3 , UT_MASS                     , UNIT_ROW(U_carat        ) },
  { ITM_PINTLQtoML       /*  351 */, ITM_MLtoPINTLQ       , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_pintus       ) },
  { ITM_JINtoKG          /*  352 */, ITM_KGtoJIN          , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_jin          ) },
  { ITM_GtoCARAT         /*  353 */, ITM_CARATtoG         , ITM_CARATtoG       , -3 , UT_MASS                     , UNIT_ROW(U_g            ) },
  { ITM_PINTUKtoML       /*  354 */, ITM_MLtoPINTUK       , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_pintuk       ) },
  { ITM_KGtoJIN          /*  355 */, ITM_JINtoKG          , ITM_JINtoKG        , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_QTtoL            /*  356 */, ITM_LtoQT            , ITM_NULL           , +0 , UT_VOLUME                   , UNIT_ROW(U_qtuk         ) },
  { ITM_LtoQT            /*  357 */, ITM_QTtoL            , ITM_QTtoL          , +0 , UT_VOLUME                   , UNIT_ROW(U_L            ) },
  { ITM_FATHOMtoM        /*  358 */, ITM_MtoFATHOM        , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_fathom       ) },
  { ITM_QTtoML           /*  359 */, ITM_MLtoQT           , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_qtuk         ) },
  { ITM_NMItoM           /*  360 */, ITM_MtoNMI           , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_nmi          ) },
  { ITM_MtoFATHOM        /*  361 */, ITM_FATHOMtoM        , ITM_FATHOMtoM      , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_QTUStoML         /*  362 */, ITM_MLtoQTUS         , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_qtus         ) },
  { ITM_MtoNMI           /*  363 */, ITM_NMItoM           , ITM_NMItoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_BARRELtoM3       /*  364 */, ITM_M3toBARREL       , ITM_NULL           , +3 , UT_VOLUME                   , UNIT_ROW(U_barrel       ) },
  { ITM_TBSPCtoFZUS      /*  365 */, ITM_FZUStoTBSPC      , ITM_FZUStoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_tbspus       ) },
  { ITM_M3toBARREL       /*  366 */, ITM_BARRELtoM3       , ITM_BARRELtoM3     , +3 , UT_VOLUME                   , UNIT_ROW(U_m3           ) },
  { ITM_HMStoHR          /*  367 */, ITM_HRtoHMS          , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_HRtoHMS          /*  368 */, ITM_HMStoHR          , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_TBSPCtoML        /*  369 */, ITM_MLtoTBSPC        , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_tbspus       ) },
  { ITM_HECTAREtoM2      /*  370 */, ITM_M2toHECTARE      , ITM_NULL           , +0 , UT_AREA                     , UNIT_ROW(U_ha           ) },
  { ITM_M2toHECTARE      /*  371 */, ITM_HECTAREtoM2      , ITM_NULL           , +4 , UT_AREA                     , UNIT_ROW(U_m2           ) },
  { ITM_MUtoM2           /*  372 */, ITM_M2toMU           , ITM_NULL           , +0 , UT_AREA                     , UNIT_ROW(U_mu           ) },
  { ITM_M2toMU           /*  373 */, ITM_MUtoM2           , ITM_MUtoM2         , +0 , UT_AREA                     , UNIT_ROW(U_m2           ) },
  { ITM_LItoM            /*  374 */, ITM_MtoLI            , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_li           ) },
  { ITM_MtoLI            /*  375 */, ITM_LItoM            , ITM_LItoM          , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_CHItoM           /*  376 */, ITM_MtoCHI           , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_chi          ) },
  { ITM_MtoCHI           /*  377 */, ITM_CHItoM           , ITM_CHItoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_YINtoM           /*  378 */, ITM_MtoYIN           , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_yin          ) },
  { ITM_MtoYIN           /*  379 */, ITM_YINtoM           , ITM_YINtoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_CUNtoM           /*  380 */, ITM_MtoCUN           , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_cun          ) },
  { ITM_MtoCUN           /*  381 */, ITM_CUNtoM           , ITM_CUNtoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_ZHANGtoM         /*  382 */, ITM_MtoZHANG         , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_zhang        ) },
  { ITM_TBSPUKtoFZUK     /*  383 */, ITM_FZUKtoTBSPUK     , ITM_FZUKtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_tbspuk       ) },
  { ITM_MtoZHANG         /*  384 */, ITM_ZHANGtoM         , ITM_ZHANGtoM       , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_TBSPUKtoML       /*  385 */, ITM_MLtoTBSPUK       , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_tbspuk       ) },
  { ITM_FENtoM           /*  386 */, ITM_MtoFEN           , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_fen          ) },
  { ITM_MtoFEN           /*  387 */, ITM_FENtoM           , ITM_FENtoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_MI2toKM2         /*  388 */, ITM_KM2toMI2         , ITM_NULL           , +6 , UT_AREA                     , UNIT_ROW(U_mi2          ) },
  { ITM_KM2toMI2         /*  389 */, ITM_MI2toKM2         , ITM_MI2toKM2       , +6 , UT_AREA                     , UNIT_ROW(U_km2          ) },
  { ITM_NMI2toKM2        /*  390 */, ITM_KM2toNMI2        , ITM_NULL           , +6 , UT_AREA                     , UNIT_ROW(U_nmi2         ) },
  { ITM_KM2toNMI2        /*  391 */, ITM_NMI2toKM2        , ITM_NMI2toKM2      , +6 , UT_AREA                     , UNIT_ROW(U_km2          ) },
  { ITM_TSPCtoFZUS       /*  392 */, ITM_FZUStoTSPC       , ITM_FZUStoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_tspus        ) },
  { ITM_TSPCtoML         /*  393 */, ITM_MLtoTSPC         , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_tspus        ) },
  { ITM_TSPUKtoFZUK      /*  394 */, ITM_FZUKtoTSPUK      , ITM_FZUKtoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_tspuk        ) },
  { ITM_TSPUKtoML        /*  395 */, ITM_MLtoTSPUK        , ITM_NULL           , -3 , UT_VOLUME                   , UNIT_ROW(U_tspuk        ) },
  { ITM_GLUStoFZUS       /* 1902 */, ITM_FZUStoGLUS       , ITM_FZUStoML       , -3 , UT_VOLUME                   , UNIT_ROW(U_galus        ) },
  { ITM_FZUStoGLUS       /* 1903 */, ITM_GLUStoFZUS       , ITM_GLUStoL        , +0 , UT_VOLUME                   , UNIT_ROW(U_flozus       ) },
  { ITM_KNOTtoKMH        /* 2084 */, ITM_KMHtoKNOT        , ITM_KMHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_knot         ) },
  { ITM_KMHtoKNOT        /* 2085 */, ITM_KNOTtoKMH        , ITM_KNOTtoMPS      , +0 , UT_SPEED                    , UNIT_ROW(U_kmh          ) },
  { ITM_KMHtoMPS         /* 2086 */, ITM_MPStoKMH         , ITM_NULL           , +0 , UT_SPEED                    , UNIT_ROW(U_kmh          ) },
  { ITM_MPStoKMH         /* 2087 */, ITM_KMHtoMPS         , ITM_KMHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_mps          ) },
  { ITM_RPMtoDEGPS       /* 2088 */, ITM_DEGPStoRPM       , ITM_DEGPStoRADPS   , +0 , UT_ANGULAR_SPEED            , UNIT_ROW(U_rpm          ) },
  { ITM_DEGPStoRPM       /* 2089 */, ITM_RPMtoDEGPS       , ITM_RPMtoRADPS     , +0 , UT_ANGULAR_SPEED            , UNIT_ROW(U_degps        ) },
  { ITM_MPHtoKMH         /* 2090 */, ITM_KMHtoMPH         , ITM_KMHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_mph          ) },
  { ITM_KMHtoMPH         /* 2091 */, ITM_MPHtoKMH         , ITM_MPHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_kmh          ) },
  { ITM_MPHtoMPS         /* 2092 */, ITM_MPStoMPH         , ITM_NULL           , +0 , UT_SPEED                    , UNIT_ROW(U_mph          ) },
  { ITM_MPStoMPH         /* 2093 */, ITM_MPHtoMPS         , ITM_MPHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_mps          ) },
  { ITM_RPMtoRADPS       /* 2094 */, ITM_RADPStoRPM       , ITM_NULL           , +0 , UT_ANGULAR_SPEED            , UNIT_ROW(U_rpm          ) },
  { ITM_RADPStoRPM       /* 2095 */, ITM_RPMtoRADPS       , ITM_RPMtoRADPS     , +0 , UT_ANGULAR_SPEED            , UNIT_ROW(U_radps        ) },
  { ITM_DEGtoRAD         /* 2096 */, ITM_RADtoDEG         , ITM_NULL           , +0 , UT_ANGLE                    , UNIT_ROW(U_deg          ) },
  { ITM_RADtoDEG         /* 2097 */, ITM_DEGtoRAD         , ITM_DEGtoRAD       , +0 , UT_ANGLE                    , UNIT_ROW(U_rad          ) },
  { ITM_DEGtoGRAD        /* 2098 */, ITM_GRADtoDEG        , ITM_GRADtoRAD      , +0 , UT_ANGLE                    , UNIT_ROW(U_deg          ) },
  { ITM_GRADtoDEG        /* 2099 */, ITM_DEGtoGRAD        , ITM_DEGtoRAD       , +0 , UT_ANGLE                    , UNIT_ROW(U_grad         ) },
  { ITM_GRADtoRAD        /* 2100 */, ITM_RADtoGRAD        , ITM_NULL           , +0 , UT_ANGLE                    , UNIT_ROW(U_grad         ) },
  { ITM_RADtoGRAD        /* 2101 */, ITM_GRADtoRAD        , ITM_GRADtoRAD      , +0 , UT_ANGLE                    , UNIT_ROW(U_rad          ) },
  { ITM_INCHtoCM         /* 2163 */, ITM_CMtoINCH         , ITM_NULL           , -2 , UT_DISTANCE                 , UNIT_ROW(U_in           ) },
  { ITM_CMtoINCH         /* 2164 */, ITM_INCHtoCM         , ITM_INCHtoCM       , -2 , UT_DISTANCE                 , UNIT_ROW(U_cm           ) },
  { ITM_NMItoMI          /* 2167 */, ITM_MItoNMI          , ITM_MILEtoM        , +0 , UT_DISTANCE                 , UNIT_ROW(U_nmi          ) },
  { ITM_MItoNMI          /* 2168 */, ITM_NMItoMI          , ITM_NMItoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_mi           ) },
  { ITM_FURtoM           /* 2169 */, ITM_MtoFUR           , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_fur          ) },
  { ITM_MtoFUR           /* 2170 */, ITM_FURtoM           , ITM_FURtoM         , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_FTNtoS           /* 2171 */, ITM_StoFTN           , ITM_NULL           , +0 , UT_TIME                     , UNIT_ROW(U_ftn          ) },
  { ITM_StoFTN           /* 2172 */, ITM_FTNtoS           , ITM_FTNtoS         , +0 , UT_TIME                     , UNIT_ROW(U_s            ) },
  { ITM_FPFtoMPS         /* 2173 */, ITM_MPStoFPF         , ITM_NULL           , +0 , UT_SPEED                    , UNIT_ROW(U_furftn       ) },
  { ITM_MPStoFPF         /* 2174 */, ITM_FPFtoMPS         , ITM_FPFtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_mps          ) },
  { ITM_BRDStoM          /* 2175 */, ITM_MtoBRDS          , ITM_NULL           , +0 , UT_DISTANCE                 , UNIT_ROW(U_brds         ) },
  { ITM_MtoBRDS          /* 2176 */, ITM_BRDStoM          , ITM_BRDStoM        , +0 , UT_DISTANCE                 , UNIT_ROW(U_m            ) },
  { ITM_FIRtoKG          /* 2177 */, ITM_KGtoFIR          , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_fir          ) },
  { ITM_KGtoFIR          /* 2178 */, ITM_FIRtoKG          , ITM_FIRtoKG        , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_FPFtoKPH         /* 2179 */, ITM_KPHtoFPF         , ITM_KMHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_furftn       ) },
  { ITM_KPHtoFPF         /* 2180 */, ITM_FPFtoKPH         , ITM_FPFtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_kmh          ) },
  { ITM_BRDStoIN         /* 2181 */, ITM_INtoBRDS         , ITM_INCHtoCM       , -2 , UT_DISTANCE                 , UNIT_ROW(U_brds         ) },
  { ITM_INtoBRDS         /* 2182 */, ITM_BRDStoIN         , ITM_BRDStoM        , +0 , UT_DISTANCE                 , UNIT_ROW(U_in           ) },
  { ITM_FIRtoLB          /* 2183 */, ITM_LBtoFIR          , ITM_LBStoKG        , +0 , UT_MASS                     , UNIT_ROW(U_fir          ) },
  { ITM_LBtoFIR          /* 2184 */, ITM_FIRtoLB          , ITM_FIRtoKG        , +0 , UT_MASS                     , UNIT_ROW(U_lbs          ) },
  { ITM_FPFtoMPH         /* 2185 */, ITM_MPHtoFPF         , ITM_MPHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_furftn       ) },
  { ITM_MPHtoFPF         /* 2186 */, ITM_FPFtoMPH         , ITM_FPFtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_mph          ) },
  { ITM_FPStoKMH         /* 2187 */, ITM_KMHtoFPS         , ITM_KMHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_fps          ) },
  { ITM_KMHtoFPS         /* 2188 */, ITM_FPStoKMH         , ITM_FPStoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_kmh          ) },
  { ITM_FPStoMPS         /* 2189 */, ITM_MPStoFPS         , ITM_NULL           , +0 , UT_SPEED                    , UNIT_ROW(U_fps          ) },
  { ITM_MPStoFPS         /* 2190 */, ITM_FPStoMPS         , ITM_FPStoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_mps          ) },
  { ITM_L100toKML        /* 2204 */, ITM_KMLtoL100        , ITM_KMLtoL100      , +0 , UT_FUELECON                 , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_KMLtoL100        /* 2205 */, ITM_L100toKML        , ITM_NULL           , +0 , UT_FUELECON                 , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_KMLEtoK100K      /* 2206 */, ITM_K100KtoKMLE      , ITM_NULL           , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100KtoKMLE      /* 2207 */, ITM_KMLEtoK100K      , ITM_KMLEtoK100K    , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100KtoKMK       /* 2208 */, ITM_KMKtoK100K       , ITM_KMKtoK100K     , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_KMKtoK100K       /* 2209 */, ITM_K100KtoKMK       , ITM_NULL           , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_L100toMGUS       /* 2210 */, ITM_MGUStoL100       , ITM_MGUStoL100     , +0 , UT_FUELECON                 , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_MGUStoL100       /* 2211 */, ITM_L100toMGUS       , ITM_NULL           , +0 , UT_FUELECON                 , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_MGEUStoK100M     /* 2212 */, ITM_K100MtoMGEUS     , ITM_K100MtoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100MtoMGEUS     /* 2213 */, ITM_MGEUStoK100M     , ITM_MGEUStoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100KtoK100M     /* 2214 */, ITM_K100MtoK100K     , ITM_K100MtoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100MtoK100K     /* 2215 */, ITM_K100KtoK100M     , ITM_NULL           , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_L100toMGUK       /* 2216 */, ITM_MGUKtoL100       , ITM_MGUKtoL100     , +0 , UT_FUELECON                 , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_MGUKtoL100       /* 2217 */, ITM_L100toMGUK       , ITM_NULL           , +0 , UT_FUELECON                 , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_MGEUKtoK100M     /* 2218 */, ITM_K100MtoMGEUK     , ITM_K100MtoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100MtoMGEUK     /* 2219 */, ITM_MGEUKtoK100M     , ITM_MGEUKtoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100MtoMIK       /* 2220 */, ITM_MIKtoK100M       , ITM_MIKtoK100K     , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_MIKtoK100M       /* 2221 */, ITM_K100MtoMIK       , ITM_K100MtoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_EVtoJ            /* 2464 */, ITM_JtoEV            , ITM_NULL           , +0 , UT_ENERGY                   , UNIT_ROW(U_eV           ) },
  { ITM_JtoEV            /* 2465 */, ITM_EVtoJ            , ITM_EVtoJ          , +0 , UT_ENERGY                   , UNIT_ROW(U_J            ) },
  { ITM_BANANAtoINCH     /* 2466 */, ITM_INCHtoBANANA     , ITM_INCHtoCM       , -2 , UT_DISTANCE                 , UNIT_ROW(U_banana       ) },
  { ITM_INCHtoBANANA     /* 2467 */, ITM_BANANAtoINCH     , ITM_BANANAtoMM     , -3 , UT_DISTANCE                 , UNIT_ROW(U_in           ) },
  { ITM_BANANAtoMM       /* 2468 */, ITM_MMtoBANANA       , ITM_NULL           , -3 , UT_DISTANCE                 , UNIT_ROW(U_banana       ) },
  { ITM_MMtoBANANA       /* 2469 */, ITM_BANANAtoMM       , ITM_BANANAtoMM     , -3 , UT_DISTANCE                 , UNIT_ROW(U_mm           ) },
  { ITM_ERGtoJ           /* 2658 */, ITM_JtoERG           , ITM_NULL           , +0 , UT_ENERGY                   , UNIT_ROW(U_erg          ) },
  { ITM_JtoERG           /* 2659 */, ITM_ERGtoJ           , ITM_ERGtoJ         , +0 , UT_ENERGY                   , UNIT_ROW(U_J            ) },
  { ITM_FoetoJ           /* 2660 */, ITM_JtoFoe           , ITM_NULL           , +0 , UT_ENERGY                   , UNIT_ROW(U_foe          ) },
  { ITM_JtoFoe           /* 2661 */, ITM_FoetoJ           , ITM_FoetoJ         , +0 , UT_ENERGY                   , UNIT_ROW(U_J            ) },
  { ITM_CtoK             /* 2665 */, ITM_KtoC             , ITM_NULL           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_degC         ) },
  { ITM_KtoC             /* 2666 */, ITM_CtoK             , ITM_CtoK           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_K            ) },
  { ITM_RAtoK            /* 2667 */, ITM_KtoRA            , ITM_NULL           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_degR         ) },
  { ITM_KtoRA            /* 2668 */, ITM_RAtoK            , ITM_RAtoK          , +0 , UT_TEMPERATURE              , UNIT_ROW(U_K            ) },
  { ITM_RAtoF            /* 2669 */, ITM_FtoRA            , ITM_FtoK           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_degR         ) },
  { ITM_FtoRA            /* 2670 */, ITM_RAtoF            , ITM_RAtoK          , +0 , UT_TEMPERATURE              , UNIT_ROW(U_degF         ) },
  { ITM_EVKBtoK          /* 2671 */, ITM_KtoEVKB          , ITM_NULL           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_eVkB         ) },
  { ITM_KtoEVKB          /* 2672 */, ITM_EVKBtoK          , ITM_EVKBtoK        , +0 , UT_TEMPERATURE              , UNIT_ROW(U_K            ) },
  { ITM_FtoK             /* 2673 */, ITM_KtoF             , ITM_NULL           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_degF         ) },
  { ITM_KtoF             /* 2674 */, ITM_FtoK             , ITM_FtoK           , +0 , UT_TEMPERATURE              , UNIT_ROW(U_K            ) },
  { ITM_KNOTtoMPS        /* 2743 */, ITM_MPStoKNOT        , ITM_NULL           , +0 , UT_SPEED                    , UNIT_ROW(U_knot         ) },
  { ITM_MPStoKNOT        /* 2744 */, ITM_KNOTtoMPS        , ITM_KNOTtoMPS      , +0 , UT_SPEED                    , UNIT_ROW(U_mps          ) },
  { ITM_DEGPStoRADPS     /* 2745 */, ITM_RADPStoDEGPS     , ITM_NULL           , +0 , UT_ANGULAR_SPEED            , UNIT_ROW(U_degps        ) },
  { ITM_RADPStoDEGPS     /* 2746 */, ITM_DEGPStoRADPS     , ITM_DEGPStoRADPS   , +0 , UT_ANGULAR_SPEED            , UNIT_ROW(U_radps        ) },
  { ITM_SLUGtoKG         /* 2747 */, ITM_KGtoSLUG         , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_slug         ) },
  { ITM_KGtoSLUG         /* 2748 */, ITM_SLUGtoKG         , ITM_SLUGtoKG       , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_SLINCHtoKG       /* 2749 */, ITM_KGtoSLINCH       , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_slinch       ) },
  { ITM_KGtoSLINCH       /* 2750 */, ITM_SLINCHtoKG       , ITM_SLINCHtoKG     , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_BLOBtoKG         /* 2751 */, ITM_KGtoBLOB         , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_blob         ) },
  { ITM_KGtoBLOB         /* 2752 */, ITM_BLOBtoKG         , ITM_BLOBtoKG       , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_TONNEtoKG        /* 2753 */, ITM_KGtoTONNE        , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_t            ) },
  { ITM_KGtoTONNE        /* 2754 */, ITM_TONNEtoKG        , ITM_TONNEtoKG      , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_LBSFT2toPA       /* 2800 */, ITM_PAtoLBSFT2       , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_lbfft2       ) },
  { ITM_PAtoLBSFT2       /* 2801 */, ITM_LBSFT2toPA       , ITM_LBSFT2toPA     , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_INLBStoNM        /* 2802 */, ITM_NMtoINLBS        , ITM_NULL           , +0 , UT_TORQUE                   , UNIT_ROW(U_inlbf        ) },
  { ITM_NMtoINLBS        /* 2803 */, ITM_INLBStoNM        , ITM_INLBStoNM      , +0 , UT_TORQUE                   , UNIT_ROW(U_Nm           ) },
  { ITM_LBSFTtoNPM       /* 2804 */, ITM_NPMtoLBSFT       , ITM_NULL           , +0 , UT_LINEAR_FORCE_DENSITY     , UNIT_ROW(U_lbfpft       ) },
  { ITM_NPMtoLBSFT       /* 2805 */, ITM_LBSFTtoNPM       , ITM_LBSFTtoNPM     , +0 , UT_LINEAR_FORCE_DENSITY     , UNIT_ROW(U_Npm          ) },
  { ITM_KGFtoN           /* 2806 */, ITM_NtoKGF           , ITM_NULL           , +0 , UT_FORCE                    , UNIT_ROW(U_kgf          ) },
  { ITM_NtoKGF           /* 2807 */, ITM_KGFtoN           , ITM_KGFtoN         , +0 , UT_FORCE                    , UNIT_ROW(U_N            ) },
  { ITM_MS2toFTS2        /* 2808 */, ITM_FTS2toMS2        , ITM_FTS2toMS2      , +0 , UT_ACCELERATION             , UNIT_ROW(U_mps2         ) },
  { ITM_FTS2toMS2        /* 2809 */, ITM_MS2toFTS2        , ITM_NULL           , +0 , UT_ACCELERATION             , UNIT_ROW(U_fps2         ) },
  { ITM_MS2toINS2        /* 2810 */, ITM_INS2toMS2        , ITM_INS2toMS2      , +0 , UT_ACCELERATION             , UNIT_ROW(U_mps2         ) },
  { ITM_INS2toMS2        /* 2811 */, ITM_MS2toINS2        , ITM_NULL           , +0 , UT_ACCELERATION             , UNIT_ROW(U_ins2         ) },
  { ITM_KSItoMPA         /* 2812 */, ITM_MPAtoKSI         , ITM_NULL           , +6 , UT_PRESSURE                 , UNIT_ROW(U_ksi          ) },
  { ITM_MPAtoKSI         /* 2813 */, ITM_KSItoMPA         , ITM_KSItoMPA       , +6 , UT_PRESSURE                 , UNIT_ROW(U_MPa          ) },
  { ITM_LBSIN3toBLOBIN3  /* 2814 */, ITM_BLOBIN3toLBSIN3  , ITM_BLOBIN3toKGM3  , +0 , UT_DENSITY                  , UNIT_ROW(U_lbsin3       ) },
  { ITM_BLOBIN3toLBSIN3  /* 2815 */, ITM_LBSIN3toBLOBIN3  , ITM_LBSIN3toKGM3   , +0 , UT_DENSITY                  , UNIT_ROW(U_blobin3      ) },
  { ITM_LBSIN3toTMM3     /* 2816 */, ITM_TMM3toLBSIN3     , ITM_TMM3toKGM3     , +0 , UT_DENSITY                  , UNIT_ROW(U_lbsin3       ) },
  { ITM_TMM3toLBSIN3     /* 2817 */, ITM_LBSIN3toTMM3     , ITM_LBSIN3toKGM3   , +0 , UT_DENSITY                  , UNIT_ROW(U_tmm3         ) },
  { ITM_LBSIN3toKGM3     /* 2818 */, ITM_KGM3toLBSIN3     , ITM_NULL           , +0 , UT_DENSITY                  , UNIT_ROW(U_lbsin3       ) },
  { ITM_KGM3toLBSIN3     /* 2819 */, ITM_LBSIN3toKGM3     , ITM_LBSIN3toKGM3   , +0 , UT_DENSITY                  , UNIT_ROW(U_kgm3         ) },
  { ITM_KGM3toBLOBIN3    /* 2820 */, ITM_BLOBIN3toKGM3    , ITM_BLOBIN3toKGM3  , +0 , UT_DENSITY                  , UNIT_ROW(U_kgm3         ) },
  { ITM_BLOBIN3toKGM3    /* 2821 */, ITM_KGM3toBLOBIN3    , ITM_NULL           , +0 , UT_DENSITY                  , UNIT_ROW(U_blobin3      ) },
  { ITM_KGM3toTMM3       /* 2822 */, ITM_TMM3toKGM3       , ITM_TMM3toKGM3     , +0 , UT_DENSITY                  , UNIT_ROW(U_kgm3         ) },
  { ITM_TMM3toKGM3       /* 2823 */, ITM_KGM3toTMM3       , ITM_NULL           , +0 , UT_DENSITY                  , UNIT_ROW(U_tmm3         ) },
  { ITM_LBFTtoKGM        /* 2824 */, ITM_KGMtoLBFT        , ITM_NULL           , +0 , UT_LINEAR_MASS_DENSITY      , UNIT_ROW(U_lbspft       ) },
  { ITM_KGMtoLBFT        /* 2825 */, ITM_LBFTtoKGM        , ITM_LBFTtoKGM      , +0 , UT_LINEAR_MASS_DENSITY      , UNIT_ROW(U_kgpm         ) },
  { ITM_IN3toMM3         /* 2826 */, ITM_MM3toIN3         , ITM_NULL           , -6 , UT_VOLUME                   , UNIT_ROW(U_in3          ) },
  { ITM_MM3toIN3         /* 2827 */, ITM_IN3toMM3         , ITM_IN3toMM3       , -6 , UT_VOLUME                   , UNIT_ROW(U_mm3          ) },
  { ITM_IN2toMM2         /* 2828 */, ITM_MM2toIN2         , ITM_NULL           , -6 , UT_AREA                     , UNIT_ROW(U_in2          ) },
  { ITM_MM2toIN2         /* 2829 */, ITM_IN2toMM2         , ITM_IN2toMM2       , -6 , UT_AREA                     , UNIT_ROW(U_mm2          ) },
  { ITM_IN4toMM4         /* 2830 */, ITM_MM4toIN4         , ITM_NULL           , +0 , UT_SECOND_MOMENT_OF_AREA    , UNIT_ROW(U_in4          ) },
  { ITM_MM4toIN4         /* 2831 */, ITM_IN4toMM4         , ITM_IN4toMM4       , +0 , UT_SECOND_MOMENT_OF_AREA    , UNIT_ROW(U_mm4          ) },
  { ITM_IN6toMM6         /* 2832 */, ITM_MM6toIN6         , ITM_NULL           , +0 , UT_WARPING_CONSTANT         , UNIT_ROW(U_in6          ) },
  { ITM_MM6toIN6         /* 2833 */, ITM_IN6toMM6         , ITM_IN6toMM6       , +0 , UT_WARPING_CONSTANT         , UNIT_ROW(U_mm6          ) },
  { ITM_KGFPMtoNPM       /* 2834 */, ITM_NPMtoKGFPM       , ITM_NULL           , +0 , UT_LINEAR_FORCE_DENSITY     , UNIT_ROW(U_kgfpm        ) },
  { ITM_NPMtoKGFPM       /* 2835 */, ITM_KGFPMtoNPM       , ITM_KGFPMtoNPM     , +0 , UT_LINEAR_FORCE_DENSITY     , UNIT_ROW(U_Npm          ) },
  { ITM_KGFtoLBF         /* 2836 */, ITM_LBFtoKGF         , ITM_LBFtoN         , +0 , UT_FORCE                    , UNIT_ROW(U_kgf          ) },
  { ITM_LBFtoKGF         /* 2837 */, ITM_KGFtoLBF         , ITM_KGFtoN         , +0 , UT_FORCE                    , UNIT_ROW(U_lbf          ) },
  { ITM_UNSLUGtoKG       /* 2838 */, ITM_KGtoUNSLUG       , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_slug         ) },
  { ITM_KGtoUNSLUG       /* 2839 */, ITM_UNSLUGtoKG       , ITM_UNSLUGtoKG     , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_UNSLINCHtoKG     /* 2840 */, ITM_KGtoUNSLINCH     , ITM_NULL           , +0 , UT_MASS                     , UNIT_ROW(U_slinch       ) },
  { ITM_KGtoUNSLINCH     /* 2841 */, ITM_UNSLINCHtoKG     , ITM_UNSLINCHtoKG   , +0 , UT_MASS                     , UNIT_ROW(U_kg           ) },
  { ITM_MPHtoKNOT        /* 2860 */, ITM_KNOTtoMPH        , ITM_KNOTtoMPS      , +0 , UT_SPEED                    , UNIT_ROW(U_mph          ) },
  { ITM_KNOTtoMPH        /* 2861 */, ITM_MPHtoKNOT        , ITM_MPHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_knot         ) },
  { ITM_MPHtoFPS         /* 2862 */, ITM_FPStoMPH         , ITM_FPStoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_mph          ) },
  { ITM_FPStoMPH         /* 2863 */, ITM_MPHtoFPS         , ITM_MPHtoMPS       , +0 , UT_SPEED                    , UNIT_ROW(U_fps          ) },
  { ITM_MGEUStoK100K     /* 2864 */, ITM_K100KtoMGEUS     , ITM_NULL           , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100KtoMGEUS     /* 2865 */, ITM_MGEUStoK100K     , ITM_MGEUStoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_MGEUKtoK100K     /* 2866 */, ITM_K100KtoMGEUK     , ITM_NULL           , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100KtoMGEUK     /* 2867 */, ITM_MGEUKtoK100K     , ITM_MGEUKtoK100K   , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_MIKtoK100K       /* 2868 */, ITM_K100KtoMIK       , ITM_NULL           , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_K100KtoMIK       /* 2869 */, ITM_MIKtoK100K       , ITM_MIKtoK100K     , +0 , UT_EVECON                   , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_DEGtoMIL         /* 2870 */, ITM_MILtoDEG         , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(U_deg          ) },
  { ITM_MILtoDEG         /* 2871 */, ITM_DEGtoMIL         , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_DEGtoARCSEC      /* 2872 */, ITM_ARCSECtoDEG      , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(U_deg          ) },
  { ITM_ARCSECtoDEG      /* 2873 */, ITM_DEGtoARCSEC      , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(U_as           ) },
  { ITM_DEGtoMRAD        /* 2874 */, ITM_MRADtoDEG        , ITM_NULL           , -3 , UT_ANGLE                    , UNIT_ROW(U_deg          ) },
  { ITM_MRADtoDEG        /* 2875 */, ITM_DEGtoMRAD        , ITM_DEGtoRAD       , +0 , UT_ANGLE                    , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_KPAtoPA          /* 2876 */, ITM_PAtoKPA          , ITM_NULL           , +0 , UT_PRESSURE                 , UNIT_ROW(U_kPa          ) },
  { ITM_PAtoKPA          /* 2877 */, ITM_KPAtoPA          , ITM_KPAtoPA        , +0 , UT_PRESSURE                 , UNIT_ROW(U_Pa           ) },
  { ITM_KWHtoJ           /* 2878 */, ITM_JtoKWH           , ITM_NULL           , +0 , UT_ENERGY                   , UNIT_ROW(U_kWh          ) },
  { ITM_JtoKWH           /* 2879 */, ITM_KWHtoJ           , ITM_KWHtoJ         , +0 , UT_ENERGY                   , UNIT_ROW(U_J            ) },
  { ITM_MWtoDBM          /* 2880 */, ITM_DBMtoMW          , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_DBMtoMW          /* 2881 */, ITM_MWtoDBM          , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_WtoDBW           /* 2885 */, ITM_DBWtoW           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(U_W            ) },
  { ITM_DBWtoW           /* 2886 */, ITM_WtoDBW           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
  { ITM_VtoDBV           /* 2887 */, ITM_DBVtoV           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(U_V            ) },
  { ITM_DBVtoV           /* 2888 */, ITM_VtoDBV           , ITM_NULL           , +0 , UT_NOT_CONFIGURABLE         , UNIT_ROW(UNIT_TERM_EMPTY) },
};

static const convPair_t *findPair(int16_t input) {                              // binary search; NULL if not found
  uint16_t lo = 0, hi = NUM_CONVERT_PAIRS, mid;
  while(lo < hi) {
    mid = (lo + hi) >> 1;
    if(convertPairs[mid].item < input) {
      lo = mid + 1;
    }
    else {
      hi = mid;
    }
  }
  return (lo < NUM_CONVERT_PAIRS && convertPairs[lo].item == input) ? &convertPairs[lo] : NULL;
}

int16_t conversionPartner(int16_t input, int16_t *unity, int8_t *exponent, uint8_t *type) {
  const convPair_t *entry = findPair(input);
  if(!entry) {
    return 0;                                                                    // not found
  }
  if(unity)    {*unity    = entry->unity;}
  if(exponent) {*exponent = entry->exponent;}
  if(type)     {*type     = entry->type;}
  return entry->partner;
}

bool_t isItemConversion(int16_t itemNr) {
  return findPair(itemNr) != NULL;                                               // search itemNr in the conversion table
}

bool_t areBothConvertConfigurable(int16_t item1Nr, int16_t item2Nr) {
  const convPair_t *entry1 = findPair(item1Nr);
  const convPair_t *entry2 = findPair(item2Nr);
  return entry1 && entry2 && entry1->type == entry2->type && entry1->type != UT_NOT_CONFIGURABLE;  // both conversions are of the same configurable type, preventing the mixing of units
}

bool_t isStandardPair(int16_t item1Nr, int16_t item2Nr) {  // True when item2Nr is the standard table partner of item1Nr: a fixed pair, use the direct partner conversion, no SI round-trip and no configured-pair magic
  return item2Nr != 0 && conversionPartner(item1Nr, NULL, NULL, NULL) == item2Nr;
}

bool_t isOneOfAConvertPair(uint16_t x, int16_t itemNr, int16_t *oddNrPartner) {
  const convPair_t *entry = findPair(itemNr);
  if(!entry) {
    return false;                                                                // not a conversion-pair member
  }
  if((x & 1) == 0) {
    *oddNrPartner = entry->partner;                                              // even x = left softkey: report partner
  }
  return true;
}

void runConversionToSI(int16_t itemNr) {
  const convPair_t *entry = findPair(itemNr);
  if(!entry) {
    return;                                                                      // not a conversion item; nothing to do
  }
  if(entry->exponent < -100 || entry->exponent > 99) {
    displayBugScreen("In function runConversionToSI: conversion exponent out of range");   // 100 + exponent must stay below fnMultiplySI's base-2 span and not go negative
    return;
  }
  if(entry->unity != ITM_NULL) {
    runFunction(entry->unity);                                                   // execute a conversion
    if(lastErrorCode != ERROR_NONE) {
      return;
    }
  }
  if(entry->exponent != 0) {
    convertIntRegisterToReal(REGISTER_X);                                        // a conversion acts on a Real: convert a long or short integer in X, with no out-of-range refusal
    fnMultiplySI(100 + entry->exponent);                                         // scale by 10^exponent
  }
}

void runConversionFromSI(int16_t itemNr) {
  const convPair_t *entry = findPair(itemNr);
  if(!entry) {
    return;
  }
  if(entry->exponent < -99 || entry->exponent > 100) {
    displayBugScreen("In function runConversionFromSI: conversion exponent out of range");   // 100 - exponent must stay below fnMultiplySI's base-2 span and not go negative
    return;
  }
  if(entry->exponent != 0) {
    convertIntRegisterToReal(REGISTER_X);                                        // a conversion acts on a Real: convert a long or short integer in X, with no out-of-range refusal
    fnMultiplySI(100 - entry->exponent);                                         // undo the exponent
    if(lastErrorCode != ERROR_NONE) {
      return;
    }
  }
  if(entry->unity != ITM_NULL) {
    const convPair_t *unityEntry = findPair(entry->unity);                       // a unity outside convertPairs[] must not crash
    if(unityEntry != NULL) {
      runFunction(unityEntry->partner);                                          // execute the inverse of the unity step
      if(lastErrorCode != ERROR_NONE) {
        return;
      }
    }
  }
  runFunction(entry->partner);                                                   // execute the inverse of the user's choice
}



void fullConvSoftMenuItemNameInclHPCONV(int16_t item, char *outString) {
  if(!isItemConversion(item)) {                                                  // not a conversion: plain softmenu name
    stringCopy(outString, indexOfItems[item].itemSoftmenuName);
    return;
  }
  const int16_t useNameExcludingRightArrowOnLeft  = item;
  const int16_t useNameExcludingRightArrowOnRight = conversionPartner(item, NULL, NULL, NULL);
  char scratch[64];
  stringCopy(scratch, indexOfItems[useNameExcludingRightArrowOnLeft].itemSoftmenuName);  // left side: source name up to (but excluding) the arrow
  truncateAtArrow(scratch);
  stringCopy(outString, scratch);
  stringCopy(outString + stringByteLength(outString), STD_RIGHT_ARROW);                  // normal right facing arrow between the two sides
  stringCopy(scratch, indexOfItems[useNameExcludingRightArrowOnRight].itemSoftmenuName); // right side: source name up to (but excluding) the arrow
  truncateAtArrow(scratch);
  stringCopy(outString + stringByteLength(outString), scratch);
}


// Determine the conversion pair that will actually execute:
//   - Custom non-standard pair when the active softkey context provides a different pair (MyMenu or DYNAMIC user menus) of the SAME configurable UT
//   - Otherwise the standard pair (conversionPartner(item))
// Outputs optional: pass NULL for either to skip
//   itemNrPair: receives the custom partner ONLY when a custom non-standard pair applies; otherwise 0
//   pairName:   receives the combined "left" STD_RIGHT_ARROW "right" softmenu name reflecting the executed pair, honouring FLAG_HPCONV.
// Dependencies not in the signature: globals dynamicMenuItem, softmenuStack, softmenu[], userMenuItems[], userMenus[], currentUserMenu; flag FLAG_HPCONV.
void executionConversionPartner(int16_t item, int16_t *itemNrPair, char *pairName) {
  if(!isItemConversion(item)) {                                                  // not a conversion: plain softmenu name, no partner work
    if(itemNrPair != NULL) {
      *itemNrPair = 0;
    }
    if(pairName != NULL) {
      stringCopy(pairName, indexOfItems[item].itemSoftmenuName);
    }
    return;
  }
  const int16_t softKeyIx      = dynamicMenuItem ^ 1;
  const int16_t curMenu        = -softmenu[softmenuStack[0].softmenuId].menuItem;
  const int16_t softKeyPartner = (dynamicMenuItem < 0)    ? 0                                      // no softkey: a program step, or an item run by its number
                               : (curMenu == MNU_MyMenu)  ? userMenuItems[softKeyIx].item
                               : (curMenu == MNU_DYNAMIC) ? userMenus[currentUserMenu].menuItem[softKeyIx].item
                               : 0;
  if(areBothConvertConfigurable(item, softKeyPartner) && !isStandardPair(item, softKeyPartner)) {  // custom non-standard pair of the SAME configurable UT
    if(itemNrPair != NULL) {
      *itemNrPair = softKeyPartner;
    }
    if(pairName != NULL) {
      const int16_t leftItem  = getSystemFlag(FLAG_HPCONV) ? conversionPartner(softKeyPartner, NULL, NULL, NULL) : item;
      const int16_t rightItem = getSystemFlag(FLAG_HPCONV) ? conversionPartner(item,           NULL, NULL, NULL) : softKeyPartner;
      char scratch[64];
      stringCopy(scratch, indexOfItems[leftItem].itemSoftmenuName);
      truncateAtArrow(scratch);
      stringCopy(pairName, scratch);
      stringCopy(pairName + stringByteLength(pairName), STD_RIGHT_ARROW);
      stringCopy(scratch, indexOfItems[rightItem].itemSoftmenuName);
      truncateAtArrow(scratch);
      stringCopy(pairName + stringByteLength(pairName), scratch);
    }
  }
  else {
    if(itemNrPair != NULL) {                                                     // standard pair (or mismatched UTs): no extra dispatch work
      *itemNrPair = 0;
    }
    if(pairName != NULL) {                                                       // delegate the standard-pair name to the existing helper
      fullConvSoftMenuItemNameInclHPCONV(item, pairName);
    }
  }
}


// The two units executionConversionPartner() puts in the pair name, each as the conversion item that starts from that unit: a custom pair of a user menu converts
// between its two assigned units, in the reverse direction with FLAG_HPCONV set.
static void executionConversionUnits(int16_t item, int16_t *fromItem, int16_t *toItem) {
  int16_t itemNrPair;
  executionConversionPartner(item, &itemNrPair, NULL);                           // itemNrPair: a custom non-standard partner, else 0
  const bool_t hpConv = getSystemFlag(FLAG_HPCONV);
  *fromItem = (itemNrPair != 0 &&  hpConv) ? conversionPartner(itemNrPair, NULL, NULL, NULL) : item;
  *toItem   = (itemNrPair != 0 && !hpConv) ? itemNrPair : conversionPartner(item, NULL, NULL, NULL);
}


// The unit an angle conversion item converts from, as the angular mode and the number of these units in one unit of that mode; for amMultPi, in 1/100 of it.
// Returns false when the item does not convert an angle.
static bool_t angleUnitOfItem(int16_t item, angularMode_t *mode, const real_t **factor) {
  *factor = const_1;
  switch(item) {
    case ITM_DEGtoRAD:
    case ITM_DEGtoGRAD:
    case ITM_DEGtoMIL:
    case ITM_DEGtoARCSEC:
    case ITM_DEGtoMRAD: {
      *mode = amDegree;
      return true;
    }
    case ITM_RADtoDEG:
    case ITM_RADtoGRAD: {
      *mode = amRadian;
      return true;
    }
    case ITM_GRADtoDEG:
    case ITM_GRADtoRAD: {
      *mode = amGrad;
      return true;
    }
    case ITM_MRADtoDEG: {
      *mode = amRadian;
      *factor = const_1000;
      return true;
    }
    case ITM_ARCSECtoDEG: {
      *mode = amDegree;
      *factor = const_3600;
      return true;
    }
    case ITM_MILtoDEG: {
      *mode = amMultPi;                                                          // 3200 mil in pi radians
      *factor = const_32;
      return true;
    }
    default: {
      return false;
    }
  }
}

// An angle conversion item on a tagged angle in X: the tag gives the unit of X, X is converted to radians, and the radians to the "to" unit of the item. The result has
// no tag. A tag that is not the "from" unit of the item is a cross tag, see ALLOW_CROSS_TAG; a D.MS tag is an angle in degrees. Returns false when X has no tag or the
// item does not convert an angle.
static bool_t taggedAngleConversion(int16_t item) {
  if(!registerIsAngle(REGISTER_X) || !isItemConversion(item)) {
    return false;
  }
  int16_t fromItem, toItem;
  angularMode_t itemMode, toMode;
  const real_t *factor;
  executionConversionUnits(item, &fromItem, &toItem);
  if(!angleUnitOfItem(fromItem, &itemMode, &factor)) {
    return false;
  }
  const angularMode_t fromMode = getRegisterAngularMode(REGISTER_X);
  if(!ALLOW_CROSS_TAG && (factor != const_1 || itemMode != (fromMode == amDMS ? amDegree : fromMode))) {
    displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function taggedAngleConversion:", "the tag of the angle in X is not the unit this item converts from", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return true;
  }
  if(!angleUnitOfItem(toItem, &toMode, &factor)) {
    return false;
  }
  real_t angle;
  real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &angle);
  if(!saveLastX()) {
    return true;
  }
  convertAngleFromTo(&angle, fromMode, amRadian, &ctxtReal75);
  convertAngleFromTo(&angle, amRadian, toMode, &ctxtReal75);
  if(toMode == amMultPi) {
    realMultiply(&angle, const_100, &angle, &ctxtReal75);
  }
  realMultiply(&angle, factor, &angle, &ctxtReal51);                             // 51 digits remove the error of the two pi steps: 100 grad is exactly 90 deg
  convertRealToResultRegister(&angle, REGISTER_X, amNone);
  adjustResult(REGISTER_X, false, false, -1, -1, -1);
  return true;
}


#if defined(OPTION_UNIT_ALGEBRA)
// A conversion item on a unit value in X. X in the "from" unit of the item is re-expressed in its "to" unit through the unit algebra. X in any other unit, or an item
// with a unit that has no masterUnits[] row, leaves X as it is, with no error. Returns true whenever X is a unit value and item is a conversion.
static bool_t convUnitAlgebraBridge(int16_t item) {
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34) {
    return false;                                                                // X is a plain value: the ordinary conversion applies
  }
  if(!isItemConversion(item)) {
    return false;                                                                // not a conversion item
  }
  int16_t fromItem, toItem;
  executionConversionUnits(item, &fromItem, &toItem);
  const uint8_t fromRow = findPair(fromItem)->unitRow;
  const uint8_t toRow   = findPair(toItem)->unitRow;
  if(fromRow != UNIT_TERM_EMPTY && toRow != UNIT_TERM_EMPTY) {
    unitBlob_t want;
    unitBlobClear(&want);
    want.term[0].idx  = fromRow;
    want.term[0].exp2 = 2;                                                       // the "from" unit to the first power, no SI prefix
    if(unitBlobsEqual(REGISTER_UNIT_BLOB(REGISTER_X), &want)) {
      fnUnitOp((uint16_t)((UNIT_OP_CONVERT << 8) | toRow));
      return true;
    }
  }
  return true;
}
#endif // OPTION_UNIT_ALGEBRA

// Any-to-any conversion between two same-type conversion items, chained through the type's SI anchor.
static void unitConversion(const real_t * const coefficient, uint16_t multiplyDivide, bool_t invert) {
  real_t reX;

  #if defined(OPTION_UNIT_ALGEBRA)
  if(convUnitAlgebraBridge(lastFuncNo())) {                                      // lastFunc is the conversion item that is running
    return;
  }
  #endif // OPTION_UNIT_ALGEBRA

  if(taggedAngleConversion(lastFuncNo())) {
    return;
  }

  if(!getRegisterAsReal(REGISTER_X, &reX)) {
    return;
  }

  if(!saveLastX()) {
    return;
  }

  if(invert && realIsZero(&reX) && !getSystemFlag(FLAG_SPCRES)) {
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function unitConversion:", "cannot calculate divide by zero", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
  }

  if(invert) {
    if(multiplyDivide == multiply) {
      realDivide(coefficient, &reX, &reX, &ctxtReal34);
    }
    else {
      realMultiply(&reX, coefficient, &reX, &ctxtReal39);
      realDivide(const_1, &reX, &reX, &ctxtReal34);
    }
  }
  else if(multiplyDivide == multiply) {
    realMultiply(&reX, coefficient, &reX, &ctxtReal34);
  }
  else {
    realDivide(&reX, coefficient, &reX, &ctxtReal34);
  }

  convertRealToResultRegister(&reX, REGISTER_X, amNone);
  adjustResult(REGISTER_X, false, false, -1, -1, -1);
}

TO_QSPI static const real_t * const conversionFactors[constFactorEND] = {
    [constFactorFt2Hectare]   = const_Ft2ToHa,      /*   0 */
    [constFactorFt2M2]        = const_Ft2ToM2,
    [constFactorHectareKm2]   = const_100,
    [constFactorAcreHa]       = const_AccreToHa,
    [constFactorAcreusHa]     = const39_AccreusToHa,
    [constFactorAtmPa]        = const_AtmToPa,
    [constFactorAuM]          = const_AuToM,
    [constFactorBarPa]        = const_BarToPa,
    [constFactorBtuJ]         = const_BtuToJ,
    [constFactorCalJ]         = const_CalToJ,
    [constFactorLbfftNm]      = const_LbfftToNm,    /*  10 */
    [constFactorCwtKg]        = const_CwtToKg,
    [constFactorFtM]          = const_FtToM,
    [constFactorSfeetM]       = const39_SfeetToM,
    [constFactorFlozukIn3]    = const39_FlozukToIn3,
    [constFactorFlozukMl]     = const_FlozukToMl,
    [constFactorFlozusIn3]    = const_FlozusToIn3,
    [constFactorFlozusMl]     = const_FlozusToMl,
    [constFactorFt3toGalUS]   = const39_Ft3ToGalUS,
    [constFactorGalukL]       = const_GalukToL,
    [constFactorGalusL]       = const_GalusToL,     /*  20 */
    [constFactorHpeW]         = const_HpeToW,
    [constFactorHpmW]         = const_HpmToW,
    [constFactorHpukW]        = const_HpukToW,
    [constFactorInhgPa]       = const_InhgToPa,
    [constFactorInchMm]       = const_InchToMm,
    [constFactorWhJ]          = const_WhToJ,
    [constFactorLbKg]         = const_LbToKg,
    [constFactorOzG]          = const_OzToG,
    [constFactorShortcwtKg]   = const_ShortcwtToKg,
    [constFactorStoneKg]      = const_StoneToKg,    /*  30 */
    [constFactorShorttonKg]   = const_ShorttonToKg,
    [constFactorTonKg]        = const_LongtonToKg,
    [constFactorLiangKg]      = const_20,
    [constFactorTrozG]        = const_TrozToG,
    [constFactorLbfN]         = const_LbfToN,
    [constFactorLyM]          = const_LyToM,
    [constFactorMmhgPa]       = const_MmhgToPa,
    [constFactorMiKm]         = const_MiToKm,
    [constFactorNmiKm]        = const_NmiToKm,
    [constFactorPcM]          = const39_PcToM,      /*  40 */
    [constFactorPointMm]      = const39_PointToMm,
    [constFactorMileM]        = const_MiToM,
    [constFactorYardM]        = const_YardToM,
    [constFactorPsiPa]        = const39_PsiToPa,
    [constFactorTorrPa]       = const39_TorrToPa,
    [constFactorYearS]        = const_YearToS,
    [constFactorCaratG]       = const_CaratToG,
    [constFactorJinKg]        = const_2,
    [constFactorQuartL]       = const_QuartToL,
    [constFactorFathomM]      = const_FathomToM,    /*  50 */
    [constFactorNMiM]         = const_NmiToM,
    [constFactorBarrelM3]     = const_BarrelToM3,
    [constFactorHectareM2]    = const_10000,
    [constFactorMuM2]         = const_MuToM2,
    [constFactorLiM]          = const_LiToM,
    [constFactorChiM]         = const_3,
    [constFactorYinM]         = const_YinToM,
    [constFactorCunM]         = const_CunToM,
    [constFactorZhangM]       = const_ZhangToM,
    [constFactorFenM]         = const_FenToM,       /*  60 */
    [constFactorMi2Km2]       = const_MiSqToKmSq,
    [constFactorNmi2Km2]      = const_NmiSqToKmSq,
    [constFactorKmphmps]      = const39_Kmphmps,
    [constFactorRpmDegps]     = const_RpmDegps,
    [constFactorMphmps]       = const_Mphmps,
    [constFactorRpmRadps]     = const39_RpmRadps,
    [constFactorInchCm]       = const_InchToCm,
    [constFactorNmiMi]        = const39_NmiToMi,
    [constFactorFurtom]       = const_furToM,
    [constFactorFtntos]       = const_ftnToS,       /*  70 */
    [constFactorFpftomps]     = const39_fpfToMps,
    [constFactorBrdstom]      = const_brdsTom,
    [constFactorFirtokg]      = const_firToKg,
    [constFactorFpftokph]     = const39_fpfToKph,
    [constFactorBrdstoin]     = const39_brdsToIn,
    [constFactorFirtolb]      = const_firToLb,
    [constFactorFpftomph]     = const39_fpfToMph,
    [constFactorFpstokph]     = const_fpsToKph,
    [constFactorFpstomps]     = const_fpsToMps,
    [constFactorL100Tokml]    = const_100,          /*  80 */
    [constFactorKmletok100K]  = NULL,
    [constFactorK100Ktokmk]   = const_100,
    [constFactorL100Tomgus]   = NULL,
    [constFactorMgeustok100M] = NULL,
    [constFactorK100Ktok100M] = const_MiToKm,
    [constFactorL100Tomguk]   = NULL,
    [constFactorMgeuktok100M] = NULL,
    [constFactorK100Mtomik]   = const_100,
    [constFactorCupcFzus]     = const_CupcFzus,
    [constFactorCupcMl]       = const_CupcMl,       /*  90 */
    [constFactorCupukFzuk]    = const_CupukFzuk,
    [constFactorCupukMl]      = const_CupukMl,
    [constFactorFzukCupuk]    = const_CupukFzuk,
    [constFactorFzukTbspuk]   = const_FzukTbspuk,
    [constFactorFzukTspuk]    = const_FzukTspuk,
    [constFactorFzusCupc]     = const_CupcFzus,
    [constFactorFzusTbspc]    = const_FzusTbspc,
    [constFactorFzusTspc]     = const_FzusTspc,
    [constFactorMlCupc]       = const_CupcMl,
    [constFactorMlCupuk]      = const_CupukMl,      /* 100 */
    [constFactorMlPintlq]     = const_PintlqMl,
    [constFactorMlPintuk]     = const_PintukMl,
    [constFactorMlQt]         = const_QtMl,
    [constFactorMlQtus]       = const_QtusMl,
    [constFactorMlTbspc]      = const_TbspcMl,
    [constFactorMlTbspuk]     = const_TbspukMl,
    [constFactorMlTspc]       = const_TspcMl,
    [constFactorMlTspuk]      = const39_TspukMl,
    [constFactorPintlqMl]     = const_PintlqMl,
    [constFactorPintukMl]     = const_PintukMl,     /* 110 */
    [constFactorQtMl]         = const_QtMl,
    [constFactorQtusMl]       = const_QtusMl,
    [constFactorTbspcFzus]    = const_FzusTbspc,
    [constFactorTbspcMl]      = const_TbspcMl,
    [constFactorTbspukFzuk]   = const_FzukTbspuk,
    [constFactorTbspukMl]     = const_TbspukMl,
    [constFactorTspcFzus]     = const_FzusTspc,
    [constFactorTspcMl]       = const_TspcMl,
    [constFactorTspukFzuk]    = const_FzukTspuk,
    [constFactorTspukMl]      = const39_TspukMl,    /* 120 */
    [constFactorMlIn3]        = const_In3Ml,
    [constFactorIn3Ml]        = const_In3Ml,
    [constFactorFt3Gluk]      = const_Ft3Gluk,
    [constFactorGlukFt3]      = const_Ft3Gluk,
    [constFactorLFt3]         = const_Ft3L,
    [constFactorFt3L]         = const_Ft3L,
    [constFactorLQtus]        = const39_LQtus,
    [constFactorQtusL]        = const39_LQtus,
    [constFactorGlukFzuk]     = const_GlukFzuk,
    [constFactorFzukGluk]     = const_GlukFzuk,     /* 130 */
    [constFactorGlusFzus]     = const_GlusFzus,
    [constFactorFzusGlus]     = const_GlusFzus,
    [constFactoreVJ]          = const_e,
    [constFactorJeV]          = const_e,
    [constFactormmBanana]     = const_bananamm,
    [constFactorBananamm]     = const_bananamm,
    [constFactorInchBanana]   = const39_bananaInch,
    [constFactorBananaInch]   = const39_bananaInch,
    [constFactorErgJ]         = const_ErgToJ,
    [constFactorFoeJ]         = const_FoeToJ,       /* 140 */
    [constFactorKnotMps]      = const39_KnotToMps,
    [constFactor180onPi]      = const39_180onPi,
    [constFactorSlugKg]       = const39_SlugToKg,
    [constFactorSlinchKg]     = const39_SlinchToKg,
    [constFactorBlobKg]       = const39_SlinchToKg,
    [constFactorTonneKg]      = const_1000,
    [constFactorLbsft2Pa]     = const39_Lbsft2ToPa,
    [constFactorInlbsNm]      = const_InlbsToNm,
    [constFactorLbsftNpm]     = const39_SlugToKg,
    [constFactorKgfN]         = const_gEarth,       /* 150 */
    [constFactorKsiMpa]       = const39_KsiToMpa,
    [constFactorLbsBlob]      = const39_BlobInLbs,
    [constFactorLbsin3Tmm3]   = const39_Lbsin3ToTmm3,
    [constFactorLbsin3Kgm3]   = const39_Lbsin3ToKgm3,
    [constFactorKgm3Blobin3]  = const39_Kgm3ToBlobin3,
    [constFactorKgm3Tmm3]     = const_1e_12,
    [constFactorLbsftKgm]     = const39_LbsftToKgm,
    [constFactorIn3Mm3]       = const_In3ToMm3,
    [constFactorIn2Mm2]       = const_In2ToMm2,
    [constFactorIn4Mm4]       = const_In4ToMm4,     /* 160 */
    [constFactorIn6Mm6]       = const_In6ToMm6,
    [constFactorKgmNpm]       = const_gEarth,
    [constFactorInchM]        = const_InchToM,      /* 163 */
    [constFactorLbfKgf]       = const_LbToKg,
    [constFactorMphKnot]      = const39_MphToKnot,
    [constFactorMphFps]       = const39_MphToFps,   /* 166 */
    [constFactorMgeusK100K]   = const39_MgeusToK100K,
    [constFactorMgeukK100K]   = const39_MgeukToK100K,
    [constFactorMikK100K]     = const39_MikToK100K, /* 169 */
    [constFactorDegMil]       = const39_DegToMil,
    [constFactorDegArcsec]    = const_3600,
    [constFactorDegMrad]      = const39_DegToMrad,  /* 172 */
    [constFactorKpaPa]        = const_KpaToPa,
    [constFactorKwhJ]         = const_KwhToJ,
  };


void fnUnitConvert(uint16_t arg) {
    const uint16_t multiply = arg & 0x8000;
    const bool_t invert = (arg & 0x4000) != 0;
    const uint16_t idx = arg & 0x3fff;

    unitConversion(conversionFactors[idx], multiply, invert);
}


//  {[(x - B) / C] * D} + E
TO_QSPI static const real_t * const cvtTempConsts[12][4] = {
  //   B              C             D             E
  {const_0,       const_1,       const_9on5,    const_32     }, // ITM_CtoF     ix =  0
  {const_32,      const_9on5,    const_1,       const_0      }, // ITM_FtoC     ix =  1
  {const_0,       const_1,       const_1,       const_273p15 }, // ITM_CtoK     ix =  2
  {const_273p15,  const_1,       const_1,       const_0      }, // ITM_KtoC     ix =  3
  {const_0,       const_9on5,    const_1,       const_0      }, // ITM_RAtoK    ix =  4
  {const_0,       const_1,       const_9on5,    const_0      }, // ITM_KtoRA    ix =  5
  {const_459p67,  const_1,       const_1,       const_0      }, // ITM_RAtoF    ix =  6
  {const_0,       const_1,       const_1,       const_459p67 }, // ITM_FtoRA    ix =  7
  {const_0,       const39_kBeVK, const_1,       const_0      }, // ITM_EVKBtoK  ix =  8
  {const_0,       const_1,       const39_kBeVK, const_0      }, // ITM_KtoEVKB  ix =  9
  {const_32,      const_9on5,    const_1,       const_273p15 }, // ITM_FtoK     ix = 10
  {const_273p15,  const_1,       const_9on5,    const_32     }, // ITM_KtoF     ix = 11
};

void fnCvtTemp(uint16_t ix) {
  real_t reX;
  realContext_t *context;

  #if defined(OPTION_UNIT_ALGEBRA)
  if(convUnitAlgebraBridge(lastFuncNo())) {
    return;
  }
  #endif // OPTION_UNIT_ALGEBRA

  if(!getRegisterAsReal(REGISTER_X, &reX)) {
    return;
  }

  if(!saveLastX()) {
    return;
  }

  if(ix >= 12) {
    return;
  }

  if(ix == 10) {
    // (F + 459.67) / 1.8 keeps the small distance from absolute zero.
    realAdd(&reX, const_459p67, &reX, &ctxtReal39);
    realDivide(&reX, const_9on5, &reX, &ctxtReal39);
  }
  else if(ix == 11) {
    realMultiply(&reX, const_9on5, &reX, &ctxtReal39);
    realSubtract(&reX, const_459p67, &reX, &ctxtReal39);
  }
  else {
    context = ix < 2 ? &ctxtReal39 : &ctxtReal34;
    if(cvtTempConsts[ix][0] != const_0) {realSubtract(&reX, cvtTempConsts[ix][0], &reX, context);}
    if(cvtTempConsts[ix][1] != const_1) {realDivide  (&reX, cvtTempConsts[ix][1], &reX, context);}
    if(cvtTempConsts[ix][2] != const_1) {realMultiply(&reX, cvtTempConsts[ix][2], &reX, context);}
    if(cvtTempConsts[ix][3] != const_0) {realAdd     (&reX, cvtTempConsts[ix][3], &reX, context);}
  }

  convertRealToResultRegister(&reX, REGISTER_X, amNone);

  adjustResult(REGISTER_X, false, false, -1, -1, -1);
}


void fnCvtDegRad(uint16_t multiplyDivide) {
  unitConversion(const39_180onPi, multiplyDivide, noninverting);
}

void fnCvtDegGrad(uint16_t multiplyDivide) {
  unitConversion(const_9on10, multiplyDivide, noninverting);
}

void fnCvtGradRad(uint16_t multiplyDivide) {
  unitConversion(const39_200onPi, multiplyDivide, noninverting);
}

void fnKmletok100K   (uint16_t multiplyDivide) {
  //note multiplyDivide is not used, as the formula is biderectional!
  //100*liter_equivalent  / (value), both ways
  real_t factor;
  realMultiply(const_GaluseqE, const_100, &factor, &ctxtReal39);
  realDivide(&factor, const_GalusToL, &factor, &ctxtReal39);
  unitConversion(&factor, multiply, inverting);
}

void fnL100Tomgus   (uint16_t multiplyDivide) {
  //note multiplyDivide is not used, as the formula is biderectional!
  //100 *gallon_US/mile   /  (value), both ways
  real_t factor;
  realMultiply(const_100, const_GalusToL, &factor, &ctxtReal39);
  realDivide(&factor, const_MiToKm, &factor, &ctxtReal39);
  unitConversion(&factor, multiply, inverting);
}

void fnMgeustok100M   (uint16_t multiplyDivide) {
  //note multiplyDivide is not used, as the formula is biderectional!
  //100*gallon_US_equivalent / (value), both ways
  real_t factor;
  realMultiply(const_GaluseqE, const_100, &factor, &ctxtReal39);
  unitConversion(&factor, multiply, inverting);
}

void fnL100Tomguk   (uint16_t multiplyDivide) {
  //note multiplyDivide is not used, as the formula is biderectional!
  //100*gallon_UK/mile  / (value), both ways
  real_t factor;
  realMultiply(const_100, const_GalukToL, &factor, &ctxtReal39);
  realDivide(&factor, const_MiToKm, &factor, &ctxtReal39);
  unitConversion(&factor, multiply, inverting);
}

void fnMgeuktok100M   (uint16_t multiplyDivide) {
  //note multiplyDivide is not used, as the formula is biderectional!
  //100*gallon_UK_equivalent  / (value), both ways
  //const_GalukToL / const_GalusToL * 33.7 * 100
  real_t factor;
  realMultiply(const_GaluseqE, const_100, &factor, &ctxtReal39);
  realMultiply(&factor, const_GalukToL, &factor, &ctxtReal39);
  realDivide(&factor, const_GalusToL, &factor, &ctxtReal39);
  unitConversion(&factor, multiply, inverting);
}


void fnCvtHMSHR   (uint16_t multiplyDivide) {
  if(multiplyDivide == divide) {
    fnHMStoTM(0);
    if(lastErrorCode == ERROR_NONE) {                          // a refused input stays untouched behind its error
      fnToReal(0);
    }
  }
  else {
    fnHRtoTM(0);
    fnFrom_ms(0);
  }
}





/********************************************//**
 * \brief Converts power or field ratio to dB
 * dB = (10 or 20) * log10((power or field) ratio) this is the exact formula
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void fnCvtRatioDb(uint16_t tenOrTwenty) { // ten: power ratio   twenty: field ratio
  real_t reX;

  if(!getRegisterAsReal(REGISTER_X, &reX)) {
    return;
  }

  if(!saveLastX()) {
    return;
  }

  realLog10(&reX, &reX, &ctxtReal39);
  realMultiply(&reX, (tenOrTwenty == 10 ? const_10 : const_20), &reX, &ctxtReal39);

  convertRealToResultRegister(&reX, REGISTER_X, amNone);

  adjustResult(REGISTER_X, false, false, -1, -1, -1);
}



/********************************************//**
 * \brief Converts dB to power or field ratio
 * (power or field) ratio = 10^(dB / 10 or 20) this is the exact formula
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void fnCvtDbRatio(uint16_t tenOrTwenty) { // ten: power ratio   twenty: field ratio
  real_t reX;

  if(!getRegisterAsReal(REGISTER_X, &reX)) {
    return;
  }

  if(!saveLastX()) {
    return;
  }

  realDivide(&reX, (tenOrTwenty == 10 ? const_10 : const_20), &reX, &ctxtReal39);
  realPower10(&reX, &reX, &ctxtReal39);

  convertRealToResultRegister(&reX, REGISTER_X, amNone);

  adjustResult(REGISTER_X, false, false, -1, -1, -1);
}
