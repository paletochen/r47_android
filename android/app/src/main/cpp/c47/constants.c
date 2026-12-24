// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file constants.c List of constant description
 * see: https://physics.nist.gov/cuu/index.html
 ***********************************************/

#include "c47.h"

extern const real_t *realtConstants[NOUC];

#if defined(OPTION_UNIT_ALGEBRA)
  // The SI unit each constant takes when FLAG_UCNST is set, spelled as the state file spells a unit and parsed by unitParseAscii at
  // recall; "" for the mathematical constants, the ratios, the geodetic shape numbers, NaN and the infinities, which stay plain.
  // Index = the generateConstants.c order; unitsCheck.py proves every spelling parses and that the derived constants' dimensions follow
  // from the base ones (R = N_A k, c2 = h c / k, ...).
  TO_QSPI static const char * const constantUnits[NOUC] = {
  /*000*/ "d",            /*001*/ "m",            /*002*/ "m",            /*003*/ "m",             // a a0 aMoon aEarth
  /*004*/ "m/s",          /*005*/ "W*m^2",        /*006*/ "m*K",          /*007*/ "C",             // c c1 c2 e
  /*008*/ "",             /*009*/ "C/mol",        /*010*/ "",             /*011*/ "",              // eE F Falpha Fdelta
  /*012*/ "m^3/kg/s^2",   /*013*/ "S",            /*014*/ "",             /*015*/ "",              // G G0 GC ge
  /*016*/ "m^3/s^2",      /*017*/ "m/s^2",        /*018*/ "J*s",          /*019*/ "J*s",           // GM gEarth Planck PlanckOn2pi
  /*020*/ "J/K",          /*021*/ "Hz/V",         /*022*/ "m",            /*023*/ "kg",            // k KJ lPL me
  /*024*/ "kg",           /*025*/ "kg",           /*026*/ "",             /*027*/ "kg",            // MMoon mn mnOnmp mp
  /*028*/ "kg",           /*029*/ "",             /*030*/ "kg",           /*031*/ "J",             // mPL mpOnme mu muc2
  /*032*/ "kg",           /*033*/ "kg",           /*034*/ "kg",           /*035*/ "1/mol",         // mmu mSun mEarth NA
  /*036*/ "",             /*037*/ "Pa",           /*038*/ "J/mol/K",      /*039*/ "m",             // NaN p0 R re
  /*040*/ "ohm",          /*041*/ "m",            /*042*/ "1/m",          /*043*/ "m",             // RK RMoon RInfinity RSun
  /*044*/ "m",            /*045*/ "m",            /*046*/ "m",            /*047*/ "",              // REarth Sa Sb Se2
  /*048*/ "",             /*049*/ "",             /*050*/ "K",            /*051*/ "K",             // Sep2 Sfm1 T0 TP
  /*052*/ "s",            /*053*/ "m^3/mol",      /*054*/ "ohm",          /*055*/ "",              // tPL Vm Z0 alpha
  /*056*/ "",             /*057*/ "",             /*058*/ "Hz/T",         /*059*/ "Hz",            // K0 gammaEM gammap DELTAvcs
  /*060*/ "F/m",          /*061*/ "m",            /*062*/ "m",            /*063*/ "m",             // epsilon0 lambdaC lambdaCn lambdaCp
  /*064*/ "H/m",          /*065*/ "J/T",          /*066*/ "J/T",          /*067*/ "",              // mu0 muB mue mueOnmuB
  /*068*/ "J/T",          /*069*/ "J/T",          /*070*/ "J/T",          /*071*/ "J/T",           // mun mup muu mumu
  /*072*/ "W/m^2/K^4",    /*073*/ "",             /*074*/ "Wb",           /*075*/ "rad/s",         // sigmaB PHI PHI0 omega
  /*076*/ "",             /*077*/ "",             /*078*/ "",             /*079*/ "",              // minusInfinity plusInfinity 0 BB
  /*080*/ "",             /*081*/ "",             /*082*/ "",             /*083*/ "",              // DeltaS movSofa 2pi pi
  };
#endif // OPTION_UNIT_ALGEBRA

/********************************************//**
 * \brief Replaces the X content with the selected
 * constant. Enables \b stack \b lift and refreshes the stack
 *
 * \param[in] constant uint16_t Index of the constant to store in X
 * \return void
 ***********************************************/
void fnConstant(const uint16_t constant) {
  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    if(constant >= NOUC) {
      sprintf(errorMessage, "parameter constant (%" PRIu16 ") is out of bounds, constant must be less or equal to %" PRId32, constant, NOUC - 1);
      moreInfoOnError("In function fnConstant:", errorMessage, NULL, NULL);
      return;
    }
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)

  liftStack();
  currentSolverStatus &= ~SOLVER_STATUS_READY_TO_EXECUTE;

  reallocateRegister(REGISTER_X, dtReal34, 0, amNone);

  realToReal34(realtConstants[constant], REGISTER_REAL34_DATA(REGISTER_X));

  #if defined(OPTION_UNIT_ALGEBRA)
    if(getSystemFlag(FLAG_UCNST) && constantUnits[constant][0] != 0) {        // the constant takes its SI unit: g is 9.80665 m/s^2, k is J/K
      unitBlob_t blob;
      real34_t v;
      real34Copy(REGISTER_REAL34_DATA(REGISTER_X), &v);
      if(unitParseAscii(constantUnits[constant], &blob)) {
        unitMaterialize(REGISTER_X, &v, &blob);
      }
    }
  #endif // OPTION_UNIT_ALGEBRA

  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);

  setLastintegerBasetoZero();
}



/********************************************//**
 * \brief Replaces the X content with the circumference
 * to diameter ratio pi: 3,1415926. Enables \b stack
 * \b lift and refreshes the stack.
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 * \return void
 ***********************************************/
void fnPi(uint16_t unusedButMandatoryParameter) {
  liftStack();
  currentSolverStatus &= ~SOLVER_STATUS_READY_TO_EXECUTE;

  convertRealToResultRegister(const39_pi, REGISTER_X, amNone);
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);

  setLastintegerBasetoZero();
}
