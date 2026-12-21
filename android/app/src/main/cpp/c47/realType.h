// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/**
 * \file realType.h
 */

#if !defined(REALTYPE_H)
  #define REALTYPE_H

  typedef decContext realContext_t;
  typedef decNumber  real_t;   // 75 digits and 60 bytes
  typedef decQuad    real34_t; // 34 digits and 128 bits = 16 bytes

  // The leading fields have the same layout at every supported precision.
  // Use this view for metadata so a shortened decNumber is not treated as a
  // complete 75-digit object by compiler bounds analysis.
  typedef struct {
    int32_t       digits;
    int32_t       exponent;
    uint8_t       bits;
    decNumberUnit lsu[1];
  } realHeader_t;

  _Static_assert(__builtin_offsetof(real_t, digits)   == __builtin_offsetof(realHeader_t, digits),   "real digit layout");
  _Static_assert(__builtin_offsetof(real_t, exponent) == __builtin_offsetof(realHeader_t, exponent), "real exponent layout");
  _Static_assert(__builtin_offsetof(real_t, bits)     == __builtin_offsetof(realHeader_t, bits),     "real flag layout");
  _Static_assert(__builtin_offsetof(real_t, lsu)      == __builtin_offsetof(realHeader_t, lsu),      "real coefficient layout");

  #define REAL_MAX_DIGITS(digits)      (((digits + 2) / 6) * 6 + 3) // Assuming DECDPUN=3 and memory alignment is 4 bytes
  #define REAL_SIZE_IN_BYTES(digits)   (10 + sizeof(decNumberUnit) * (REAL_MAX_DIGITS(digits) / DECDPUN)) // This is always a multiple of 4
  #define REAL_SIZE_IN_BLOCKS(digits)  TO_BLOCKS(REAL_SIZE_IN_BYTES(digits))
  #define REAL_T_PTR(name, digits)     uint32_t _ ## name ## _data[REAL_SIZE_IN_BYTES(digits) / 4]; real_t *const name=(real_t *)_ ## name ## _data
  // cplx_t is two full reals and takes no digits: it cannot be shortened the way a real_t can. Its type comes from typeDefinitions.h, reached where the macro is used.
  // The frame form pairs with CPLX_T_ALLOC below: a function written against the pointer swaps storage by changing one word per declaration, with no change to its body.
  // CPLX_T_ALLOC(X0) becomes CPLX_T_PTR(X0), the matching CPLX_T_FREE(X0) goes, and every X0 and X0->Real in the body stays as written.
  #define CPLX_T_PTR(name)             cplx_t _ ## name ## _data; cplx_t *const name=&_ ## name ## _data

  // malloc/free version
#if (defined __GNUC__ && __GNUC__ + (__GNUC_MINOR__ >= 3) > 4) || (defined __clang__ && __clang_major__ >= 3)
  // Self freeing
  void auto_free(void *p);
  #define REAL_T_ALLOC(name, digits)   uint32_t *_ ## name ## _data __attribute__((cleanup(auto_free)))=malloc(REAL_SIZE_IN_BYTES(digits)); \
                                       real_t *name=(real_t *)_ ## name ## _data
  #define REAL_T_FREE(name, digits)
  #define CPLX_T_ALLOC(name)           cplx_t *name __attribute__((cleanup(auto_free)))=(cplx_t *)malloc(sizeof(cplx_t))
  #define CPLX_T_FREE(name)
  // A function's working values in one heap block named work, taken and freed as REAL_T_ALLOC's are: one malloc and one free in place of one of each per value.
  // list names each value once, as REAL(name, digits), VALUE(name, type) or ARRAY(name, type, count). The block is a struct with a member per value, and each name
  // becomes a pointer to its member, to the first element for an ARRAY.
  #define WORK_BLOCK(list)             struct { list(WORK_MEMBER_REAL, WORK_MEMBER_VALUE, WORK_MEMBER_ARRAY) } \
                                       *work __attribute__((cleanup(auto_free)))=malloc(sizeof(*work)) \
                                       list(WORK_POINTER_REAL, WORK_POINTER_VALUE, WORK_POINTER_ARRAY)
  #define WORK_BLOCK_FREE
#else
  #define REAL_T_ALLOC(name, digits)   uint32_t *_ ## name ## _data=malloc(REAL_SIZE_IN_BYTES(digits)); real_t *const name=(real_t *)_ ## name ## _data
  #define REAL_T_FREE(name, digits)    free(name)
  #define CPLX_T_ALLOC(name)           cplx_t *const name=(cplx_t *)malloc(sizeof(cplx_t))
  #define CPLX_T_FREE(name)            free(name)
  #define WORK_BLOCK(list)             struct { list(WORK_MEMBER_REAL, WORK_MEMBER_VALUE, WORK_MEMBER_ARRAY) } *const work=malloc(sizeof(*work)) \
                                       list(WORK_POINTER_REAL, WORK_POINTER_VALUE, WORK_POINTER_ARRAY)
  #define WORK_BLOCK_FREE              free(work)
#endif  // (defined __GNUC__ && __GNUC__ + (__GNUC_MINOR__ >= 3) > 4) || (defined __clang__ && __clang_major__ >= 3)

  // The two halves of WORK_BLOCK's list: a struct member per value, then a pointer to it. Each pointer opens with the semicolon that closes the declaration before it.
  #define WORK_MEMBER_REAL(name, digits)          uint32_t name[REAL_SIZE_IN_BYTES(digits) / 4];
  #define WORK_MEMBER_VALUE(name, type)           type name;
  #define WORK_MEMBER_ARRAY(name, type, count)    type name[count];
  #define WORK_POINTER_REAL(name, digits)         ; real_t *const name=(real_t *)work->name
  #define WORK_POINTER_VALUE(name, type)          ; type *const name=&work->name
  #define WORK_POINTER_ARRAY(name, type, count)   ; type *const name=work->name

  // allocC47Blocks/freeC47Blocks version
  //#define REAL_T_ALLOC(name, digits)   real_t * const name=(real_t *)allocC47Blocks(REAL_SIZE_IN_BLOCKS(digits))
  //#define REAL_T_FREE(name, digits)    freeC47Blocks(name, REAL_SIZE_IN_BLOCKS(digits));

  typedef struct {
    real34_t real, imag;
  } complex34_t;

  #define REAL34_SIZE_IN_BLOCKS    TO_BLOCKS(sizeof(real34_t))
  #define COMPLEX34_SIZE_IN_BLOCKS TO_BLOCKS(sizeof(complex34_t))

  #define REAL34_SIZE_IN_BYTES     TO_BYTES(REAL34_SIZE_IN_BLOCKS)
  #define COMPLEX34_SIZE_IN_BYTES  TO_BYTES(COMPLEX34_SIZE_IN_BLOCKS)


  // The 2 macros below are for checking the pointer type passed to the
  // decNumber library functions. Both macros are only used in this file.
  // A wrong type generates a compilation error.
  #define TO_REAL34_T(ptr) (                        \
    _Generic((ptr),                                 \
      real34_t *         : (ptr),                   \
      complex34_t *      : (real34_t *)(ptr),       \
      const complex34_t *: (const real34_t *)(ptr), \
      const real34_t *   : (const real34_t *)(ptr)  \
    )                                               \
  )

  #define TO_REAL_T(ptr) (   \
    _Generic((ptr),          \
      real_t *      : (ptr), \
      const real_t *: (ptr)  \
    )                        \
  )

  #define TO_REAL_HEADER(ptr) (                         \
    _Generic((ptr),                                     \
      real_t *      : (realHeader_t *)(ptr),            \
      const real_t *: (const realHeader_t *)(ptr)       \
    )                                                   \
  )

  #define VARIABLE_REAL34_DATA(a)  ((real34_t *)(a))
  #define VARIABLE_IMAG34_DATA(a)  ((real34_t *)(a) + 1)

  #if !defined(bool_t)
    typedef bool bool_t;
  #endif // !bool_t

  int32_t  realToInt32C47      (const real_t *r, bool_t *error);
  uint32_t realToUint32C47     (const real_t *r, bool_t *error);
  //int64_t  realToInt64C47      (const real_t *r);
  //uint64_t realToUint64C47     (const real_t *r);
  bool_t   realIsZero          (const real_t *r);
  void     realSetZero         (real_t *r);
  void     realSetOne          (real_t *r);
  void     realSetNegativeOne  (real_t *r);
  void     realSetNaN          (real_t *r);
  void     realSetPlusInfinity (real_t *r);
  void     realSetMinusInfinity(real_t *r);
  void     copyComplex34       (const real34_t *source, real34_t *destination);
  void     setReal34NegativeSign(real34_t *r);
  // A routine that is the same under addition and under subtraction takes one of these. real34Add and real34Subtract are macros and cannot be pointed at.
  typedef void (*real34Op_t)   (const real34_t *y, const real34_t *x, real34_t *res);
  void     real34AddOp         (const real34_t *y, const real34_t *x, real34_t *res);
  void     real34SubtractOp    (const real34_t *y, const real34_t *x, real34_t *res);
  typedef void (*realOp_t)     (const real_t *y, const real_t *x, real_t *res, realContext_t *realContext);
  void     realAddOp           (const real_t *y, const real_t *x, real_t *res, realContext_t *realContext);
  void     realSubtractOp      (const real_t *y, const real_t *x, real_t *res, realContext_t *realContext);
  void     realMultiplyOp      (const real_t *y, const real_t *x, real_t *res, realContext_t *realContext);

  #define complex34ChangeSign(operand)                           do { real34ChangeSign(TO_REAL34_T(operand)); real34ChangeSign(TO_REAL34_T(operand) + 1); } while(0)
  #define complex34Copy(source, destination)                     copyComplex34            (TO_REAL34_T(source), TO_REAL34_T(destination))
  #define int32ToReal34(source, destination)                     decQuadFromInt32         (TO_REAL34_T(destination), source)
  #define real34Add(operand1, operand2, res)                     decQuadAdd               (TO_REAL34_T(res), TO_REAL34_T(operand1), TO_REAL34_T(operand2), &ctxtReal34)
  #define real34ChangeSign(operand)                              decQuadCopyNegate        (TO_REAL34_T(operand), TO_REAL34_T(operand))
  #define real34Compare(operand1, operand2, res)                 decQuadCompare           (TO_REAL34_T(res), TO_REAL34_T(operand1), TO_REAL34_T(operand2), &ctxtReal34)
  #define real34Copy(source, destination)                        decQuadCopy              ((real34_t *)(destination), TO_REAL34_T(source))
  #define real34CopyAbs(source, destination)                     decQuadCopyAbs           (TO_REAL34_T(destination), TO_REAL34_T(source))
  #define real34Digits(source)                                   decQuadDigits            (TO_REAL34_T(source))
  #define real34Divide(operand1, operand2, res)                  decQuadDivide            (TO_REAL34_T(res), TO_REAL34_T(operand1), TO_REAL34_T(operand2), &ctxtReal34)
  #define real34DivideRemainder(operand1, operand2, res)         decQuadRemainder         (TO_REAL34_T(res), TO_REAL34_T(operand1), TO_REAL34_T(operand2), &ctxtReal34)
  #define real34FMA(factor1, factor2, term, res)                 decQuadFMA               (TO_REAL34_T(res), TO_REAL34_T(factor1),  TO_REAL34_T(factor2),  TO_REAL34_T(term), &ctxtReal34)
  #define real34GetCoefficient(source, destination)              decQuadGetCoefficient    (TO_REAL34_T(source), (uint8_t *)(destination))
  #define real34GetExponent(source)                              decQuadGetExponent       (TO_REAL34_T(source))
  #define real34IsInfinite(source)                               decQuadIsInfinite        (TO_REAL34_T(source))
  #define real34IsNaN(source)                                    decQuadIsNaN             (TO_REAL34_T(source))
  #define real34IsNegative(source)                               (!!decQuadIsSigned       (TO_REAL34_T(source)))
  #define real34IsPositive(source)                               (!decQuadIsSigned        (TO_REAL34_T(source)))
  #define real34IsSpecial(source)                                (!decQuadIsFinite(TO_REAL34_T(source)))
  #define real34IsZero(source)                                   decQuadIsZero            (TO_REAL34_T(source))
  #define real34Minus(operand, res)                              decQuadMinus             (TO_REAL34_T(res), TO_REAL34_T(operand), &ctxtReal34)
  #define real34Multiply(operand1, operand2, res)                decQuadMultiply          (TO_REAL34_T(res), TO_REAL34_T(operand1), TO_REAL34_T(operand2), &ctxtReal34)
  #define real34NextMinus(operand, res)                          decQuadNextMinus         (TO_REAL34_T(res), TO_REAL34_T(operand), &ctxtReal34)
  #define real34NextPlus(operand, res)                           decQuadNextPlus          (TO_REAL34_T(res), TO_REAL34_T(operand), &ctxtReal34)
  #define real34Plus(operand, res)                               decQuadPlus              (TO_REAL34_T(res), TO_REAL34_T(operand), &ctxtReal34)
  #define real34Reduce(operand, res)                             decQuadReduce            (TO_REAL34_T(res), TO_REAL34_T(operand), &ctxtReal34)
  #define real34SetNegativeSign(operand)                         setReal34NegativeSign    (TO_REAL34_T(operand))
  #define real34SetPositiveSign(operand)                         decQuadCopyAbs           (TO_REAL34_T(operand), TO_REAL34_T(operand))
  #define real34Subtract(operand1, operand2, res)                decQuadSubtract          (TO_REAL34_T(res), TO_REAL34_T(operand1), TO_REAL34_T(operand2), &ctxtReal34)
  #define real34ToInt32(source)                                  decQuadToInt32           (TO_REAL34_T(source), &ctxtReal34, DEC_ROUND_DOWN)
  #define real34ToIntegralValue(source, destination, mode)       decQuadToIntegralValue   (TO_REAL34_T(destination), TO_REAL34_T(source), &ctxtReal34, mode)
  #define real34ToReal(source, destination)                      decQuadToNumber          (TO_REAL34_T(source), destination)
  #define real34ToString(source, destination)                    decQuadToString          (TO_REAL34_T(source), destination)
  #define real34ToUInt32(source)                                 decQuadToUInt32          (TO_REAL34_T(source), &ctxtReal34, DEC_ROUND_DOWN)
  #define real34SetZero(destination)                             decQuadZero              (destination)
  #define real34SetOne(destination)                              decQuadFromInt32         (destination, 1)
  #define real34ScaleB(source, shift, destination)               decQuadScaleB            ((real34_t *)(destination), (real34_t *)(source), (real34_t *)(shift), &ctxtReal34)
  //#define real34SetZero(destination)                              xcopy                    (destination, const34_0, REAL34_SIZE_IN_BYTES)
  /*#define real34SetZero(destination)                              do {   *(uint64_t *)(destination)     =   *(uint64_t *)const34_0;     \
                                                                         *(((uint64_t *)(destination))+1) = *(((uint64_t *)const34_0)+1); \
                                                                    } while(0)*/
  #define stringToReal34(source, destination)                    decQuadFromString        (TO_REAL34_T(destination), source, &ctxtReal34)
  #define uInt32ToReal34(source, destination)                    decQuadFromUInt32        (TO_REAL34_T(destination), source)





  #define int32ToReal(source, destination)                       decNumberFromInt32       (TO_REAL_T(destination), source)
  #define realAdd(operand1, operand2, res, ctxt)                 decNumberAdd             (TO_REAL_T(res), TO_REAL_T(operand1), TO_REAL_T(operand2), ctxt)
  #define realChangeSign(operand)                                TO_REAL_HEADER(operand)->bits ^= DECNEG
  #define realCompare(operand1, operand2, res, ctxt)             decNumberCompare         (TO_REAL_T(res), TO_REAL_T(operand1), TO_REAL_T(operand2), ctxt)
  #define realCopy(source, destination)                          decNumberCopy            (TO_REAL_T(destination), TO_REAL_T(source))
  #define realCopyAbs(source, destination)                       decNumberCopyAbs         (TO_REAL_T(destination), TO_REAL_T(source))
  #define realDivide(operand1, operand2, res, ctxt)              decNumberDivide          (TO_REAL_T(res), TO_REAL_T(operand1), TO_REAL_T(operand2), ctxt)
  #define realDivideBy2(operand, ctxt)                           decNumberMultiply        (TO_REAL_T(operand), TO_REAL_T(operand), const_1on2, ctxt)
  #define realDivideRemainder(operand1, operand2, res, ctxt)     decNumberRemainder       (TO_REAL_T(res), TO_REAL_T(operand1), TO_REAL_T(operand2), ctxt)
  #define realFMA(factor1, factor2, term, res, ctxt)             decNumberFMA             (TO_REAL_T(res), TO_REAL_T(factor1),  TO_REAL_T(factor2),  TO_REAL_T(term), ctxt)
  #define realGetCoefficient(source, destination)                decNumberGetBCD          (TO_REAL_T(source), (uint8_t *)(destination))
  #define realStoredDigits(source)                               (TO_REAL_HEADER(source)->digits)
  #define realGetExponent(source)                                (TO_REAL_HEADER(source)->digits + TO_REAL_HEADER(source)->exponent - 1)
  #define realGetSign(source)                                    (TO_REAL_HEADER(source)->bits & DECNEG)
  #define realGetUnadjustedExponent(source)                      (TO_REAL_HEADER(source)->exponent)
  #define realIsInfinite(source)                                 ((TO_REAL_HEADER(source)->bits & DECINF) != 0)
  #define realIsNaN(source)                                      ((TO_REAL_HEADER(source)->bits & (DECNAN | DECSNAN)) != 0)
  #define realIsNegative(source)                                 ((TO_REAL_HEADER(source)->bits & DECNEG) != 0)
  #define realIsPositive(source)                                 ((TO_REAL_HEADER(source)->bits & DECNEG) == 0)
  #define realIsSpecial(source)                                  ((TO_REAL_HEADER(source)->bits & DECSPECIAL) != 0)
  #define realLn(operand, res, ctxt)                             decNumberLn              (TO_REAL_T(res), TO_REAL_T(operand), ctxt)
  #define realLog10Dec(operand, res, ctxt)                       decNumberLog10           (TO_REAL_T(res), TO_REAL_T(operand), ctxt)
  #define realMinus(operand, res, ctxt)                          decNumberMinus           (TO_REAL_T(res), TO_REAL_T(operand), ctxt)
  #define realMultiply(operand1, operand2, res, ctxt)            decNumberMultiply        (TO_REAL_T(res), TO_REAL_T(operand1), TO_REAL_T(operand2), ctxt)
  #define realNextToward(from, toward, res, ctxt)                decNumberNextToward      (TO_REAL_T(res), TO_REAL_T(from),     TO_REAL_T(toward),   ctxt)
  #define realPlus(operand, res, ctxt)                           decNumberPlus            (TO_REAL_T(res), TO_REAL_T(operand), ctxt)
  #define realPower(operand1, operand2, res, ctxt)               decNumberPower           (TO_REAL_T(res), TO_REAL_T(operand1), TO_REAL_T(operand2), ctxt)
  #define realRescale(operand, res, acc, ctxt)                   decNumberRescale         (TO_REAL_T(res), TO_REAL_T(operand), TO_REAL_T(acc), ctxt)
  #define realReduce(operand, res, ctxt)                         decNumberReduce          (TO_REAL_T(res), TO_REAL_T(operand), ctxt)
  #define realSetNegativeSign(operand)                           TO_REAL_HEADER(operand)->bits |= DECNEG
  #define realSetPositiveSign(operand)                           TO_REAL_HEADER(operand)->bits &= (uint8_t)~DECNEG
  #define realSetSignFrom(source, destination)                   decNumberCopySign        (TO_REAL_T(destination), TO_REAL_T(destination), TO_REAL_T(source))
  #define realSetUnadjustedExponent(destination, value)          TO_REAL_HEADER(destination)->exponent = (value)
  #define realAdjustExponent(destination, adjustment)            TO_REAL_HEADER(destination)->exponent += (adjustment)
  #define realSquareRoot(operand, res, ctxt)                     decNumberSquareRoot      (TO_REAL_T(res), TO_REAL_T(operand), ctxt)
  #define realSubtract(operand1, operand2, res, ctxt)            decNumberSubtract        (TO_REAL_T(res), TO_REAL_T(operand1), TO_REAL_T(operand2), ctxt)
  #define realToReal34(source, destination)                      decQuadFromNumber        (TO_REAL34_T(destination), TO_REAL_T(source), &ctxtReal34)
  #define realToString(source, destination)                      decNumberToString        (TO_REAL_T(source), destination)
  #define stringToReal(source, destination, ctxt)                decNumberFromString      (TO_REAL_T(destination), source, ctxt)
  #define uInt32ToReal(source, destination)                      decNumberFromUInt32      (TO_REAL_T(destination), source)

  static inline realContext_t rampedContext(const realContext_t *base, int32_t digits) {
    realContext_t c = *base;
    c.digits = digits;
    c.status = 0;
    return c;
  }
#endif // !REALTYPE_H
