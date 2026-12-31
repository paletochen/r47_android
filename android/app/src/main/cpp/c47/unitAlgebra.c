// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file unitAlgebra.c   The unit-expression engine behind dtUnitReal34: attach, convert, UBASE, UVAL, UFACT, the arithmetic dispatchers, rendering and
 *                       serialization; unitTypeBlocksOp raises the type error wherever a unit value is not accepted.
 ***********************************************/

#include "c47.h"

#if defined(OPTION_UNIT_ALGEBRA)

// ================================================================================================= blob basics

void unitBlobClear(unitBlob_t *blob) {
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    blob->term[i].idx  = UNIT_TERM_EMPTY;
    blob->term[i].exp2 = 0;
    blob->term[i].pfx  = 0;
  }
}

bool_t unitBlobIsEmpty(const unitBlob_t *blob) {
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(blob->term[i].idx != UNIT_TERM_EMPTY) {
      return false;
    }
  }
  return true;
}

static bool_t unitDecomposeTerm(uint8_t *idx, int8_t *exp2) {                    // m2^e onto m^2e: no powered spelling survives into a blob term
  uint8_t power;
  const uint8_t base = unitPowerSplit(*idx, &power);
  if(power == 1) {
    return true;
  }
  const int e = (int)*exp2 * power;
  if(e < -127 || e > 127) {
    return false;
  }
  *idx  = base;
  *exp2 = (int8_t)e;
  return true;
}

static bool_t unitMergeTerm(unitBlob_t *blob, uint8_t idx, int8_t pfx, int8_t exp2Delta);  // the parser and the algebra share the bounded merge

static void unitBlobNormalize(unitBlob_t *blob) {                               // drop zero terms, decompose a powered or compound row, merge a repeated symbol; the order
  unitBlob_t out;                                                                // a value was built in is kept, so 1 N.m stays N.m and UFACT prints the factored unit first
  int m = 0;
  unitBlobClear(&out);
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    const unitTerm_t t = blob->term[i];
    if(t.idx == UNIT_TERM_EMPTY || t.exp2 == 0) {
      continue;
    }
    if(!unitMergeTerm(&out, t.idx, t.pfx, t.exp2)) {                             // off the grid or without room for a second part: the term stays whole and apart
      for(int j = 0; j < UNIT_MAX_TERMS; j++) {
        if(out.term[j].idx == UNIT_TERM_EMPTY) {
          out.term[j] = t;
          break;
        }
      }
    }
  }
  unitBlobClear(blob);
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(out.term[i].idx != UNIT_TERM_EMPTY && out.term[i].exp2 != 0) {            // kg x kg^-1 from a factoring cancels here, not on the display
      blob->term[m++] = out.term[i];
    }
  }
}

static void unitBlobStandardise(unitBlob_t *blob) {                              // normalized, then sorted ascending by idx: the form two expressions are compared in,
  unitBlobNormalize(blob);                                                       // never the form one is stored or printed in
  for(int i = 1; i < UNIT_MAX_TERMS && blob->term[i].idx != UNIT_TERM_EMPTY; i++) {  // insertion sort: n <= 8
    unitTerm_t t = blob->term[i];
    int j = i - 1;
    while(j >= 0 && (blob->term[j].idx > t.idx || (blob->term[j].idx == t.idx && blob->term[j].pfx > t.pfx))) {
      blob->term[j + 1] = blob->term[j];                                         // one row, two prefixes: um before mm, ascending
      j--;
    }
    blob->term[j + 1] = t;
  }
}

bool_t unitBlobsEqual(const unitBlob_t *a, const unitBlob_t *b) {
  unitBlob_t ca = *a, cb = *b;
  unitBlobStandardise(&ca);
  unitBlobStandardise(&cb);
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(ca.term[i].idx != cb.term[i].idx || (ca.term[i].idx != UNIT_TERM_EMPTY && (ca.term[i].exp2 != cb.term[i].exp2 || ca.term[i].pfx != cb.term[i].pfx))) {
      return false;
    }
  }
  return true;
}

static bool_t unitBlobIsTagAngle(const unitBlob_t *blob, angularMode_t *am) {   // exactly one degree, radian or grad to the first power, unprefixed:
  unitBlob_t c = *blob;                                                          // the value is that tagged angle, never a unit value
  unitBlobNormalize(&c);
  return c.term[1].idx == UNIT_TERM_EMPTY && c.term[0].idx != UNIT_TERM_EMPTY && c.term[0].pfx == 0 && c.term[0].exp2 == 2 && unitRowTag(c.term[0].idx, am);
}

void unitMaterialize(calcRegister_t reg, const real34_t *v34, const unitBlob_t *blob) {  // the one place a unit register is written: a pure degree,
  real34_t v = *v34;                                                             // radian or grad lands as the tagged angle it is, the same way a dimensionless
  angularMode_t am;                                                              // result lands as a plain real
  if(unitBlobIsTagAngle(blob, &am)) {
    if(reallocateRegister(reg, dtReal34, 0, am)) {
      real34Copy(&v, REGISTER_REAL34_DATA(reg));
    }
    return;
  }
  if(!reallocateRegister(reg, dtUnitReal34, 0, amNone)) {                        // no RAM, or a reserved variable, which takes a real only: its error is raised
    return;
  }
  real34Copy(&v, REGISTER_REAL34_DATA(reg));
  *REGISTER_UNIT_BLOB(reg) = *blob;
}

// ================================================================================================= dimensions and scale

static void unitBlobDims(const unitBlob_t *blob, int16_t dims4[UNIT_DIM_COUNT]) {  // QUARTER-unit exponents: unit half-dims x term half-exponent
  for(int d = 0; d < UNIT_DIM_COUNT; d++) {
    dims4[d] = 0;
  }
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(blob->term[i].idx != UNIT_TERM_EMPTY) {
      for(int d = 0; d < UNIT_DIM_COUNT; d++) {
        dims4[d] += (int16_t)masterUnits[blob->term[i].idx].dim[d] * blob->term[i].exp2;
      }
    }
  }
}

static bool_t unitDimsAllZero(const int16_t dims4[UNIT_DIM_COUNT]) {
  for(int d = 0; d < UNIT_DIM_COUNT; d++) {
    if(dims4[d] != 0) {
      return false;
    }
  }
  return true;
}

static bool_t unitSameDims(const unitBlob_t *a, const unitBlob_t *b) {
  int16_t da[UNIT_DIM_COUNT], db[UNIT_DIM_COUNT];
  unitBlobDims(a, da);
  unitBlobDims(b, db);
  return memcmp(da, db, sizeof(da)) == 0;
}

bool_t unitValuesConform(calcRegister_t r1, calcRegister_t r2) {                 // two unit values of one dimension: they have an order
  return getRegisterDataType(r1) == dtUnitReal34 && getRegisterDataType(r2) == dtUnitReal34 && unitSameDims(REGISTER_UNIT_BLOB(r1), REGISTER_UNIT_BLOB(r2));
}

static void unitFactorOfTerm(const unitTerm_t *term, real_t *factor) {           // (prefix x toSI x 10^exp10)^(exp2/2). The reciprocal takes 75 digits: 5/9 for degR is
  const masterUnit_t *u = &masterUnits[term->idx];                               // followed by the subtraction of an offset, which cancels leading digits
  real_t base, power;
  if(u->flagsGroup & UF_RECIP) {
    realDivide(const_1, u->toSI, &base, &ctxtReal75);                            // the scale reuses a divide-direction constant
  }
  else {
    realCopy(u->toSI, &base);
  }
  realAdjustExponent(&base, (int32_t)u->exp10 + (int32_t)term->pfx);             // the prefix binds to the symbol, inside the power: km^2 is 10^6 m^2
  if(term->exp2 == 2) {
    realCopy(&base, factor);
    return;
  }
  int32ToReal(term->exp2, &power);
  realMultiply(&power, const_1on2, &power, &ctxtReal39);
  realPower(&base, &power, factor, &ctxtReal39);
}

static void unitBlobToSIFactor(const unitBlob_t *blob, real_t *factor) {         // product over the terms
  real_t f;
  realCopy(const_1, factor);
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(blob->term[i].idx != UNIT_TERM_EMPTY) {
      unitFactorOfTerm(&blob->term[i], &f);
      realMultiply(factor, &f, factor, &ctxtReal75);
    }
  }
}

static uint8_t unitAffineRow(const unitBlob_t *blob) {                            // the row of a single affine term to the power 1, UNIT_TERM_EMPTY for every other blob
  uint8_t row = UNIT_TERM_EMPTY;
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    const unitTerm_t *t = &blob->term[i];
    if(t->idx != UNIT_TERM_EMPTY) {
      if(row != UNIT_TERM_EMPTY || !(masterUnits[t->idx].flagsGroup & UF_AFFINE) || t->exp2 != 2 || t->pfx != 0) {
        return UNIT_TERM_EMPTY;
      }
      row = t->idx;
    }
  }
  return row;
}

static void unitValueToSI(const real_t *v, const unitBlob_t *blob, real_t *out) {  // affine only for the pure single-term case. Both offsets terminate in their own
  const uint8_t affine = unitAffineRow(blob);                                    // unit, so the difference of two levels cancels no digit of the 34 at 75 digits
  if(affine != UNIT_TERM_EMPTY) {
    realAdd(v, unitAffineOffsetOf(affine), out, &ctxtReal75);
    realDivide(out, masterUnits[affine].toSI, out, &ctxtReal75);                 // degF divides by 9/5, degC by 1
    return;
  }
  real_t factor;
  unitBlobToSIFactor(blob, &factor);
  realMultiply(v, &factor, out, &ctxtReal75);
}

static void unitValueFromSI(const real_t *v, const unitBlob_t *blob, real_t *out) {
  const uint8_t affine = unitAffineRow(blob);
  if(affine != UNIT_TERM_EMPTY) {
    realMultiply(v, masterUnits[affine].toSI, out, &ctxtReal75);
    realSubtract(out, unitAffineOffsetOf(affine), out, &ctxtReal75);
    return;
  }
  real_t factor;
  unitBlobToSIFactor(blob, &factor);
  realDivide(v, &factor, out, &ctxtReal75);
}

// ================================================================================================= rendering and serialization

static void unitAppendExponent(char *out, int8_t exp2, bool_t positivize) {      // nothing for ^1; superscripts otherwise, a half as digits, radix mark, 5
  int8_t e = positivize && exp2 < 0 ? (int8_t)-exp2 : exp2;
  if(e == 2) {
    return;
  }
  char *p = out + stringByteLength(out);
  int8_t n = (int8_t)(abs(e) / 2);
  if(e < 0) {
    p = stringCopy(p, STD_SUP_MINUS);
  }
  char sup[3];
  sup[0] = STD_SUP_0[0];
  sup[2] = 0;
  if(n >= 10) {
    sup[1] = (char)(STD_SUP_0[1] + n / 10);
    p = stringCopy(p, sup);
  }
  sup[1] = (char)(STD_SUP_0[1] + n % 10);
  p = stringCopy(p, sup);
  if(e & 1) {
    p = stringCopy(p, RADIX34_MARK_SUPSTRING);                                    // the superscript radix follows the display setting, dot or comma
    stringCopy(p, STD_SUP_5);
  }
}

static const unitPrefix_t *unitPrefixOf(int8_t pfx) {                            // the table entry for a term's decimal exponent, NULL for none
  if(pfx != 0) {
    for(uint8_t i = 0; i < numUnitPrefixes(); i++) {
      if(unitPrefixes[i].exp10 == pfx) {
        return &unitPrefixes[i];
      }
    }
  }
  return NULL;
}

// The prefix menu cells: the six everyday prefixes first, then the unprefixed unit opening page two with the others grouped by reach. The item parameter's slot is 0
// for that cell and the prefix index plus one for the others, so the menu order and the parameter numbering stay independent.
uint8_t unitPrefixMenuCount(void) {
  return (uint8_t)(numUnitPrefixes() + 1);
}

uint8_t unitPrefixSlotOfCell(uint8_t cell) {                                     // the renderer and the key decoder both take the menu order from here
  return cell < unitPrefixMenuCount() ? unitPrefixCells[cell] : 0;
}

const char *unitPrefixLabelOfSlot(uint8_t slot) {
  if(slot == 0 || slot > numUnitPrefixes()) {
    return "1";                                                                  // no prefix: the unit as it is written
  }
  const char *a = unitPrefixes[slot - 1].ascii;
  return (a[0] == 'u' && a[1] == 0) ? STD_mu : a;
}

static bool_t unitSymbolIsCompound(const char *sym) {                            // a row spelled as a quotient or product; the parts of every such row but eV/k_B
                                                                                 // are rows of their own, so eV/k_B is the one a term still takes
  for(const char *g = sym; *g != 0; g += (*g & 0x80) ? 2 : 1) {
    if(*g == '/' || (g[0] == STD_DOT[0] && g[1] == STD_DOT[1])) {
      return true;
    }
  }
  return false;
}

static void unitAppendSymbol(char *out, const unitTerm_t *term, bool_t alone) {  // the prefix glyph, then the row's symbol; a compound symbol raised to a
  const unitPrefix_t *p = unitPrefixOf(term->pfx);                               // power, divided by or joined to another term is printed inside parentheses
  const char *sym = masterUnits[term->idx].symbol;
  const bool_t paren = !alone && unitSymbolIsCompound(sym);
  char *end = out + stringByteLength(out);
  if(paren) {
    end = stringCopy(end, "(");
  }
  if(p != NULL) {
    end = stringCopy(end, p->ascii[0] == 'u' && p->ascii[1] == 0 ? STD_mu : p->ascii);  // micro is the one prefix with a glyph of its own
  }
  end = stringCopy(end, sym);
  if(paren) {
    stringCopy(end, ")");
  }
}

// The number of a unit value beside its unit: real34ToDisplayString shrinks the FIX digits to zero and then stops, so a 20-digit integer part plus the unit's
// width still runs off the screen (2.7E19 in FIX 4 with mm attached). When the rendering is wider than maxWidth the number gives way to SCI, the rule a
// FIX display follows when the number does not fit, and the unit stays on the screen. The plain X line is untouched.
void unitRealToDisplayString(const real34_t *real34, uint32_t tag, char *out, const font_t *font, int16_t maxWidth, int16_t digits, bool_t limitExponent, bool_t frontSpace, int limitIrfrac) {
  real34ToDisplayString(real34, tag, out, font, maxWidth, digits, limitExponent, frontSpace, (irfracOption_t)limitIrfrac);
  if(stringWidth(out, font, true, true) > maxWidth && displayFormat != DF_SCI && displayFormat != DF_ENG) {
    const uint8_t savedFormat = displayFormat;
    displayFormat = DF_SCI;
    real34ToDisplayString(real34, tag, out, font, maxWidth, digits, limitExponent, frontSpace, (irfracOption_t)limitIrfrac);
    displayFormat = savedFormat;
  }
}

void unitToDisplayString(const unitBlob_t *blob, char *out) {                    // positive terms dot-joined, one slash, negatives positivized
  unitBlob_t c = *blob;
  unitBlobNormalize(&c);
  out[0] = 0;
  bool_t haveNegative = false, first = true;
  int terms = 0;
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    terms += c.term[i].idx != UNIT_TERM_EMPTY;
  }
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(c.term[i].idx != UNIT_TERM_EMPTY && c.term[i].exp2 > 0) {
      if(!first) {
        stringCopy(out + stringByteLength(out), STD_DOT);
      }
      unitAppendSymbol(out, &c.term[i], terms == 1 && c.term[i].exp2 == 2);
      unitAppendExponent(out, c.term[i].exp2, false);
      first = false;
    }
    haveNegative = haveNegative || (c.term[i].idx != UNIT_TERM_EMPTY && c.term[i].exp2 < 0);
  }
  if(haveNegative) {
    if(first) {
      stringCopy(out + stringByteLength(out), STD_SUP_1);                        // pure negative expression: ¹/s; raised so 1.234 ¹/mm cannot read as 1.2341 /mm
    }
    stringCopy(out + stringByteLength(out), "/");
    first = true;
    for(int i = 0; i < UNIT_MAX_TERMS; i++) {
      if(c.term[i].idx != UNIT_TERM_EMPTY && c.term[i].exp2 < 0) {
        if(!first) {
          stringCopy(out + stringByteLength(out), STD_DOT);
        }
        unitAppendSymbol(out, &c.term[i], false);
        unitAppendExponent(out, c.term[i].exp2, true);
        first = false;
      }
    }
  }
}

typedef struct {
  const char *glyph;                                                             ///< the 2-byte C47 glyph as it appears in unit symbols
  const char *ascii;                                                             ///< its serialization spelling
} glyphAscii_t;

// clang-format off
TO_QSPI static const glyphAscii_t glyphAscii[] = {                               // unitsCheck.py mirrors this mapping and asserts full coverage
  { STD_DEGREE,          "deg" },
  { STD_DOT,             ""    },                                                // the dot vanishes: N.m -> Nm
  { STD_SPACE_3_PER_EM,  ""    },
  { STD_mu,              "u"   },
  { STD_OMEGA,           "ohm" },
  { STD_litre,           "L"   },
  { STD_US,              "US"  },                                                // the marks and the subscripts spell as the glyph is drawn: hp_E is hpE, gal^US is galUS
  { STD_UK,              "UK"  },
  { STD_SUB_B,           "B"   },
  { STD_SUB_E,           "E"   },
  { STD_SUB_M,           "M"   },
  { STD_SUB_S,           "s"   },
  { STD_SUB_0,           "0"   },
  { STD_a_GRAVE,         "a"   },
  { STD_a_BREVE,         "a"   },
  { STD_e_MACRON,        "e"   },
  { STD_i_BREVE,         "i"   },
  { STD_i_MACRON,        "i"   },
  { STD_u_GRAVE,         "u"   },
  { STD_u_BREVE,         "u"   },
  { STD_A_RING,          "angstrom" },                                            // Å alone would collide with the ampere
};
// clang-format on

static const char *unitGlyphAscii(const char *glyph) {                          // the serialization spelling of a two-byte glyph; NULL for one no unit name uses
  for(unsigned g = 0; g < sizeof(glyphAscii) / sizeof(glyphAscii[0]); g++) {
    if(glyph[0] == glyphAscii[g].glyph[0] && glyph[1] == glyphAscii[g].glyph[1]) {
      return glyphAscii[g].ascii;
    }
  }
  return NULL;
}

static void unitDeriveAsciiSep(uint8_t idx, char *out, char slash) {              // name from the display symbol; 'p' (per) gives the serialization name, '/' the printed symbol
  const char *s = masterUnits[idx].symbol;
  char *p = out;
  while(*s) {
    uint8_t b0 = (uint8_t)s[0];
    if(b0 < 0x80) {                                                              // ASCII passes through, spaces vanish: tr oz is troz
      if(*s == '/') {
        *p++ = slash;
      }
      else if(*s != ' ') {
        *p++ = *s;
      }
      s++;
      continue;
    }
    uint8_t b1 = (uint8_t)s[1];                                                  // two-byte C47 glyphs used in unit symbols
    if(b0 == (uint8_t)STD_SUP_0[0] && b1 >= (uint8_t)STD_SUP_0[1] && b1 <= (uint8_t)STD_SUP_9[1]) {
      *p++ = (char)('0' + (b1 - (uint8_t)STD_SUP_0[1]));
    }
    else {
      const char *ascii = unitGlyphAscii(s);
      p = stringCopy(p, ascii != NULL ? ascii : "_");                            // unmapped glyph: unitsCheck.py asserts this never happens
    }
    s += 2;
  }
  *p = 0;
}

static void unitDeriveAscii(uint8_t idx, char *out) {                            // the serialization name: N.m is Nm, m/s is mps
  unitDeriveAsciiSep(idx, out, 'p');
}

static char *unitAppendAsciiTerm(char *p, const unitTerm_t *term) {              // prefix, name and, when not ^1, the positivized exponent
  const unitPrefix_t *pre = unitPrefixOf(term->pfx);
  if(pre != NULL) {
    p = stringCopy(p, pre->ascii);
  }
  unitDeriveAscii(term->idx, p);
  p += stringByteLength(p);
  int e = abs((int)term->exp2);
  if(e != 2) {
    sprintf(p, (e & 1) == 0 ? "^%d" : "^%d.5", e / 2);
    p += stringByteLength(p);
  }
  return p;
}

void unitToAsciiString(const unitBlob_t *blob, char *out) {                      // name[^exp] ('*' ...)* ('/' ...)* over derived names
  unitBlob_t c = *blob;
  unitBlobNormalize(&c);
  char *p = out;
  *p = 0;
  bool_t any = false;
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {                                      // positive terms joined by *
    if(c.term[i].idx != UNIT_TERM_EMPTY && c.term[i].exp2 > 0) {
      if(any) {
        *p++ = '*';
      }
      p = unitAppendAsciiTerm(p, &c.term[i]);
      any = true;
    }
  }
  if(!any) {
    p = stringCopy(p, "1");                                                      // pure negative expression: 1/s
  }
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {                                      // each negative term behind its own slash
    if(c.term[i].idx != UNIT_TERM_EMPTY && c.term[i].exp2 < 0) {
      *p++ = '/';
      p = unitAppendAsciiTerm(p, &c.term[i]);
    }
  }
  *p = 0;
}

static bool_t unitLookupName(const char *name, uint8_t *idx, int8_t *pfx) {      // a row of the table, else an SI prefix on a prefixable row
  char candidate[16];
  for(uint8_t i = 0; i < numMasterUnits(); i++) {                                // a spelled-out row always wins: mm is the millimetre row, never milli on m
    unitDeriveAscii(i, candidate);
    if(strcmp(candidate, name) == 0) {
      *idx = i;
      *pfx = 0;
      return true;
    }
  }
  for(int len = 2; len >= 1; len--) {                                            // longest prefix first: dam is deka on m, not deci on am
    for(uint8_t p = 0; p < numUnitPrefixes(); p++) {
      const char *a = unitPrefixes[p].ascii;
      if((int)stringByteLength(a) != len || strncmp(name, a, (size_t)len) != 0) {
        continue;
      }
      for(uint8_t i = 0; i < numMasterUnits(); i++) {
        if(!unitIsPrefixable(i)) {
          continue;
        }
        unitDeriveAscii(i, candidate);
        if(strcmp(candidate, name + len) == 0) {
          *idx = i;
          *pfx = unitPrefixes[p].exp10;
          return true;
        }
      }
    }
  }
  return false;
}

#define UNIT_PAREN_DEPTH 3                                                       // (a/(b*c))^2 is the deepest unit expression accepted; the frames are small, the DM42 stack is not

static bool_t unitParseExponent(const char **sp, const char *end, int *e2) {     // ^[-]n[.5] in half-units, +2 when the term has none
  const char *s = *sp;
  int whole = 0;
  bool_t neg = false, half = false;
  *e2 = 2;
  if(s >= end || *s != '^') {
    return true;
  }
  s++;
  if(s < end && *s == '-') {
    neg = true;
    s++;
  }
  while(s < end && *s >= '0' && *s <= '9') {
    whole = whole * 10 + (*s++ - '0');
    if(whole > 64) {
      return false;
    }
  }
  if(end - s >= 2 && s[0] == '.' && s[1] == '5') {
    half = true;
    s += 2;
  }
  *e2 = whole * 2 + (half ? 1 : 0);
  if(neg) {
    *e2 = -*e2;
  }
  if(*e2 == 0 || *e2 < -127 || *e2 > 127) {
    return false;
  }
  *sp = s;
  return true;
}

static bool_t unitParseAsciiRange(const char *s, const char *end, unitBlob_t *blob, int depth) {
  unitBlobClear(blob);
  int termCount = 0;
  int8_t sign = 2;                                                               // half-units per power: positives first
  if(end - s >= 2 && s[0] == '1' && s[1] == '/') {
    s += 1;                                                                      // pure negative form: 1/s
  }
  while(s < end) {
    if(*s == '*') {                                                              // left to right, as the HP-48 takes it: m/s*kg is m*kg/s;
      sign = 2;                                                                  // the serializer gives every denominator its own slash
      s++;
    }
    else if(*s == '/') {
      sign = -2;
      s++;
    }
    if(s < end && *s == '(') {                                                   // a group: the operator before it applies to every term inside, so /(ft^2*h) divides by both
      unitBlob_t group;
      const char *open = ++s;
      int nest = 1, e2;
      while(s < end && nest > 0) {
        if(*s == '(') {
          nest++;
        }
        else if(*s == ')' && --nest == 0) {
          break;
        }
        s++;
      }
      if(nest != 0 || s >= end || depth >= UNIT_PAREN_DEPTH) {
        return false;                                                            // unbalanced, or nested deeper than the reader goes
      }
      if(!unitParseAsciiRange(open, s, &group, depth + 1)) {
        return false;
      }
      s++;                                                                       // past the ')'
      if(!unitParseExponent(&s, end, &e2)) {
        return false;
      }
      for(int i = 0; i < UNIT_MAX_TERMS; i++) {
        if(group.term[i].idx == UNIT_TERM_EMPTY) {
          continue;
        }
        const int scaled = (int)group.term[i].exp2 * e2;
        if((scaled % 2) != 0 || scaled == 0 || scaled / 2 < -127 || scaled / 2 > 127) {
          return false;                                                          // (m^0.5)^0.5 is off the half-unit grid
        }
        if(!unitMergeTerm(blob, group.term[i].idx, group.term[i].pfx, (int8_t)(sign < 0 ? -scaled / 2 : scaled / 2))) {
          return false;
        }
      }
      termCount++;
      continue;
    }
    char name[16];
    int n = 0;
    while(s < end && *s != '*' && *s != '/' && *s != '^' && *s != '(' && *s != ')' && n < 15) {
      name[n++] = *s++;
    }
    name[n] = 0;
    if(n == 0) {
      return false;
    }
    uint8_t idx;
    int8_t  pfx;
    int     e2;
    if(!unitLookupName(name, &idx, &pfx) || !unitParseExponent(&s, end, &e2)) {
      return false;
    }
    if(!unitMergeTerm(blob, idx, pfx, (int8_t)(sign < 0 ? -e2 : e2))) {           // merges a repeated name; false on a ninth unit or an off-grid exponent
      return false;
    }
    termCount++;
  }
  unitBlobNormalize(blob);
  return termCount > 0;
}

static bool_t unitParseAsciiWholeRow(const char *in, unitBlob_t *blob) {         // a symbol that shows its own slash names one row and is never a division: eV/k_B is
  char candidate[16];                                                            // eVpkB serialized, but eV/kB is what the table prints and what a user types
  for(uint8_t i = 0; i < numMasterUnits(); i++) {
    unitDeriveAsciiSep(i, candidate, '/');
    if(strcmp(candidate, in) == 0) {
      unitBlobClear(blob);
      if(!unitMergeTerm(blob, i, 0, 2)) {
        return false;
      }
      unitBlobNormalize(blob);                                                // the same shape the term path leaves, a powered spelling decomposed
      return true;
    }
  }
  return false;
}

bool_t unitParseAscii(const char *in, unitBlob_t *blob) {                        // inverse of unitToAsciiString; false on any unknown name or grid violation
  return unitParseAsciiRange(in, in + stringByteLength(in), blob, 0) || unitParseAsciiWholeRow(in, blob);
}

// ================================================================================================= the algebra

static void   unitError     (const char *info);                                  // defined with the items below
static void   unitWriteX    (const real_t *v, const unitBlob_t *blobIn);
static void   unitWriteXAs  (const real_t *v, const unitBlob_t *from, const unitBlob_t *to);  // the quantity v from, written in to
static void   unitWriteXCombined(const real_t *v, const unitBlob_t *blob);       // an arithmetic result, combined onto its named unit under UCOMB

static bool_t unitTaggedAngle(calcRegister_t reg, real_t *v, unitBlob_t *blob) {  // a tagged angle is the unit angle its tag names: deg, rad, grad;
  if(getRegisterDataType(reg) != dtReal34) {                                     // MUL-pi as its radian measure, D.MS as its degrees. false: not one
    return false;
  }
  angularMode_t am = getRegisterAngularMode(reg);
  if(am == amNone) {
    return false;
  }
  real34ToReal(REGISTER_REAL34_DATA(reg), v);
  if(am == amMultPi) {
    convertAngleFromTo(v, amMultPi, amRadian, &ctxtReal39);
  }
  unitBlobClear(blob);
  blob->term[0].idx  = unitRowOfAngleTag(am);
  blob->term[0].exp2 = 2;
  return true;
}

bool_t unitRowIsAngle(uint8_t idx) {                                             // a pure angle row to the first power: deg, rad, grad, arcmin, arcs; not sr
  for(int d = 0; d < UNIT_DIM_COUNT - 1; d++) {
    if(masterUnits[idx].dim[d] != 0) {
      return false;
    }
  }
  return masterUnits[idx].dim[UNIT_DIM_COUNT - 1] == 2;
}

static bool_t unitReadUnited(calcRegister_t reg, real_t *v, unitBlob_t *blob) {  // a unit value, or a tagged angle as the unit angle it is; false for anything else
  if(getRegisterDataType(reg) == dtUnitReal34) {
    real34ToReal(REGISTER_REAL34_DATA(reg), v);
    *blob = *REGISTER_UNIT_BLOB(reg);
    return true;
  }
  return unitTaggedAngle(reg, v, blob);
}

static bool_t unitGetOperand(calcRegister_t reg, real_t *v, unitBlob_t *blob) {  // false = refused with the type error
  if(unitReadUnited(reg, v, blob)) {
    return true;
  }
  if(getRegisterDataType(reg) == dtReal34 || getRegisterDataType(reg) == dtLongInteger) {
    unitBlobClear(blob);
    return getRegisterAsReal(reg, v);
  }
  unitError("the operation on a unit value takes reals, long integers or unit values");
  return false;
}

static bool_t unitMergeBlob(unitBlob_t *into, const unitBlob_t *from, int sign) {  // false when 8 distinct units cannot contain the product
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(from->term[i].idx != UNIT_TERM_EMPTY) {
      if(!unitMergeTerm(into, from->term[i].idx, from->term[i].pfx, (int8_t)(sign * from->term[i].exp2))) {
        return false;
      }
    }
  }
  return true;
}

static bool_t unitBaseFormOf(const unitBlob_t *blob, unitBlob_t *base) {         // the SI-base expression of the blob's dimensions
  int16_t dims4[UNIT_DIM_COUNT];
  unitBlobDims(blob, dims4);
  unitBlobClear(base);
  int n = 0;
  for(int d = 0; d < UNIT_DIM_COUNT; d++) {
    if(dims4[d] != 0) {
      if((dims4[d] & 1) != 0 || dims4[d] / 2 < -127 || dims4[d] / 2 > 127 || n >= UNIT_MAX_TERMS) {
        return false;
      }
      base->term[n].idx  = unitBaseOfDim[d];
      base->term[n].exp2 = (int8_t)(dims4[d] / 2);
      base->term[n].pfx  = 0;                                                    // the SI base form takes no prefix
      n++;
    }
  }
  return true;
}

bool_t unitDyadicCore(uint8_t op, bool_t resultUnitsFromX) {                     // Y op X into the X register; true = the operands involved a unit value
  const bool_t xU = getRegisterDataType(REGISTER_X) == dtUnitReal34;
  const bool_t yU = getRegisterDataType(REGISTER_Y) == dtUnitReal34;
  if(!xU && !yU) {
    return false;
  }
  if(op == UNIT_DYA_ADD) {                                                       // a string takes a unit value as it takes a number: the on-screen text
    if(getRegisterDataType(REGISTER_Y) == dtString) {
      addStriUnit();
      return true;
    }
    if(getRegisterDataType(REGISTER_X) == dtString) {
      addRegYStri();
      return true;
    }
  }
  real_t x, y, r;
  unitBlob_t bx, by;
  if(!unitGetOperand(REGISTER_Y, &y, &by) || !unitGetOperand(REGISTER_X, &x, &bx)) {
    return true;
  }
  switch(op) {
    case UNIT_DYA_ADD:
    case UNIT_DYA_SUB: {
      if(unitBlobIsEmpty(&bx) || unitBlobIsEmpty(&by)) {                         // a bare number adopts the other side's unit:
        if(unitBlobIsEmpty(&by)) {                                              // 80 degC + 15 is 95 degC, 25 km + 5 is 30 km; a tagged angle is not bare
          by = bx;
        }
        else {
          bx = by;
        }
      }
      if(!unitSameDims(&bx, &by)) {
        unitError("inconsistent units");
        return true;
      }
      // the same unit on both sides takes no scaling: a repeating factor (5/9 for degF) would leave the round trip an ulp off, 31 degF - 31 degF gave -1E-37
      const bool_t same = unitBlobsEqual(&bx, &by);
      const bool_t affine = resultUnitsFromX && !same && (unitAffineRow(&bx) != UNIT_TERM_EMPTY || unitAffineRow(&by) != UNIT_TERM_EMPTY);
      if(!same) {
        real_t fx, fy;
        const bool_t scaleY = resultUnitsFromX && !affine;                       // the interactive + and - take X's units, the HP-48 rule (4 ft - 39 in is 9 in);
        real_t *scaled = scaleY ? &y : &x;                                       // STO+/RCL+ keep the accumulator's, in Y, and so does a temperature's interval sum
        unitBlobToSIFactor(&bx, &fx);
        unitBlobToSIFactor(&by, &fy);
        realMultiply(scaled, scaleY ? &fy : &fx, scaled, &ctxtReal39);
        realDivide(scaled, scaleY ? &fx : &fy, scaled, &ctxtReal39);
      }
      if(op == UNIT_DYA_SUB) {
        realChangeSign(&x);
      }
      realAdd(&y, &x, &r, &ctxtReal75);
      if(affine) {                                                               // the temperature rule (the 48GX and Plus42 line): the interval sum forms in Y's unit
        unitValueToSI(&r, &by, &r);                                              // and the RESULT converts to X's unit as a temperature: 80 degC + 15 K is 368.15 K,
        unitValueFromSI(&r, &bx, &r);                                            // 80 K + 15 degC is -178.15 degC, and 0 degC + 0 degC stays an interval, 0 degC
      }
      unitWriteXCombined(&r, resultUnitsFromX ? &bx : &by);
      break;
    }
    case UNIT_DYA_MUL:
    case UNIT_DYA_DIV: {
      if(op == UNIT_DYA_MUL) {
        realMultiply(&y, &x, &r, &ctxtReal75);
      }
      else if(realIsZero(&x) && !getSystemFlag(FLAG_SPCRES)) {                   // the real path's refusals: 0/0 and n/0 are domain errors unless SPCRES
        displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          moreInfoOnError("Unit algebra:", realIsZero(&y) ? "cannot divide 0 by 0" : "cannot divide a unit value by 0", NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        return true;
      }
      else {
        realDivide(&y, &x, &r, &ctxtReal75);                                     // under SPCRES a zero divisor gives NaN or the signed infinity, as divRealReal answers
      }
      unitBlob_t merged = by;
      if(!unitMergeBlob(&merged, &bx, op == UNIT_DYA_MUL ? +1 : -1)) {           // overflow: renormalize both sides to SI base and retry
        real_t fy2, fx2;
        unitBlob_t baseY, baseX;
        if(!unitBaseFormOf(&by, &baseY) || !unitBaseFormOf(&bx, &baseX)) {
          unitError("the unit expression has no room for the result");
          return true;
        }
        unitBlobToSIFactor(&by, &fy2);
        unitBlobToSIFactor(&bx, &fx2);
        realMultiply(&r, &fy2, &r, &ctxtReal39);                                 // both operands land on SI scales
        if(op == UNIT_DYA_MUL) {
          realMultiply(&r, &fx2, &r, &ctxtReal39);
        }
        else {
          realDivide(&r, &fx2, &r, &ctxtReal39);
        }
        merged = baseY;
        if(!unitMergeBlob(&merged, &baseX, op == UNIT_DYA_MUL ? +1 : -1)) {
          unitError("the unit expression has no room for the result");
          return true;
        }
      }
      unitWriteXCombined(&r, &merged);
      break;
    }
    default: {
      unitError("the operation does not accept unit values; UVAL strips the unit");
      return true;
    }
  }
  return true;
}

bool_t unitDispatchDyadic(uint8_t op) {                                          // the keyboard + - x /: HP-48 result-unit rule
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34 && getRegisterDataType(REGISTER_Y) != dtUnitReal34) {
    return false;
  }
  unitDyadicCore(op, true);
  adjustResult(REGISTER_X, true, false, REGISTER_X, REGISTER_Y, -1);            // the result rounds, a refusal undoes: what the matrix functions do
  return true;
}

bool_t unitDyadicCoreFor(void (* const op[NUMBER_OF_DATA_TYPES_FOR_CALCULATIONS][NUMBER_OF_DATA_TYPES_FOR_CALCULATIONS])(void)) {
  if(op == addition) {                                                          // the STO+/RCL+ family names its matrix; Y contains the accumulator,
    return unitDyadicCore(UNIT_DYA_ADD, false);                                 // which keeps its own units
  }
  if(op == subtraction) {
    return unitDyadicCore(UNIT_DYA_SUB, false);
  }
  if(op == multiplication) {
    return unitDyadicCore(UNIT_DYA_MUL, false);
  }
  if(op == division) {
    return unitDyadicCore(UNIT_DYA_DIV, false);
  }
  return unitTypeBlocksOp(REGISTER_X, REGISTER_Y);                               // an unknown matrix with a unit operand blocks
}

// The exponent grid arithmetic every power-like operation shares: multiply each term's half-unit exponent by num/den. The prefix rides with the symbol, so it is
// copied unchanged: (um)^2 is (10^-6 m)^2, which the factor already accounts for. false = the result leaves the grid.
static bool_t unitScaleExponents(const unitBlob_t *in, int num, int den, unitBlob_t *out) {
  unitBlobClear(out);
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(in->term[i].idx != UNIT_TERM_EMPTY) {
      const int e = (int)in->term[i].exp2 * num;
      if(e % den != 0) {
        return false;
      }
      const int r = e / den;
      if(r < -127 || r > 127) {                                                  // -128 is off the grid the parser accepts: it would not survive a state file
        return false;
      }
      out->term[i].idx  = in->term[i].idx;
      out->term[i].exp2 = (int8_t)r;
      out->term[i].pfx  = in->term[i].pfx;
    }
  }
  return true;
}

static void unitPowerCore(void) {                                                // Y^X: Y a unit value, X a plain integer or half integer
  real_t x, y, r, n2r;
  unitBlob_t bx, by;
  if(getRegisterDataType(REGISTER_X) == dtUnitReal34 || (getRegisterDataType(REGISTER_X) == dtReal34 && getRegisterAngularMode(REGISTER_X) != amNone)) {
    unitError("an exponent takes no unit; UVAL strips the unit");
    return;
  }
  if(!unitGetOperand(REGISTER_X, &x, &bx) || !unitGetOperand(REGISTER_Y, &y, &by)) {
    return;
  }
  if(!saveLastX()) {
    return;
  }
  real_t two;
  int32ToReal(2, &two);
  realMultiply(&x, &two, &n2r, &ctxtReal39);                                     // the exponent on the half grid
  int32_t n2 = realToInt32C47(&n2r, NULL);
  real_t back;
  int32ToReal(n2, &back);
  if(realCompareEqual(&n2r, &back) == false) {
    unitError("a unit value takes integer or half-integer powers only");
    return;
  }
  if(n2 < -255 || n2 > 255) {                                                    // any larger power leaves the grid for every nonzero term
    unitError("the power leaves the half-exponent grid");
    return;
  }
  if((n2 & 1) != 0 && realIsNegative(&y) && !realIsZero(&y)) {                    // a half-integer power of a negative value has no real result
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
    return;
  }
  unitBlob_t scaled;
  if(!unitScaleExponents(&by, n2, 2, &scaled)) {
    unitError("the power leaves the half-exponent grid");
    return;
  }
  realPower(&y, &x, &r, &ctxtReal39);
  unitWriteXCombined(&r, &scaled);
}

bool_t unitDispatchPower(void) {
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34 && getRegisterDataType(REGISTER_Y) != dtUnitReal34) {
    return false;
  }
  unitPowerCore();
  adjustResult(REGISTER_X, true, false, REGISTER_X, REGISTER_Y, -1);
  return true;
}

static void unitSqrtCore(void) {
  real_t x, r;
  unitBlob_t bx, halved;
  if(!unitGetOperand(REGISTER_X, &x, &bx)) {
    return;
  }
  if(realIsNegative(&x) && !realIsZero(&x)) {                                    // unit values are real-only: no complex square root
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
    return;
  }
  if(!saveLastX()) {
    return;
  }
  if(!unitScaleExponents(&bx, 1, 2, &halved)) {
    unitError("the square root leaves the half-exponent grid");
    return;
  }
  realSquareRoot(&x, &r, &ctxtReal39);
  unitWriteXCombined(&r, &halved);
}

bool_t unitDispatchSqrt(void) {
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34) {
    return false;
  }
  unitSqrtCore();
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
  return true;
}

uint8_t unitPeelXthRoot(unitBlob_t *scaled, unitBlob_t *operand) {                // Y^(1/X): Y takes the unit, X is the plain root order
  if(getRegisterDataType(REGISTER_X) == dtUnitReal34) {
    unitError("a root order takes no unit; UVAL strips the unit");
    return UNIT_POW_REFUSED;
  }
  if(getRegisterDataType(REGISTER_Y) != dtUnitReal34) {
    return UNIT_POW_NONE;
  }
  real_t n, back;
  if(!getRegisterAsReal(REGISTER_X, &n)) {
    return UNIT_POW_REFUSED;
  }
  const int32_t order = realToInt32C47(&n, NULL);
  int32ToReal(order, &back);
  if(!realCompareEqual(&n, &back) || order == 0) {
    unitError("a unit value takes integer root orders only");
    return UNIT_POW_REFUSED;
  }
  real_t y;
  real34ToReal(REGISTER_REAL34_DATA(REGISTER_Y), &y);
  if((order & 1) == 0 && realIsNegative(&y) && !realIsZero(&y)) {
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);   // unit values are real-only, as the square root refuses
    return UNIT_POW_REFUSED;
  }
  *operand = *REGISTER_UNIT_BLOB(REGISTER_Y);
  if(!unitScaleExponents(operand, 1, order, scaled)) {
    unitError("the root leaves the half-exponent grid");
    return UNIT_POW_REFUSED;
  }
  unitStripToReal(REGISTER_Y, operand);
  return UNIT_POW_PEELED;
}

void unitRewrapPeeled(calcRegister_t reg, const unitBlob_t *scaled, const unitBlob_t *operand) {
  if(lastErrorCode == ERROR_NONE) {                                              // the value path may have refused after the peel: an error leaves the
    unitRewrap(reg, scaled);                                                     // operand as it was rather than relabelling it with the scaled unit
  }
  else {
    unitRewrap(reg, operand);
  }
}

bool_t unitStripToReal(calcRegister_t reg, unitBlob_t *saved) {                  // the round family: peel, operate, rewrap
  if(getRegisterDataType(reg) != dtUnitReal34) {
    return false;
  }
  real34_t v34;
  *saved = *REGISTER_UNIT_BLOB(reg);
  real34Copy(REGISTER_REAL34_DATA(reg), &v34);
  reallocateRegister(reg, dtReal34, 0, amNone);
  real34Copy(&v34, REGISTER_REAL34_DATA(reg));
  return true;
}

bool_t unitToSIReal(calcRegister_t reg) {                                       // the number in coherent SI base units, kg as the base: 5 km is 5000, 20 degC is 293.15
  if(getRegisterDataType(reg) != dtUnitReal34) {
    return false;
  }
  real_t v, si;
  unitBlob_t blob = *REGISTER_UNIT_BLOB(reg);
  real34ToReal(REGISTER_REAL34_DATA(reg), &v);
  unitValueToSI(&v, &blob, &si);
  convertRealToResultRegister(&si, reg, amNone);
  return true;
}

void unitRewrap(calcRegister_t reg, const unitBlob_t *blob) {
  if(getRegisterDataType(reg) != dtReal34) {                                     // the operation changed the type: leave its result alone
    return;
  }
  real34_t v34;
  real34Copy(REGISTER_REAL34_DATA(reg), &v34);
  unitMaterialize(reg, &v34, blob);
}

bool_t unitValueAsRadians(calcRegister_t reg, real_t *rad) {                     // a pure angle value (deg, rad, grad, arcmin, ...) as its radian measure,
  if(getRegisterDataType(reg) != dtUnitReal34) {                                 // so the trigonometric functions take 30 deg as the HP-48 does
    return false;
  }
  unitBlob_t c = *REGISTER_UNIT_BLOB(reg);
  int16_t dims4[UNIT_DIM_COUNT];
  unitBlobDims(&c, dims4);
  for(int d = 0; d < UNIT_DIM_COUNT - 1; d++) {
    if(dims4[d] != 0) {
      return false;
    }
  }
  if(dims4[UNIT_DIM_COUNT - 1] != 4) {                                           // quarter-unit exponents: the radian to the first power
    return false;
  }
  real_t v;
  real34ToReal(REGISTER_REAL34_DATA(reg), &v);
  unitValueToSI(&v, &c, rad);
  return true;
}

bool_t unitAngleToTag(calcRegister_t reg, angularMode_t am, real_t *out) {     // a pure angle unit value (arcmin, arcs, mrad, ...) as the number the tag
  real_t rad;                                                                    // names, through the SI radian; a degree, radian or grad is never a unit value
  if(!unitValueAsRadians(reg, &rad)) {
    return false;
  }
  unitBlob_t target;
  unitBlobClear(&target);
  target.term[0].idx  = unitRowOfAngleTag(am);
  target.term[0].exp2 = 2;
  unitValueFromSI(&rad, &target, out);
  if(am == amMultPi) {
    convertAngleFromTo(out, amRadian, amMultPi, &ctxtReal39);
  }
  return true;
}

bool_t unitMonadicPowerOp(int num, int den, void (*op)(void)) {                  // the value operates and every exponent scales by num/den: x^2, x^3, 1/x and the cube
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34) {                          // root; 1/1 for IP FP SIGN CEIL FLOOR and |x|, which keep the unit expression.
    return false;                                                                // false = X has no unit and the caller runs its normal path
  }
  unitBlob_t operand, scaled;
  if(!unitScaleExponents(REGISTER_UNIT_BLOB(REGISTER_X), num, den, &scaled)) {
    unitError("the result leaves the half-exponent grid");
    return true;
  }
  if(!saveLastX()) {                                                             // LASTx keeps the united value; the strip happens after
    return true;
  }
  unitStripToReal(REGISTER_X, &operand);
  op();
  unitRewrapPeeled(REGISTER_X, &scaled, &operand);                               // a result of another type (SIGN's long integer) stays plain
  adjustResult(REGISTER_X, false, true, REGISTER_X, -1, -1);
  return true;
}

uint8_t unitCompareSI(calcRegister_t r1, calcRegister_t r2, real_t *v1, real_t *v2) {  // comparisons: both values as SI absolutes, affine for pure
  const bool_t u1 = getRegisterDataType(r1) == dtUnitReal34;                     // temperatures, so 12 degC > 52 degF compares 285.15 K to 284.26 K, as the
  const bool_t u2 = getRegisterDataType(r2) == dtUnitReal34;                     // HP-48 does
  if(!u1 && !u2) {
    return UNIT_CMP_NONE;
  }
  real_t a, b;
  unitBlob_t ba, bb;
  const bool_t t1 = !u1 && unitTaggedAngle(r1, &a, &ba);                         // a tagged angle compares as the unit angle its tag names
  const bool_t t2 = !u2 && unitTaggedAngle(r2, &b, &bb);
  if((!u1 && !t1) || (!u2 && !t2)) {                                             // one bare side: there is no scale to compare on
    return UNIT_CMP_REFUSED;
  }
  if(u1) {
    real34ToReal(REGISTER_REAL34_DATA(r1), &a);
    ba = *REGISTER_UNIT_BLOB(r1);
  }
  if(u2) {
    real34ToReal(REGISTER_REAL34_DATA(r2), &b);
    bb = *REGISTER_UNIT_BLOB(r2);
  }
  if(!unitSameDims(&ba, &bb)) {
    return UNIT_CMP_REFUSED;
  }
  unitValueToSI(&a, &ba, v1);
  unitValueToSI(&b, &bb, v2);
  return UNIT_CMP_OK;
}

uint8_t unitCompareOrder(calcRegister_t r1, calcRegister_t r2, real_t *v1, real_t *v2) {  // unitCompareSI for the comparisons: one unit on both sides compares its numbers,
  const uint8_t uc = unitCompareSI(r1, r2, v1, v2);                              // two units compare their SI values at the 34 digits a conversion answers, so
  if(uc == UNIT_CMP_OK) {                                                        // 3 chi and 1 m are equal although 1/3 repeats
    if(getRegisterDataType(r1) == dtUnitReal34 && getRegisterDataType(r2) == dtUnitReal34 && unitBlobsEqual(REGISTER_UNIT_BLOB(r1), REGISTER_UNIT_BLOB(r2))) {
      real34ToReal(REGISTER_REAL34_DATA(r1), v1);
      real34ToReal(REGISTER_REAL34_DATA(r2), v2);
    }
    else {
      realPlus(v1, v1, &ctxtReal34);
      realPlus(v2, v2, &ctxtReal34);
    }
  }
  return uc;
}

bool_t unitValueAsAngle(calcRegister_t reg, real_t *val, angularMode_t *am) {     // a pure angle value for SIN COS TAN: a row that divides by its toSI (arcmin, arcs) as its
  if(getRegisterDataType(reg) != dtUnitReal34) {                                 // degrees, so 5400 arcmin is the exact right angle; a radian measure as its radians
    return false;
  }
  *am = (masterUnits[REGISTER_UNIT_BLOB(reg)->term[0].idx].flagsGroup & UF_RECIP) ? amDegree : amRadian;
  if(!unitAngleToTag(reg, *am, val)) {
    return false;
  }
  if(*am == amDegree) {
    realPlus(val, val, &ctxtReal34);
  }
  return true;
}

// ================================================================================================= the type gate

bool_t unitTypeBlocksOp(calcRegister_t r1, calcRegister_t r2) {
  if(getRegisterDataType(r1) != dtUnitReal34 && getRegisterDataType(r2) != dtUnitReal34) {
    return false;
  }
  displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    moreInfoOnError("In function unitTypeBlocksOp:", "the operation does not accept unit values;", "UVAL strips the unit", NULL);
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  return true;
}

void unitOpAssignName(uint16_t param, char *out) {                               // the assignment's name for a captured UNITS cell: exactly the label the
  const uint8_t op  = (uint8_t)(param >> 8);                                     // cell renders, so an assigned key is labelled like the menu it came from
  const uint8_t idx = (uint8_t)(param & 0xff);
  out[0] = 0;
  if(op > UNIT_OP_DIVIDE || idx >= numMasterUnits()) {                           // an encode naming no operation or no table row is nothing, not a read past either
    return;
  }
  if(op == UNIT_OP_CONVERT) {
    stringCopy(out, STD_RIGHT_ARROW);
  }
  else if(op == UNIT_OP_DIVIDE) {
    stringCopy(out, "/");
  }
  stringCopy(out + stringByteLength(out), masterUnits[idx].symbol);
}

bool_t unitOpAssignDecode(const char *name, uint16_t *param) {                   // the inverse, at press time: symbols are unique and none starts with an
  uint8_t op = UNIT_OP_ATTACH;                                                   // arrow or a slash, so the leading glyph is the operation
  if(name[0] == STD_RIGHT_ARROW[0] && name[1] == STD_RIGHT_ARROW[1]) {
    op = UNIT_OP_CONVERT;
    name += 2;
  }
  else if(name[0] == '/') {
    op = UNIT_OP_DIVIDE;
    name += 1;
  }
  const uint8_t n = numMasterUnits();
  for(int i = 0; i < n; i++) {
    if(strcmp(name, masterUnits[i].symbol) == 0) {
      *param = (uint16_t)((op << 8) | i);
      return true;
    }
  }
  return false;
}

void unitOpRunAssigned(const char *name) {                                       // an assigned UNITS cell, on a key or in a user menu
  uint16_t param;
  if(!unitOpAssignDecode(name, &param)) {                                        // no unit bears the name: a state file from another firmware
    displayCalcErrorMessage(ERROR_INVALID_UNIT, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "string '%s' names no unit", name);
      moreInfoOnError("In function unitOpRunAssigned:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }
  else if(calcMode != CM_PEM) {
    reallyRunFunction(ITM_UNITOP, param);
  }
  else if(!getSystemFlag(FLAG_ALPHA)) {                                          // a step inserted into an open alpha literal would be swallowed
    insertNumericParamItemInProgram(ITM_UNITOP, param);
  }
}

// ================================================================================================= items

static void unitError(const char *info) {
  displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    moreInfoOnError("Unit algebra:", info, NULL, NULL);
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  #if (EXTRA_INFO_ON_CALC_ERROR != 1)
    (void)info;
  #endif // (EXTRA_INFO_ON_CALC_ERROR != 1)
}

// ================================================================================================= combining onto a named unit

static int unitLeadTerm(const unitBlob_t *blob) {                                // the term a prefix goes on: the first positive power, else the first term; -1 when empty
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(blob->term[i].idx != UNIT_TERM_EMPTY && blob->term[i].exp2 > 0) {
      return i;
    }
  }
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(blob->term[i].idx != UNIT_TERM_EMPTY) {
      return i;
    }
  }
  return -1;
}

static bool_t unitTermMovePrefix(unitTerm_t *term, int8_t decades) {             // the prefix moved by decades at any power, m^2 + 3 is km^2: false for a unit that
  int8_t had;                                                                    // takes no prefix, a prefix the table lacks, or a spelling of another row
  const uint8_t base = unitPrefixSplit(term->idx, term->pfx, &had);
  if(!unitIsPrefixable(base)) {
    return false;
  }
  const int wanted = (int)had + (int)decades;
  if(wanted != 0) {
    if(unitPrefixOf((int8_t)wanted) == NULL || unitPrefixForbids(base, (int8_t)wanted)) {
      return false;
    }
  }
  int8_t pfx;
  term->idx = unitPrefixApply(base, (int8_t)wanted, &pfx);
  term->pfx = pfx;
  return true;
}

static bool_t unitTermSetPrefix(unitTerm_t *term, int8_t decades) {              // the term's prefix moved by decades, kg + 3 is Mg: false for a power (km^2 is 10^6 m^2),
  if(term->exp2 != 2) {                                                          // a unit that takes no prefix, a prefix the table lacks, or a spelling of another row
    return false;
  }
  return unitTermMovePrefix(term, decades);
}

static bool_t unitDisplayFoldPrefix(unitBlob_t *blob, int8_t decades) {          // display only: the stored value is untouched
  unitBlobNormalize(blob);
  const int lead = unitLeadTerm(blob);
  if(lead < 0) {
    return false;
  }
  return unitTermSetPrefix(&blob->term[lead], decades);
}

// ←ENG and ENG→ on a unit value: the leading unit's prefix steps to the next multiple of three and the number takes the opposite power of ten, so the
// quantity is unchanged. The key moves the radix as it does on a plain real: ←ENG makes the number smaller, so 15 000 m becomes 15 km, and on a leading
// negative power the prefix steps the other way, so 5000 /s becomes 5 /ms. cm steps to m on ←ENG and to mm on ENG→. LASTx is untouched, as for a plain real.
// False leaves X as it is and the caller scales the display as for a plain real: ft and degC take no prefix, Q and q have no step beyond them, a half
// power has no step by a whole power of ten, and the shifted number must fit a real34 exactly.
bool_t unitEngStep(int16_t direction) {
  REAL_T_PTR(v, 34);
  REAL_T_PTR(back, 34);
  unitBlob_t blob;
  real34_t v34;
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34 || !unitReadUnited(REGISTER_X, v, &blob)) {
    return false;
  }
  unitBlobNormalize(&blob);
  const int lead = unitLeadTerm(&blob);
  if(lead < 0 || (blob.term[lead].exp2 & 1) != 0) {
    return false;
  }
  int8_t had;
  unitPrefixSplit(blob.term[lead].idx, blob.term[lead].pfx, &had);
  const int16_t up = blob.term[lead].exp2 > 0 ? direction : (int16_t)-direction;
  const int16_t off = (int16_t)modulo(had, 3);
  const int8_t decades = (int8_t)(up > 0 ? 3 - off : (off == 0 ? -3 : -off));
  if(!unitTermMovePrefix(&blob.term[lead], decades)) {
    return false;
  }
  realAdjustExponent(v, -(int32_t)decades * blob.term[lead].exp2 / 2);
  realToReal34(v, &v34);
  real34ToReal(&v34, back);
  if(!realCompareEqual(back, v)) {
    return false;
  }
  unitWriteX(v, &blob);
  return true;
}

// The unit value in X after an SI multiplier .k .M .m and the others: the leading unit's prefix is the one PFX shows on a plain real, a multiple of three with
// the number from 1 to below 1000, so 0.5 m with .k is 500 m and again 500 km. One prefix step of a square is 10^6 and of a cube 10^9, so there the number is from
// 1 to below 10^6 and 10^9: 1.2 km^2 with .k is 1200 km^2 and again 1.2 Mm^2. On a leading negative power the prefix steps the other way: 5 /s with .k is 5 /ms.
// The quantity is unchanged. The prefix ends at Q and q, and the number takes what is beyond. X stays as it is for a zero, a half power, a unit that takes no
// prefix and a prefix that spells another unit.
void unitPfxForm(void) {
  REAL_T_PTR(v, 34);
  unitBlob_t blob;
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34 || real34IsSpecial(REGISTER_REAL34_DATA(REGISTER_X)) || real34IsZero(REGISTER_REAL34_DATA(REGISTER_X)) || !unitReadUnited(REGISTER_X, v, &blob)) {
    return;
  }
  unitBlobNormalize(&blob);
  const int lead = unitLeadTerm(&blob);
  if(lead < 0 || (blob.term[lead].exp2 & 1) != 0) {
    return;
  }
  const int32_t power = blob.term[lead].exp2 / 2;
  const int32_t step = 3 * abs(power);
  int8_t had;
  unitPrefixSplit(blob.term[lead].idx, blob.term[lead].pfx, &had);
  const int32_t size = realGetExponent(v) + had * power;                         // the power of ten of the number on the unit without a prefix
  int32_t wanted = (size - modulo(size, step)) / power;
  wanted = min(max(wanted, -30), 30);
  if(!unitTermMovePrefix(&blob.term[lead], (int8_t)(wanted - had))) {
    return;
  }
  realAdjustExponent(v, (had - wanted) * power);
  unitWriteX(v, &blob);
}

// CLENG on a unit value in X: the leading unit without its prefix, the number adjusted, so 5 km is 5000 m and 5 kN is 5000 N. A mass goes to kg, the SI base unit.
void unitEngClear(void) {
  REAL_T_PTR(v, 34);
  unitBlob_t blob;
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34 || !unitReadUnited(REGISTER_X, v, &blob)) {
    return;
  }
  unitBlobNormalize(&blob);
  const int lead = unitLeadTerm(&blob);
  if(lead < 0) {
    return;
  }
  int8_t had, pfx;
  const uint8_t base = unitPrefixSplit(blob.term[lead].idx, blob.term[lead].pfx, &had);
  const uint8_t kilo = unitPrefixApply(base, 3, &pfx);
  const int8_t wanted = (pfx == 0 && (masterUnits[kilo].flagsGroup & UF_SIBASE)) ? 3 : 0;
  unitBlob_t target = blob;
  if(had == wanted || !unitTermMovePrefix(&target.term[lead], (int8_t)(wanted - had))) {
    return;
  }
  const int32_t halves = (had - wanted) * blob.term[lead].exp2;
  if((halves & 1) != 0) {                                                        // kilo on m^0.5 is 10^1.5
    unitWriteXAs(v, &blob, &target);
  }
  else {
    realAdjustExponent(v, halves / 2);
    unitWriteX(v, &target);
  }
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}

static int8_t unitDisplayPrefixOf(char *number) {                                // exponentToUnitDisplayString writes one space and one SI letter after the digits
  char *space = NULL;
  for(char *p = number; *p != 0; p += (*p & 0x80) ? 2 : 1) {
    if(*p == ' ') {
      space = p;
    }
  }
  if(space == NULL || space[1] == 0) {
    return 0;
  }
  for(uint8_t i = 0; i < numUnitPrefixes(); i++) {
    if(strcmp(unitPrefixLabelOfSlot((uint8_t)(i + 1)), space + 1) == 0) {
      *space = 0;
      return unitPrefixes[i].exp10;
    }
  }
  return 0;
}

bool_t unitDisplayMovePrefix(char *number, unitBlob_t *blob) {                   // the letter of a PFX number goes onto the unit: 25.0 k and m are 25.0 and km
  const int8_t decades = unitDisplayPrefixOf(number);                            // false when the unit takes none (ft, psi, a power) and the number is to be written in ENG
  return decades == 0 || unitDisplayFoldPrefix(blob, decades);
}

// A unit value as one text, the one the stack shows: the number, an underscore and the unit. 25.0_mm is a length, and 25.0 m under PFX is a plain number in milli.
// maxWidth is for the number alone.
void unitValueToDisplayString(const real34_t *real34, const unitBlob_t *blob, char *out, const font_t *font, int16_t maxWidth, int16_t digits, bool_t limitExponent, bool_t frontSpace, int limitIrfrac) {
  unitBlob_t shown = *blob;
  const uint8_t savedFormat = displayFormat;
  if(displayFormat == DF_UN && getSystemFlag(FLAG_2TO10)) {                      // a binary prefix names no unit
    displayFormat = DF_ENG;
  }
  unitRealToDisplayString(real34, amNone, out, font, maxWidth, digits, limitExponent, frontSpace, limitIrfrac);
  if(displayFormat == DF_UN && !unitDisplayMovePrefix(out, &shown)) {
    displayFormat = DF_ENG;
    unitRealToDisplayString(real34, amNone, out, font, maxWidth, digits, limitExponent, frontSpace, limitIrfrac);
  }
  displayFormat = savedFormat;
  unitToDisplayString(&shown, stringCopy(out + stringByteLength(out), "_"));
}

static bool_t unitScaleIsDecimal(const masterUnit_t *u) {                        // the row's scale is a power of ten: coherent, or g, dyn, L, t and the prefixed spellings
  if(u->flagsGroup & UF_AFFINE) {
    return false;
  }
  real_t p;
  realCopy(u->toSI, &p);
  realAdjustExponent(&p, -realGetExponent(&p));
  return realCompareEqual(&p, const_1);
}

static uint8_t unitCollapseTarget(const int16_t dims4[UNIT_DIM_COUNT]) {        // the one row of the dimension with scale exactly 1; UNIT_TERM_EMPTY for none or two (J and N.m)
  uint8_t found = UNIT_TERM_EMPTY;
  for(uint8_t i = 0; i < numMasterUnits(); i++) {
    const masterUnit_t *u = &masterUnits[i];
    real_t cmp;
    realCompare(u->toSI, const_1, &cmp, &ctxtReal39);
    if(!realIsZero(&cmp) || u->exp10 != 0 || (u->flagsGroup & UF_AFFINE)) {
      continue;
    }
    bool_t same = true;
    for(int d = 0; d < UNIT_DIM_COUNT; d++) {
      if(dims4[d] != 2 * (int16_t)u->dim[d]) {
        same = false;
      }
    }
    if(same) {
      if(found != UNIT_TERM_EMPTY) {
        return UNIT_TERM_EMPTY;
      }
      found = i;
    }
  }
  return found;
}

static bool_t unitCollapse(const real_t *v, const unitBlob_t *blobIn, bool_t automatic, real_t *vOut, unitBlob_t *blobOut) {  // automatic is UCOMB's rule on a fresh
  unitBlob_t blob = *blobIn;                                                     // arithmetic result; else UBASE-> on whatever X contains
  unitBlobNormalize(&blob);
  int terms = 0;
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(blob.term[i].idx != UNIT_TERM_EMPTY) {
      terms++;
      if(automatic && !unitScaleIsDecimal(&masterUnits[blob.term[i].idx])) {    // an hour, a pound-force or an inch keeps the result symbolic: 10 A.h stays 10 A.h
        return false;
      }
    }
  }
  if(terms == 0 || (automatic && terms == 1)) {                                 // one unit is what was typed or asked for: 1000 mV, 5 dyn and mm^4 stay
    return false;
  }
  int16_t dims4[UNIT_DIM_COUNT];
  unitBlobDims(&blob, dims4);
  const uint8_t target = unitCollapseTarget(dims4);
  if(target == UNIT_TERM_EMPTY || (terms == 1 && blob.term[0].idx == target && blob.term[0].pfx == 0 && blob.term[0].exp2 == 2)) {
    return false;
  }
  unitBlobClear(blobOut);
  unitMergeTerm(blobOut, target, 0, 2);
  real_t si, cmp;
  unitValueToSI(v, &blob, &si);
  realCompare(&si, v, &cmp, &ctxtReal39);
  realCopy(&si, vOut);
  if(realIsZero(&cmp) || realIsZero(&si) || realIsSpecial(&si)) {              // the prefixes cancelled (123 V / 10 A) or there is nothing to scale: the number stays
    return true;
  }
  int e = realGetExponent(&si);                                                  // the engineering decade at or below the leading digit
  e -= ((e % 3) + 3) % 3;
  if(e < -30) {
    e = -30;
  }
  if(e > 30) {
    e = 30;
  }
  unitTerm_t t = blobOut->term[0];
  if(e != 0 && unitTermSetPrefix(&t, (int8_t)e)) {                              // 123 mV / 10 A is 12.3 mohm, 100 kN / 200 mm^2 is 500 MPa, 3 km / 2 s is 1.5 km/s; a power takes none
    blobOut->term[0] = t;
    realAdjustExponent(vOut, -e);
  }
  return true;
}

static void unitWriteXCombined(const real_t *v, const unitBlob_t *blob) {        // an arithmetic result: under UCOMB it combines onto the named unit of its dimension
  real_t out;
  unitBlob_t combined;
  if(getSystemFlag(FLAG_UCOMB) && unitCollapse(v, blob, true, &out, &combined)) {
    unitWriteX(&out, &combined);
    return;
  }
  unitWriteX(v, blob);
}

static void unitWriteX(const real_t *v, const unitBlob_t *blobIn) {              // demote a dimensionless result eagerly; a pure degree, radian or grad lands tagged
  unitBlob_t blob = *blobIn;
  unitBlobNormalize(&blob);
  if(unitBlobIsEmpty(&blob)) {
    convertRealToResultRegister(v, REGISTER_X, amNone);
    return;
  }
  int16_t dims4[UNIT_DIM_COUNT];
  unitBlobDims(&blob, dims4);
  if(unitDimsAllZero(dims4)) {
    real_t factor, out;
    unitBlobToSIFactor(&blob, &factor);                                          // ft/m takes its residual scale into the plain real
    realMultiply(v, &factor, &out, &ctxtReal39);
    convertRealToResultRegister(&out, REGISTER_X, amNone);
    return;
  }
  real34_t v34;
  realToReal34(v, &v34);
  unitMaterialize(REGISTER_X, &v34, &blob);
}

static void unitWriteXAs(const real_t *v, const unitBlob_t *from, const unitBlob_t *to) {
  real_t r;
  unitValueToSI(v, from, &r);
  unitValueFromSI(&r, to, &r);
  unitWriteX(&r, to);
}

static bool_t unitMergeRaw(unitBlob_t *blob, uint8_t idx, int8_t pfx, int8_t exp2Delta) {  // one term as it is given: false when a 9th distinct unit or an exponent
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {                                      // beyond the grid would be needed
    if(blob->term[i].idx == idx && blob->term[i].pfx == pfx) {                   // um and mm are two units, not one merged m
      const int e = (int)blob->term[i].exp2 + exp2Delta;
      if(e < -127 || e > 127) {
        return false;
      }
      blob->term[i].exp2 = (int8_t)e;
      return true;
    }
  }
  for(int i = 0; i < UNIT_MAX_TERMS; i++) {
    if(blob->term[i].idx == UNIT_TERM_EMPTY || blob->term[i].exp2 == 0) {        // a term that cancelled gives its place to the next unit
      blob->term[i].idx  = idx;
      blob->term[i].exp2 = exp2Delta;
      blob->term[i].pfx  = pfx;
      return true;
    }
  }
  return false;
}

static bool_t unitMergeTerm(unitBlob_t *blob, uint8_t idx, int8_t pfx, int8_t exp2Delta) {  // the funnel every term enters a blob through: a powered spelling lands on
  if(!unitDecomposeTerm(&idx, &exp2Delta)) {                                     // its base and a compound spelling on its two parts, so neither reaches a term
    return false;
  }
  const unitCompoundRow_t *compound = unitCompoundOf(idx);
  if(compound == NULL) {
    return unitMergeRaw(blob, idx, pfx, exp2Delta);
  }
  const int lead = (int)exp2Delta * compound->leadPower;
  const int next = (int)exp2Delta * compound->nextPower;
  if(lead < -127 || lead > 127 || next < -127 || next > 127) {
    return false;
  }
  unitBlob_t both = *blob;                                                       // both parts land or neither does, so a refusal leaves the expression as it was
  if(!unitMergeRaw(&both, compound->lead, pfx, (int8_t)lead) || !unitMergeRaw(&both, compound->next, 0, (int8_t)next)) {
    return false;
  }
  *blob = both;
  return true;
}

void fnUnitOp(uint16_t param) {
  uint8_t       op  = (uint8_t)(param >> 8);
  const uint8_t idx = (uint8_t)(param & 0xff);
  const int8_t  pfx = 0;                                                         // the SI prefix is UNIT.PFX's business, one step of its own
  real_t v;
  unitBlob_t blob;
  if(idx >= numMasterUnits()) {
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
    return;
  }
  if(op == UNIT_OP_ATTACH && unitRowIsAngle(idx) && getRegisterDataType(REGISTER_X) == dtReal34 && getRegisterAngularMode(REGISTER_X) != amNone) {
    op = UNIT_OP_CONVERT;                                                        // an angle key on a tagged angle: the tag already names its unit, so the key
  }                                                                              // converts; on a plain number the degree, radian and grad keys tag it, as =>DEG does
  if(!unitGetOperand(REGISTER_X, &v, &blob)) {
    return;
  }
  if(!saveLastX()) {
    return;
  }
  switch(op) {
    case UNIT_OP_ATTACH:
    case UNIT_OP_DIVIDE: {
      if(!unitMergeTerm(&blob, idx, pfx, op == UNIT_OP_ATTACH ? 2 : -2)) {
        unitError("the unit expression has no room for the result");            // adjustResult undoes a refusal, LASTx included
        break;
      }
      unitWriteX(&v, &blob);
      break;
    }
    case UNIT_OP_CONVERT: {
      if(unitBlobIsEmpty(&blob)) {                                               // converting a plain value attaches, the HP-48 convenience
        unitMergeTerm(&blob, idx, pfx, 2);
        unitWriteX(&v, &blob);
        break;
      }
      unitBlob_t target;
      unitBlobClear(&target);
      unitMergeTerm(&target, idx, pfx, 2);
      if(unitBlobsEqual(&blob, &target)) {                                       // the unit it already has: the number stays exactly as it is
        unitWriteX(&v, &target);
        break;
      }
      if(!unitSameDims(&blob, &target)) {
        unitError("inconsistent units");
        break;
      }
      unitWriteXAs(&v, &blob, &target);
      break;
    }
    default: {
      displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
      break;
    }
  }
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}

void fnUnitPfx(uint16_t param) {                                                 // the SI prefix on the leading unit of X: set it, or re-express in it
  const uint8_t op   = (uint8_t)(param >> 8);
  const uint8_t slot = (uint8_t)(param & 0xff);
  if(op > UNIT_PFX_CONVERT || slot > numUnitPrefixes()) {
    displayCalcErrorMessage(ERROR_ARG_EXCEEDS_FUNCTION_DOMAIN, ERR_REGISTER_LINE);
    return;
  }
  real_t v;
  unitBlob_t blob;
  if(!unitReadUnited(REGISTER_X, &v, &blob)) {                                   // a tagged radian takes a prefix like any radian
    unitError("an SI prefix needs a unit value; attach the unit first");
    return;
  }
  unitBlobNormalize(&blob);
  const int lead = unitLeadTerm(&blob);                                          // the prefix goes where a reader expects it: on the leading symbol of km/s
  if(lead < 0) {
    unitError("an SI prefix needs a unit value; attach the unit first");
    return;
  }
  int8_t  had;
  uint8_t base = unitPrefixSplit(blob.term[lead].idx, blob.term[lead].pfx, &had);
  if(!unitIsPrefixable(base)) {                                                  // ft, psi and the compound symbols take no prefix: km.s is built from its parts
    unitError("this unit takes no SI prefix");
    return;
  }
  int8_t wanted = slot == 0 ? 0 : unitPrefixExpOf((uint8_t)(slot - 1));
  if(unitPrefixForbids(base, wanted)) {                                          // the spelling belongs to a row of another dimension: femto on the tonne prints ft,
    unitError("that prefix spells another unit");                                // which is the foot, so the value is never made
    return;
  }
  int8_t pfx;
  uint8_t idx = unitPrefixApply(base, wanted, &pfx);                             // kilo on m is the km row, not a prefixed m
  if(!saveLastX()) {
    return;
  }
  unitBlob_t target = blob;
  target.term[lead].idx = idx;
  target.term[lead].pfx = pfx;
  if(op == UNIT_PFX_SET) {                                                       // the number stays put: 5 m was meant to read 5 um
    unitWriteX(&v, &target);
  }
  else {
    unitWriteXAs(&v, &blob, &target);                                            // the same quantity, spelled with the new prefix
  }
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}

void fnUBase(uint16_t unusedButMandatoryParameter) {
  real_t v, si;
  unitBlob_t blob;
  if(!unitReadUnited(REGISTER_X, &v, &blob)) {
    unitError("UBASE takes a unit value");
    return;
  }
  if(!saveLastX()) {
    return;
  }
  unitValueToSI(&v, &blob, &si);
  unitBlob_t base;
  if(!unitBaseFormOf(&blob, &base)) {                                            // quarter-grid residue or an exponent beyond the grid
    unitError("the unit expression has no SI base form");                       // adjustResult undoes the refusal, LASTx included
  }
  else {
    unitWriteX(&si, &base);
  }
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}

void fnUBaseFrom(uint16_t unusedButMandatoryParameter) {                        // X onto the one coherent SI unit of its dimension: kg.m/s^2 is N, 10 A.h is 36 000 C;
  real_t v, out;                                                                 // a dimension with two such rows (J and N.m) or none leaves X as it is
  unitBlob_t blob, combined;
  if(!unitReadUnited(REGISTER_X, &v, &blob)) {
    unitError("UBASE-> takes a unit value");
    return;
  }
  if(!saveLastX()) {
    return;
  }
  if(unitCollapse(&v, &blob, false, &out, &combined)) {
    unitWriteX(&out, &combined);
  }
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}

void fnUVal(uint16_t unusedButMandatoryParameter) {
  real_t v;
  unitBlob_t dropped;
  const bool_t tagged = unitTaggedAngle(REGISTER_X, &v, &dropped);
  if(getRegisterDataType(REGISTER_X) != dtUnitReal34 && !tagged) {
    unitError("UVAL takes a unit value");
    return;
  }
  if(!saveLastX()) {
    return;
  }
  if(tagged) {                                                                   // the tag drops as a unit would; MUL-pi and D.MS keep their stored number
    real34ToReal(REGISTER_REAL34_DATA(REGISTER_X), &v);
    convertRealToResultRegister(&v, REGISTER_X, amNone);
  }
  else {
    unitStripToReal(REGISTER_X, &dropped);
  }
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}

void fnUnitConvertYX(uint16_t unusedButMandatoryParameter) {                     // Y expressed in X's units; X's number is ignored
  real_t vy, vx;
  unitBlob_t blobY, blobX;
  if(!unitReadUnited(REGISTER_X, &vx, &blobX) || !unitReadUnited(REGISTER_Y, &vy, &blobY)) {  // a tagged angle names its unit on either side
    unitError("CONVERT takes unit values or angles in X and Y");
    return;
  }
  if(!saveLastX()) {
    return;
  }
  if(!unitSameDims(&blobY, &blobX)) {
    unitError("inconsistent units");                                            // adjustResult undoes the refusal, LASTx included
  }
  else {
    unitWriteXAs(&vy, &blobY, &blobX);
  }
  adjustResult(REGISTER_X, true, false, REGISTER_X, REGISTER_Y, -1);
}

void fnToUnit(uint16_t unusedButMandatoryParameter) {                            // Y takes X's unit expression verbatim
  real_t vx;
  unitBlob_t blobX;
  if(!unitReadUnited(REGISTER_X, &vx, &blobX)) {                                 // a tagged angle names its unit
    unitError("toUNIT takes a unit value in X");
    return;
  }
  if(   (getRegisterDataType(REGISTER_Y) != dtReal34 && getRegisterDataType(REGISTER_Y) != dtLongInteger)
     || (getRegisterDataType(REGISTER_Y) == dtReal34 && getRegisterAngularMode(REGISTER_Y) != amNone)) {
    unitError("toUNIT takes a plain value in Y");
    return;
  }
  if(!saveLastX()) {
    return;
  }
  real_t vy;
  if(!getRegisterAsReal(REGISTER_Y, &vy)) {
    undo();
    return;
  }
  unitWriteX(&vy, &blobX);
  adjustResult(REGISTER_X, true, false, REGISTER_X, REGISTER_Y, -1);
}

static bool_t unitTypedToAscii(const char *typed, char *out, size_t size) {      // the keys' glyphs onto the ascii spelling: x . -> *, the obelus -> /, degree,
  char *p = out, *end = out + size - sizeof("angstrom");                         // mu and omega as the names spell them, superscript digits as ^n, comma as the
  bool_t inSup = false;                                                          // radix; anything else passes through for the parser to judge
  while(*typed && p < end) {
    const uint8_t b0 = (uint8_t)typed[0];
    if(b0 < 0x80) {
      if(*typed != ' ') {                                                        // no ascii name has a space: tr oz is troz
        *p++ = *typed == ',' ? '.' : *typed;
      }
      inSup = false;
      typed++;
      continue;
    }
    const uint8_t b1 = (uint8_t)typed[1];
    if(p == out && b0 == (uint8_t)STD_SUP_1[0] && b1 == (uint8_t)STD_SUP_1[1] && typed[2] == '/') {
      *p++ = '1';                                                                // the display's leading ¹/ typed back is the plain 1/
    }
    else if(b0 == (uint8_t)STD_SUP_0[0] && b1 >= (uint8_t)STD_SUP_0[1] && b1 <= (uint8_t)STD_SUP_9[1]) {
      if(!inSup) {
        *p++ = '^';
      }
      *p++ = (char)('0' + (b1 - (uint8_t)STD_SUP_0[1]));
      inSup = true;
    }
    else if(b0 == (uint8_t)STD_SUP_MINUS[0] && b1 == (uint8_t)STD_SUP_MINUS[1]) {
      p = stringCopy(p, "^-");
      inSup = true;
    }
    else if(inSup && ((b0 == (uint8_t)STD_SUP_DOT[0] && b1 == (uint8_t)STD_SUP_DOT[1]) || (b0 == (uint8_t)STD_SUP_COMMA[0] && b1 == (uint8_t)STD_SUP_COMMA[1]))) {
      *p++ = '.';                                                                // the display's own half exponent typed back: m^0.5 under either radix
    }
    else {
      inSup = false;
      if(b0 == (uint8_t)STD_CROSS[0] && b1 == (uint8_t)STD_CROSS[1]) {
        *p++ = '*';
      }
      else if(b0 == (uint8_t)STD_DOT[0] && b1 == (uint8_t)STD_DOT[1]) {
        *p++ = '*';
      }
      else if(b0 == (uint8_t)STD_DIVIDE[0] && b1 == (uint8_t)STD_DIVIDE[1]) {
        *p++ = '/';
      }
      else if(b0 == (uint8_t)STD_MICRO[0] && b1 == (uint8_t)STD_MICRO[1]) {
        *p++ = 'u';                                                              // the micro sign of ALPHAMATH, beside the Greek letter the symbols use
      }
      else {
        const char *ascii = unitGlyphAscii(typed);
        if(ascii != NULL) {
          p = stringCopy(p, ascii);
        }
        else {
          *p++ = typed[0];                                                       // an unmapped glyph stays as typed and fails the parser
          *p++ = typed[1];
        }
      }
    }
    typed += 2;
  }
  *p = 0;
  return *typed == 0;                                                            // false: the typed text did not fit
}

bool_t unitParseTyped(const char *typed, unitBlob_t *blob) {                    // the keys' glyphs onto a blob; false on any unknown name (the UENTRY route)
  char ascii[128];
  return unitTypedToAscii(typed, ascii, sizeof(ascii)) && unitParseAscii(ascii, blob) && !unitBlobIsEmpty(blob);
}

static bool_t unitTypedBlob(const char *typed, unitBlob_t *blob) {             // the typed expression onto a blob; ERROR_INVALID_UNIT names what failed
  if(unitParseTyped(typed, blob)) {
    return true;
  }
  displayCalcErrorMessage(ERROR_INVALID_UNIT, ERR_REGISTER_LINE);
  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    sprintf(errorMessage, "%s is not a unit expression", typed);
    moreInfoOnError("In function UENTRY:", errorMessage, "names are as the AN0034 appendix spells them", NULL);
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  return false;
}

bool_t unitTypedValid(const char *typed) {                                       // the typed expression parses; ERROR_INVALID_UNIT names what failed
  unitBlob_t blob;
  return unitTypedBlob(typed, &blob);
}

void fnUnitExpr(uint16_t unusedButMandatoryParameter) {                          // the typed unit expression, the HP-48 entry route: 5 UENTRY mV
  const char *typed = (programRunStop == PGM_RUNNING ? tmpStringLabelOrVariableName : aimBuffer);
  unitBlob_t blob, had;
  real_t v;
  if(typed == NULL || typed[0] == 0) {                                           // an empty prompt is a no-op, not an error
    return;
  }
  if(!unitTypedBlob(typed, &blob)) {
    return;
  }
  if(!unitGetOperand(REGISTER_X, &v, &had)) {                                                      // X keeps its number; the typed expression multiplies what X already has,
    return;                                                                      // as the softkey it is written for would (1/s divides): 5 m UENTRY s is 5 m.s
  }
  if(!saveLastX()) {
    return;
  }
  if(!unitMergeBlob(&had, &blob, 1)) {
    unitError("the unit expression has no room for the result");                    // adjustResult undoes the refusal, LASTx included
  }
  else {
    unitWriteX(&v, &had);
  }
  adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
}

void unitAttachTyped(const char *typed) {                                        // the unit typed after a number in NIM, 123_mV: attached as UENTRY attaches it, but
  unitBlob_t blob, had;                                                          // entering a number is not an operation, so L stays and there is nothing to undo;
  real_t v;                                                                      // an expression that is not a unit leaves the plain number in X under its error
  if(typed[0] == 0 || !unitTypedBlob(typed, &blob) || !unitGetOperand(REGISTER_X, &v, &had)) {
    return;
  }
  if(unitMergeBlob(&had, &blob, 1)) {
    unitWriteX(&v, &had);
  }
  else {
    unitError("the unit expression has no room for the result");
  }
}

void fnUFact(uint16_t unusedButMandatoryParameter) {                             // Y expressed as X's unit times the SI-base form of what is left over
  real_t v, vx;
  unitBlob_t factor, blob;
  if(!unitReadUnited(REGISTER_X, &vx, &factor) || !unitReadUnited(REGISTER_Y, &v, &blob)) {  // X names the unit, its number is ignored as CONVERT
    unitError("UFACT takes the value in Y and the unit to factor out in X");     // ignores X's; a tagged angle names its unit on either side
    return;
  }
  unitBlobNormalize(&factor);
  if(unitBlobIsEmpty(&factor)) {
    unitError("UFACT takes the unit to factor out in X");
    return;
  }
  if(!saveLastX()) {
    return;
  }
  int16_t dims4[UNIT_DIM_COUNT], dimsU[UNIT_DIM_COUNT];
  unitBlobDims(&blob, dims4);
  unitBlobDims(&factor, dimsU);
  unitBlob_t remainder = factor;                                                      // the factored expression stays whole: 1 lbf.ft factors out as it is written
  int n = 0;
  while(n < UNIT_MAX_TERMS && remainder.term[n].idx != UNIT_TERM_EMPTY) {
    n++;
  }
  for(int d = 0; d < UNIT_DIM_COUNT; d++) {
    const int16_t r = (int16_t)(dims4[d] - dimsU[d]);
    if(r != 0) {
      if((r & 1) != 0 || r / 2 < -127 || r / 2 > 127 || n >= UNIT_MAX_TERMS) {   // the bound is the grid's, not int8_t's: an unchecked cast wraps silently
        unitError("the remainder has no SI base form");
        adjustResult(REGISTER_X, true, false, REGISTER_X, REGISTER_Y, -1);      // undoes the refusal, LASTx included
        return;
      }
      remainder.term[n].idx  = unitBaseOfDim[d];
      remainder.term[n].exp2 = (int8_t)(r / 2);
      remainder.term[n].pfx  = 0;
      n++;
    }
  }
  unitWriteXAs(&v, &blob, &remainder);                                           // affine-aware both ways, so UFACT agrees with UBASE on temperatures
  adjustResult(REGISTER_X, true, false, REGISTER_X, REGISTER_Y, -1);             // drops Y, as CONVERT and ->UNIT do
}

#endif // OPTION_UNIT_ALGEBRA
