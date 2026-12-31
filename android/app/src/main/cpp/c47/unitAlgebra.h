// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file unitAlgebra.h
 ***********************************************/
#if !defined(UNITALGEBRA_H)
  #define UNITALGEBRA_H

  // unitCompareSI's verdict, visible on every build so the comparison call sites need no guards
  #define UNIT_CMP_NONE     0   ///< neither side has a unit: the ordinary comparison applies
  #define UNIT_CMP_OK       1   ///< both sides one dimension: v1/v2 contain the SI absolutes
  #define UNIT_CMP_REFUSED  2   ///< mixed dimensions or a bare side: the comparison is a type error

  #if defined(OPTION_UNIT_ALGEBRA)

  /**
   * \struct masterUnit_t
   * One unit of the algebra: display symbol, dimension vector and the scale onto the strict SI base.
   * value_in_SI = value_in_unit x *toSI x 10^exp10, plus the affine offset for a single-term degC/degF expression.
   */
  typedef struct {
    const char   *symbol;               ///< display form in the C47 character set; the ascii serialization name derives from it
    const real_t *toSI;                 ///< scale onto the strict SI base product of dim[]
    int8_t        dim[UNIT_DIM_COUNT];  ///< HALF-unit exponents over m, kg, s, A, K, mol, cd, rad
    int8_t        exp10;                ///< decimal exponent absorbed outside the constant
    uint8_t       flagsGroup;           ///< unitType_t group in the low 5 bits, UF_* above
  } masterUnit_t;

  #define UF_AFFINE               0x80  ///< degC / degF: offset applies when the whole expression is this unit to the power 1
  #define UF_SIBASE               0x40  ///< a coherent SI unit; the audit in unitsCheck.py uses it, UBASE composes from unitBaseOfDim[]
  #define UF_RECIP                0x20  ///< the scale DIVIDES by toSI: reuses divide-direction constants (5/9 via 9on5 etc.)

  extern const masterUnit_t masterUnits[];
  extern const uint8_t      unitBaseOfDim[UNIT_DIM_COUNT];  ///< masterUnits index of each dimension's base unit
  uint8_t unitRowOfAngleTag(angularMode_t am);               ///< the row a tagged angle enters the algebra as (deg, rad, grad)
  bool_t  unitRowTag       (uint8_t idx, angularMode_t *am);   ///< the tag a pure row is (deg, rad, grad); false for every other row

  /**
   * \struct unitPrefix_t
   * One SI prefix. The decimal exponent is what the term stores; the ascii spelling is the serialization form and, through glyphAscii, also the
   * display form: micro is the one prefix whose printed symbol is not its ascii, and it renders as STD_mu.
   */
  typedef struct {
    int8_t      exp10;                ///< k = 3, u = -6
    const char *ascii;                ///< "k", "u", "da"
  } unitPrefix_t;

  /**
   * \struct unitPrefixRow_t
   * A (prefixable unit, prefix) pair that the table already spells as a row of its own: k with m is the km row, not a prefixed m. Collapsing keeps
   * one spelling per unit, so the serialization names stay unique and a prefixed value written by this firmware is restored as the same term.
   * unitsCheck.py derives the complete set and fails the build if one is missing or mis-scaled.
   */
  typedef struct {
    uint8_t idx;                      ///< the prefixable row
    int8_t  pfx;                      ///< the prefix applied to it
    uint8_t row;                      ///< the row that already means exactly that
  } unitPrefixRow_t;

  /**
   * \struct unitPowerRow_t
   * A row whose symbol is another row raised to an integer power: m2 is m to the 2, in3 is in to the 3. No blob keeps such a row: entry decomposes
   * it onto its base, so m2 and m.m meet as one term and the power and prefix machinery take only power-1 symbols.
   * unitsCheck.py derives the complete set and fails the build if one is missing or mis-scaled.
   */
  typedef struct {
    uint8_t row;                      ///< the powered spelling
    uint8_t base;                     ///< the row it is a power of
    uint8_t power;                    ///< the integer power
  } unitPowerRow_t;

  /**
   * \struct unitCompoundRow_t
   * A row whose symbol is written as an expression of other rows: m/s is m per s, N.m is N times m, kg/m3 is kg per m to the 3. No blob keeps such
   * a row: entry decomposes it onto its parts, so the menu cell and the typed expression meet as one value, a power reaches the parts and a component
   * cancels against them. A row spelled as one name, mph or Wh, is a unit and not an expression, and stays one term. unitsCheck.py derives the
   * complete set and fails the build if one is missing or mis-scaled.
   */
  typedef struct {
    uint8_t row;                      ///< the compound spelling
    uint8_t lead;                     ///< the row of the leading part
    int8_t  leadPower;                ///< its integer power
    uint8_t next;                     ///< the row of the second part
    int8_t  nextPower;                ///< its integer power, negative under the line
  } unitCompoundRow_t;

  extern const unitPrefix_t      unitPrefixes[];
  extern const unitPrefixRow_t   unitPrefixRows[];
  extern const unitPrefixRow_t   unitPrefixForbidden[];   ///< (row, prefix) pairs whose spelling is a row of another dimension
  extern const unitPowerRow_t    unitPowerRows[];
  extern const unitCompoundRow_t unitCompoundRows[];
  extern const uint8_t           unitPrefixCells[];   ///< the SI× menu order, as prefix slots

  uint8_t       numMasterUnits    (void);
  uint8_t       numUnitPrefixes   (void);
  const real_t *unitAffineOffsetOf(uint8_t idx);
  bool_t        unitIsPrefixable  (uint8_t idx);                          ///< SI prefixes attach to the coherent power-1 symbols only
  bool_t        unitPrefixForbids (uint8_t idx, int8_t pfx);              ///< femto on the tonne would print ft, which is the foot
  uint8_t       unitPrefixApply   (uint8_t idx, int8_t pfx, int8_t *pfxOut);  ///< the row and residual prefix a (unit, prefix) pick means
  uint8_t       unitPrefixSplit   (uint8_t idx, int8_t pfx, int8_t *pfxOut);  ///< its inverse: the prefixable row a term is built on
  uint8_t       unitPowerSplit    (uint8_t idx, uint8_t *power);              ///< the base a powered spelling is built on; power 1 when idx is its own base
  const unitCompoundRow_t *unitCompoundOf(uint8_t idx);                      ///< the parts a compound spelling decomposes onto; NULL when the row is not one
  int8_t        unitPrefixExpOf   (uint8_t prefixIndex);                  ///< the menu cell's decimal exponent
  uint8_t       unitPrefixMenuCount(void);                                ///< cells in the SI prefix menu: the prefixes plus the unprefixed one
  uint8_t       unitPrefixSlotOfCell(uint8_t cell);                       ///< the item parameter's prefix slot for a menu cell
  const char   *unitPrefixLabelOfSlot(uint8_t slot);                      ///< the label a prefix slot shows, "1" for none

  // register plumbing
  void    unitBlobClear     (unitBlob_t *blob);
  bool_t  unitBlobIsEmpty   (const unitBlob_t *blob);
  void    unitToDisplayString(const unitBlob_t *blob, char *out);              // kg . m / s^2 in C47 glyphs
  void    unitRealToDisplayString(const real34_t *real34, uint32_t tag, char *out, const font_t *font, int16_t maxWidth, int16_t digits, bool_t limitExponent, bool_t frontSpace, int limitIrfrac);  // the number beside its unit, SCI when FIX cannot fit; limitIrfrac is an irfracOption_t
  void    unitToAsciiString (const unitBlob_t *blob, char *out);               // kg*m/s^2 serialization form
  // The longest text unitToAsciiString() writes: UNIT_MAX_TERMS terms of the longest names in the table, each with a prefix and "^-63.5", and the "1" of a pure quotient.
  // unitsCheck.py computes it from the table and fails the build when it is larger.
  #define UNIT_ASCII_MAX       111
  bool_t  unitParseAscii    (const char *in, unitBlob_t *blob);                // inverse of unitToAsciiString
  bool_t  unitParseTyped    (const char *typed, unitBlob_t *blob);             // the keys' glyphs (x . / degree mu omega superscripts) onto a blob, the UENTRY route
  void    unitAttachTyped   (const char *typed);                               // the unit typed after a number in NIM, attached to the plain real in X; L untouched
  bool_t  unitTypedValid    (const char *typed);                               // the typed expression parses, else ERROR_INVALID_UNIT is raised and names it
  bool_t  unitBlobsEqual    (const unitBlob_t *a, const unitBlob_t *b);        // standardised compare
  void    unitMaterialize   (calcRegister_t reg, const real34_t *v34, const unitBlob_t *blob);  // a unit register, or the tagged angle a pure degree, radian or grad is

  // a UNITS cell captured by ASN sits in the assignment as its own label ("km", ->"km", "/km"): the name round-trips the (op << 8) | index parameter the way a label's or
  // variable's name does its target
  void    unitOpAssignName  (uint16_t param, char *out);                       // out takes up to 16 bytes, the argumentName size
  bool_t  unitOpAssignDecode(const char *name, uint16_t *param);               // false when no unit bears the name
  void    unitOpRunAssigned (const char *name);                                // runs the cell of that name, or inserts it in a program; ERROR_INVALID_UNIT when no unit bears it

  // the operation behind the ~29 dispatch-matrix call sites: raises the type error when a unit value reaches an operation the algebra does not (yet) implement; true =
  // consumed, caller returns. Every function that indexes a dispatch matrix with getRegisterDataType MUST guard first: the matrices stay 10x10 and dtUnitReal34 = 10
  // would index out of bounds.
  bool_t  unitTypeBlocksOp  (calcRegister_t r1, calcRegister_t r2);
  // L was saved already: the refusal undoes as a type error does
  #define UNIT_BLOCKS_XY()    if(unitTypeBlocksOp(REGISTER_X, REGISTER_Y)) { \
                                undo();                                     \
                                return;                                     \
                              }
  #define UNIT_BLOCKS_X()     if(unitTypeBlocksOp(REGISTER_X, REGISTER_X)) { \
                                undo();                                     \
                                return;                                     \
                              }

  // the algebra: Y op X with at least one unit operand; true = handled (or refused with the type error)
  #define UNIT_DYA_ADD  0
  #define UNIT_DYA_SUB  1
  #define UNIT_DYA_MUL  2
  #define UNIT_DYA_DIV  3
  bool_t  unitDyadicCore    (uint8_t op, bool_t resultUnitsFromX);  // computes into X, no stack bookkeeping; sums take X's units
                                                            // (the HP-48 rule) when resultUnitsFromX, the accumulator's (Y's) otherwise
  bool_t  unitValuesConform (calcRegister_t r1, calcRegister_t r2);            // both are unit values of one dimension
  bool_t  unitDyadicCoreFor (void (* const op[NUMBER_OF_DATA_TYPES_FOR_CALCULATIONS][NUMBER_OF_DATA_TYPES_FOR_CALCULATIONS])(void));
  bool_t  unitDispatchDyadic(uint8_t op);                   // the + - x / wrappers: core plus drop-Y adjustResult, which undoes a refusal
  #define UNIT_DYADIC(op)     if(unitDispatchDyadic(op)) { \
                                return;                    \
                              }
  bool_t  unitDispatchPower (void);                         // Y^X, X a plain integer or half integer
  bool_t  unitDispatchSqrt  (void);
  // x^2, x^3, 1/x, the cube and x-th roots: the unit expression scales by the same rational the value does, so the ordinary real path computes the number between a
  // peel and a rewrap.
  #define UNIT_POW_NONE     0   ///< X has no unit value: the ordinary path applies unchanged
  #define UNIT_POW_PEELED   1   ///< X is now a plain real; unitRewrap it with the returned blob
  #define UNIT_POW_REFUSED  2   ///< off the grid, the error is raised: return at once
  uint8_t unitPeelXthRoot   (unitBlob_t *scaled, unitBlob_t *operand);
  void    unitRewrapPeeled  (calcRegister_t reg, const unitBlob_t *scaled, const unitBlob_t *operand);  ///< scaled on success, operand on error
  bool_t  unitStripToReal   (calcRegister_t reg, unitBlob_t *saved);  // true when reg contained a unit value, now a plain real
  bool_t  unitToSIReal      (calcRegister_t reg);                     // true when reg contained a unit value, now the plain real of its SI base reading
  void    unitRewrap        (calcRegister_t reg, const unitBlob_t *blob);
  bool_t  unitMonadicPowerOp(int num, int den, void (*op)(void));  // strip, operate, rewrap with every exponent scaled by num/den; false = X has no unit
  #define unitMonadicValueOp(op) unitMonadicPowerOp(1, 1, op)      // IP FP SIGN CEIL FLOOR: the unit expression stays
  bool_t  unitValueAsRadians(calcRegister_t reg, real_t *rad);  // a pure angle value as its radian measure; false when reg is anything else
  bool_t  unitRowIsAngle    (uint8_t idx);                       // a pure angle row to the first power (deg, rad, grad, arcmin, arcs), not sr
  bool_t  unitAngleToTag    (calcRegister_t reg, angularMode_t am, real_t *out);  // a pure angle unit value as the number the tag names; false when reg is anything else
  bool_t  unitValueAsAngle  (calcRegister_t reg, real_t *val, angularMode_t *am);
  uint8_t unitCompareOrder  (calcRegister_t r1, calcRegister_t r2, real_t *v1, real_t *v2);
  uint8_t unitCompareSI     (calcRegister_t r1, calcRegister_t r2, real_t *v1, real_t *v2);  // both sides as SI absolutes, affine for pure temperatures

  // items
  void    fnUnitOp          (uint16_t param);   // (op << 8) | masterUnits index: 0 attach x unit, 1 convert to unit, 2 divide by unit
  void    fnUBase           (uint16_t unusedButMandatoryParameter);
  void    fnUVal            (uint16_t unusedButMandatoryParameter);
  void    fnUnitConvertYX   (uint16_t unusedButMandatoryParameter);            // Y expressed in X's units
  void    fnToUnit          (uint16_t unusedButMandatoryParameter);            // Y gets X's unit expression
  void    fnUFact           (uint16_t unusedButMandatoryParameter);           // Y as X's unit times the SI-base remainder
  void    fnUnitExpr        (uint16_t unusedButMandatoryParameter);           // X takes the typed unit expression
  void    fnUBaseFrom       (uint16_t unusedButMandatoryParameter);           // X onto the one coherent SI unit of its dimension; unchanged where there are two or none
  bool_t  unitDisplayMovePrefix(char *number, unitBlob_t *blob);              // the SI letter a PFX number ends in goes onto the leading unit's prefix; false when that unit takes none
  void    unitValueToDisplayString(const real34_t *real34, const unitBlob_t *blob, char *out, const font_t *font, int16_t maxWidth, int16_t digits, bool_t limitExponent, bool_t frontSpace, int limitIrfrac);  // the number, an underscore and the unit
  bool_t  unitEngStep       (int16_t direction);                               // ←ENG (+1) and ENG→ (-1) on a unit value in X: the leading prefix steps by three
  void    unitPfxForm       (void);                                            // the unit value in X with the prefix PFX shows: the SI multipliers end with it
  void    unitEngClear      (void);                                            // CLENG on a unit value in X: the leading unit without its prefix

  #define UNIT_OP_ATTACH  0
  #define UNIT_OP_CONVERT 1
  #define UNIT_OP_DIVIDE  2

  // fnUnitPfx's parameter: the prefix slot in bits 0-7 (0 = none, else the unitPrefixes index plus one) and the operation in 8-9. It works on the unit expression
  // already in X, so no press has to be remembered across keystrokes and the recorded program step is one parameterized item.
  #define UNIT_PFX_SET      0           ///< relabel: 5 m becomes 5 um, the entry direction
  #define UNIT_PFX_CONVERT  1           ///< re-express: 5 m becomes 0.005 km, the reading direction
  #define UNIT_PFX_PARAM(op, slot)  ((uint16_t)(((uint16_t)(op) << 8) | (uint8_t)(slot)))

  void    fnUnitPfx         (uint16_t param);

  // the UNITS menu tree: static menus whose cells map onto fnUnitOp by row and column
  typedef struct {
    int16_t        menuItem;            ///< the MNU_U_* item
    uint8_t        count;               ///< units in this menu; pages = (count + 5) / 6
    const uint8_t *units;               ///< masterUnits indices, six per page
  } unitsMenu_t;

  extern const unitsMenu_t unitsMenus[];
  const unitsMenu_t *unitsMenuOf(int16_t menuItem);

  #else // !OPTION_UNIT_ALGEBRA

  #define unitTypeBlocksOp(r1, r2) (false)
  #define unitDyadicCoreFor(op)    (false)
  #define unitMonadicValueOp(op)   (false)
  #define unitMonadicPowerOp(n, d, op) (false)
  #define unitValueAsRadians(r, v) (false)
  #define unitRowIsAngle(i)        (false)
  #define unitAngleToTag(r, a, v)  (false)
  #define unitCompareOrder(r1, r2, v1, v2) ((void)(v1), (void)(v2), UNIT_CMP_NONE)
  #define unitCompareSI(r1, r2, v1, v2) ((void)(v1), (void)(v2), UNIT_CMP_NONE)
  #define UNIT_BLOCKS_XY()
  #define UNIT_BLOCKS_X()
  #define UNIT_DYADIC(op)

  void    fnUnitOp          (uint16_t param);   // notAvail stubs so the item table links on every target
  void    fnUnitPfx         (uint16_t param);
  void    fnUBase           (uint16_t unusedButMandatoryParameter);
  void    fnUVal            (uint16_t unusedButMandatoryParameter);
  void    fnUnitConvertYX   (uint16_t unusedButMandatoryParameter);
  void    fnToUnit          (uint16_t unusedButMandatoryParameter);
  void    fnUFact           (uint16_t unusedButMandatoryParameter);
  void    fnUnitExpr        (uint16_t unusedButMandatoryParameter);
  void    fnUBaseFrom       (uint16_t unusedButMandatoryParameter);

  #endif // OPTION_UNIT_ALGEBRA
#endif // !UNITALGEBRA_H
