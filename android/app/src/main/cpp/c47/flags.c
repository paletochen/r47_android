// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file flags.c
 ***********************************************/

#include "c47.h"

uint64_t systemFlags0Changed = 0xFFFFFFFFFFFFFFFF;
uint64_t systemFlags1Changed = 0xFFFFFFFFFFFFFFFF;
uint64_t systemFlags2Changed = 0xFFFFFFFFFFFFFFFF;


static void _setSystemFlag(unsigned int sf) {
  int32_t flag = sf & 0x3fff;

  if(flag < 64) {
    systemFlags0Changed |= (~systemFlags0 & ((uint64_t)1 << flag));
    systemFlags0 |= ((uint64_t)1 << flag);
  }
  else {
    systemFlags1Changed |= (~systemFlags1 & ((uint64_t)1 << (flag - 64)));
    systemFlags1 |= ((uint64_t)1 << (flag - 64));
  }
}

static void _clearSystemFlag(unsigned int sf) {
  int32_t flag = sf & 0x3fff;

  if(flag < 64) {
    systemFlags0Changed |= (systemFlags0 & ((uint64_t)1 << flag));
    systemFlags0 &= ~((uint64_t)1 << flag);
  }
  else {
    systemFlags1Changed |= (systemFlags1 & ((uint64_t)1 << (flag - 64)));
    systemFlags1 &= ~((uint64_t)1 << (flag - 64));
  }
}

static void _flipSystemFlag(unsigned int sf) {
  int32_t flag = sf & 0x3fff;

  if(flag < 64) {
    systemFlags0Changed |= ((uint64_t)1 << flag);
    systemFlags0 ^=  ((uint64_t)1 << flag);
  }
  else {
    systemFlags1Changed |= ((uint64_t)1 << (flag - 64));
    systemFlags1 ^=  ((uint64_t)1 << (flag - 64));
  }
}

bool_t getSystemFlag(int32_t sf);

TO_QSPI const uint16_t refreshStateFlags[] = {       //these flags need to update the corresponding softkey status
  FLAG_YMD, FLAG_DMY, FLAG_MDY, FLAG_TDM24, FLAG_CPXRES, FLAG_SPCRES,
  FLAG_CPXj, FLAG_POLAR, FLAG_LEAD0, FLAG_DENANY, FLAG_DENFIX, FLAG_SSIZE8,
  FLAG_MULTx, FLAG_ENGOVR, FLAG_ENDPMT, FLAG_HPRP, FLAG_MNUp1, FLAG_HPBASE,
  FLAG_NUMLOCK, FLAG_CPXMULT, FLAG_ERPN, FLAG_TOPFX, FLAG_CARRY, FLAG_OVERFLOW, FLAG_FRCYC, FLAG_M_ALL,
  FLAG_LARGELI, FLAG_alphaCAP, FLAG_2TO10, FLAG_AMORT_HP12C, FLAG_CPXPLOT, FLAG_IMPLOT, FLAG_SHOWX, FLAG_SHOWY,
  FLAG_PBOX, FLAG_PCURVE, FLAG_PCROS, FLAG_PPLUS, FLAG_PLINE, FLAG_SCALE,
  FLAG_VECT, FLAG_NVECT, FLAG_TOPHEX, FLAG_FGGR, FLAG_BOLD, FLAG_SIGZEROS,
  FLAG_PRMS, FLAG_PINTG, FLAG_PDIFF, FLAG_PSHADE, FLAG_PL_2L, FLAG_AUTOVALID, FLAG_GRFRHS,
  FLAG_SERCON, FLAG_T47, FLAG_UCNST, FLAG_UCOMB
};

TO_QSPI const uint16_t clearStatusBarFlags[] = {       //these flags need to clear the statusbar and start SB again
  FLAG_SBdate, FLAG_SBcr, FLAG_SBcpx, FLAG_SBang, FLAG_SBint, FLAG_SBmx,
  FLAG_SBtvm, FLAG_SBoc, FLAG_SBss, FLAG_SBstpw, FLAG_SBser, FLAG_SBprn,
  FLAG_SBbatV, FLAG_SBshfR, FLAG_SBfrac, FLAG_SBwoy, FLAG_SBtime, FLAG_FRACT,
  FLAG_IRFRAC, FLAG_IRFRQ, FLAG_SBadm
};

static void systemFlagAction(uint16_t systemFlag, flagAction_t action) {
  // Check refreshStateFlags:        //these flags need to update the corresponding softkey status
  for(uint_fast16_t i = 0; i < nbrOfElements(refreshStateFlags); i++) {
    if(systemFlag == refreshStateFlags[i]) {
      fnRefreshState();
      goto doInteractionFlags;
    }
  }

  // Check clearStatusBarFlags       //these flags need to clear the statusbar and start SB again
  for(uint_fast16_t i = 0; i < nbrOfElements(clearStatusBarFlags); i++) {
    if(systemFlag == clearStatusBarFlags[i]) {
      reallyClearStatusBar(201);
      fnRefreshState();
      screenUpdatingMode &= ~SCRUPD_MANUAL_STATUSBAR;
      goto doInteractionFlags;
    }
  }

  if(systemFlag == FLAG_BCD) {
    if(getSystemFlag(systemFlag) && action != FLAG_CLEAR && lastIntegerBase == 0) {
      fnChangeBaseJM(10);
    }
  }

doInteractionFlags:
  switch(systemFlag) {
    case FLAG_SBfrac:
              lastIntegerBase = 0; //needed to reset the annunciator
              break;

    case FLAG_SBadm:
    case FLAG_SBang:
              if(systemFlag == FLAG_SBadm && !getSystemFlag(FLAG_SBadm)) {  //the basic angular mode annunciator cannot remain without the angular mode display
                _clearSystemFlag(FLAG_SBang);
              }
              else if(systemFlag == FLAG_SBang && getSystemFlag(FLAG_SBang)) { //and the basic annunciator requires the angular mode display
                _setSystemFlag(FLAG_SBadm);
              }
              break;

    case FLAG_SBdate:
              if(getSystemFlag(FLAG_SBdate) && getSystemFlag(FLAG_SBtime) && getSystemFlag(FLAG_SBwoy)) {
                _clearSystemFlag(FLAG_SBtime);  // date, time and WoY do not fit together; the default clears the time
              }
              break;

    case FLAG_SBwoy :
    case FLAG_SBtime:
              if(systemFlag == FLAG_SBtime && getSystemFlag(FLAG_SBtime) && getSystemFlag(FLAG_SBdate)) {    // time and WoY are exclusive only while the date shows;
                _clearSystemFlag(FLAG_SBwoy);
              }
              else if(systemFlag == FLAG_SBwoy && getSystemFlag(FLAG_SBwoy) && getSystemFlag(FLAG_SBdate)) { // with the date off both fit, the time in the date position.
                _clearSystemFlag(FLAG_SBtime);
              }
              break;

    case FLAG_FRACT:
              if(getSystemFlag(FLAG_FRACT)) {
                _clearSystemFlag(FLAG_IRFRAC);
                _clearSystemFlag(FLAG_IRFRQ);
              }
              break;

    case FLAG_IRFRAC:
              if(getSystemFlag(FLAG_IRFRAC)) {
                _clearSystemFlag(FLAG_FRACT);
                _setSystemFlag(FLAG_IRFRQ);
              }
              break;

     case FLAG_IRFRQ:
              if(getSystemFlag(FLAG_FRACT)) {
                _clearSystemFlag(FLAG_FRACT);
                _setSystemFlag(FLAG_IRFRAC);
              }
              break;

    // Graph plot marker interlocks: at least one of PLINE/PBOX/PCROS/PPLUS stays on;
    // PBOX/PCROS/PPLUS are mutually exclusive; PCURVE implies PLINE
    case FLAG_PLINE:
              if(!getSystemFlag(FLAG_PLINE) && !getSystemFlag(FLAG_PCROS) && !getSystemFlag(FLAG_PBOX) && !getSystemFlag(FLAG_PPLUS)) {
                _setSystemFlag(FLAG_PBOX);
              }
              if(!getSystemFlag(FLAG_PLINE)) {
                _clearSystemFlag(FLAG_PCURVE);
              }
              break;

    case FLAG_PBOX:
              if(getSystemFlag(FLAG_PBOX)) {
                _clearSystemFlag(FLAG_PCROS);
                _clearSystemFlag(FLAG_PPLUS);
              }
              if(!getSystemFlag(FLAG_PCROS) && !getSystemFlag(FLAG_PBOX) && !getSystemFlag(FLAG_PPLUS)) {
                _setSystemFlag(FLAG_PLINE);
              }
              break;

    case FLAG_PCROS:
              if(getSystemFlag(FLAG_PCROS)) {
                _clearSystemFlag(FLAG_PBOX);
                _clearSystemFlag(FLAG_PPLUS);
              }
              if(!getSystemFlag(FLAG_PCROS) && !getSystemFlag(FLAG_PBOX) && !getSystemFlag(FLAG_PPLUS)) {
                _setSystemFlag(FLAG_PLINE);
              }
              break;

    case FLAG_PPLUS:
              if(getSystemFlag(FLAG_PPLUS)) {
                _clearSystemFlag(FLAG_PBOX);
                _clearSystemFlag(FLAG_PCROS);
              }
              if(!getSystemFlag(FLAG_PCROS) && !getSystemFlag(FLAG_PBOX) && !getSystemFlag(FLAG_PPLUS)) {
                _setSystemFlag(FLAG_PLINE);
              }
              break;

    case FLAG_PCURVE:
              if(getSystemFlag(FLAG_PCURVE)) {
                _setSystemFlag(FLAG_PLINE);
              }
              break;

    // Graph plot overlay interlocks: overlays and vectors are mutually exclusive groups;
    // PSHADE implies PINTG (nothing to shade without the integral)
    case FLAG_PINTG:
              if(getSystemFlag(FLAG_PINTG)) {
                _clearSystemFlag(FLAG_VECT);
                _clearSystemFlag(FLAG_NVECT);
              }
              else {
                _clearSystemFlag(FLAG_PSHADE);
              }
              break;

    case FLAG_PDIFF:
    case FLAG_PRMS:
              if(getSystemFlag(systemFlag)) {
                _clearSystemFlag(FLAG_VECT);
                _clearSystemFlag(FLAG_NVECT);
              }
              break;

    case FLAG_PSHADE:
              if(getSystemFlag(FLAG_PSHADE)) {
                _setSystemFlag(FLAG_PINTG);
                _clearSystemFlag(FLAG_VECT);
                _clearSystemFlag(FLAG_NVECT);
              }
              break;

    case FLAG_VECT:
              if(getSystemFlag(FLAG_VECT)) {
                _clearSystemFlag(FLAG_NVECT);
                _clearSystemFlag(FLAG_PINTG);
                _clearSystemFlag(FLAG_PDIFF);
                _clearSystemFlag(FLAG_PRMS);
                _clearSystemFlag(FLAG_PSHADE);
              }
              break;

    case FLAG_NVECT:
              if(getSystemFlag(FLAG_NVECT)) {
                _clearSystemFlag(FLAG_VECT);
                _clearSystemFlag(FLAG_PINTG);
                _clearSystemFlag(FLAG_PDIFF);
                _clearSystemFlag(FLAG_PRMS);
                _clearSystemFlag(FLAG_PSHADE);
              }
              break;

    // Complex plot interlocks: CPXPLOT and IMPLOT are mutually exclusive
    case FLAG_CPXPLOT:
              if(getSystemFlag(FLAG_CPXPLOT)) {
                _clearSystemFlag(FLAG_IMPLOT);
              }
              break;

    case FLAG_IMPLOT:
              if(getSystemFlag(FLAG_IMPLOT)) {
                _clearSystemFlag(FLAG_CPXPLOT);
              }
              break;

    case FLAG_TDM24:
              timeSetSystemTimeFormat(action);
              break;

    case FLAG_SERCON:
              serialConsoleApply();
              #if defined(SERIAL_CONSOLE_AVAILABLE)
                if(getSystemFlag(FLAG_SERCON) && !serialConsoleIsOn()) {
                  _clearSystemFlag(FLAG_SERCON);  // SERIO_IS_ENABLED is still 0: in the simulator the port could not be opened, or there is no free memory
                  displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
                  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
                    moreInfoOnError("In function systemFlagAction:", "the serial console port did not start.", NULL, NULL);
                  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
                }
              #endif // SERIAL_CONSOLE_AVAILABLE
              if(!getSystemFlag(FLAG_SERCON)) {
                _clearSystemFlag(FLAG_T47);  // T47 needs the serial console
              }
              break;

    case FLAG_T47:
              if(getSystemFlag(FLAG_T47) && !getSystemFlag(FLAG_SERCON)) {
                _clearSystemFlag(FLAG_T47);  // The requests come on the serial console
                displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
                #if (EXTRA_INFO_ON_CALC_ERROR == 1)
                  moreInfoOnError("In function systemFlagAction:", "T47 needs the serial console: set S.CON first.", NULL, NULL);
                #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
              }
              break;

    default: break;
  }

  updateShiftOnTline();                                // a status bar setting can have taken the room for the shift indicator, or given it back
}

void setSystemFlag(unsigned int sf) {
  _setSystemFlag(sf);
  systemFlagAction(sf, FLAG_SET);
}

void clearSystemFlag(unsigned int sf) {
  _clearSystemFlag(sf);
  systemFlagAction(sf, FLAG_CLEAR);
}

void flipSystemFlag(unsigned int sf) {
  _flipSystemFlag(sf);
  systemFlagAction(sf, FLAG_FLIP);
}

bool_t getSystemFlag(int32_t sf) {
  int32_t flag = sf & 0x3fff;

  if(flag < 64) {
    return (systemFlags0 & ((uint64_t)1 << flag)) != 0;
  }
  else {
    return (systemFlags1 & ((uint64_t)1 << (flag - 64))) != 0;
  }
}

bool_t didSystemFlagChange(int32_t sf) {
  int32_t flag = sf & 0x3fff;
  bool_t returnvalue;
  if(flag < 64) {
    returnvalue = (systemFlags0Changed & ((uint64_t)1 << flag)) != 0;
    systemFlags0Changed &= ~((uint64_t)1 << flag);
  }
  else if(flag < 128) {
    returnvalue = (systemFlags1Changed & ((uint64_t)1 << (flag - 64))) != 0;
    systemFlags1Changed &= ~((uint64_t)1 << (flag - 64));
  }
  else {
    returnvalue = (systemFlags2Changed & ((uint64_t)1 << (flag - 128))) != 0;
    systemFlags2Changed &= ~((uint64_t)1 << (flag - 128));
  }
  return returnvalue;
}

void setSystemFlagChanged(int32_t sf) {  // only valid for labels from SETTING_...
  int32_t flag = sf & 0x3fff;

  if(flag < 64) {
    systemFlags0Changed |= ((uint64_t)1 << (flag-0));
  }
  else if(flag < 128) {
    systemFlags1Changed |= ((uint64_t)1 << (flag-64));
  }
  else {
    systemFlags2Changed |= ((uint64_t)1 << (flag-128));
  }
}

void setAllSystemFlagChanged(void) {
  systemFlags0Changed = 0xFFFFFFFFFFFFFFFF;
  systemFlags1Changed = 0xFFFFFFFFFFFFFFFF;
  systemFlags2Changed = 0xFFFFFFFFFFFFFFFF;
}


/********************************************//**
 * \brief Puts back system flags saved earlier, without the flag actions. The flags that differ are marked changed for the status bar, and the status bar
 *        is cleared and drawn again when one of them moves the fields on it
 *
 * \param[in] sf0 uint64_t the saved systemFlags0
 * \param[in] sf1 uint64_t the saved systemFlags1
 * \return void
 ***********************************************/
void restoreSystemFlags(uint64_t sf0, uint64_t sf1) {
  const uint64_t changed0 = systemFlags0 ^ sf0;
  const uint64_t changed1 = systemFlags1 ^ sf1;
  systemFlags0Changed |= changed0;
  systemFlags1Changed |= changed1;
  systemFlags0 = sf0;
  systemFlags1 = sf1;
  for(uint_fast16_t i = 0; i < nbrOfElements(clearStatusBarFlags); i++) {
    const int32_t flag = clearStatusBarFlags[i] & 0x3fff;
    if(((flag < 64 ? changed0 >> flag : changed1 >> (flag - 64)) & 1) != 0) {
      reallyClearStatusBar(202);
      screenUpdatingMode &= ~SCRUPD_MANUAL_STATUSBAR;
      return;
    }
  }
}



void forceSystemFlag(unsigned int sf, int set) {
  if(set) {
    setSystemFlag(sf);
  }
  else {
    clearSystemFlag(sf);
  }
}



static void _setAlpha(void) {
  if(calcMode != CM_EIM) {
    calcModeAim(NOPARAM);
  }
}

static void _clearAlpha(void) {
  if(calcMode == CM_EIM) {
    if(softmenu[softmenuStack[0].softmenuId].menuItem == -MNU_EQ_EDIT) {
      calcModeNormal();
      if(allFormulae[currentFormula].pointerToFormulaData == C47_NULL) {
        deleteEquation(currentFormula);
      }
    }
    popSoftmenu();
  }
  else {
    calcModeNormal();
  }
}



/********************************************//**
 * \brief Returns the status of a flag
 *
 * \param[in] flag uint16_t
 * \return bool_t
 ***********************************************/
bool_t getFlag(uint16_t flag) {
  if(flag & 0x8000) { // System flag
    return getSystemFlag(flag);
  }

  else if(flag <= FLAG_K) { // Global flag
    return (globalFlags[flag/16] & (1u << (flag%16))) != 0;
  }

  else if(flag <= LAST_LOCAL_FLAG) { // Local flag
    if(currentLocalFlags != NULL) {
      flag -= NUMBER_OF_GLOBAL_FLAGS;
      if(flag < NUMBER_OF_LOCAL_FLAGS) {
        return (*currentLocalFlags & (1u << (uint32_t)flag)) != 0;
      }
      else {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgNotDefinedMustBe], "getFlag", "local flag", flag, NUMBER_OF_LOCAL_FLAGS - 1);
        displayBugScreen(errorMessage);
      }
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    else {
      moreInfoOnError("In function getFlag:", "no local flags defined!", "", "");
    }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else if(FLAG_M <= flag && flag <= FLAG_W) { // Extra global flag
    flag -= 99;
    return (globalFlags[flag/16] & (1u << (flag%16))) != 0;
  }

  return false;
 }



/********************************************//**
 * \brief Returns the status of a system flag
 *
 * \param[in] systemFlag uint16_t
 * \return void
 ***********************************************/
void fnGetSystemFlag(uint16_t systemFlag) {
  if(getSystemFlag(systemFlag)) {
    temporaryInformation = TI_TRUE;
  }
  else {
    temporaryInformation = TI_FALSE;
  }
 }



/********************************************//**
 * \brief Sets a flag
 *
 * \param[in] flag uint16_t
 * \return void
 ***********************************************/
void fnSetFlag(uint16_t flag) {
  if(flag & 0x8000) { // System flag
    if(isSystemFlagWriteProtected(flag)) {
      temporaryInformation = TI_NO_INFO;
      if(programRunStop == PGM_WAITING) {
        programRunStop = PGM_STOPPED;
      }
      displayCalcErrorMessage(ERROR_WRITE_PROTECTED_SYSTEM_FLAG, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "protected system flag (%" PRIu16 ")!", (uint16_t)(flag & 0x3fff));
        moreInfoOnError("In function fnSetFlag:", "Tying to set a write", errorMessage, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }
    else if(flag == FLAG_ALPHA) {
      leaveTamModeIfEnabled();
      _setAlpha();
    }
    else {
      setSystemFlag(flag);
    }
  }

  else if(flag <= FLAG_K) { // Global flag
    globalFlags[flag/16] |= 1u << (flag%16);
  }

  else if(flag <= LAST_LOCAL_FLAG) { // Local flag
    if(currentLocalFlags != NULL) {
      flag -= NUMBER_OF_GLOBAL_FLAGS;
      if(flag < NUMBER_OF_LOCAL_FLAGS) {
        *currentLocalFlags |=  (1u << (uint32_t)flag);
      }
      else {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgNotDefinedMustBe], "fnSetFlag", "local flag", flag, NUMBER_OF_LOCAL_FLAGS - 1);
        displayBugScreen(errorMessage);
      }
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    else {
      moreInfoOnError("In function fnSetFlag:", "no local flags defined!", "", "");
    }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else if(FLAG_M <= flag && flag <= FLAG_W) { // Extra global flag
    flag -= 99;
    globalFlags[flag/16] |= 1u << (flag%16);
  }

  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
  else {
    if(flag < FLAG_M) {
      sprintf(tmpString, "there is no local flag above .31 (%" PRIu16 ")", flag);
    }
    else {
      sprintf(tmpString, "there is no flag beyond FLAG_W (%" PRIu16 ")", flag);
    }
    moreInfoOnError("In function fnSetFlag:", tmpString, "", "");
  }
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
}



/********************************************//**
 * \brief Clears a flag
 *
 * \param[in] flags uint16_t
 * \return void
 ***********************************************/
void fnClearFlag(uint16_t flag) {
  if(flag & 0x8000) { // System flag
    if(isSystemFlagWriteProtected(flag)) {
      temporaryInformation = TI_NO_INFO;
      if(programRunStop == PGM_WAITING) {
        programRunStop = PGM_STOPPED;
      }
      displayCalcErrorMessage(ERROR_WRITE_PROTECTED_SYSTEM_FLAG, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "protected system flag (%" PRIu16 ")!", (uint16_t)(flag & 0x3fff));
        moreInfoOnError("In function fnClearFlag:", "Tying to clear a write", errorMessage, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }
    else if(flag == FLAG_ALPHA) {
      leaveTamModeIfEnabled();
      _clearAlpha();
    }
    else {
      clearSystemFlag(flag);
    }
  }

  else if(flag <= FLAG_K) { // Global flag
    globalFlags[flag/16] &= ~(1u << (flag%16));
  }

  else if(flag <= LAST_LOCAL_FLAG) { // Local flag
    if(currentLocalFlags != NULL) {
      flag -= NUMBER_OF_GLOBAL_FLAGS;
      if(flag < NUMBER_OF_LOCAL_FLAGS) {
        *currentLocalFlags &= ~(1u << (uint32_t)flag);
      }
      else {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgNotDefinedMustBe], "fnClearFlag", "local flag", flag, NUMBER_OF_LOCAL_FLAGS - 1);
        displayBugScreen(errorMessage);
      }
    }

    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
       moreInfoOnError("In function fnClearFlag:", "no local flags defined!", "", "");
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else if(FLAG_M <= flag && flag <= FLAG_W) { // Extra global flag
    flag -= 99;
    globalFlags[flag/16] &= ~(1u << (flag%16));
  }

  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
  else {
    if(flag < FLAG_M) {
      sprintf(tmpString, "there is no local flag above .31 (%" PRIu16 ")", flag);
    }
    else {
      sprintf(tmpString, "there is no flag beyond FLAG_W (%" PRIu16 ")", flag);
    }
    moreInfoOnError("In function fnClearFlag:", tmpString, "", "");
  }
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
}



/********************************************//**
 * \brief Flips a flag
 *
 * \param[in] flags uint16_t
 * \return void
 ***********************************************/
void fnFlipFlag(uint16_t flag) {
  if(flag & 0x8000) { // System flag
    if(isSystemFlagWriteProtected(flag)) {
      temporaryInformation = TI_NO_INFO;
      if(programRunStop == PGM_WAITING) {
        programRunStop = PGM_STOPPED;
      }
      displayCalcErrorMessage(ERROR_WRITE_PROTECTED_SYSTEM_FLAG, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "protected system flag (%" PRIu16 ")!", (uint16_t)(flag & 0x3fff));
        moreInfoOnError("In function fnFlipFlag:", "Tying to flip a write", errorMessage, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }
    else if(flag == FLAG_ALPHA) {
      leaveTamModeIfEnabled();
      if(getSystemFlag(FLAG_ALPHA)) {
        _clearAlpha();
      }
      else {
        _setAlpha();
      }
    }
    else {
      flipSystemFlag(flag);
    }
  }

  else if(flag <= FLAG_K) { // Global flag
    globalFlags[flag/16] ^=  1u << (flag%16);
  }

  else if(flag <= LAST_LOCAL_FLAG) { // Local flag
    if(currentLocalFlags != NULL) {
      flag -= NUMBER_OF_GLOBAL_FLAGS;
      if(flag < NUMBER_OF_LOCAL_FLAGS) {
        *currentLocalFlags ^=  (1u << (uint32_t)flag);
      }
      else {
        sprintf(errorMessage, commonBugScreenMessages[bugMsgNotDefinedMustBe], "fnFlipFlag", "local flag", flag, NUMBER_OF_LOCAL_FLAGS - 1);
        displayBugScreen(errorMessage);
      }
    }
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      else {
        moreInfoOnError("In function fnFlipFlag:", "no local flags defined!", "", "");
      }
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }

  else if(FLAG_M <= flag && flag <= FLAG_W) { // Extra global flag
    flag -= 99;
    globalFlags[flag/16] ^=  1u << (flag%16);
  }

  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
  else {
    if(flag < FLAG_M) {
      sprintf(tmpString, "there is no local flag above .31 (%" PRIu16 ")", flag);
    }
    else {
      sprintf(tmpString, "there is no flag beyond FLAG_W (%" PRIu16 ")", flag);
    }
    moreInfoOnError("In function fnFlipFlag:", tmpString, "", "");
  }
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
}



/********************************************//**
 * \brief Clear all global flags and the local flags
 *
 * \param[in] flags uint16_t
 * \return void
 ***********************************************/
void fnClFAll(uint16_t confirmation) {
  if((confirmation == NOT_CONFIRMED) && (programRunStop != PGM_RUNNING)) {
    setConfirmationMode(fnClFAll);
  }
  else {
    memset(globalFlags, 0, sizeof(globalFlags)); // Clear global flags from 00 to 99 and X to W

    if(currentLocalFlags != NULL) {
      *currentLocalFlags = 0; // Clear local flags
    }
    if(programRunStop != PGM_RUNNING) {
      temporaryInformation = TI_CLEAR_ALL_FLAGS;
    }
    else {
      temporaryInformation = TI_NO_INFO;
    }
    screenUpdatingMode = SCRUPD_AUTO;
  }
}


void fnIsFlagClear(uint16_t flag) {
  SET_TI_TRUE_FALSE(!getFlag(flag));
}


void fnIsFlagClearClear(uint16_t flag) {
  SET_TI_TRUE_FALSE(!getFlag(flag));
  fnClearFlag(flag);
}


void fnIsFlagClearSet(uint16_t flag) {
  SET_TI_TRUE_FALSE(!getFlag(flag));
  fnSetFlag(flag);
}


void fnIsFlagClearFlip(uint16_t flag) {
  SET_TI_TRUE_FALSE(!getFlag(flag));
  fnFlipFlag(flag);
}


void fnIsFlagSet(uint16_t flag) {
  SET_TI_TRUE_FALSE(getFlag(flag));
}


void fnIsFlagSetClear(uint16_t flag) {
  SET_TI_TRUE_FALSE(getFlag(flag));
  fnClearFlag(flag);
}


void fnIsFlagSetSet(uint16_t flag) {
  SET_TI_TRUE_FALSE(getFlag(flag));
  fnSetFlag(flag);
}


void fnIsFlagSetFlip(uint16_t flag) {
  SET_TI_TRUE_FALSE(getFlag(flag));
  fnFlipFlag(flag);
}



/********************************************//**
 * \brief Sets/resets flag
 *
 * \param[in] jmConfig uint16_t
 * \return void
 ***********************************************/

TO_QSPI const struct {
  uint16_t clearConfig;
  uint16_t setConfig;
  uint16_t flag;
} clearSetPairs[] = {                                    // Clear/Set flag pairs: {config_clear, config_set, flag}
  {TF_H12,         TF_H24,         FLAG_TDM24},
  {CU_I,           CU_J,           FLAG_CPXj},
  {PS_DOT,         PS_CROSS,       FLAG_MULTx},
  {SS_4,           SS_8,           FLAG_SSIZE8},
  {CM_RECTANGULAR, CM_POLAR,       FLAG_POLAR},
  {DO_SCI,         DO_ENG,         FLAG_ENGOVR}
};

TO_QSPI const uint16_t flipFlags[] = {                   // Flags that have HP42 compatible menu set buttons operating the underlying flags
  FLAG_HPRP,
  FLAG_MNUp1,
  FLAG_HPBASE,
  FLAG_2TO10,
  FLAG_AMORT_HP12C,
  FLAG_BOLD,
  FLAG_SIGZEROS,
  FLAG_PROPFR,
  FLAG_PRTACT,
  FLAG_LEAD0,
  FLAG_CPXRES,
  FLAG_SPCRES,
  FLAG_ERPN,
  FLAG_TOPFX,
  FLAG_SERCON,
  FLAG_T47,
  FLAG_M_ALL,
  FLAG_CARRY,
  FLAG_OVERFLOW,
  FLAG_FRCYC,
  FLAG_CPXMULT,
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
  FLAG_TOPHEX,
  FLAG_BCD,
  FLAG_LARGELI,
  FLAG_FRACT,
  FLAG_IRFRAC,
  FLAG_G_DOUBLETAP,
  FLAG_SHFT_4s,
  FLAG_FGGR,
  FLAG_TRACE,
  FLAG_NORM,
  FLAG_AUTOVALID,
  FLAG_GRFRHS,
  FLAG_UCNST,
  FLAG_UCOMB
};


void SetSetting(uint16_t jmConfig) {

  for(uint_fast16_t i = 0; i < nbrOfElements(clearSetPairs); i++) {   // Clear/Set flag pairs: (config_clear, config_set, flag)
    if(jmConfig == clearSetPairs[i].clearConfig) {
      fnClearFlag(clearSetPairs[i].flag);
      fnRefreshState();
      return;
    }
    if(jmConfig == clearSetPairs[i].setConfig) {
      fnSetFlag(clearSetPairs[i].flag);
      fnRefreshState();
      return;
    }
  }

  for(uint_fast16_t i = 0; i < nbrOfElements(flipFlags); i++) {       // Check simple flip flags - this list is for flags that have HP42 compatible menu set buttons operating the underlying flags
    if(jmConfig == flipFlags[i]) {
      fnFlipFlag(jmConfig);
      fnRefreshState();
      return;
    }
  }

  // Handle special cases
  switch(jmConfig) {
    case JC_NL:            fnFlipFlag(FLAG_NUMLOCK);                                      showAlphaModeonGui();           break;
    case FLAG_DENANY:      fnFlipFlag(jmConfig);                                          clearSystemFlag(FLAG_DENFIX);   break;
    case FLAG_DENFIX:      fnFlipFlag(jmConfig);                                          clearSystemFlag(FLAG_DENANY);   break;
    case FLAG_HOME_TRIPLE: fnFlipFlag(jmConfig);     if(getSystemFlag(FLAG_HOME_TRIPLE)) {clearSystemFlag(FLAG_MYM_TRIPLE );}; break;
    case FLAG_MYM_TRIPLE:  fnFlipFlag(jmConfig);     if(getSystemFlag(FLAG_MYM_TRIPLE )) {clearSystemFlag(FLAG_HOME_TRIPLE);}; break;
    case FLAG_BASE_MYM:    fnFlipFlag(jmConfig);     if(getSystemFlag(FLAG_BASE_MYM   )) {clearSystemFlag(FLAG_BASE_HOME);}  ; break;
    case FLAG_BASE_HOME:   fnFlipFlag(jmConfig);     if(getSystemFlag(FLAG_BASE_HOME  )) {clearSystemFlag(FLAG_BASE_MYM );}  ; break;
    case FLAG_FGLNFUL:     fnFlipFlag(jmConfig);     if(getSystemFlag(FLAG_FGLNFUL    )) {clearSystemFlag(FLAG_FGLNLIM );}  ; break;
    case FLAG_FGLNLIM:     fnFlipFlag(jmConfig);     if(getSystemFlag(FLAG_FGLNLIM    )) {clearSystemFlag(FLAG_FGLNFUL );}  ; break;
    case ITM_DREAL:        fnFlipFlag(FLAG_DREAL);   break;
    case JC_UC:
      if(alphaCase == AC_LOWER) {
        alphaCase = AC_UPPER;
      }
      else {
        alphaCase = AC_LOWER;
      }
      break;
    case JC_SS:                                      //call sub/sup script
      if(scrLock == NC_NORMAL) {
        scrLock = NC_SUBSCRIPT;
      }
      else if(scrLock == NC_SUBSCRIPT) {
        scrLock = NC_SUPERSCRIPT;
      }
      else if(scrLock == NC_SUPERSCRIPT) {
        scrLock = NC_NORMAL;
      }
      else {
        scrLock = NC_NORMAL;
      }
      nextChar = scrLock;
      showAlphaModeonGui();
      break;
    default: break;
  }
  fnRefreshState();
}

