// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file unitTable.c   The master unit table: every unit of the algebra, its dimension vector and its scale onto the strict SI base. unitsCheck.py
 *                     re-derives every entry from the conversion tables at build time and fails the build on any drift.
 ***********************************************/

#include "c47.h"

#if defined(OPTION_UNIT_ALGEBRA)

#include "unitTableIndices.h"

#define S3EM STD_SPACE_3_PER_EM

// The dimension columns are HALF-unit exponents.
//                     ascii                     symbol                     toSI                        m  kg   s   A   K mol  cd rad   10^  flags | group
// clang-format off
TO_QSPI const masterUnit_t masterUnits[] = {
  /*   0 m        */ { "m",                               const_1,                  {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_DISTANCE },
  /*   1 mm       */ { "mm",                              const_1,                  {   2,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_DISTANCE },
  /*   2 cm       */ { "cm",                              const_1,                  {   2,  0,  0,  0,  0,  0,  0,  0 },  -2, UT_DISTANCE },
  /*   3 km       */ { "km",                              const_1,                  {   2,  0,  0,  0,  0,  0,  0,  0 },   3, UT_DISTANCE },
  /*   4 in       */ { "in",                              const_InchToM,            {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*   5 ft       */ { "ft",                              const_FtToM,              {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*   6 sft      */ { "ft" STD_US,                       const39_SfeetToM,         {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*   7 yd       */ { "yd",                              const_YardToM,            {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*   8 mi       */ { "mi",                              const_MiToM,              {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*   9 nmi      */ { "nmi",                             const_NmiToM,             {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  10 fathom   */ { "fathom",                          const_FathomToM,          {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  11 fur      */ { "fur",                             const_furToM,             {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  12 point    */ { "point",                           const39_PointToMm,        {   2,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_DISTANCE },
  /*  13 au       */ { "au",                              const_AuToM,              {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  14 ly       */ { "ly",                              const_LyToM,              {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  15 pc       */ { "pc",                              const39_PcToM,            {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  16 li       */ { "l" STD_i_BREVE,                   const_LiToM,              {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  17 chi      */ { "ch" STD_i_BREVE,                  const39_1on3,             {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  18 yin      */ { "y" STD_i_BREVE "n",               const39_1on3,             {   2,  0,  0,  0,  0,  0,  0,  0 },   2, UT_DISTANCE },
  /*  19 cun      */ { "c" STD_u_GRAVE "n",               const39_1on3,             {   2,  0,  0,  0,  0,  0,  0,  0 },  -1, UT_DISTANCE },
  /*  20 zhang    */ { "zh" STD_a_GRAVE "ng",             const39_1on3,             {   2,  0,  0,  0,  0,  0,  0,  0 },   1, UT_DISTANCE },
  /*  21 fen      */ { "f" STD_e_MACRON "n",              const39_1on3,             {   2,  0,  0,  0,  0,  0,  0,  0 },  -2, UT_DISTANCE },
  /*  22 brds     */ { "brds",                            const_brdsTom,            {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /*  23 banana   */ { "Banana",                          const_bananamm,           {   2,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_DISTANCE },
  /*  24 m2       */ { "m" STD_SUP_2,                     const_1,                  {   4,  0,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_AREA },
  /*  25 mm2      */ { "mm" STD_SUP_2,                    const_1,                  {   4,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_AREA },
  /*  26 km2      */ { "km" STD_SUP_2,                    const_1,                  {   4,  0,  0,  0,  0,  0,  0,  0 },   6, UT_AREA },
  /*  27 ha       */ { "ha",                              const_10000,              {   4,  0,  0,  0,  0,  0,  0,  0 },   0, UT_AREA },
  /*  28 acre     */ { "acre",                            const_AccreToHa,          {   4,  0,  0,  0,  0,  0,  0,  0 },   4, UT_AREA },
  /*  29 acreus   */ { "acre" STD_US,                     const39_AccreusToHa,      {   4,  0,  0,  0,  0,  0,  0,  0 },   4, UT_AREA },
  /*  30 mu       */ { "m" STD_u_BREVE,                   const_MuToM2,             {   4,  0,  0,  0,  0,  0,  0,  0 },   0, UF_RECIP | UT_AREA },
  /*  31 ft2      */ { "ft" STD_SUP_2,                    const_Ft2ToM2,            {   4,  0,  0,  0,  0,  0,  0,  0 },   0, UT_AREA },
  /*  32 in2      */ { "in" STD_SUP_2,                    const_In2ToMm2,           {   4,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_AREA },
  /*  33 mi2      */ { "mi" STD_SUP_2,                    const_MiSqToKmSq,         {   4,  0,  0,  0,  0,  0,  0,  0 },   6, UT_AREA },
  /*  34 nmi2     */ { "nmi" STD_SUP_2,                   const_NmiSqToKmSq,        {   4,  0,  0,  0,  0,  0,  0,  0 },   6, UT_AREA },
  /*  35 m3       */ { "m" STD_SUP_3,                     const_1,                  {   6,  0,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_VOLUME },
  /*  36 L        */ { STD_litre,                         const_1,                  {   6,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_VOLUME },
  /*  37 mL       */ { "m" STD_litre,                     const_1,                  {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  38 mm3      */ { "mm" STD_SUP_3,                    const_1,                  {   6,  0,  0,  0,  0,  0,  0,  0 },  -9, UT_VOLUME },
  /*  39 in3      */ { "in" STD_SUP_3,                    const_In3Ml,              {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  40 ft3      */ { "ft" STD_SUP_3,                    const_Ft3L,               {   6,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_VOLUME },
  /*  41 galuk    */ { "gal" STD_UK,                      const_GalukToL,           {   6,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_VOLUME },
  /*  42 galus    */ { "gal" STD_US,                      const_GalusToL,           {   6,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_VOLUME },
  /*  43 flozuk   */ { "floz" STD_UK,                     const_FlozukToMl,         {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  44 flozus   */ { "floz" STD_US,                     const_FlozusToMl,         {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  45 qtuk     */ { "qt" STD_UK,                       const_QuartToL,           {   6,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_VOLUME },
  /*  46 qtus     */ { "qt" STD_US,                       const_QtusMl,             {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  47 pintuk   */ { "pint" STD_UK,                     const_PintukMl,           {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  48 pintus   */ { "pint" STD_US,                     const_PintlqMl,           {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  49 cupuk    */ { "cup" STD_UK,                      const_CupukMl,            {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  50 cupus    */ { "cup" STD_US,                      const_CupcMl,             {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  51 tbspuk   */ { "tbsp" STD_UK,                     const_TbspukMl,           {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  52 tbspus   */ { "Tbsp" STD_US,                     const_TbspcMl,            {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  53 tspuk    */ { "tsp" STD_UK,                      const39_TspukMl,          {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  54 tspus    */ { "tsp" STD_US,                      const_TspcMl,             {   6,  0,  0,  0,  0,  0,  0,  0 },  -6, UT_VOLUME },
  /*  55 barrel   */ { "barrel",                          const_BarrelToM3,         {   6,  0,  0,  0,  0,  0,  0,  0 },   0, UT_VOLUME },
  /*  56 kg       */ { "kg",                              const_1,                  {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_MASS },
  /*  57 g        */ { "g",                               const_1,                  {   0,  2,  0,  0,  0,  0,  0,  0 },  -3, UT_MASS },
  /*  58 t        */ { "t",                               const_1000,               {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  59 lbs      */ { "lbs",                             const_LbToKg,             {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  60 oz       */ { "oz",                              const_OzToG,              {   0,  2,  0,  0,  0,  0,  0,  0 },  -3, UT_MASS },
  /*  61 stone    */ { "stone",                           const_StoneToKg,          {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  62 cwt      */ { "cwt",                             const_CwtToKg,            {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  63 shortcwt */ { "s.cwt",                           const_ShortcwtToKg,       {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  64 shortton */ { "s.ton",                           const_ShorttonToKg,       {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  65 longton  */ { "l.ton",                           const_LongtonToKg,        {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  66 troz     */ { "tr" S3EM "oz",                    const_TrozToG,            {   0,  2,  0,  0,  0,  0,  0,  0 },  -3, UT_MASS },
  /*  67 carat    */ { "carat",                           const_CaratToG,           {   0,  2,  0,  0,  0,  0,  0,  0 },  -3, UT_MASS },
  /*  68 jin      */ { "j" STD_i_MACRON "n",              const_1on2,               {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  69 liang    */ { "li" STD_a_BREVE "ng",             const_1on2,               {   0,  2,  0,  0,  0,  0,  0,  0 },  -1, UT_MASS },
  /*  70 fir      */ { "fir",                             const_firToKg,            {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  71 slug     */ { "slug",                            const39_SlugToKg,         {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  72 slinch   */ { "slinch",                          const39_SlinchToKg,       {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  73 blob     */ { "blob",                            const39_SlinchToKg,       {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /*  74 s        */ { "s",                               const_1,                  {   0,  0,  2,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_TIME },
  /*  75 year     */ { "year",                            const_YearToS,            {   0,  0,  2,  0,  0,  0,  0,  0 },   0, UT_TIME },
  /*  76 ftn      */ { "ftn",                             const_ftnToS,             {   0,  0,  2,  0,  0,  0,  0,  0 },   0, UT_TIME },
  /*  77 K        */ { "K",                               const_1,                  {   0,  0,  0,  0,  2,  0,  0,  0 },   0, UF_SIBASE | UT_TEMPERATURE },
  /*  78 degC     */ { STD_DEGREE "C",                    const_1,                  {   0,  0,  0,  0,  2,  0,  0,  0 },   0, UF_AFFINE | UT_TEMPERATURE },
  /*  79 degF     */ { STD_DEGREE "F",                    const_9on5,               {   0,  0,  0,  0,  2,  0,  0,  0 },   0, UF_RECIP | UF_AFFINE | UT_TEMPERATURE },
  /*  80 degR     */ { STD_DEGREE "R",                    const_9on5,               {   0,  0,  0,  0,  2,  0,  0,  0 },   0, UF_RECIP | UT_TEMPERATURE },
  /*  81 eVkB     */ { "eV/k" STD_SUB_B,                  const39_kBeVK,            {   0,  0,  0,  0,  2,  0,  0,  0 },   0, UF_RECIP | UT_TEMPERATURE },
  /*  82 Pa       */ { "Pa",                              const_1,                  {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_PRESSURE },
  /*  83 kPa      */ { "kPa",                             const_KpaToPa,            {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  84 MPa      */ { "MPa",                             const_1,                  {  -2,  2, -4,  0,  0,  0,  0,  0 },   6, UT_PRESSURE },
  /*  85 bar      */ { "bar",                             const_BarToPa,            {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  86 atm      */ { "atm",                             const_AtmToPa,            {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  87 psi      */ { "psi",                             const39_PsiToPa,          {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  88 ksi      */ { "ksi",                             const39_KsiToMpa,         {  -2,  2, -4,  0,  0,  0,  0,  0 },   6, UT_PRESSURE },
  /*  89 torr     */ { "torr",                            const39_TorrToPa,         {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  90 mmHg     */ { "mmHg",                            const_MmhgToPa,           {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  91 inHg     */ { "inHg",                            const_InhgToPa,           {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  92 lbfft2   */ { "lbf/ft" STD_SUP_2,                const39_Lbsft2ToPa,       {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /*  93 J        */ { "J",                               const_1,                  {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_ENERGY },
  /*  94 Wh       */ { "Wh",                              const_WhToJ,              {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_ENERGY },
  /*  95 kWh      */ { "kWh",                             const_KwhToJ,             {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_ENERGY },
  /*  96 cal      */ { "cal",                             const_CalToJ,             {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_ENERGY },
  /*  97 Btu      */ { "Btu",                             const_BtuToJ,             {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_ENERGY },
  /*  98 eV       */ { "eV",                              const_e,                  {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_ENERGY },
  /*  99 erg      */ { "erg",                             const_1,                  {   4,  2, -4,  0,  0,  0,  0,  0 },  -7, UT_ENERGY },
  /* 100 foe      */ { "foe",                             const_1,                  {   4,  2, -4,  0,  0,  0,  0,  0 },  44, UT_ENERGY },
  /* 101 W        */ { "W",                               const_1,                  {   4,  2, -6,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_POWER },
  /* 102 hpE      */ { "hp" STD_SUB_E,                    const_HpeToW,             {   4,  2, -6,  0,  0,  0,  0,  0 },   0, UT_POWER },
  /* 103 hpM      */ { "hp" STD_SUB_M,                    const_HpmToW,             {   4,  2, -6,  0,  0,  0,  0,  0 },   0, UT_POWER },
  /* 104 hpUK     */ { "hp" STD_UK,                       const_HpukToW,            {   4,  2, -6,  0,  0,  0,  0,  0 },   0, UT_POWER },
  /* 105 N        */ { "N",                               const_1,                  {   2,  2, -4,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_FORCE },
  /* 106 lbf      */ { "lbf",                             const_LbfToN,             {   2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_FORCE },
  /* 107 kgf      */ { "kgf",                             const_gEarth,             {   2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_FORCE },
  /* 108 Nm       */ { "N" STD_DOT "m",                   const_1,                  {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_TORQUE },
  /* 109 ftlbf    */ { "ft" STD_DOT "lbf",                const_LbfftToNm,          {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_TORQUE },
  /* 110 inlbf    */ { "in" STD_DOT "lbf",                const_InlbsToNm,          {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_TORQUE },
  /* 111 mps      */ { "m/s",                             const_1,                  {   2,  0, -2,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_SPEED },
  /* 112 kmh      */ { "km/h",                            const39_Kmphmps,          {   2,  0, -2,  0,  0,  0,  0,  0 },   0, UT_SPEED },
  /* 113 mph      */ { "mph",                             const_Mphmps,             {   2,  0, -2,  0,  0,  0,  0,  0 },   0, UT_SPEED },
  /* 114 knot     */ { "knot",                            const39_KnotToMps,        {   2,  0, -2,  0,  0,  0,  0,  0 },   0, UT_SPEED },
  /* 115 fps      */ { "ft/s",                            const_fpsToMps,           {   2,  0, -2,  0,  0,  0,  0,  0 },   0, UT_SPEED },
  /* 116 furftn   */ { "fur/ftn",                         const39_fpfToMps,           {   2,  0, -2,  0,  0,  0,  0,  0 },   0, UT_SPEED },
  /* 117 rad      */ { "rad",                             const_1,                  {   0,  0,  0,  0,  0,  0,  0,  2 },   0, UF_SIBASE | UT_ANGLE },
  /* 118 radps    */ { "rad/s",                           const_1,                  {   0,  0, -2,  0,  0,  0,  0,  2 },   0, UF_SIBASE | UT_ANGULAR_SPEED },
  /* 119 rpm      */ { "RPM",                             const39_RpmRadps,         {   0,  0, -2,  0,  0,  0,  0,  2 },   0, UT_ANGULAR_SPEED },
  /* 120 degps    */ { STD_DEGREE "/s",                   const39_180onPi,          {   0,  0, -2,  0,  0,  0,  0,  2 },   0, UF_RECIP | UT_ANGULAR_SPEED },
  /* 121 mps2     */ { "m/s" STD_SUP_2,                   const_1,                  {   2,  0, -4,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_ACCELERATION },
  /* 122 fps2     */ { "ft/s" STD_SUP_2,                  const_FtToM,              {   2,  0, -4,  0,  0,  0,  0,  0 },   0, UT_ACCELERATION },
  /* 123 ins2     */ { "in/s" STD_SUP_2,                  const_InchToM,            {   2,  0, -4,  0,  0,  0,  0,  0 },   0, UT_ACCELERATION },
  /* 124 kgm3     */ { "kg/m" STD_SUP_3,                  const_1,                  {  -6,  2,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_DENSITY },
  /* 125 lbsin3   */ { "lbs/in" STD_SUP_3,                const39_Lbsin3ToKgm3,     {  -6,  2,  0,  0,  0,  0,  0,  0 },   0, UT_DENSITY },
  /* 126 tmm3     */ { "t/mm" STD_SUP_3,                  const_1,                  {  -6,  2,  0,  0,  0,  0,  0,  0 },  12, UT_DENSITY },
  /* 127 blobin3  */ { "blob/in" STD_SUP_3,               const39_Kgm3ToBlobin3,    {  -6,  2,  0,  0,  0,  0,  0,  0 },   0, UF_RECIP | UT_DENSITY },
  /* 128 Npm      */ { "N/m",                             const_1,                  {   0,  2, -4,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_LINEAR_FORCE_DENSITY },
  /* 129 lbfpft   */ { "lbf/ft",                          const39_SlugToKg,         {   0,  2, -4,  0,  0,  0,  0,  0 },   0, UT_LINEAR_FORCE_DENSITY },
  /* 130 kgfpm    */ { "kgf/m",                           const_gEarth,             {   0,  2, -4,  0,  0,  0,  0,  0 },   0, UT_LINEAR_FORCE_DENSITY },
  /* 131 kgpm     */ { "kg/m",                            const_1,                  {  -2,  2,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_LINEAR_MASS_DENSITY },
  /* 132 lbspft   */ { "lbs/ft",                          const39_LbsftToKgm,       {  -2,  2,  0,  0,  0,  0,  0,  0 },   0, UT_LINEAR_MASS_DENSITY },
  /* 133 m4       */ { "m" STD_SUP_4,                     const_1,                  {   8,  0,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_SECOND_MOMENT_OF_AREA },
  /* 134 mm4      */ { "mm" STD_SUP_4,                    const_1,                  {   8,  0,  0,  0,  0,  0,  0,  0 }, -12, UT_SECOND_MOMENT_OF_AREA },
  /* 135 in4      */ { "in" STD_SUP_4,                    const_In4ToMm4,           {   8,  0,  0,  0,  0,  0,  0,  0 }, -12, UT_SECOND_MOMENT_OF_AREA },
  /* 136 m6       */ { "m" STD_SUP_6,                     const_1,                  {  12,  0,  0,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_WARPING_CONSTANT },
  /* 137 mm6      */ { "mm" STD_SUP_6,                    const_1,                  {  12,  0,  0,  0,  0,  0,  0,  0 }, -18, UT_WARPING_CONSTANT },
  /* 138 in6      */ { "in" STD_SUP_6,                    const_In6ToMm6,           {  12,  0,  0,  0,  0,  0,  0,  0 }, -18, UT_WARPING_CONSTANT },
  /* 139 A        */ { "A",                               const_1,                  {   0,  0,  0,  2,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 140 mol      */ { "mol",                             const_1,                  {   0,  0,  0,  0,  0,  2,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 141 cd       */ { "cd",                              const_1,                  {   0,  0,  0,  0,  0,  0,  2,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  // The coherent electrical and magnetic units. They anchor no printed conversion pair, so they have no conversion type; the algebra reaches them through their
  // dimensions and the SI prefixes give the working spellings, mV through GHz, without a row each.
  /* 142 V        */ { "V",                               const_1,                  {   4,  2, -6, -2,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 143 ohm      */ { STD_OMEGA,                         const_1,                  {   4,  2, -6, -4,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 144 C        */ { "C",                               const_1,                  {   0,  0,  2,  2,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 145 F        */ { "F",                               const_1,                  {  -4, -2,  8,  4,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 146 H        */ { "H",                               const_1,                  {   4,  2, -4, -4,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 147 S        */ { "S",                               const_1,                  {  -4, -2,  6,  4,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 148 Wb       */ { "Wb",                              const_1,                  {   4,  2, -4, -2,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 149 T        */ { "T",                               const_1,                  {   0,  2, -4, -2,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 150 Hz       */ { "Hz",                              const_1,                  {   0,  0, -2,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_NOT_CONFIGURABLE },
  /* 151 Ah       */ { "Ah",                              const_3600,               {   0,  0,  2,  2,  0,  0,  0,  0 },   0, UT_NOT_CONFIGURABLE },
  // The HP-48 and Plus42 catalogue. Rows are APPENDED, never inserted: the index is the serialized UNIT.OP parameter, so an inserted row would silently re-point
  // every recorded program step.
  /* 152 min      */ { "min",                             const_60,                 {   0,  0,  2,  0,  0,  0,  0,  0 },   0, UT_TIME },
  /* 153 h        */ { "h",                               const_3600,               {   0,  0,  2,  0,  0,  0,  0,  0 },   0, UT_TIME },
  /* 154 d        */ { "d",                               const_86400,              {   0,  0,  2,  0,  0,  0,  0,  0 },   0, UT_TIME },
  /* 155 mil      */ { "mil",                             const_InchToM,            {   2,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_DISTANCE },
  /* 156 chain    */ { "chain",                           const39_ChainToM,           {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /* 157 rd       */ { "rd",                              const39_RodToM,             {   2,  0,  0,  0,  0,  0,  0,  0 },   0, UT_DISTANCE },
  /* 158 fermi    */ { "fermi",                           const_1,                  {   2,  0,  0,  0,  0,  0,  0,  0 }, -15, UT_DISTANCE },
  /* 159 a        */ { "a",                               const_1,                  {   4,  0,  0,  0,  0,  0,  0,  0 },   2, UT_AREA },
  /* 160 b        */ { "b",                               const_1,                  {   4,  0,  0,  0,  0,  0,  0,  0 }, -28, UT_AREA },
  /* 161 bu       */ { "bu",                              const_BushelToM3,         {   6,  0,  0,  0,  0,  0,  0,  0 },   0, UT_VOLUME },
  /* 162 pk       */ { "pk",                              const_PeckToM3,           {   6,  0,  0,  0,  0,  0,  0,  0 },   0, UT_VOLUME },
  /* 163 fbm      */ { "fbm",                             const_FbmToM3,            {   6,  0,  0,  0,  0,  0,  0,  0 },   0, UT_VOLUME },
  /* 164 st       */ { "st",                              const_1,                  {   6,  0,  0,  0,  0,  0,  0,  0 },   0, UT_VOLUME },
  /* 165 galC     */ { "galC",                            const_GalukToL,           {   6,  0,  0,  0,  0,  0,  0,  0 },  -3, UT_VOLUME },
  /* 166 grain    */ { "grain",                           const_GrainToG,           {   0,  2,  0,  0,  0,  0,  0,  0 },  -3, UT_MASS },
  /* 167 lbt      */ { "lbt",                             const_LbtToG,             {   0,  2,  0,  0,  0,  0,  0,  0 },  -3, UT_MASS },
  /* 168 Da       */ { "Da",                              const15_AmuToKg,            {   0,  2,  0,  0,  0,  0,  0,  0 },   0, UT_MASS },
  /* 169 dyn      */ { "dyn",                             const_1,                  {   2,  2, -4,  0,  0,  0,  0,  0 },  -5, UT_FORCE },
  /* 170 pdl      */ { "pdl",                             const_PdlToN,             {   2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_FORCE },
  /* 171 kip      */ { "kip",                             const_LbfToN,             {   2,  2, -4,  0,  0,  0,  0,  0 },   3, UT_FORCE },
  /* 172 therm    */ { "therm",                           const_ThermToJ,           {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_ENERGY },
  /* 173 inH2O    */ { "inH2O",                           const_Inh2oToPa,          {  -2,  2, -4,  0,  0,  0,  0,  0 },   0, UT_PRESSURE },
  /* 174 deg      */ { STD_DEGREE,                        const39_180onPi,          {   0,  0,  0,  0,  0,  0,  0,  2 },   0, UF_RECIP | UT_ANGLE },
  /* 175 grad     */ { "grad",                            const39_200onPi,          {   0,  0,  0,  0,  0,  0,  0,  2 },   0, UF_RECIP | UT_ANGLE },
  /* 176 arcmin   */ { "arcmin",                          const39_10800onPi,        {   0,  0,  0,  0,  0,  0,  0,  2 },   0, UF_RECIP | UT_ANGLE },
  /* 177 as       */ { "as",                              const39_648000onPi,       {   0,  0,  0,  0,  0,  0,  0,  2 },   0, UF_RECIP | UT_ANGLE },
  /* 178 sr       */ { "sr",                              const_1,                  {   0,  0,  0,  0,  0,  0,  0,  4 },   0, UF_SIBASE | UT_ANGLE },
  /* 179 lm       */ { "lm",                              const_1,                  {   0,  0,  0,  0,  0,  0,  2,  4 },   0, UF_SIBASE | UT_LUMINOUS },
  /* 180 lx       */ { "lx",                              const_1,                  {  -4,  0,  0,  0,  0,  0,  2,  4 },   0, UF_SIBASE | UT_LUMINOUS },
  /* 181 fc       */ { "fc",                              const_Ft2ToM2,            {  -4,  0,  0,  0,  0,  0,  2,  4 },   0, UF_RECIP | UT_LUMINOUS },
  /* 182 ph       */ { "ph",                              const_1,                  {  -4,  0,  0,  0,  0,  0,  2,  4 },   4, UT_LUMINOUS },
  /* 183 sb       */ { "sb",                              const_1,                  {  -4,  0,  0,  0,  0,  0,  2,  0 },   4, UT_LUMINOUS },
  /* 184 lam      */ { "lam",                             const39_1onpi,            {  -4,  0,  0,  0,  0,  0,  2,  0 },   4, UT_LUMINOUS },
  /* 185 flam     */ { "flam",                            const39_FlamToCdm2,         {  -4,  0,  0,  0,  0,  0,  2,  0 },   0, UT_LUMINOUS },
  /* 186 Gy       */ { "Gy",                              const_1,                  {   4,  0, -4,  0,  0,  0,  0,  0 },   0, UF_SIBASE | UT_RADIATION },
  /* 187 Sv       */ { "Sv",                              const_1,                  {   4,  0, -4,  0,  0,  0,  0,  0 },   0, UT_RADIATION },
  /* 188 Bq       */ { "Bq",                              const_1,                  {   0,  0, -2,  0,  0,  0,  0,  0 },   0, UT_RADIATION },
  /* 189 Ci       */ { "Ci",                              const_CiToBq,             {   0,  0, -2,  0,  0,  0,  0,  0 },   0, UT_RADIATION },
  /* 190 R        */ { "R",                               const_RToCkg,             {   0, -2,  2,  2,  0,  0,  0,  0 },   0, UT_RADIATION },
  /* 191 P        */ { "P",                               const_1,                  {  -2,  2, -2,  0,  0,  0,  0,  0 },  -1, UT_VISCOSITY },
  /* 192 St       */ { "St",                              const_1,                  {   4,  0, -2,  0,  0,  0,  0,  0 },  -4, UT_VISCOSITY },
  /* 193 c        */ { "c",                               const_c,                  {   2,  0, -2,  0,  0,  0,  0,  0 },   0, UT_SPEED },
  /* 194 ga       */ { "ga",                              const_gEarth,             {   2,  0, -4,  0,  0,  0,  0,  0 },   0, UT_ACCELERATION },
  /* 195 angstrom */ { STD_A_RING,                        const_1,                  {   2,  0,  0,  0,  0,  0,  0,  0 }, -10, UT_DISTANCE },
  /* 196 var      */ { "var",                             const_1,                  {   4,  2, -6,  0,  0,  0,  0,  0 },   0, UT_NOT_CONFIGURABLE },
  /* 197 varh     */ { "varh",                            const_3600,               {   4,  2, -4,  0,  0,  0,  0,  0 },   0, UT_NOT_CONFIGURABLE },
  /* 198 VA       */ { "V" STD_DOT "A",                   const_1,                  {   4,  2, -6,  0,  0,  0,  0,  0 },   0, UT_NOT_CONFIGURABLE },
};
// clang-format on

TO_QSPI const uint8_t unitBaseOfDim[UNIT_DIM_COUNT] = { U_m, U_kg, U_s, U_A, U_K, U_mol, U_cd, U_rad };

uint8_t unitRowOfAngleTag(angularMode_t am) {                                    // the row a tagged angle enters the algebra as: MUL-pi in radians, D.MS in degrees
  switch(am) {
    case amRadian:
    case amMultPi: return U_rad;
    case amGrad:   return U_grad;
    default:       return U_deg;
  }
}

bool_t unitRowTag(uint8_t idx, angularMode_t *am) {                              // the tag a pure row IS: deg, rad, grad; every other row false
  switch(idx) {
    case U_deg:
      *am = amDegree;
      return true;
    case U_rad:
      *am = amRadian;
      return true;
    case U_grad:
      *am = amGrad;
      return true;
    default:
      return false;
  }
}

uint8_t numMasterUnits(void) {
  return (uint8_t)(sizeof(masterUnits) / sizeof(masterUnits[0]));
}

const real_t *unitAffineOffsetOf(uint8_t idx) {                                  // the additive offset in kelvin of the affine units
  if(idx == U_degC) {
    return const_273p15;
  }
  if(idx == U_degF) {
    return const_459p67;
  }
  return NULL;
}


// The SI prefixes, ascending. The spelling is the serialization form and, through the same glyphAscii mapping the unit symbols use, the display form: micro is the one
// prefix whose printed symbol is not its ascii, and it renders as STD_mu.
// clang-format off
TO_QSPI const unitPrefix_t unitPrefixes[] = {
  { -30, "q"  }, { -27, "r" }, { -24, "y" }, { -21, "z" }, { -18, "a" }, { -15, "f" },
  { -12, "p"  }, {  -9, "n" }, {  -6, "u" }, {  -3, "m" }, {  -2, "c" }, {  -1, "d" },
  {   1, "da" }, {   2, "h" }, {   3, "k" }, {   6, "M" }, {   9, "G" }, {  12, "T" },
  {  15, "P"  }, {  18, "E" }, {  21, "Z" }, {  24, "Y" }, {  27, "R" }, {  30, "Q" },
};
// clang-format on

// The rows an SI prefix may attach to: the coherent power-1 symbols, plus the accepted non-SI units the prefixes are printed on in practice (litre, watt hour,
// electronvolt, bar). A compound symbol is absent unless the printed convention fixes which part the prefix binds to: kN.m does not state it, so the expression
// is built from its parts, kN divided by m; kVA is kV.A, the prefix on the lead part, which is where the entry puts it.
// clang-format off
TO_QSPI static const uint8_t unitsPrefixable[] = {
  U_m,
  U_L,
  U_g,        // kg is the SI base of mass, but the prefixes build on the gram
  U_s,
  U_K,
  U_Pa,
  U_bar,
  U_J,
  U_Wh,
  U_eV,
  U_W,
  U_N,
  U_rad,
  U_A,
  U_mol,
  U_cd,
  U_V,
  U_ohm,
  U_C,
  U_F,
  U_H,
  U_S,
  U_Wb,
  U_T,
  U_Hz,
  U_Ah,       // A.h like W.h: not coherent, but mAh is how the quantity is written
  U_pc,       // Mpc is how the distance is written, and the HP-48 takes it as a unit
  U_cal,      // kcal, the dietary calorie, likewise
  U_t,        // the tonne under its SI symbol: kt and Mt; femto is refused because ft is the foot
  U_Da,       // kDa, the biochemists' spelling
  U_as,       // the arcsecond under its SI symbol: mas and uas; atto on the second is refused for the same reason
  U_var,      // reactive power, the watt's equal: Mvar
  U_varh,     // and its hour, as the watt hour: kvarh
  U_VA,       // apparent power, V.A: the prefix binds to the lead part, kVA is kV.A
};
// clang-format on

// (prefixable row, prefix) pairs the table already spells as rows of their own. unitsCheck.py derives this set from the ascii names and fails the build if a pair is
// missing, points at a row of another dimension, or disagrees with it at 34 digits.
// clang-format off
TO_QSPI const unitPrefixRow_t unitPrefixRows[] = {
  { U_m,     -3,  U_mm    },  // m  milli -> mm
  { U_m,     -2,  U_cm    },  // m  centi -> cm
  { U_m,     3,   U_km    },  // m  kilo  -> km
  { U_L,     -3,  U_mL    },  // L  milli -> mL
  { U_g,     3,   U_kg    },  // g  kilo  -> kg
  { U_Pa,    3,   U_kPa   },  // Pa kilo  -> kPa
  { U_Pa,    6,   U_MPa   },  // Pa mega  -> MPa
  { U_Wh,    3,   U_kWh   },  // Wh kilo  -> kWh
  { 255,     0,   0       },  // terminator
};
// clang-format on

// (prefixable row, prefix) pairs whose spelling is a row of ANOTHER dimension, or another prefix on another row, so the prefixed reading must not be formed: a
// femto tonne would print ft and be read back as the foot, an atto second would print as and be read back as the arcsecond, a deci arcsecond would print das and be
// read back as ten seconds. unitsCheck.py derives this set the same way and fails the build if a pair here is spellable after all, or a two-reading spelling is
// refused on neither side.
// clang-format off
TO_QSPI const unitPrefixRow_t unitPrefixForbidden[] = {
  { U_t,     -15, U_ft    },  // t  femto -> ft, which is the foot
  { U_s,     -18, U_as    },  // s  atto  -> as, which is the arcsecond
  { U_as,    -1,  U_s     },  // as deci  -> das, which is deca on s, the reading the parser takes
  { 255,     0,   0       },  // terminator
};
// clang-format on

// Rows that are another row raised to an integer power: the m2 row is m to the 2. No blob keeps one: entry decomposes it onto its base, so m2 and m.m meet as one
// term, sqrt of an area lands back on the length, and the prefix and power machinery take only power-1 symbols. unitsCheck.py derives this set from the symbols and
// fails the build if a row is missing, mis-based or mis-scaled.
// clang-format off
TO_QSPI const unitPowerRow_t unitPowerRows[] = {
  { U_m2,    U_m,    2 },  // m2   = m^2
  { U_mm2,   U_mm,   2 },  // mm2  = mm^2
  { U_km2,   U_km,   2 },  // km2  = km^2
  { U_ft2,   U_ft,   2 },  // ft2  = ft^2
  { U_in2,   U_in,   2 },  // in2  = in^2
  { U_mi2,   U_mi,   2 },  // mi2  = mi^2
  { U_nmi2,  U_nmi,  2 },  // nmi2 = nmi^2
  { U_m3,    U_m,    3 },  // m3   = m^3
  { U_mm3,   U_mm,   3 },  // mm3  = mm^3
  { U_in3,   U_in,   3 },  // in3  = in^3
  { U_ft3,   U_ft,   3 },  // ft3  = ft^3
  { U_m4,    U_m,    4 },  // m4   = m^4
  { U_mm4,   U_mm,   4 },  // mm4  = mm^4
  { U_in4,   U_in,   4 },  // in4  = in^4
  { U_m6,    U_m,    6 },  // m6   = m^6
  { U_mm6,   U_mm,   6 },  // mm6  = mm^6
  { U_in6,   U_in,   6 },  // in6  = in^6
  { 255,     0,      0 },  // terminator
};
// clang-format on

// Rows whose symbol is written as an expression of other rows: the m/s row is m per s and the N.m row is N times m. No blob keeps one: entry decomposes it onto its
// parts, so the menu cell and the typed expression are one value, a power reaches the parts and a component cancels against them. A row spelled as one name, mph or
// Wh, is a unit and not an expression and stays one term. unitsCheck.py derives this set from the symbols and fails the build if a row is missing, mis-parted or
// mis-scaled. The eV/k_B row is the one expression that cannot decompose: k_B is a constant and not a row.
// clang-format off
TO_QSPI const unitCompoundRow_t unitCompoundRows[] = {
  { U_lbfft2,  U_lbf,   1, U_ft,  -2 },   // lbf/ft^2
  { U_Nm,      U_N,     1, U_m,    1 },   // N * m
  { U_ftlbf,   U_ft,    1, U_lbf,  1 },   // ft * lbf
  { U_inlbf,   U_in,    1, U_lbf,  1 },   // in * lbf
  { U_mps,     U_m,     1, U_s,   -1 },   // m/s
  { U_kmh,     U_km,    1, U_h,   -1 },   // km/h
  { U_fps,     U_ft,    1, U_s,   -1 },   // ft/s
  { U_furftn,  U_fur,   1, U_ftn, -1 },   // fur/ftn
  { U_radps,   U_rad,   1, U_s,   -1 },   // rad/s
  { U_degps,   U_deg,   1, U_s,   -1 },   // deg/s
  { U_mps2,    U_m,     1, U_s,   -2 },   // m/s^2
  { U_fps2,    U_ft,    1, U_s,   -2 },   // ft/s^2
  { U_ins2,    U_in,    1, U_s,   -2 },   // in/s^2
  { U_kgm3,    U_kg,    1, U_m,   -3 },   // kg/m^3
  { U_lbsin3,  U_lbs,   1, U_in,  -3 },   // lbs/in^3
  { U_tmm3,    U_t,     1, U_mm,  -3 },   // t/mm^3
  { U_blobin3, U_blob,  1, U_in,  -3 },   // blob/in^3
  { U_Npm,     U_N,     1, U_m,   -1 },   // N/m
  { U_lbfpft,  U_lbf,   1, U_ft,  -1 },   // lbf/ft
  { U_kgfpm,   U_kgf,   1, U_m,   -1 },   // kgf/m
  { U_kgpm,    U_kg,    1, U_m,   -1 },   // kg/m
  { U_lbspft,  U_lbs,   1, U_ft,  -1 },   // lbs/ft
  { U_VA,      U_V,     1, U_A,    1 },   // V * A
  { 255,       0,       0, 0,      0 },   // terminator
};
// clang-format on

// The order the SI× menu shows the multipliers in, as prefix slots (0 = none, else the unitPrefixes index plus one). unitPrefixes[] stays in magnitude order because
// the certificate and the AN0034 appendix are ordered by it; the menu leads with the six people reach for, so the common case is one press instead of a page hunt.
// Page 2 opens with "1", which strips a prefix.
// clang-format off
TO_QSPI const uint8_t unitPrefixCells[] = {
   8,  9, 10, 15, 16, 17,      // n  u  m  k  M  G
   0,  7, 11, 12, 13, 14,      // 1  p  c  d  da h
   1,  2,  3,  4,  5,  6,      // q  r  y  z  a  f
  18, 19, 20, 21, 22, 23,      // T  P  E  Z  Y  R
  24,                          // Q
};
// clang-format on

uint8_t numUnitPrefixes(void) {
  return (uint8_t)(sizeof(unitPrefixes) / sizeof(unitPrefixes[0]));
}

int8_t unitPrefixExpOf(uint8_t prefixIndex) {
  return prefixIndex < numUnitPrefixes() ? unitPrefixes[prefixIndex].exp10 : 0;
}

bool_t unitIsPrefixable(uint8_t idx) {
  for(unsigned i = 0; i < sizeof(unitsPrefixable) / sizeof(unitsPrefixable[0]); i++) {
    if(unitsPrefixable[i] == idx) {
      return true;
    }
  }
  return false;
}

bool_t unitPrefixForbids(uint8_t idx, int8_t pfx) {                             // the prefixed spelling is a row of another dimension, so the pick is refused
  for(int i = 0; unitPrefixForbidden[i].idx != 255; i++) {
    if(unitPrefixForbidden[i].idx == idx && unitPrefixForbidden[i].pfx == pfx) {
      return true;
    }
  }
  return false;
}


uint8_t unitPrefixSplit(uint8_t idx, int8_t pfx, int8_t *pfxOut) {               // the inverse: the km row is milli's starting point, m with a kilo on it
  *pfxOut = pfx;
  if(pfx == 0) {
    for(int i = 0; unitPrefixRows[i].idx != 255; i++) {
      if(unitPrefixRows[i].row == idx) {
        *pfxOut = unitPrefixRows[i].pfx;
        return unitPrefixRows[i].idx;
      }
    }
  }
  return idx;
}

uint8_t unitPrefixApply(uint8_t idx, int8_t pfx, int8_t *pfxOut) {               // the row and residual prefix a (unit, prefix) pick means
  *pfxOut = 0;
  if(pfx == 0 || !unitIsPrefixable(idx)) {
    return idx;
  }
  for(int i = 0; unitPrefixRows[i].idx != 255; i++) {
    if(unitPrefixRows[i].idx == idx && unitPrefixRows[i].pfx == pfx) {
      return unitPrefixRows[i].row;                                              // the table already has this one spelled out
    }
  }
  *pfxOut = pfx;
  return idx;
}

uint8_t unitPowerSplit(uint8_t idx, uint8_t *power) {                            // the base a powered spelling is built on; power 1 when idx is its own base
  *power = 1;
  for(int i = 0; unitPowerRows[i].row != 255; i++) {
    if(unitPowerRows[i].row == idx) {
      *power = unitPowerRows[i].power;
      return unitPowerRows[i].base;
    }
  }
  return idx;
}

const unitCompoundRow_t *unitCompoundOf(uint8_t idx) {                          // the two parts a compound spelling decomposes onto; NULL when the row is not one
  for(int i = 0; unitCompoundRows[i].row != 255; i++) {
    if(unitCompoundRows[i].row == idx) {
      return &unitCompoundRows[i];
    }
  }
  return NULL;
}


// The UNITS menu tree: per menu the units it shows by U_ name, six per page; the softkey row selects the operation (unshifted attaches, f converts to, g divides by).
// softmenus.c renders the labels from the symbols and keyboard.c maps the pressed cell onto fnUnitOp. The groups follow the CONV family and the HP-48 catalogue; the
// audit asserts every row is reachable from exactly one of them.
// clang-format off
TO_QSPI static const uint8_t unitsOf_LENGTH[] = { U_m, U_mm, U_cm, U_km, U_in, U_ft,
                                                  U_sft, U_yd, U_mi, U_nmi, U_fathom, U_fur,
                                                  U_point, U_au, U_ly, U_pc, U_li, U_chi,
                                                  U_yin, U_cun, U_zhang, U_fen, U_brds, U_banana,
                                                  U_mil, U_chain, U_rd, U_fermi, U_angstrom };  // 29 units
TO_QSPI static const uint8_t unitsOf_AREA[] = { U_m2, U_mm2, U_km2, U_ha, U_acre, U_acreus, U_mu, U_ft2, U_in2, U_mi2, U_nmi2, U_a, U_b };  // 13 units
TO_QSPI static const uint8_t unitsOf_VOLUME[] = { U_m3, U_L, U_mL, U_mm3, U_in3, U_ft3,
                                                  U_galuk, U_flozuk, U_qtuk, U_pintuk, U_cupuk, U_tbspuk,
                                                  U_galus, U_flozus, U_qtus, U_pintus, U_cupus, U_tbspus,
                                                  U_tspuk, U_tspus, U_barrel, U_bu, U_pk, U_fbm,
                                                  U_st, U_galC };  // 26 units; the seventh pair spills adjacent
TO_QSPI static const uint8_t unitsOf_MASS[] = { U_kg, U_g, U_t, U_lbs, U_oz, U_stone,
                                                U_cwt, U_shortcwt, U_shortton, U_longton, U_troz, U_carat,
                                                U_jin, U_liang, U_fir, U_slug, U_slinch, U_blob,
                                                U_grain, U_lbt, U_Da, U_mol };  // 22 units
TO_QSPI static const uint8_t unitsOf_TIME[] = { U_year, U_d, U_h, U_min, U_s, U_Hz, U_ftn };  // 7 units, the HP-48 softkey order: year d h min s Hz | ftn
TO_QSPI static const uint8_t unitsOf_TEMPERATURE[] = { U_K, U_degC, U_degF, U_degR, U_eVkB };  // 5 units
TO_QSPI static const uint8_t unitsOf_PRESSURE[] = { U_Pa, U_kPa, U_MPa, U_bar, U_atm, U_psi, U_ksi, U_torr, U_mmHg, U_inHg, U_inH2O, U_lbfft2 };  // 12 units
TO_QSPI static const uint8_t unitsOf_FORCE[] = { U_N, U_lbf, U_kgf, U_dyn, U_pdl, U_kip };  // 6 units
TO_QSPI static const uint8_t unitsOf_ENERGY[] = { U_J, U_Wh, U_kWh, U_cal, U_Btu, U_eV, U_erg, U_foe, U_therm, U_varh };  // 10 units
TO_QSPI static const uint8_t unitsOf_POWER[] = { U_W, U_hpE, U_hpM, U_hpUK, U_var, U_VA };  // 6 units
TO_QSPI static const uint8_t unitsOf_SPEED[] = { U_mps, U_kmh, U_fps, U_mph, U_knot, U_furftn, U_c, U_mps2, U_fps2, U_ins2, U_ga };  // 11 units
TO_QSPI static const uint8_t unitsOf_ANGLE[] = { U_deg, U_rad, U_grad, U_arcmin, U_as, U_sr, U_degps, U_radps, U_rpm };  // 9 units
TO_QSPI static const uint8_t unitsOf_ELEC[] = { U_A, U_V, U_ohm, U_C, U_F, U_H, U_S, U_Wb, U_T, U_Ah };  // 10 units
TO_QSPI static const uint8_t unitsOf_STRUCT[] = { U_Nm, U_ftlbf, U_inlbf, U_kgm3, U_lbsin3, U_tmm3,
                                                  U_blobin3, U_Npm, U_lbfpft, U_kgfpm, U_kgpm, U_lbspft,
                                                  U_m4, U_mm4, U_in4, U_m6, U_mm6, U_in6 };  // 18 units
TO_QSPI static const uint8_t unitsOf_LIGHT[] = { U_cd, U_lm, U_lx, U_fc, U_ph, U_sb, U_lam, U_flam };  // 8 units
TO_QSPI static const uint8_t unitsOf_RADIATION[] = { U_Gy, U_Sv, U_Bq, U_Ci, U_R };  // 5 units
TO_QSPI static const uint8_t unitsOf_VISCOSITY[] = { U_P, U_St };  // 2 units

TO_QSPI const unitsMenu_t unitsMenus[] = {
  { MNU_U_LENGTH,         29, unitsOf_LENGTH },
  { MNU_U_AREA,           13, unitsOf_AREA },
  { MNU_U_VOLUME,         26, unitsOf_VOLUME },
  { MNU_U_MASS,           22, unitsOf_MASS },
  { MNU_U_TIME,            7, unitsOf_TIME },
  { MNU_U_TEMPERATURE,     5, unitsOf_TEMPERATURE },
  { MNU_U_PRESSURE,       12, unitsOf_PRESSURE },
  { MNU_U_FORCE,           6, unitsOf_FORCE },
  { MNU_U_ENERGY,         10, unitsOf_ENERGY },
  { MNU_U_POWER,           6, unitsOf_POWER },
  { MNU_U_SPEED,          11, unitsOf_SPEED },
  { MNU_U_ANGLE,           9, unitsOf_ANGLE },
  { MNU_U_ELEC,           10, unitsOf_ELEC },
  { MNU_U_STRUCT,         18, unitsOf_STRUCT },
  { MNU_U_LIGHT,           8, unitsOf_LIGHT },
  { MNU_U_RADIATION,       5, unitsOf_RADIATION },
  { MNU_U_VISCOSITY,       2, unitsOf_VISCOSITY },
};
// clang-format on

const unitsMenu_t *unitsMenuOf(int16_t menuItem) {
  for(unsigned i = 0; i < sizeof(unitsMenus) / sizeof(unitsMenus[0]); i++) {
    if(unitsMenus[i].menuItem == menuItem) {
      return &unitsMenus[i];
    }
  }
  return NULL;
}

#endif // OPTION_UNIT_ALGEBRA
