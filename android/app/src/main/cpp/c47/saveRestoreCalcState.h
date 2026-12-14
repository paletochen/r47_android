// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/**
 * \file saveRestoreCalcState.h
 */
#if !defined(SAVERESTORECALCSTATE_H)
  #define SAVERESTORECALCSTATE_H


  #define autoLoad   0
  #define manualLoad 1
  #define stateLoad  2
  #define autoSave   3
  #define manualSave 4
  #define stateSave  5

  void     convertOldMenuNumbers(void);

  void     fnSave        (uint16_t unusedButMandatoryParameter);
  void     fnLoad        (uint16_t loadMode);
  void     fnSaveAuto    (uint16_t unusedButMandatoryParameter);
  void     fnLoadAuto    (void);
  void     fnLoadedFile  (uint16_t unusedButMandatoryParameter);
  uint8_t  stringToUint8 (const char *str);
  uint16_t stringToUint16(const char *str);
  uint32_t stringToUint32(const char *str);
  uint64_t stringToUint64(const char *str);
  int8_t   stringToInt8  (const char *str);
  int16_t  stringToInt16 (const char *str);
  int32_t  stringToInt32 (const char *str);
  int64_t  stringToInt64 (const char *str);

  int32_t  toInt32 (const char *str);

  void     readLine      (char *line, size_t maxLen);
  void     read2Lines    (char *line1, size_t maxLen1, char *line2, size_t maxLen2);

  void     doLoad        (uint16_t loadMode, uint16_t s, uint16_t n, uint16_t d, uint16_t loadType);

  void     fnDeleteBackup(uint16_t confirmation);

  // Shared with saveRestoreBackup.c
  void     save          (const void *buffer, uint32_t size);
  void     _updateConstantsInEquations(void);
  uint8_t  convert001090400T001090500(uint8_t parameter, uint8_t offset);

  void     fnSaveStackRegisters(uint16_t unusedButMandatoryParameter);
  void     fnSaveXFNRegister   (uint16_t unusedButMandatoryParameter);
  void     fnSaveLetteredRegisters(uint16_t unusedButMandatoryParameter);
  void     fnSaveNRegisters    (uint16_t N);
  void     fnSaveRegister      (uint16_t unusedButMandatoryParameter);
  void     fnSaveGlobalFlags   (uint16_t N);
  void     fnSaveLocalFlags    (uint16_t N);
  void     fnSaveSystemFlags   (uint16_t unusedButMandatoryParameter);
  void     fnLoadRegisters     (uint16_t unusedButMandatoryParameter);

  #if defined(OPTION_SERCON)
    // Lines of a value for S.SEND and S.RCV: a register in the state file format, with the type tag and the value on one line, and each matrix element on a separate
    // line after it

    /********************************************//**
     * \brief Returns the state file type tag of a register, and its value as written in the state file
     *
     * The value is in tmpString and the type tag in a static buffer of saveRestoreCalcState.c. Both stay valid until the next call or the next save.
     *
     * \param[in] regist calcRegister_t
     * \param[out] value const char** The value; for a matrix, its number of rows and columns
     * \return const char* The type tag, such as Real, LonI or Rema, with its angle suffix
     ***********************************************/
    const char *registerToTypedLine(calcRegister_t regist, const char **value);

    /********************************************//**
     * \brief Writes one element of a real or complex matrix in the state file format: a real, or the real and imaginary parts separated by a space
     *
     * \param[in] regist calcRegister_t A dtReal34Matrix or dtComplex34Matrix register
     * \param[in] element uint32_t 0 to rows * columns - 1, row by row
     * \param[out] line char* Buffer of at least 100 bytes
     * \return void
     ***********************************************/
    void        matrixElementToTypedLine(calcRegister_t regist, uint32_t element, char *line);

    /********************************************//**
     * \brief Restores a register from a line with a type tag, a space and a value, using restoreRegister() of the state file
     *
     * Only the types a stack register can contain are accepted: Real, Time, Date, LonI, Stri, ShoI with a base from 2 to 16, Cplx, Rema and Cxma, with their angle
     * suffix. The line is changed.
     *
     * \param[in] regist calcRegister_t
     * \param[in,out] line char*
     * \param[out] elements uint32_t* Number of matrix elements still to restore with typedLineToMatrixElement(), 0 when the value is not a matrix
     * \return bool_t false for a type that is not accepted, a matrix without elements, or a value that restoreRegister() refused with an error
     ***********************************************/
    bool_t      typedLineToRegister(calcRegister_t regist, char *line, uint32_t *elements);

    /********************************************//**
     * \brief Restores one element of the matrix started by typedLineToRegister(), from a line written by matrixElementToTypedLine()
     *
     * \param[in] regist calcRegister_t
     * \param[in] element uint32_t
     * \param[in,out] line char* The line is changed
     * \return void
     ***********************************************/
    void        typedLineToMatrixElement(calcRegister_t regist, uint32_t element, char *line);
  #endif // OPTION_SERCON



#endif // !SAVERESTORECALCSTATE_H
