// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/**
 * \file registers.h
 */
#if !defined(REGISTERS_H)
  #define REGISTERS_H

  /**
   * Returns the data type of a register.
   *
   * \param[in] regist Register number
   * \return Data type
   */
  uint32_t       getRegisterDataType             (calcRegister_t regist);
  void           clampShortIntegerRegistersToWordSize(void);

  /**
   * Returns the data pointer of a register.
   *
   * \param[in] regist Register number
   * \return Data pointer
   */
  void          *getRegisterDataPointer          (calcRegister_t regist);

  // Helper macros to get register data in the appropriate format
  #define REGISTER_REAL34_DATA(a)                                ((real34_t             *)(getRegisterDataPointer(a)))
  #define REGISTER_IMAG34_DATA(a)                                ((real34_t             *)(getRegisterDataPointer(a) + REAL34_SIZE_IN_BYTES))
  #define REGISTER_UNIT_BLOB(a)                                  ((unitBlob_t           *)(getRegisterDataPointer(a) + REAL34_SIZE_IN_BYTES))
  #define REGISTER_COMPLEX34_DATA(a)                             ((complex34_t          *)(getRegisterDataPointer(a)))

  #define REGISTER_STRING_HEADER(a)                              ((strLgIntHeader_t     *)(getRegisterDataPointer(a)))
  #define REGISTER_STRING_DATA(a)                                ((char                 *)(getRegisterDataPointer(a) + sizeof(strLgIntHeader_t)))
  // Safe copy of a register string: skips the copy if the register pointer is NULL. Used only where register string is both the source and length argument, which is the pattern GCC's flags on the Windows build
  void           copyRegisterStringTo            (char *dest, calcRegister_t regist);
  #define COPY_REGISTER_STRING_TO(dest, regist)                  copyRegisterStringTo(dest, regist)

  #define REGISTER_CONFIG_DATA(a)                                ((dtConfigDescriptor_t *)(getRegisterDataPointer(a)))

  #define REGISTER_MATRIX_HEADER(a)                              ((matrixHeader_t       *)(getRegisterDataPointer(a)))
  #define REGISTER_REAL34_MATRIX_ELEMENTS(a)                     ((real34_t             *)(getRegisterDataPointer(a) + sizeof(matrixHeader_t)))
  #define REGISTER_REAL34_MATRIX(a)                              ((real34Matrix_t       *)(getRegisterDataPointer(a)))
  #define REGISTER_COMPLEX34_MATRIX_ELEMENTS(a)                  ((complex34_t          *)(getRegisterDataPointer(a) + sizeof(matrixHeader_t)))
  #define REGISTER_COMPLEX34_MATRIX(a)                           ((complex34Matrix_t    *)(getRegisterDataPointer(a)))

  #define REGISTER_SHORT_INTEGER_DATA(a)                         ((uint64_t             *)(getRegisterDataPointer(a)))

  #define REGISTER_LONG_INTEGER_HEADER(a)                        ((strLgIntHeader_t     *)(getRegisterDataPointer(a)))
  #define REGISTER_LONG_INTEGER_DATA(a)                          ((uint8_t              *)(getRegisterDataPointer(a) + sizeof(strLgIntHeader_t)))

  /**
   * Returns the data information of a register.
   * This is the angular mode or base.
   *
   * \param[in] regist Register number
   * \return Angular mode
   */
  uint32_t       getRegisterTag                  (calcRegister_t regist);

  /**
   * Returns the max length of a string.
   * This is including the trailing 0, or a long integer in blocks.
   *
   * \param[in] regist Register number
   * \return Number of blocks
   */
  uint16_t       getRegisterMaxDataLengthInBlocks(calcRegister_t regist);

  /**
   * Sets the data type of a register.
   *
   * \param[in] regist   Register number
   * \param[in] dataType Data type
   * \param[in] tag      Tag
   */
  void           setRegisterDataType             (calcRegister_t regist, uint16_t dataType, uint32_t tag);

  /**
   * Sets the data pointer of a register.
   *
   * \param[in] regist Register number
   * \param[in] memPtr Data pointer
   */
  void           setRegisterDataPointer          (calcRegister_t regist, const void *memPtr);

  /**
   * Sets the data information of a register.
   * This is the angular mode or base.
   *
   * \param[in] regist Register number
   * \param[in] tag    Angular mode
   */
  void           setRegisterTag                  (calcRegister_t regist, uint32_t tag);

  /**
   * Sets the max length of string in blocks.
   *
   * \param[in] regist     Register number
   * \param[in] maxDataLen Max length of the string
   */
  void           setRegisterMaxDataLengthInBlocks(calcRegister_t regist, uint16_t maxDataLen);

  /**
   * Allocates local registers.
   * Works when increasing and when decreasing the number of local registers.
   *
   * \param[in] numberOfRegistersToAllocate Number of registers to allocate
   */
  void           allocateLocalRegisters          (uint16_t numberOfRegistersToAllocate);

  /**
   * Check if the given name follows the naming convention
   *
   * \param[in] name                 Name of variable/label/menu
   * \return `true` if given name is valid, `false` otherwise
   */
  bool_t         validateName                    (const char *name);

  /**
   * Check if the given name is not yet in use as a user menu
   *
   * \param[in] name                 Name of menu
   * \return `true` if given name is unique, `false` if duplicate
   */
  bool_t         isUniqueMenuName                (const char *name);

  /**
   * Allocates one named variable.
   *
   * \param[in] variableName         Variable name
   * \param[in] dataType             The content type of the variable
   * \param[in] fullDataSizeInBlocks How many blocks the named variable will require for storage
   */
  void           allocateNamedVariable           (const char *variableName, dataType_t dataType, uint16_t fullDataSizeInBlocks);

  /**
   * Retrieves the register number for the named variable.
   *
   * \param[in] variableName Register name
   * \return register number to be used by other functions, or INVALID_VARIABLE
   *         if not found
   */
  calcRegister_t findNamedVariable               (const char *variableName);

  /**
   * Whether regist is the named variable STATS, matching findNamedVariable("STATS") on the single register without scanning the list.
   *
   * \param[in] regist Register number
   * \return true when regist is the STATS matrix variable
   */
  bool_t         namedVariableIsStats            (calcRegister_t regist);

  /**
   * Retrieves the register number for the named variable, allocating it if it doesn't exist.
   *
   * \param[in] variableName Register name
   * \return Register number to be used by other functions, or INVALID_VARIABLE
   *         if not possible to allocate (all named variables defined)
   */
  calcRegister_t findOrAllocateNamedVariable     (const char *variableName);

  /********************************************//**
   * \brief Allocates a new named variable; call only after findNamedVariable() returned INVALID_VARIABLE. The new variable is a real34 zero.
   *
   * \param[in] variableName const char* name of the variable
   * \return calcRegister_t the new register, or INVALID_VARIABLE
   ***********************************************/
  calcRegister_t allocateNamedVariableOnMiss     (const char *variableName);

  /**
   * Drops the scan hits findNamedVariable() remembers. Call it from anything that removes a named variable or rebuilds the
   * whole table, so a remembered index cannot outlive the entry it named. Appending a variable, and changing a variable's
   * value or type, leave every index describing the same variable and need no call.
   */
  void           invalidateNamedVariableCache    (void);

  /**
   * Returns the full data size of a register in blocks.
   *
   * \param[in] regist Register number
   * \return Number of blocks. For a string this
   *         is the number of bytes reserved for
   *         the string (including the ending 0)
   *         plus 1 block holding the max size
   *         of the string.
   */
  uint16_t       getRegisterFullSizeInBlocks             (calcRegister_t regist);

  /**
   * Clears a register.
   * That is, set it to 0,0 real34.
   *
   * \param[in] regist Register number
   */
  void           clearRegister                   (calcRegister_t regist);

  /**
   * Clears all the regs.
   * This includes all globals and locals, which are set to 0,0 real34s
   *
   * \param[in] confirmation Current status of the confirmation of clearing registers
   */
  void           fnClearRegisters                (uint16_t confirmation);

  /**
   * Deletes one named variable.
   * After deleting a variable, register numbers of remaining named variables
   * will be shifted so that there is no unallocated gap.
   *
   * \param[in] regist Register
   */
  void           fnDeleteVariable                (uint16_t regist);

  /**
   * Deletes all named variable.
   * After deleting all named variables, Mat_A, Mat-B and Mat_X will be created for SIM EQ.
   *
   * \param[in] confirmation Current status of the confirmation of dleting user variables
   */
  void           fnDeleteAllVariables           (uint16_t confirmation);

  /**
   * Clear all named variable.
   * Reserved variables STATS and HISTO are cleared by a call ClSigma, Mat_A, Mat-B and Mat_X are redimmed to single elements matrices for SIM EQ.
   *
   * \param[in] confirmation Current status of the confirmation of dleting user variables
   */
  void           fnClearAllVariables            (uint16_t confirmation);

  /**
   * Sets X to the number of local registers.
   *
   * \param[in] unusedButMandatoryParameter
   */
  void           fnGetLocR                       (uint16_t unusedButMandatoryParameter);

  void           roundReal34ResultToSignificantDigits(real34_t *val);
  void           adjustResult                    (calcRegister_t result, bool_t dropY, bool_t setCpxRes, calcRegister_t op1, calcRegister_t op2, calcRegister_t op3);

  /**
   * Duplicates register source to register destination.
   *
   * \param[in] sourceRegister Source register
   * \param[in] destRegister   Destination register
   */
  void           copySourceRegisterToDestRegister(calcRegister_t rSource, calcRegister_t rDest);

  /**
   * Returns the integer part of the value of a register.
   *
   * \param regist Register
   */
  int16_t        indirectAddressing              (calcRegister_t regist, uint16_t parameterType, int16_t minValue, int16_t maxValue, bool_t tryAllocate);

  bool_t         reallocateRegister              (calcRegister_t regist, uint32_t dataType, uint16_t dataSizeWithoutDataLenBlocks, uint32_t tag);
  void           fnToReal                        (uint16_t unusedButMandatoryParameter);

  void           printStringToConsole            (const char *str, const char *before, const char *after);
  void           printC47ShortStringToConsole    (const char *s, const char *prefix, const char *suffix);
  void           printReal34ToConsole            (const real34_t *value, const char *before, const char *after);
  void           printRealToConsole              (const real_t *value, const char *before, const char *after);
  void           printRealInfoToConsole          (const real_t *value, const char *name);
  void           printComplex34ToConsole         (const complex34_t *value, const char *before, const char *after);

  /**
   * Prints the content of a long integer to the console.
   *
   * \param[in] value  long integer value to print
   * \param[in] before text to display before the value
   * \param[in] after  text to display after the value
   */
  void           printLongIntegerToConsole       (const longInteger_t value, const char *before, const char *after);

  /**
   * Prints the content of a register to the console.
   *
   * \param[in] regist register number
   * \param[in] before text to display before the register value
   * \param[in] after  text to display after the register value
   */
  void           printRegisterToConsole          (calcRegister_t regist, const char *before, const char *after);

  void           printRegisterDescriptorToConsole(calcRegister_t regist);


  #define getRegisterAngularMode(reg)            (getRegisterTag(reg) & amAngleMask)
  #define setRegisterAngularMode(reg, am)        setRegisterTag(reg, am)
  #define EXP_FIELD_SHIFT                        5
  #define EXP_FIELD_MASK                         (15u << EXP_FIELD_SHIFT)
  #define EXP_STEP_OFF                           (-8)                                                                        // the off sentinel signed step; nibble 0 decodes to -8, which is out of range
  #define getRegisterExpField(reg)               ((getRegisterTag(reg) >> EXP_FIELD_SHIFT) & 15u)                            // the raw 0..15 exponent-step nibble in tag bits 5-8; 0 is off
  #define getRegisterExpFixed(reg)               (getRegisterExpField(reg) != 0)                                            // boolean on, like the Polar and 3D flags: on when the nibble is not 0
  #define clearRegisterExpFixed(reg)             setRegisterTag(reg, getRegisterTag(reg) & ~EXP_FIELD_MASK)                 // nibble 0 is off; the angle bits and the Polar bit are kept
  #define getRegisterExpStep(reg)                ((int16_t)((int16_t)getRegisterExpField(reg) - 8))                         // signed step V-8, so -8..+7; -8 (nibble 0) is the off sentinel, out of range
  #define setRegisterExpStep(reg, step)          setRegisterTag(reg, (getRegisterTag(reg) & ~EXP_FIELD_MASK) | ((((step) + 8) & 15u) << EXP_FIELD_SHIFT))   // store step+8 in bits 5-8, keep angle and Polar
  #define getRegisterShortIntegerBase(reg)       getRegisterTag(reg)
  #define setRegisterShortIntegerBase(reg, base) setRegisterTag(reg, base)
  #define getRegisterLongIntegerSign(reg)        getRegisterTag(reg)
  #define setRegisterLongIntegerSign(reg, sign)  setRegisterTag(reg, sign)

  #define getComplexRegisterAngularMode(reg)     (getRegisterTag(reg) & amAngleMask)
  #define setComplexRegisterAngularMode(reg, am) setRegisterTag(reg, (am & amAngleMask) | (getRegisterTag(reg) & (amPolar | EXP_FIELD_MASK)))    // keep the Polar bit and the expFixed nibble; a display-mode change is not an operation and must not clear the fixed exponent
  #define getComplexRegisterPolarMode(reg)       (getRegisterTag(reg) & amPolar)
  //#define setComplexRegisterPolarMode(reg, pm) setRegisterTag(reg, (getRegisterTag(reg) & amAngleMask) | (pm & amPolar))    // Intended to maintain bits 0-3 for amAngle (amAngleMask), clear the polar bit 4, and then OR only the polar bit.
  #define setComplexRegisterPolarMode(reg, pm)   setRegisterTag(reg, (((pm & amPolar) != 0) ? (getRegisterTag(reg) & amAngleMask) : amNone) | (pm & amPolar) | (getRegisterTag(reg) & EXP_FIELD_MASK))   // if polar bit clear, force angle to amNone; if set, preserve angle bits; the expFixed nibble is kept either way
  #define isXYRegisterMatrix                      ((getRegisterDataType(REGISTER_X) == dtReal34Matrix) || (getRegisterDataType(REGISTER_X) == dtComplex34Matrix) || (getRegisterDataType(REGISTER_Y) == dtReal34Matrix) || (getRegisterDataType(REGISTER_Y) == dtComplex34Matrix) )

  /**
   * Returns whether a register is a long integer, or a real without an angular mode.
   *
   * \param[in] regist Register number
   * \return true for a value without an angle
   */
  bool_t         registerIsNoAngle               (calcRegister_t regist);

  /**
   * Returns whether three registers from regist on are reals or long integers, the two above regist without an angular mode.
   *
   * \param[in] regist Number of the lowest of the three registers
   * \return true when the three registers are valid XFN operands
   */
  bool_t         isXFNregisterValid3r            (calcRegister_t regist);

  #define amPolarCYL 64  //  virtual bit, working in addition to the tag bit 4 = amPolar = 16. The register header tag is bits 0-8, with bits 5-8 the expFixed nibble, so CYL and SPH stay virtual logic bits and take no header bit.
  #define amPolarSPH 128 //  virtual bit, see typeDefinitions.h, amPolar

  /**
   * Returns whether a register is a real matrix of 1 by 3 or 3 by 1.
   *
   * \param[in] regist Register number
   * \return true for a 3D vector
   */
  bool_t         isRegisterMatrix3dVector        (calcRegister_t regist);

  /**
   * Returns whether a register is a real matrix of 1 by 2 or 2 by 1.
   *
   * \param[in] regist Register number
   * \return true for a 2D vector
   */
  bool_t         isRegisterMatrix2dVector        (calcRegister_t regist);

  /**
   * Returns whether a register is a 2D or 3D vector.
   *
   * \param[in] regist Register number
   * \return true for a 2D or 3D vector
   */
  bool_t         isRegisterMatrixVector          (calcRegister_t regist);
  #define getVectorRegisterAngularMode(reg)      ((getRegisterDataType(reg) == dtReal34Matrix) ? (getTagAngularMode(getRegisterTag(reg)) & amAngleMask) : amNone) //maybe conditional on 2D 3D????
  #define setVectorRegisterAngularMode(reg, am)  (setRegisterTag(reg, (am & amAngleMask) | (getRegisterTag(reg) & amPolar)))                                      //note maybe conditional on Mx???

  /**
   * Returns the polar mode of a vector register.
   *
   * \param[in] regist Register number
   * \return amPolarSPH or amPolarCYL for a 3D vector, amPolar or 0 for a 2D vector, 0 for a vector without an angular mode or any other register
   */
  uint32_t       getVectorRegisterPolarMode      (calcRegister_t regist);

  /**
   * Sets the polar mode of a vector register.
   *
   * \param[in] regist    Register number
   * \param[in] polarMode 0, amPolar, amPolarSPH or amPolarCYL
   */
  void           setVectorRegisterPolarMode      (calcRegister_t regist, uint32_t polarMode);

  /********************************************//**
   * \brief Save register X to register X
   *
   * \return true if succeeded
   ***********************************************/
  bool_t         saveLastX                       (void);

  void           fnRegClr                        (uint16_t unusedButMandatoryParameter);
  void           fnRegCopy                       (uint16_t unusedButMandatoryParameter);
  void           fnRegSort                       (uint16_t unusedButMandatoryParameter);
  void           fnRegSwap                       (uint16_t unusedButMandatoryParameter);
  bool_t         isFunctionAllowingNewVariable   (uint16_t op);
  uint8_t        getRegParam                     (bool_t *f, uint16_t *s, uint16_t *n, uint16_t *d);

  extern const registerLetter_t registerLetter[];
#endif // !REGISTERS_H
