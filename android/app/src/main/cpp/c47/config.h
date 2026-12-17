// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file config.h
 ***********************************************/
#if !defined(CONFIG_H)
#define CONFIG_H

enum {
    CFG_DFLT,
    CFG_CHINA, CFG_EUROPE, CFG_INDIA, CFG_JAPAN, CFG_UK, CFG_USA
};

bool_t   isConfigCommon               (uint16_t id);
void     configCommon                 (uint16_t idx);
void     showSoftmenu                 (int16_t  id);
void     fnShowVersion                (uint16_t option);
extern const enum rounding roundingModeTable[7];
extern const uint8_t angularModeToAdm[5];
// currentAngularMode in the external ADM encoding (legacy RCL ADM): 0=DEG, 1=D.MS, 2=RAD, 3=MULT<pi>, 4=GRAD
#define admValue() (currentAngularMode < nbrOfElements(angularModeToAdm) ? angularModeToAdm[currentAngularMode] : 0)

void     fnSetHP35                    (uint16_t unusedButMandatoryParameter);
void     fnSetJM                      (uint16_t unusedButMandatoryParameter);
void     fnSetRJ                      (uint16_t unusedButMandatoryParameter);
void     fnSetC47                     (uint16_t unusedButMandatoryParameter);
void     fnClrMod                     (uint16_t unusedButMandatoryParameter);
void     fnSetGapChar                 (uint16_t charParam);
void     fnSettingsDispFormatGrpL     (uint16_t param);
void     fnSettingsDispFormatGrp1Lo   (uint16_t param);
void     fnSettingsDispFormatGrp1L    (uint16_t param);
void     fnSettingsDispFormatGrpR     (uint16_t param);
void     fnSettingsDispFormatGrpHex   (uint16_t param);
void     fnSettingsDispFormatGrpBin   (uint16_t param);
void     grpGroupingHexBinDefault     (void);
void     fnMenuGapL                   (uint16_t unusedButMandatoryParameter);
void     fnMenuGapRX                  (uint16_t unusedButMandatoryParameter);
void     fnMenuGapR                   (uint16_t unusedButMandatoryParameter);
void     fnClearAllFin                (uint16_t unusedButMandatoryParameter);

#define abbreviation true
const char *getRoundModeName              (uint16_t RM, bool_t abbreviated);


/********************************************//**
 * \brief Sets the integer mode
 *
 * \param[in] mode uint16_t Integer mode
 ***********************************************/
void     fnIntegerMode                (uint16_t mode);

/********************************************//**
 * \brief Displays credits to the brave men who
 * made this project work.
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnWho                        (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Displays the version of this software
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnVersion                    (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Sets X to the amount of free RAM
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnFreeMemory                 (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Sets X to the value of the rounding mode
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/

/********************************************//**
 * \brief Display rounding mode DRM: the RM keys set it while DRMODE is the current menu
 ***********************************************/
bool_t   displayRoundActive           (void);
void     fnGetDisplayRoundingMode     (uint16_t unusedButMandatoryParameter);
void     fnSetDisplayRoundingModeM    (uint16_t unusedButMandatoryParameter);
void     fnSetDisplayRoundingModeRegist(uint16_t regist);

/********************************************//**
 * \brief Sets X to the value of the rounding mode
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnGetRoundingMode            (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Sets the rounding mode
 *
 * \param[in] RM uint16_t
 ***********************************************/
void     setRoundingMode              (uint16_t RM);
void     fnSetRoundingMode            (uint16_t RM);
void     fnSetRoundingModeM           (uint16_t unusedButMandatoryParameter);
void     fnSetRoundingModeRegist      (uint16_t regist);

/********************************************//**
 * \brief Sets X to the value of the integer mode
 ***********************************************/
void     fnGetIntegerSignMode         (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Gets the word size
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnGetWordSize                (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Sets the word size
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnSetWordSize                (uint16_t WS);

/********************************************//**
 * \brief Tests the base of a short integer
 *
 * \param[in] base uint32_t Base
 * \return bool_t          true for 2 to 16
 ***********************************************/
bool_t   isShortIntegerBase           (uint32_t base);

/********************************************//**
 * \brief Bounds the base of the integer entry supplied by a file
 *
 * \param[in] base uint32_t Base
 * \return uint32_t        The base, 0 for no base outside 2 to 16
 ***********************************************/
uint32_t boundLastIntegerBase         (uint32_t base);

void     updateShortIntegerMasks      (void);

/********************************************//**
 * \brief Bounds a day of the week rule supplied by a file
 *
 * \param[in] day        uint8_t Day, 1 (Monday) to 7 (Sunday)
 * \param[in] defaultDay uint8_t Day returned for any other value
 * \return uint8_t               The day, or defaultDay
 ***********************************************/
uint8_t  boundWeekday                 (uint8_t day, uint8_t defaultDay);

uint8_t  boundShortIntegerWordSize    (uint8_t wordSize);

/********************************************//**
 * \brief Bounds an item number supplied by a file
 *
 * \param[in] item int16_t Item number, negative for a menu
 * \return int16_t        The item number, ITM_NULL outside indexOfItems[]
 ***********************************************/
int16_t  boundItemNumber              (int16_t item);

/********************************************//**
 * \brief Bounds the item numbers of the user keyboard, the key menus, the user menus, the Norm key and the grouping items
 ***********************************************/
void     boundItemNumbers             (void);

/********************************************//**
 * \brief Sets X to the amount of free flash memory
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnFreeFlashMemory            (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Sets X to the battery voltage
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnBatteryVoltage             (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Retrieves the amount of free flash memory
 *
 * \param void
 * \return uint32_t Number of bytes free
 ***********************************************/
uint32_t getFreeFlash                 (void);

/********************************************//**
 * \brief Sets X to the number of significant digits
 * rounding after each operation
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnGetSignificantDigits       (uint16_t unusedButMandatoryParameter);
void     fnGetXSignificantDigits      (uint16_t unusedButMandatoryParameter);
void     fnGetFractionDigits          (uint16_t unusedButMandatoryParameter);

/********************************************//**
 * \brief Sets the number of significant digits
 * rounding after each operation to X
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnSetBaseNr                  (uint16_t S);
void     fnSetSignificantDigits       (uint16_t S);
void     fnSetXSignificantDigits      (uint16_t S);
void     fnSetFractionDigits          (uint16_t S);

/********************************************//**
 * \brief Sets the rounding mode
 *
 * \param[in] RM uint16_t Rounding mode
 ***********************************************/
void     fnRoundingMode               (uint16_t RM);

/********************************************//**
 * \brief Sets the angular mode
 *
 * \param[in] am uint16_t Angular mode
 ***********************************************/
void     fnAngularMode                (uint16_t angularMode);

/********************************************//**
 * \brief Activates fraction display and toggles which of
 * improper (like 3/2) or mixed (like 1 1/2) fractions is preferred.
 *
 * \param[in] unusedButMandatoryParameter uint16_t
 ***********************************************/
void     fnFractionType               (uint16_t unusedButMandatoryParameter);

#define  loadAutoSav                  true
#define  doNotLoadAutoSav             false

void     defaultStatusBar             (void);
void     resetOtherConfigurationStuff (bool_t allowUserKeys);
void     setLongPressFg               (int calcModel0, int16_t menuItem);
void     fnReset                      (uint16_t confirmation);
void     doFnReset                    (uint16_t confirmation, bool_t autoSav);
void     restoreStats                 (void);
void     setConfirmationMode          (void (*func)(uint16_t));
void     fnConfirmationYes            (uint16_t unusedButMandatoryParameter);
void     fnConfirmationNo             (uint16_t unusedButMandatoryParameter);
uint16_t getConfirmationTiId          (void);
void     dmcpResetAutoOff             (void);
int      updateVbatIntegrated         (bool_t minutePulse);
void     resetVbatSampleSchedule      (void);
void     checkBattery                 (void);
void     fnClAll                      (uint16_t confirmation);
void     backToSystem                 (uint16_t confirmation);
void     runDMCPmenu                  (uint16_t confirmation);
void     activateUSBdisk              (uint16_t confirmation);
void     fnRange                      (uint16_t R);
void     fnGetRange                   (uint16_t unusedButMandatoryParameter);
void     fnHide                       (uint16_t H);
void     fnGetHide                    (uint16_t unusedButMandatoryParameter);
void     fnGetLastErr                 (uint16_t unusedButMandatoryParameter);
void     fnKeysManagement             (uint16_t choice);
void     initSimEqMatABX              (void);

void     fnGetADM                     (uint16_t unusedButMandatoryParameter);
void     fnSetADM                     (uint16_t unusedButMandatoryParameter);
void     fnGetGRAMOD                  (uint16_t unusedButMandatoryParameter);
void     fnSetGRAMOD                  (uint16_t unusedButMandatoryParameter);
void     fnGetGRFNT                   (uint16_t unusedButMandatoryParameter);
void     fnSetGRFNT                   (uint16_t unusedButMandatoryParameter);
void     fnGetLPFCT                   (uint16_t unusedButMandatoryParameter);
void     fnSetLPFCT                   (uint16_t unusedButMandatoryParameter);
void     fnGetDPFCT                   (uint16_t unusedButMandatoryParameter);
void     fnSetDPFCT                   (uint16_t unusedButMandatoryParameter);
void     fnSetISM                     (uint16_t unusedButMandatoryParameter);
void     fnGetREALDF                  (uint16_t unusedButMandatoryParameter);
void     fnSetREALDF                  (uint16_t unusedButMandatoryParameter);
void     fnGetNDEC                    (uint16_t unusedButMandatoryParameter);
void     fnSetNDEC                    (uint16_t unusedButMandatoryParameter);
void     fnGetDMX                     (uint16_t unusedButMandatoryParameter);
void     fnSetDMX                     (uint16_t unusedButMandatoryParameter);


#endif // !CONFIG_H
