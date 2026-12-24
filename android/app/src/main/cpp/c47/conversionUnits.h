// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file conversionUnits.h
 ***********************************************/
#if !defined(CONVERSIONUNITS_H)
  #define CONVERSIONUNITS_H

//==============================================================================
         // CONV step 2/6 of ADDING to CONV    [grep for "add conversion items to CONV menu"]
         // =================================================================================
         // Append the new constFactor<Xxx> directly BEFORE constFactorEND. NEVER reorder or insert mid-list !!
         // This enum is positional (the slot index is the fnUnitConvert parameter).
         // Also increase NUM_CONVERT_PAIRS below by 2 (one per direction, i.e. 2 per conversion pair).
         // Next Step: CONV step 3/6 in src/c47/conversionUnits.c.
//==============================================================================

  enum {
    constFactorFt2Hectare,      /*   0 */
    constFactorFt2M2,
    constFactorHectareKm2,
    constFactorAcreHa,
    constFactorAcreusHa,
    constFactorAtmPa,
    constFactorAuM,
    constFactorBarPa,
    constFactorBtuJ,
    constFactorCalJ,
    constFactorLbfftNm,         /*  10 */
    constFactorCwtKg,
    constFactorFtM,
    constFactorSfeetM,
    constFactorFlozukIn3,
    constFactorFlozukMl,
    constFactorFlozusIn3,
    constFactorFlozusMl,
    constFactorFt3toGalUS,
    constFactorGalukL,
    constFactorGalusL,          /*  20 */
    constFactorHpeW,
    constFactorHpmW,
    constFactorHpukW,
    constFactorInhgPa,
    constFactorInchMm,
    constFactorWhJ,
    constFactorLbKg,
    constFactorOzG,
    constFactorShortcwtKg,
    constFactorStoneKg,         /*  30 */
    constFactorShorttonKg,
    constFactorTonKg,
    constFactorLiangKg,
    constFactorTrozG,
    constFactorLbfN,
    constFactorLyM,
    constFactorMmhgPa,
    constFactorMiKm,
    constFactorNmiKm,
    constFactorPcM,             /*  40 */
    constFactorPointMm,
    constFactorMileM,
    constFactorYardM,
    constFactorPsiPa,
    constFactorTorrPa,
    constFactorYearS,
    constFactorCaratG,
    constFactorJinKg,
    constFactorQuartL,
    constFactorFathomM,         /*  50 */
    constFactorNMiM,
    constFactorBarrelM3,
    constFactorHectareM2,
    constFactorMuM2,
    constFactorLiM,
    constFactorChiM,
    constFactorYinM,
    constFactorCunM,
    constFactorZhangM,
    constFactorFenM,            /*  60 */
    constFactorMi2Km2,
    constFactorNmi2Km2,
    constFactorKmphmps,
    constFactorRpmDegps,
    constFactorMphmps,
    constFactorRpmRadps,
    constFactorInchCm,
    constFactorNmiMi,
    constFactorFurtom,
    constFactorFtntos,          /*  70 */
    constFactorFpftomps,
    constFactorBrdstom,
    constFactorFirtokg,
    constFactorFpftokph,
    constFactorBrdstoin,
    constFactorFirtolb,
    constFactorFpftomph,
    constFactorFpstokph,
    constFactorFpstomps,
    constFactorL100Tokml,       /*  80 */
    constFactorKmletok100K,
    constFactorK100Ktokmk,
    constFactorL100Tomgus,
    constFactorMgeustok100M,
    constFactorK100Ktok100M,
    constFactorL100Tomguk,
    constFactorMgeuktok100M,
    constFactorK100Mtomik,
    constFactorCupcFzus,
    constFactorCupcMl,          /*  90 */
    constFactorCupukFzuk,
    constFactorCupukMl,
    constFactorFzukCupuk,
    constFactorFzukTbspuk,
    constFactorFzukTspuk,
    constFactorFzusCupc,
    constFactorFzusTbspc,
    constFactorFzusTspc,
    constFactorMlCupc,
    constFactorMlCupuk,         /* 100 */
    constFactorMlPintlq,
    constFactorMlPintuk,
    constFactorMlQt,
    constFactorMlQtus,
    constFactorMlTbspc,
    constFactorMlTbspuk,
    constFactorMlTspc,
    constFactorMlTspuk,
    constFactorPintlqMl,
    constFactorPintukMl,        /* 110 */
    constFactorQtMl,
    constFactorQtusMl,
    constFactorTbspcFzus,
    constFactorTbspcMl,
    constFactorTbspukFzuk,
    constFactorTbspukMl,
    constFactorTspcFzus,
    constFactorTspcMl,
    constFactorTspukFzuk,
    constFactorTspukMl,         /* 120 */
    constFactorMlIn3,
    constFactorIn3Ml,
    constFactorFt3Gluk,
    constFactorGlukFt3,
    constFactorLFt3,
    constFactorFt3L,
    constFactorLQtus,
    constFactorQtusL,
    constFactorGlukFzuk,
    constFactorFzukGluk,        /* 130 */
    constFactorGlusFzus,
    constFactorFzusGlus,
    constFactoreVJ,
    constFactorJeV,
    constFactormmBanana,
    constFactorBananamm,
    constFactorInchBanana,
    constFactorBananaInch,
    constFactorErgJ,
    constFactorFoeJ,            /* 140 */
    constFactorKnotMps,
    constFactor180onPi,
    constFactorSlugKg,
    constFactorSlinchKg,
    constFactorBlobKg,
    constFactorTonneKg,
    constFactorLbsft2Pa,
    constFactorInlbsNm,
    constFactorLbsftNpm,
    constFactorKgfN,            /* 150 */
    constFactorKsiMpa,
    constFactorLbsBlob,
    constFactorLbsin3Tmm3,
    constFactorLbsin3Kgm3,
    constFactorKgm3Blobin3,
    constFactorKgm3Tmm3,
    constFactorLbsftKgm,
    constFactorIn3Mm3,
    constFactorIn2Mm2,
    constFactorIn4Mm4,          /* 160 */
    constFactorIn6Mm6,
    constFactorKgmNpm,
    constFactorInchM,           /* 163 */
    constFactorLbfKgf,
    constFactorMphKnot,
    constFactorMphFps,          /* 166 */
    constFactorMgeusK100K,
    constFactorMgeukK100K,
    constFactorMikK100K,        /* 169 */
    constFactorDegMil,
    constFactorDegArcsec,
    constFactorDegMrad,         /* 172 */
    constFactorKpaPa,
    constFactorKwhJ,

    constFactorEND              /* MUST be last */
  };



typedef enum {
    UT_NOT_CONFIGURABLE = 0,    // Legacy partner-only conversion (e.g. dB/ratio, HMS/HR), not configurable using ASN
    UT_DISTANCE,                // length / position   SI base: m     store exp relative to m (mm:-3, cm:-2, m:0, km:+3)
    UT_AREA,                    // area                SI base: m^2   m^2:0, ha:+4 reached via m^2, km^2:+6
    UT_VOLUME,                  // volume              SI base: L     L (litre), most members convert to L or mL. mL:-3, L:0, m^3:+3
    UT_MASS,                    // mass                SI base: kg    g:-3, kg:0
    UT_TIME,                    // time                SI base: s     convert to seconds (year, fortnight). HMS<->HR is UT_NOT_CONFIGURABLE
    UT_TEMPERATURE,             // temperature         SI base: K     C<->F, F<->Ra via unity to land on K
    UT_PRESSURE,                // pressure            SI base: Pa    pascal = N/m^2). land on Pa with exp 0
    UT_ENERGY,                  // energy              SI base: J     joule). BTU, cal, Wh, eV, erg, foe
    UT_POWER,                   // power               SI base: W     watt = J/s. hp variants
    UT_FORCE,                   // force               SI base: N     newton. lbf, kgf
    UT_TORQUE,                  // torque / moment     SI base: N*m   distinct from energy
    UT_SPEED,                   // linear speed        SI base: m/s   km/h, mph, fps, fpf chain to m/s
    UT_ANGLE,                   // plane angle         SI base: rad   deg, grad
    UT_ANGULAR_SPEED,           // angular velocity    SI base: rad/s rpm, deg/s
    UT_FUELECON,                // fuel economy        no SI base:    linked-function pairs only. L100/km per L/mpg US/mpg UK
    UT_EVECON,                  // EV energy economy   no SI base:    linked-function pairs only. kWh/100km, kWh/100mi, km per kWh, mi per kWh, mpge US/UK
    UT_ACCELERATION,            // acceleration        SI base:       m/s^2 ft/s^2, in/s^2
    UT_DENSITY,                 // mass density        SI base:       kg/m^3 lbs/in^3, t/mm^3, blob/in^3
    UT_LINEAR_FORCE_DENSITY,    // force density       SI base: N/m   lbf/ft, kgf/m land on N/m with exp 0
    UT_LINEAR_MASS_DENSITY,     // mass per length     SI base: kg/m  lb/ft lands on kg/m with exp 0
    UT_SECOND_MOMENT_OF_AREA,   // area moment         anchor: mm^4   in^4 lands on mm^4 with exp 0 (strict SI m^4 arrives with the unit table)
    UT_WARPING_CONSTANT,        // warping constant    anchor: mm^6   in^6 lands on mm^6 with exp 0
    // The dimensions the unit table reaches that no printed conversion pair anchors. They have no
    // conversion items, so the audit derives them from their SI definitions alone.
    UT_LUMINOUS,                // luminous flux and illuminance  lm, lx, fc, ph, sb, lambert
    UT_RADIATION,               // absorbed and equivalent dose, activity, exposure  Gy, Sv, Bq, Ci, R
    UT_VISCOSITY                // dynamic and kinematic viscosity  P, St
  } unitType_t;

  #define NUM_CONVERT_PAIRS  340
  extern const fInMim_t MimFunctionsType3Conv[NUM_CONVERT_PAIRS];

  bool_t  isStandardPair             (int16_t item1Nr, int16_t item2Nr);
  int16_t conversionPartner          (int16_t input, int16_t *unity, int8_t *exponent, uint8_t *type);
  bool_t  isItemConversion           (int16_t itemNr);
  bool_t  isOneOfAConvertPair        (uint16_t x, int16_t itemNr, int16_t *oddNrPartner);
  void    runConversionToSI          (int16_t itemNr);
  void    runConversionFromSI        (int16_t itemNr);
  bool_t  areBothConvertConfigurable (int16_t item1Nr, int16_t item2Nr);
  void    fullConvSoftMenuItemNameInclHPCONV(int16_t item, char *outString);
  void    executionConversionPartner (int16_t item, int16_t *itemNrPair, char *pairName);

  void fnUnitConvert  (uint16_t multiplyDivide);

  // Temperature
  void fnCvtTemp      (uint16_t ix);

  // ...
  void fnCvtRatioDb   (uint16_t tenOrTwenty);
  void fnCvtDbRatio   (uint16_t tenOrTwenty);

  // Angle
  void fnCvtDegRad    (uint16_t multiplyDivide);
  void fnCvtDegGrad   (uint16_t multiplyDivide);
  void fnCvtGradRad   (uint16_t multiplyDivide);

 //YMMV
  void fnKmletok100K  (uint16_t multiplyDivide);
  void fnL100Tomgus   (uint16_t multiplyDivide);
  void fnMgeustok100M (uint16_t multiplyDivide);
  void fnL100Tomguk   (uint16_t multiplyDivide);
  void fnMgeuktok100M (uint16_t multiplyDivide);

  //TIME
  void fnCvtHMSHR     (uint16_t multiplyDivide);



#endif // !CONVERSIONUNITS_H
