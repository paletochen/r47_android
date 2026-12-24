// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#if !defined(TYPEDEFINITIONS_H)
#define TYPEDEFINITIONS_H

/**
 * Boolean type.
 */
typedef bool bool_t;



/**
 * combined complex type, used in complex solver, and elec, and more new functions/conversions
 * Mag and Arg name the same storage as Real and Imag while the value is in polar form
 */
typedef struct {
      union { real_t Real; real_t Mag; };
      union { real_t Imag; real_t Arg; };
} cplx_t;

/**
 * complex type with 159 digits of room in each part, for the 159 digit paths of SLVC, SLVQ and EIGEN
 */
typedef struct {
  union {
    real_t   Real;
    uint32_t RealStorage[REAL_SIZE_IN_BYTES(159) / 4];
  };
  union {
    real_t   Imag;
    uint32_t ImagStorage[REAL_SIZE_IN_BYTES(159) / 4];
  };
} cplx159_t;


/**
 * \enum multiplyDivide_t
   * Used for unit conversions.
   */
typedef enum {
  multiply = 0,
  divide = 0x8000,
  invert = 0x4000
} multiplyDivide_t;


/**
 * \enum trigType_t
   * Used for trig functions.
   */
typedef enum {
  trigSin,
  trigCos
} trigType_t;


/**
 * \struct fInMim_t
 * Item s allowed in bufferize, for MIMentry function tables.
 */
typedef struct {
  uint16_t itemNr;
} fInMim_t;


/**
 * \struct calcKey_t
   * Structure keeping the informations for one key.
   */
typedef struct {
  int16_t keyId;       ///< ID of the key
  int16_t primary;     ///< ID of the primary function of the key
  int16_t fShifted;    ///< ID of the f shifted function of the key
  int16_t gShifted;    ///< ID of the g shifted function of the key
  int16_t keyLblAim;   ///< ID of the main label of the key
  int16_t primaryAim;  ///< ID of the primary AIM function: latin letters
  int16_t fShiftedAim; ///< ID of the f shifted AIM function:
  int16_t gShiftedAim; ///< ID of the g shifted AIM function: greek letters
  int16_t primaryTam;  ///< ID of the primary TAM function of the key
} calcKey_t;


/**
 * \struct normKey_t
   * Structure keeping the informations for the Norm key.
   */
typedef struct {
  int16_t func;            ///< ID of the function of the Norm key
  char    funcParam[16];   ///< function parameter if required
  bool_t  used;            ///< True when Norm key is used
} normKey_t;


/**
 * \struct glyph_t
 * Structure keeping the informations for one glyph.
 */
typedef struct {
  uint16_t charCode;         ///< Unicode code point
  uint8_t  colsBeforeGlyph;  ///< Number of empty columns before the glyph
  uint8_t  colsGlyph;        ///< Number of columns of the glyph
  uint8_t  colsAfterGlyph;   ///< Number of empty columns afer the glyph
  uint8_t  rowsAboveGlyph;   ///< Number of empty rows above the glyph
  uint8_t  rowsGlyph;        ///< Number of rows of the glyph
  uint8_t  rowsBelowGlyph;   ///< Number of empty rows below the glypg
  int16_t  rank1;            ///< Rank of the replacement glyph
  int16_t  rank2;            ///< Rank of the glyph
  char     *data;            ///< Hexadecimal data representing the glyph.
                             ///< There are rowsGlyph x (colsGlyph rounded up to 8 bit boundary) bytes
} glyph_t;


/**
 * \struct font_t
 * Font description.
 */
typedef struct {
  int8_t  id;              ///< 0=numeric 1=standard
  uint16_t numberOfGlyphs; ///< Number of glyphs in the font
  glyph_t glyphs[];        ///< Pointer to the glyph description structure
} font_t;


/**
 * \struct glyphPrinter_t
 * Structure keeping the informations for one 82240 printer glyph.
 */
typedef struct {
  uint16_t charCode;         ///< Unicode code point
  char     data[5];          ///< Hexadecimal data representing the glyph (5 columns)
                             ///< There are rowsGlyph x (colsGlyph rounded up to 8 bit boundary) bytes
} glyphPrinter_t;


/**
 * \struct printerFont_t
 * Font description.
 */
typedef struct {
  uint16_t        numberOfGlyphs; ///< Number of glyphs in the font
  glyphPrinter_t  glyphs[];       ///< Pointer to the glyph description structure
} printerFont_t;


/**
 * \struct glyphMartelPrinter_t
 * Structure keeping the informations for one Martel printer glyph.
 */
typedef struct {
  uint16_t charCode;         ///< Unicode code point
  char     data[48];         ///< Hexadecimal data representing the glyph (16 columns x 24 pixels)
                             ///< There are rowsGlyph x (colsGlyph rounded up to 8 bit boundary) bytes
} glyphMartelPrinter_t;


/**
 * \struct martelFont24_t
 * Font description.
 */
typedef struct {
  uint16_t        numberOfGlyphs; ///< Number of glyphs in the font
  glyphMartelPrinter_t  glyphs[];       ///< Pointer to the glyph description structure
} martelFont24_t;

/**
 * \struct upperLower_t
 * Structure keeping the Upper case / Lower case character pairs.
 */
typedef struct {
  char upper[3];         ///< Upper case Unicode code point
  char lower[3];         ///< Lower case Unicode code point
} upperLower_t;


/**
 * \struct nameAlias_t
 * Font description.
 */
typedef struct {
  uint16_t  item;       ///< Item number
  char      name[16];    ///< 42s equivalent item name for printing
} nameAlias_t;


/**
 * \struct summationRegisterName_t
 * Font description.
 */
typedef struct {
  char      name[16];    ///< summatioon register name
} summationRegisterName_t;


/**
 * \struct freeMemoryRegion_t
 * Keeps track of free memory regions.
 */
typedef struct {
  uint16_t blockAddress; ///< Address of the free memory region
  uint16_t sizeInBlocks; ///< Size in blocks of the free memory region
} freeMemoryRegion_t;



/**
 * \enum dataType_t
 * Different data types.
 */
typedef enum {
  dtLongInteger     =  0,  ///< Z arbitrary precision integer
  dtReal34          =  1,  ///< R double precision real (128 bits)
  dtComplex34       =  2,  ///< C double precision complex (2x 128 bits)
  dtTime            =  3,  ///< Time
  dtDate            =  4,  ///< Date in various formats
  dtString          =  5,  ///< Alphanumeric string
  dtReal34Matrix    =  6,  ///< Double precision vector or matrix
  dtComplex34Matrix =  7,  ///< Double precision complex vector or matrix
  dtShortInteger    =  8,  ///< Short integer (64 bit)
  dtConfig          =  9,  ///< Configuration
  dtUnitReal34      = 10,  ///< R with a unit expression (real34 followed by a unitBlob_t); only created under OPTION_UNIT_ALGEBRA
  //dtSystemInteger   = 11,  ///< System integer (64 bits)
  //dtFlags           = 12,  ///< Flags
  //dtPgmStep         = 13,  ///< Program step
  //dtDirectory       = 14,  ///< Program
  dtNumbers         = 15,  ///< Numbers (LongInteger, Real34, Complex34)
} dataType_t; // 4 bits (NOT 5 BITS)


/**
 * \struct unitTerm_t unitBlob_t
 * A unit expression: up to UNIT_MAX_TERMS terms of (master unit index, SI prefix, exponent in half
 * units). The prefix binds to the symbol and the exponent covers both, the printed convention:
 * km^2 is (km)^2 = 10^6 m^2. The blob follows the real34 in a dtUnitReal34 register's data.
 * Unused terms are UNIT_TERM_EMPTY.
 */
#define UNIT_DIM_COUNT   8            // dimension exponents over m, kg, s, A, K, mol, cd, rad
#define UNIT_MAX_TERMS   8            // one term per dimension, so every expression has an SI base form: V.K.lm needs seven
#define UNIT_TERM_EMPTY  0xff

typedef struct {
  uint8_t idx;                        ///< index into masterUnits[]; UNIT_TERM_EMPTY = unused
  int8_t  exp2;                       ///< exponent in HALF units: +2 is ^1, +1 is ^0.5
  int8_t  pfx;                        ///< SI prefix as its decimal exponent: k = 3, u = -6, 0 = none
} unitTerm_t;

typedef struct {
  unitTerm_t term[UNIT_MAX_TERMS];    ///< 24 bytes
} unitBlob_t;


/**
 * \enum angularMode_t
 * Angular units.
 */
typedef enum {
  amRadian    =  0, // radian
  amGrad      =  1, // grad
  amDegree    =  2, // degree
  amDMS       =  3, // degrees in dd mm ss.sss...
  amMultPi    =  4, // multiples of pi
  amNone      =  5, // RECT in complex, real, vector
  amSecond    =  6, // not an angular but a time unit: for the routine unified with the real type
  TM_HMS      =  7, // not an angular but a time unit
  amAngleMask = 15,
  amPolar     = 16, // JM bit 4 of the tag is used for Polar in Complex Case
  // The expFixed exponent-step is a dedicated four-bit field in tag bits 5-8, defined in registers.h (EXP_FIELD_SHIFT and EXP_FIELD_MASK), not an angularMode_t value. The
  // stored nibble V is 0..15 and the signed step is V - 8: V = 0 (step -8) is OFF and out of range, V = 1..15 is step -7..+7. The shown exponent is three times the step and
  // the stored value never changes. The field is separate from the angle bits and the Polar bit, so a complex register takes an angle, a Polar flag and an expFixed step at once.

  //removed the idea of adding bits: See registers.h
  //  amPolarCYL  =  64, // 3D Vector: Polar cylindrical.
  //  amPolarSPH  = 128  // 3D Vector: Polar cylindrical.
  //----
  // Replaced with the logic table below, in essence, if a real matrix, and if the matrix is 1x2, 2x1, 1x3 or 3x1 then it is a vector, for which:
  //   - A 2D vector is in Rect, if the angleMode == amNone. The amPolar flag, bit 4, also is clear
  //   - A 3D vector is in Rect, if the angleMode == amNone. The amPolar flag set is Spherical Polar, and reset is Cylindrical.
  //   There are macros for this in defines.h (for matrix type) and registers.h (for registers)

  //using logic to store in a real matrix register, the states: CYL, SPH or RECT. RECT being amNone set and no Polar mode set. This can be reworked into storing the bits. Search for amPolarCYL & amPolarSPH to change.
  //9 bits stored in register header (registerHeader_t.tag), widened from 5 when the expFixed nibble was added
  //layout:    0b eeee z xxxx   xxxx : bits 0-3, amAngleMask, the angle or time type 0-7 (amRadian..TM_HMS, amNone)
  //                            z    : bit 4, amPolar, set for a Polar complex or a Spherical 3D vector
  //                            eeee : bits 5-8, the expFixed exponent-step nibble V (0-15), defined in registers.h; signed step V-8, V=0 off, V=1-15 step -7..+7

  //Real             0 -000       Real amRadian
  //Real             0 -001       Real amGrad
  //Real             0 -010       Real amDegree
  //Real             0 -011       Real amDMS
  //Real             0 -100       Real amMultPi
  //Real             0 -101       Real amNone
  //Real             0 -110       Real amSecond
  //Real             0 -111       Real TM_HMS

  // Cpx             0 -000       Rect ---
  // Cpx             0 -001       Rect ---
  // Cpx             0 -010       Rect ---
  // Cpx             0 -011       Rect ---
  // Cpx             0 -100       Rect ---
  // Cpx             0 -101       Rect amNone
  // Cpx             0 -110       Rect ---
  // Cpx             0 -111       Rect ---

  // Cpx             1 -000      Polar amRadian
  // Cpx             1 -001      Polar amGrad
  // Cpx             1 -010      Polar amDegree
  // Cpx             1 -011      Polar amDMS
  // Cpx             1 -100      Polar amMultPi
  // Cpx             1 -101            ---
  // Cpx             1 -110            ---
  // Cpx             1 -111            ---

  // RealMx 2D 3D    0 -000       Rect ---
  // RealMx 2D 3D    0 -001       Rect ---
  // RealMx 2D 3D    0 -010       Rect ---
  // RealMx 2D 3D    0 -011       Rect ---
  // RealMx 2D 3D    0 -100       Rect ---
  // RealMx 2D 3D    0 -101       Rect amNone
  // RealMx 2D 3D    0 -110       Rect ---
  // RealMx 2D 3D    0 -111       Rect ---

  // RealMx    3D    0 -000        CYL amRadian
  // RealMx    3D    0 -001        CYL amGrad
  // RealMx    3D    0 -010        CYL amDegree
  // RealMx    3D    0 -011        CYL amDMS
  // RealMx    3D    0 -100        CYL amMultPi
  // RealMx    3D    0 -101            ---
  // RealMx    3D    0 -110            ---
  // RealMx    3D    0 -111            ---

  // RealMx 2D 3D    1 -000    POL SPH amRadian
  // RealMx 2D 3D    1 -001    POL SPH amGrad
  // RealMx 2D 3D    1 -010    POL SPH amDegree
  // RealMx 2D 3D    1 -011    POL SPH amDMS
  // RealMx 2D 3D    1 -100    POL SPH amMultPi
  // RealMx 2D 3D    1 -101            ---
  // RealMx 2D 3D    1 -110            ---
  // RealMx 2D 3D    1 -111            ---


} angularMode_t;


/**
 * \enum commonBugScreenMessageCode_t
 * Common bug screen messages.
 */
typedef enum {
  bugMsgValueFor                 = 0,
  bugMsgCalcModeWhileProcKey     = 1,
  bugMsgNoNamedVariables         = 2,
  bugMsgValueReturnedByFindGlyph = 3,
  bugMsgUnexpectedSValue         = 4,
  bugMsgDataTypeUnknown          = 5,
  bugMsgRegistMustBeLessThan     = 6,
  bugMsgNotDefinedMustBe         = 7,
  bugMsgRbrMode                  = 8,
} commonBugScreenMessageCode_t;


/**
 * \struct dtConfigDescriptor_t
 * Configuration for STOCFG and RCLCFG.
 */
typedef struct {
  uint8_t        shortIntegerMode;                                         //  Sign mode
  uint8_t        shortIntegerWordSize;                                     //  Word size
  uint8_t        displayFormat;                                            //  FIX/SCI…
  uint8_t        displayFormatDigits;                                      //  Display digits for FIX, SCI…
  uint16_t       gapItemLeft;                                              //  GAP details
  uint16_t       gapItemRight;                                             //  GAP details
  uint16_t       gapItemRadix;                                             //  GAP details
  uint8_t        grpGroupingLeft;                                          //  GAP details
  uint8_t        grpGroupingGr1LeftOverflow;                               //  GAP details
  uint8_t        grpGroupingGr1Left;                                       //  GAP details
  uint8_t        grpGroupingRight;                                         //  GAP details
  angularMode_t  currentAngularMode;                                       //  ADM
  uint16_t       lrSelection;                                              //  STAT LR settings
  uint16_t       lrChosen;                                                 //  Last chosen LR
  uint32_t       denMax;                                                   //  DMX
  uint8_t        displayStack;                                             //  dSTACK
  uint32_t       firstGregorianDay;                                        //  First Gregorian Day
  uint8_t        roundingMode;                                             //  RM setting
  uint64_t       systemFlags0;                                             //  All SFL flags
  uint64_t       systemFlags1;                                             //  All SFL flags
  calcKey_t      kbd_usr[37];                                              //  All user keys
  uint8_t        compatibility_byte1;                                      //
  bool_t         compatibility_byte19;                                     //
  bool_t         compatibility_byte27;
  bool_t         compatibility_byte29;
  bool_t         compatibility_byte21;              //Spare Byte           //
  bool_t         compatibility_byte30;
  bool_t         compatibility_byte00;               //Spare Byte          //
  uint16_t       xSignificantDigits;                                       //  XSDIGS
  uint8_t        Input_Default;                                            //  iLi/R, iR, iC, iLI
  bool_t         dispBase;                                                 //  dBASE
  bool_t         compatibility_byte31;
  bool_t         compatibility_byte26;
  float          compatibility_float1;              //Spare float          //
  float          compatibility_float2;              //Spare float          //
  normKey_t      Norm_Key_00;                                              //  BlankKey Config
  uint8_t        grpGroupingHex;                                           //  HEXGRP
  uint8_t        grpGroupingBin;                                           //  BINGRP
  uint8_t        graMod;                                                   //  GRAMOD
  uint8_t        graFont;                                                  //  GRFNT
  uint8_t        drgConfig;                                                //  DRG menu
  bool_t         compatibility_byte7;               //Spare Byte           //
  bool_t         compatibility_byte8;               //Spare Byte           //
  bool_t         compatibility_byte9;               //Spare Byte           //
  bool_t         compatibility_byte10;              //Spare Byte           //
  bool_t         compatibility_byte11;              //Spare Byte           //
  bool_t         compatibility_byte12;              //Spare Byte           //
  bool_t         compatibility_byte13;              //Spare Byte           //
  uint8_t        displayRoundingMode;                                      //  DRM setting
  bool_t         compatibility_byte15;              //Spare Byte           //
  int8_t         fractionDigits;                                           //  FDIGS
  int8_t         compatibility_byte23;                                     //
  bool_t         compatibility_byte16;              //Spare Byte           //
  bool_t         compatibility_byte20;              //Spare Byte           //
  bool_t         compatibility_byte17;              //Spare Byte           //
  uint8_t        IrFractionsCurrentStatus;                                 //  Internal control flag for IRFRAC
  bool_t         compatibility_byte18;              //Spare Byte           //
  uint8_t        displayStackSHOIDISP;                                     //  dSI
  bool_t         compatibility_byte25;                                     //  BCD
  bool_t         compatibility_byte24;              //Spare Byte           //
  uint8_t        bcdDisplaySign;                                           //  BCDUNS
  uint8_t        DRG_Cycling;                                              //  Internal control flag for DRG
  uint8_t        DM_Cycling;                                               //  internal control flag for FSE
  bool_t         compatibility_byte22;                                     //
  uint8_t        LongPressM;                                               //  M.124, M.1234, M.14
  uint8_t        LongPressF;                                               //  F.1234, F.14, F.124
  uint32_t       lastDenominator;                                          //  internal control variable for last denominator used
  uint8_t        significantDigits;                                        //  SDIGS
  pcg32_random_t pcg32_global;                                             //  Random seed
  int16_t        exponentLimit;                                            //  RNG
  int16_t        exponentHideLimit;                                        //  HIDE
  uint32_t       lastIntegerBase;                                          //  internal control variable for the last base used. Control BASE mode.
  bool_t         compatibility_byte28;
  uint8_t        timeDisplayFormatDigits;                                  //  TDISP
  uint8_t        reservedForPossibleFutureUse[6]; //additional buffer to pad up to 840 bytes for the descriptor record
  //2025-04-21 Verified all variables above, and in recall.c and store.c
  //Note: Do not change entries going forward to maintain compatibility
  //Should any be added, ensure that the defaults are appropriately added when reading the state file
  //!!! IF THE CONFIG DATA LENGTH IS INCREASED, START_REGISTER_VALUE IN SaveRestoreCalcState NEEDS TO BE RE-EVALUATED !!!
} dtConfigDescriptor_t;


/**
 * \union registerHeader_t
 * 32 bits describing the register.
 */
typedef union {
  uint32_t descriptor;
  struct {
    unsigned pointerToRegisterData : 16; ///< uint32_t      Memory block number
    unsigned dataType              :  4; ///< uint32_t      dtLongInteger, dtReal34, ...
    unsigned tag                   :  9; ///< angularMode_t bits 0-3 angle, bit 4 Polar, bits 5-8 the expFixed step nibble (0 off); short integer base and long integer sign use the low bits only
    unsigned readOnly              :  1; ///< uint32_t      The register or variable is readOnly if this field is 1 (used for system named variables)
    unsigned notUsed               :  2; ///< uint32_t      2 bits free
  };
} registerHeader_t;


/**
 * \typedef matrixHeader_t
 * Header for matrix datatype.
 */
typedef struct {
  unsigned matrixRows    : 12;   ///< uint32_t      Number of rows in the matrix
  unsigned matrixColumns : 12;   ///< uint32_t      Number of columns in the matrix
  unsigned mtag          :  6;   ///< angularMode_t tag;
  unsigned notUsed       :  2;   ///< uint32_t      2 bits free
} matrixHeader_t;


/**
 * \struct strLgIntHeader_t
 * Header for string and long integer data
 */
typedef struct {
  uint16_t dataMaxLengthInBlocks; ///< Max size in blocks of the long integer or the string including trailing 0
  uint16_t unused;                ///< Unused
} strLgIntHeader_t;


typedef uint32_t localFlags_t;


/**
 * \struct subroutineLevels_t
 * allSubroutineLevels data structure
 */
typedef struct {
  uint16_t numberOfSubroutineLevels;    ///< Number of subroutine levels
  uint16_t ptrToSubroutineLevel0Header; ///< Pointer to subroutine level 0 data
} subroutineLevels_t;


/**
 * \union subroutineLevelHeader_t
 * Header for a subroutine level
 */
typedef struct {
  int16_t  returnProgramNumber;       ///< return program number >0 if in RAM and <0 if in FLASH
  uint16_t returnLocalStep;           ///< Return local step number in program number
  uint8_t  numberOfLocalFlags;        ///< Number of allocated local flags
  uint8_t  numberOfLocalRegisters;    ///< Number of allocated local registers
  uint16_t subroutineLevel;           ///< Subroutine level
  uint16_t ptrToNextLevel;            ///< Pointer to next level of subroutine data
  uint16_t ptrToPreviousLevel;        ///< Pointer to previous level of subroutine data
} subroutineLevelHeader_t;


/**
 * \struct namedVariableHeader_t
 * Header for named variables.
 */
typedef struct {
  registerHeader_t header;  ///< Header
  uint8_t variableName[16]; ///< Variable name
} namedVariableHeader_t;

typedef struct {
  char     Desc[28];
} reservedVariableDescStr_t;


/**
 * \struct reservedVariableHeader_t
 * Header for system named variables.
 */
typedef struct {
  registerHeader_t header;         ///< Header
  uint8_t reservedVariableName[8]; ///< Variable name
} reservedVariableHeader_t;


typedef struct {
  char letter[2];
} registerLetter_t;

/**
 * \struct formulaHeader_t
 * Header for EQN formulae.
 */
typedef struct {
  uint16_t pointerToFormulaData; ///< Memory block number
  uint8_t  sizeInBlocks;         ///< Size of allocated memory block
  uint8_t  unused;               ///< Padding
} formulaHeader_t;


/**
 * \enum videoMode_t
 * Video mode: normal video or reverse video.
 */
typedef enum {
  vmNormal,  ///< Normal mode: black on white background
  vmReverse  ///< Reverse mode: white on black background
} videoMode_t; // 1 bit


/**
 * \struct softmenu_t
   * Structure keeping the informations for one softmenu.
   */
typedef struct {
  int16_t menuItem;           ///< ID of the menu. The item is always negative and -item must be in the indexOfItems area
  int16_t numItems;           ///< Number of items in the softmenu (must be a multiple of 6 for now)
  const int16_t *softkeyItem; ///< Pointer to the first item of the menu
} softmenu_t;


/**
 * \struct dynamicSoftmenu_t
   * Structure keeping the informations for one variable softmenu.
   */
typedef struct {
  int16_t menuItem;           ///< ID of the menu. The item is always negative and -item must be in the indexOfItems area
  int16_t numItems;           ///< Number of items in the dynamic softmenu (must be a multiple of 6 for now)
  uint8_t *menuContent;       ///< Pointer to the menu content
} dynamicSoftmenu_t;


/**
 * \struct softmenuStack_t
   * Stack of softmenus.
   */
typedef struct {
  int16_t softmenuId; ///< Softmenu ID = rank in dynamicSoftmenu or softmenu
  int16_t firstItem;  ///< Current first item on the screen (unshifted F1 = bottom left)
  int16_t userMenuId; ///< Id of the user menu when softmenuId is a
  uint8_t calcMode;   ///< Parent mode
} softmenuStack_t;


/**
 * \typedef calcRegister_t
 * \brief A type for calculator registers
*/
typedef int16_t calcRegister_t;

/**
 * \struct real34Matrix_t
 * A type for real34Matrix.
 */
typedef struct {
   matrixHeader_t  header;
   real34_t       *matrixElements;
} real34Matrix_t;

/**
 * \struct complex34Matrix_t
 * A type for complex34Matrix.
 */
typedef struct {
   matrixHeader_t  header;
   complex34_t    *matrixElements;
} complex34Matrix_t;

/**
 * \union any34Matrix_t
 * Stores either real34Matrix_t or complex34Matrix_t.
 */
typedef union {
   matrixHeader_t    header;
   real34Matrix_t    realMatrix;
   complex34Matrix_t complexMatrix;
} any34Matrix_t;

/**
 * \struct confirmationTI_t
 * Structure keeping the TI message for items requiring confirmation.
 */
typedef struct {
  int16_t  item;                   ///< Item ID
  char     string[30];    ///< Confirmation message
} confirmationTI_t;

/**
 * \struct item_t
 * Structure keeping the information for one item.
 */
typedef struct {
  void     (*func)(uint16_t); ///< Function called to execute the item
  uint16_t param;             ///< 1st parameter to the above function
  char     itemCatalogName [16]; ///< Name of the item in the catalogs and in programs
  char     itemSoftmenuName[16]; ///< Representation of the item in the menus and on the keyboard
  uint16_t tamMinMax;         ///< Minimal value (2 bits) and maximal value (14 bits) for TAM argument
  //uint16_t tamMin;            ///< Minimal value for TAM argument
  //uint16_t tamMax;            ///< Maximal value for TAM argument
  uint16_t status;            ///< Catalog, stack lift status and undo status
  //char     catalog;           ///< Catalog in which the item is located: see #define CAT_* in defines.h
  //uint8_t  stackLiftStatus;   ///< Stack lift status after item execution.
  //uint8_t  undoStatus;        ///< Undo status after item execution.
} item_t;


/**
 * \struct userMenuItem_t
 * Structure keeping the information for one item of MyMenu and MyAlpha.
 */
typedef struct {
  int16_t  item;               ///< Item ID
  int16_t  unused;             ///< Padding
  char     argumentName[16];   ///< Name of variable or label
} userMenuItem_t;

/**
 * \struct userMenu_t
 * Structure keeping the information for a user-defined menu.
 */
typedef struct {
  char           menuName[16];  ///< Name of menu
  userMenuItem_t menuItem[18];  ///< Items
} userMenu_t;


/**
 * \struct menuRenumber_t
 * One menu item number as it was written by an older file, and the number it has now.
 */
typedef struct {
  uint16_t from;                ///< Item number in a file older than the renumbering
  uint16_t to;                  ///< Item number now
} menuRenumber_t;


/**
 * \struct programmableMenu_t
 * Structure keeping the information for programmable menu.
 */
typedef struct {
  char           itemName[18][16]; ///< Name of items
  uint16_t       itemParam[21];    ///< Parameter, XEQ if MSB set, GTO if MSB clear
  uint16_t       unused;           ///< Padding
} programmableMenu_t;


/**
 * \struct labelList_t
 * Structure keeping the information for a program label.
 */
typedef struct {
  int16_t  program;             ///< Program id
  int32_t  step;                ///< Step number of the label: <0 for a local label and >0 for a global label
  uint8_t *labelPointer;        ///< Pointer to the byte after the 0x01 op code (LBL)
  uint8_t *instructionPointer;  ///< Pointer to the instruction following the label
} labelList_t;


/**
 * \struct programList_t
 * Structure keeping the information for a program.
 */
typedef struct {
  int32_t  step;                ///< (Step number + 1) of the program begin
  uint8_t *instructionPointer;  ///< Pointer to the program begin
} programList_t;


/**
 * \struct tamState_t
 * State for TAM mode. Most of this state is internal and so not documented.
 */
typedef struct {
  /**
   * The mode used by TAM processing. If non-zero then TAM mode is active.
   * This should be used to determine whether the calculator is in TAM mode:
   *
   *     if(tam.mode) {
   *       // the calculator is in TAM mode
   *     }
   */
  uint16_t   mode;
  int16_t    function;
  /**
   * Whether input is a string rather than a number. For example, a named variable.
   * If the calculator is in alpha mode then additional details apply. See
   * ::tamProcessInput for further details.
   */
  bool_t     alpha;
  int16_t    currentOperation;
  bool_t     dot;
  bool_t     colon;
  bool_t     indirect;
  int16_t    digitsSoFar;
  int16_t    value0;       // to store the initial value for indirection
  int16_t    value;
  int16_t    min;
  int16_t    max;
  /**
   * Only used for KEYG and KEYX
   */
  int16_t    key;
  bool_t     keyAlpha;
  bool_t     keyDot;
  bool_t     keyIndirect;
  bool_t     keyInputFinished;
} tamState_t;


/**
 * \struct letteredFlagDisplay_t
   * Structure keeping the informations to display the lettered flags status.
   */
typedef struct {
  char      txt[4];              ///< lettered flag text to be displayed
  uint32_t  position;            ///< X position of the text
} letteredFlagDisplay_t;


typedef enum {
  LI_ZERO     = 0, // Long integer sign 0
  LI_NEGATIVE = 1, // Long integer sign -
  LI_POSITIVE = 2  // Long integer sign +
} longIntegerSign_t;


/**
 * \enum realParity_t
 *
 */
typedef enum {
  REAL_PARITY_NONE = 0, // NaN or a value that is not an integer
  REAL_PARITY_ODD  = 1, // Odd integer
  REAL_PARITY_EVEN = 2, // Even integer
  REAL_PARITY_INF  = 3  // Infinity of either sign
} realParity_t;


/**
 * \enum printArgument_t
 *
 */
typedef enum {
  PRINT_BYTE,
  PRINT_CHAR,
  PRINT_TAB,
  PRINT_ALPHA,
  PRINT_ALPHA_NOADV,
  PRINT_ALPHA_JUST
} printArgument_t;


/**
 * \enum printerModel_t
 *
 */
typedef enum {
  PRINTER_HP,
  PRINTER_MARTEL,
  PRINTER_OTHER
} printerModel_t;


/**
 * \enum printModes_t
 *
 */
typedef enum  {
  PMODE_DEFAULT = 0,
  PMODE_GRAPHICS = 1,
  PMODE_SMALLGRAPHICS = 2,
  PMODE_SERIAL = 3
} printModes_t;


/**
 * \enum printArea_t
 *
 */
typedef enum  {
  LINE_FULL  = 0,
  LINE_LEFT  = 1,
  LINE_RIGHT = 2,
  LINE_NOLF  = 3,
  LINE_ASIS  = 4,
} printArea_t;


/**
 * \struct printerState_t
   * Structure keeping the printer status
   */
typedef struct {
  bool_t         print_on;               ///< Printing on/off
  bool_t         trace_done;             ///< Printing on/off
  uint8_t        print_blank_line;       ///< Print space between lines
  printModes_t   print_mode;             ///< printer modes
  printerModel_t printer_model;          ///< printer model
  uint16_t       delay;                  ///< printer line delay
} printerState_t;


/**
 * \struct forLoop_t
 * One running FOR structure. The loop's own end value and increment are not here: they are in the two local registers localRegisterBase names, so they carry any
 * type a counter may be. A localStepNumber of 0, which no program step has, marks the row free.
 */
typedef struct {
  uint16_t counterRegister;    ///< Register the loop counts in
  uint16_t localStepNumber;    ///< Where the FOR stands in its program, as currentLocalStepNumber counts
  uint16_t localRegisterBase;  ///< First of the two local registers holding the end value and the increment
  uint16_t programNumber;      ///< Program the FOR is in
  uint8_t  stepDescends;       ///< FOR_STEP_DESCENDS and FOR_TOP_TESTED, the two bits of structured.h
  uint8_t  subroutineLevel;    ///< Subroutine level the loop opened in
} forLoop_t;


/**
 * \enum namedLabels_t
 */
typedef enum {
  GLOBAL_LABELS = STRING_LABEL_VARIABLE,    // Only global labels
  LOCAL_LABELS  = LOCAL_LABEL_VARIABLE,     // Only local named labels
  ALL_LABELS    = 0                         // Both global and local names lables
} namedLabels_t;


/**
 * \enum flagAction_t
 */
  typedef enum {
    FLAG_CLEAR =0,
    FLAG_SET   =1,
    FLAG_FLIP  =2
  } flagAction_t;


  #if defined(PC_BUILD)
  /**
   * \struct calcKeyboard_t
   * Structure keeping key images, image sizes, and image locations.
   */
  typedef struct {
    int x, y;
    int width[4], height[4];
    GtkWidget *keyImage[4];
  } calcKeyboard_t;

  struct cfgFileParam {
    char *param;
    struct cfgFileParam *next;
  };
  typedef struct cfgFileParam cfgFileParam_t;
  #endif // PC_BUILD
#endif // !TYPEDEFINITIONS_H
