// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file dateTime.h
 ***********************************************/
#if !defined(DATETIME_H)
  #define DATETIME_H

  void fnSetDateFormat         (uint16_t dateFormat);

  /********************************************//**
   * \brief Convert internal date representation to Julian day number (floored)
   *
   * \param[in] source real34_t*
   * \param[out] destination real34_t*
   * \return void
   ***********************************************/
  void internalDateToJulianDay (const real34_t *source, real34_t *destination);

  /********************************************//**
   * \brief Convert Julian day number (floored) to internal date representation
   *
   * \param[in] source real34_t*
   * \param[out] destination real34_t*
   * \return void
   ***********************************************/
  void julianDayToInternalDate (const real34_t *source, real34_t *destination);

  /********************************************//**
   * \brief Check date argument and get Julian day
   *
   * \param[in] regist calcRegister_t register
   * \param[out] jd real34_t* Julian day (floored)
   * \return bool_t true if valid
   ***********************************************/
  bool_t checkDateArgument     (calcRegister_t regist, real34_t *jd);
  bool_t validateReal34ToDate  (const real34_t *value, calcRegister_t dst);   // plain-real date value to range-checked dtDate; for the 42-compat ops and the FIN-12C DATE module
  bool_t read42ModuleDateJd    (calcRegister_t reg, real34_t *jd);   // plain-real module date register to its range-checked Julian Day

  /********************************************//**
   * \brief Check for leap year
   *
   * \param[in] year real34_t*
   * \return bool_t true if leap year
   ***********************************************/
  bool_t isLeapYear            (const real34_t *year);

  /********************************************//**
   * \brief Check if date is valid (e.g. 30 Feb is invalid)
   *
   * \param[in] year real34_t*
   * \param[in] month real34_t*
   * \param[in] day real34_t*
   * \return bool_t true if valid
   ***********************************************/
  bool_t isValidDay            (const real34_t *year, const real34_t *month, const real34_t *day);

  /********************************************//**
   * \brief Convert date into Julian day number floored
   *
   * \param[in] year real34_t*
   * \param[in] month real34_t*
   * \param[in] day real34_t*
   * \param[out] jd real34_t*
   * \return void
   ***********************************************/
  void composeJulianDay        (const real34_t *year, const real34_t *month, const real34_t *day, real34_t *jd);

  void composeJulianDay_g      (const real34_t *year, const real34_t *month, const real34_t *day, real34_t *jd);
  void composeJulianDay_j      (const real34_t *year, const real34_t *month, const real34_t *day, real34_t *jd);

  /********************************************//**
   * \brief Convert Julian day number (floored) into date
   *
   * \param[in] jd real34_t*
   * \param[out] year real34_t*
   * \param[out] month real34_t*
   * \param[out] day real34_t*
   * \return void
   ***********************************************/
  void decomposeJulianDay      (const real34_t *jd, real34_t *year, real34_t *month, real34_t *day);

  /********************************************//**
   * \brief Get day of week from julian day
   *
   * \param[in] jd real34_t*
   * \return uint32_t day of week (1 = Monday, 7 = Sunday)
   ***********************************************/
  uint32_t julianDayToDayOfWeek(real34_t *jd);

  /********************************************//**
   * \brief Get day of week from date in given register
   *
   * \param[in] regist calcRegister_t register
   * \return uint32_t day of week (1 = Monday, 7 = Sunday), 0 if invalid
   ***********************************************/
  uint32_t getJulianDayOfWeek (calcRegister_t regist);

  /********************************************//**
   * \brief Check date range
   *
   * \param[in] time34 real34_t*
   * \return void
   ***********************************************/
  void checkDateRange          (const real34_t *date34);

  /********************************************//**
   * \brief Convert H.MMSS into seconds
   *
   * \param[in] src real34_t* H.MMSS-formatted time value (for input)
   * \param[out] dest real34_t* time value in seconds (internal representation)
   * \return void
   ***********************************************/
  void hmmssToSeconds          (const real34_t *src, real34_t *dest);

  /********************************************//**
   * \brief Convert H.MMSS in given register into time
   *
   * \param[in] regist calcRegister_t register
   * \return void
   ***********************************************/
  void hmmssInRegisterToSeconds(calcRegister_t regist);

  /********************************************//**
   * \brief Check time range
   *
   * \param[in] time34 real34_t*
   * \return void
   ***********************************************/
  void checkTimeRange          (const real34_t *time34);

  /********************************************//**
   * \brief Get week of year from julian day
   *
   * \param[in] jd real34_t*
   * \return uint32_t week of year (1 to 53)
   ***********************************************/
  uint32_t getWeekOfYear       (real34_t *jd);

  void fnDateToJulian          (uint16_t unusedButMandatoryParameter);
  void fnJulianToDateTime      (uint16_t unusedButMandatoryParameter);
  void fnDateTimeToJulian      (uint16_t unusedButMandatoryParameter);
  void fnIsLeap                (uint16_t unusedButMandatoryParameter);
  void fnSetFirstGregorianDay  (uint16_t param);
  void fnGetFirstGregorianDay  (uint16_t unusedButMandatoryParameter);
  void fnYYDflt                (uint16_t tmp);
  void fnYYFollow              (uint16_t unusedButMandatoryParameter);
  void fnXToDate               (uint16_t unusedButMandatoryParameter);
  void fnXToDateRegister       (calcRegister_t regist);
  void fnYear                  (uint16_t unusedButMandatoryParameter);
  void fnMonth                 (uint16_t unusedButMandatoryParameter);
  void fnDay                   (uint16_t unusedButMandatoryParameter);
  void fnWday                  (uint16_t unusedButMandatoryParameter);
  void fnDateTo                (uint16_t unusedButMandatoryParameter);
  void fnToDate                (uint16_t unusedButMandatoryParameter);
  void fnToHr                  (uint16_t unusedButMandatoryParameter);
  void fnHRtoTM                (uint16_t unusedButMandatoryParameter);
  void fnHMStoTM               (uint16_t unusedButMandatoryParameter);
  void fnDate                  (uint16_t unusedButMandatoryParameter);
  void fnTime                  (uint16_t unusedButMandatoryParameter);
  void fnSetDate               (uint16_t unusedButMandatoryParameter);
  void fnSetTime               (uint16_t unusedButMandatoryParameter);
  void fnWeekOfYear            (uint16_t unusedButMandatoryParameter);
  void fnSetWeekOfYearRule     (uint16_t param);
  void fnGetWeekOfYearRule     (uint16_t unusedButMandatoryParameter);

  void fn42HmsAddSub           (uint16_t add);
  void fn42DatePlus            (uint16_t unusedButMandatoryParameter);
  void fn42DDays               (uint16_t unusedButMandatoryParameter);
  void fn42Dow                 (uint16_t unusedButMandatoryParameter);

  #if defined(PC_BUILD)
    extern bool_t testClockFrozen;                 // fnSNAP in the test build, or a script's freezeclock, fixes the rendered date so a stored capture reproduces on any day
    void freezeTestClock(uint32_t year, uint32_t month, uint32_t day);
  #endif // PC_BUILD

  /********************************************//**
   * \brief Gets the system date
   *
   * \param[out] dateString char* String receiving the system date.  Must be at least 11 bytes long (yyyy-mm-dd plus terminating 0)
   * \return void
   ***********************************************/
  void getDateString           (char *dateString);

  /********************************************//**
   * \brief Gets the system time
   *
   * \param[out] timeString char* String receiving the system time. Must be at least 8 bytes long (03:15pm plus terminating 0)
   * \return void
   ***********************************************/
  void getTimeString           (char *timeString);

  /********************************************//**
   * \brief Gets the system week of year
   *
   * \param[out] weekOfYearString char* String receiving the system week of year. Must be at least 6 bytes long (W15-2 plus terminating 0)
   * \return void
   ***********************************************/
  void getWeekOfYearString     (char *weekOfYearString);

  /********************************************//**
   * \brief Set DMCP date format
   *
   * \param[in] none
   * \return void
   ***********************************************/
  void timeSetSystemDateFormat (void);

  /********************************************//**
   * \brief Set DMCP clk24 time format
   *
   * \param[in] action 0 -> Clear clk24 , 1 -> Set clk24, 2 -> Flip clk24
   * \return void
   ***********************************************/
  void timeSetSystemTimeFormat (flagAction_t action);

#endif // !DATETIME_H
