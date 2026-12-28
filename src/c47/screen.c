// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

#include "c47.h"
#include "version.h"

#define FINISH_LOCATION_TI false                                  // false: the FINISH message sits at the ERR line, left-aligned, as a calc error; true: at the TI line on X, right-aligned

#if !defined(TI_DISK_INFO)  // Fallback for public CI builds where defines.h stays upstream
#define TI_DISK_INFO 254
#endif // !defined(TI_DISK_INFO)

static void refreshRegisterLineRestoreT(void);
static bool_t shiftGlyphOnScreen = false;                        // set where the f or g glyph is drawn, cleared where it is taken off
static bool_t functionNameOnScreen = false;                      // set where showFunctionName puts a name up, cleared where hideFunctionName takes it down
static bool_t xxfnActive   = false;                              // XXFNMODEACTIVE, worked out once a refresh instead of at each of its sites
static bool_t xxfnOnScreen = false;                              // set where the two XFN rows are drawn over the T line, cleared where that line is redrawn without them
static void _refreshPemScreen(void);


//#define DEBUGCLEARS



  #define funcNameOffset_x  (shiftOnTline ? shiftOffset : noShiftOffset)   // shiftOffset and noShiftOffset are in screen.h, the program editor taking them too
  #define lineIndent(regist) ((shiftOnTline && (regist) == REGISTER_T) ? shiftOffset : noShiftOffset)  // where a line's text starts

  bool_t shiftOnTline = false;                                       // where the status bar keeps the date and the time, the shift indicator goes on the T line

  /* Works out whether the shift indicator sits on the T line, which the status bar settings change.
   * Called where a system flag changes, and at the start of a screen or status bar refresh, the flags having been put back wholesale in between.
   */
  void updateShiftOnTline(void) {
    shiftOnTline = (Y_SHIFT != 0);
  }


// NAME BOX
//  define CHAMFERED_FN_NAME_FRAME to draw the function name box with round corners
//  Takes three pixels off each corner, which is what the frame around a function name looks like in the program editor
  #undef CHAMFERED_FN_NAME_FRAME
//  FUNC_FRAME_MIN_WIDTH is the minimum width function name assumed. The default od 80 comes form being the 90th percentile of widths of all current names including the
//  text expansion in the CONV names, measured over the 3347 item names as drawFuncName sizes them: half are 46 pixels or less, 90 percent are 79 or less.
//  Nine names in ten give a box of exactly this width. This is the visual effect I am after, comparable with the original PEM box method.
  #define FUNC_FRAME_MIN_WIDTH 80

void setLastintegerBasetoZero(void) {
  if(lastIntegerBase != 0) {
    lastIntegerBase = 0;
    screenUpdatingMode = SCRUPD_AUTO;
    screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
    refreshNIMdone = false;
    refreshScreen(56);
  }
  fnRefreshState();                                                //JMNIM
}

bool_t checkHPMode(void) {  // the HP35 settings are in force, so numbers are drawn in the HP 7-segment font; one stack line is the rarest of them, so it comes first
  return displayStack == 1 && significantDigits != 0 && significantDigits <= 16 && exponentLimit == 99 && Input_Default == ID_DP && (calcMode == CM_NORMAL || calcMode == CM_NIM);  // 0 digits are 34
}

bool_t showModeActive(void) {  // temporaryInformation is TI_NO_INFO most of the time, in number entry as well
  if(temporaryInformation == TI_NO_INFO) {
    return false;
  }
  return calcMode == CM_NORMAL && (temporaryInformation == TI_SHOW_REGISTER || temporaryInformation == TI_SHOW_REGISTER_BIG || temporaryInformation == TI_SHOW_REGISTER_SMALL ||
                                   temporaryInformation == TI_SHOW_REGISTER_TINY || temporaryInformation == TI_SHOWNOTHING);
}

bool_t baseModeActive(void) {  // the three base tests are false most of the time, so the call of showingProbMenu() comes last
  return (lastIntegerBase != 0 || dispBase > 0 || softmenu[softmenuStack[0].softmenuId].menuItem == -MNU_BASE) && !PROBMENU;
}

bool_t blockMonitoring = false;

#if defined(DMCP_BUILD)
  void setBlackPixel(uint32_t x, uint32_t y) {
    bitblt24(x, 1, y, 1, BLT_OR,   BLT_NONE);
  }

  void setWhitePixel(uint32_t x, uint32_t y) {
    bitblt24(x, 1, y, 1, BLT_ANDN, BLT_NONE);
  }

  void flipPixel(uint32_t x, uint32_t y) {
    bitblt24(x, 1, y, 1, BLT_XOR,  BLT_NONE);
  }
#endif // DMCP_BUILD


  #define spc STD_SPACE
  #define spc1 STD_SPACE STD_SPACE_3_PER_EM

  #if (CALCMODEL == USER_R47)
    #define MODELTEXT "R47"
  #else
    #define MODELTEXT "C47"
  #endif

  TO_QSPI static const char whoStr1[] = "C47 & R47 Development since 2019" spc "by" spc1
                                       "\n"
                                       "Ben" spc "GB," spc1
                                       "D" spc "A" spc "CA," spc1
                                       "Dani" spc "CH," spc1
                                       "Didier" spc "FR," spc1
                                       "\n"
                                       "H" STD_a_RING "kon" spc "NO," spc1
                                       "Jaco" spc "ZA," spc1
                                       "Martin" spc "FR," spc1
                                       "Mihail" spc "JP," spc1
                                       "\n"
                                       "Pauli" spc "AU," spc1
                                       "RJvM" spc "NL," spc1
                                       "Walter" spc "DE.";

  //WHO credits, regenerated by _Project_Improvements/who-credits/justify_whostr2.py from sweep_credits.py; tallies beside them. Never hand-space this block.
  //Non-merge commits, aliases merged. Base c43 master cf2ba05c7, plus Over_score's origin/Convert-to-32-bit-pointers and origin/FIN-12C
  //(Jaco code, Sviatoslav docs), less any commit whose git patch-id is already in the base. Coders are code-path commits; doccers the docs-path commits plus the
  //c47-wiki manual repo and its wiki page edits. A commit on both paths counts as code. Bands are commit counts: 400+, 100+, the plain band the others, most first.
  //The WHO is two buckets: a commit under neither path set (a makefile, CI file, .gitignore, a dep submodule) counts as code here; the changelog keeps those as Other.
  //Testers and porters are not tracked in git. Robbert Jan leads the doccers by decision, not by his count. Walter Bonin is a doccer only, no code.
  //The commit-count tables follow, sorted. The count column is the full total above. The two delta columns are c43 git commits per person in an interval between
  //release tags, each headed by the date the interval ends on: 15Dec is since tag 00.109.05.00b0 (12Oct release), 12Oct is since tag 00.109.04.00b0 (3Aug release). They
  //are git code-path or docs-path commits only, no wiki, measured the same way at each tag; a dot is no new commit. Before 2026-09-29 the manual sat on the wiki, so
  //the 12Oct docs deltas partly reflect the manual moving into the repo. The Cursor bot and the manual-only testers and porters are not listed.
  //┌─ Coders  code-path c43 ───────────────────┐
  //│                        count  15Dec  12Oct │
  //├─ 400+ ────────────────────────────────────┤
  //│ Jaco Mostert            4562   +148   +328 │
  //│ Martin Lorang           1331     +7     +3 │
  //│ MihailJP                1093      .      . │
  //│ Paul Dale                732   +279     +4 │
  //├─ 100+ ────────────────────────────────────┤
  //│ Didier Lachieze          308    +20    +14 │
  //│ Björn Jadelius           261   +138    +73 │
  //│ Benjamin Titmus          215      .      . │
  //│ Pasquale Pigazzini       204    +19    +17 │
  //├─ plain ───────────────────────────────────┤
  //│ David Emerson             88     +2    +27 │
  //│ Warren Young              87     +2    +17 │
  //│ Philippe Martens          82    +29     +8 │
  //│ Ralf Ahlbrink             68     +7    +19 │
  //│ Gert Menke                31      .      . │
  //│ John Boydon               29      .      . │
  //│ Ian Abbott                21      .      . │
  //│ Rémy Trotin               19      .      . │
  //│ fridlmue                  17      .      . │
  //│ Harald Overbeek            9      .      . │
  //│ Dani Rau                   8      .      . │
  //│ Stan Le                    5      .     +5 │
  //│ Nigel Dowrick              4      .      . │
  //│ Thomas Pijper              4     +4      . │
  //│ Malcolm Miller             3     +1     +2 │
  //│ Will Rutherdale            2      .      . │
  //│ Eric Brown                 1     +1      . │
  //│ valdesvj                   1     +1      . │
  //└───────────────────────────────────────────┘
  //┌─ Doccers  docs-path + wiki ───────────────────┐
  //│                            count  15Dec  12Oct │
  //├─ 400+ ────────────────────────────────────────┤
  //│ Robbert Jan van Meenen        12      .      . │
  //│ Ralf Ahlbrink               1076   +184   +190 │
  //├─ plain ───────────────────────────────────────┤
  //│ Jaco Mostert                 369    +27    +99 │
  //│ Walter Bonin                 270      .      . │
  //│ Hartmut Bromkamp             187      .      . │
  //│ Mike Leffel                  107      .      . │
  //│ Philippe Martens             106    +65    +40 │
  //│ Marcel Dan                    37      .      . │
  //│ Håkon Hansen                  36      .      . │
  //│ Michael Peter                 28      .      . │
  //│ David Emerson                 26      .    +14 │
  //│ Sviatoslav Feshchenko         21      .      . │
  //│ Will Rutherdale               19      .     +1 │
  //│ A. Vosough                    16      .      . │
  //│ Didier Lachieze               13      .     +4 │
  //│ Warren Young                  12     +1     +7 │
  //│ Martin Lorang                 10      .      . │
  //│ Paul Dale                      9     +8     +1 │
  //│ Jonas Rathert                  7     +7      . │
  //│ Björn Jadelius                 3     +2     +1 │
  //│ Malcolm Miller                 3      .     +3 │
  //│ Barry Mead                     2     +2      . │
  //│ Antoine Brandt                 1      .     +1 │
  //│ Dani Rau                       1      .      . │
  //└───────────────────────────────────────────────┘
  TO_QSPI static const char whoStr2[] = "Coders 400+" spc ":" spc STD_SPACE_4_PER_EM "Jaco" spc "Mostert," spc "Martin" spc "Lorang," spc "MihailJP," spc "Paul" spc
                                       "Dale." "\n"
                                       "Coders 100+" spc ":" spc STD_SPACE_4_PER_EM "Didier" spc STD_SPACE_FIGURE "Lachieze," spc STD_SPACE_FIGURE
                                       "Bj" STD_o_DIARESIS "rn" spc STD_SPACE_4_PER_EM "Jadelius," spc STD_SPACE_FIGURE "Benjamin" spc STD_SPACE_4_PER_EM "Titmus," "\n"
                                       spc STD_SPACE_4_PER_EM "Pasquale" spc "Pigazzini." "\n"
                                       "Coders" spc spc spc spc spc spc ":" spc STD_SPACE_4_PER_EM "David" spc STD_SPACE_4_PER_EM "Emerson," spc "Warren" spc "Young," spc
                                       STD_SPACE_4_PER_EM "Philippe" spc "Martens," spc "Ralf" "\n"
                                       spc STD_SPACE_4_PER_EM "Ahlbrink," spc spc "Gert" spc STD_SPACE_FIGURE "Menke," spc STD_SPACE_FIGURE "John" spc STD_SPACE_FIGURE
                                       "Boydon," spc STD_SPACE_FIGURE "Ian" spc STD_SPACE_FIGURE "Abbott," spc STD_SPACE_FIGURE "R" STD_e_ACUTE "my" spc STD_SPACE_FIGURE
                                       "Trotin," "\n"
                                       spc STD_SPACE_4_PER_EM "fridlmue," spc "Harald" STD_SPACE_FIGURE "Overbeek," STD_SPACE_FIGURE "Dani" STD_SPACE_FIGURE "Rau," spc
                                       "Stan" STD_SPACE_FIGURE "Le," STD_SPACE_FIGURE "Nigel" STD_SPACE_FIGURE "Dowrick," STD_SPACE_FIGURE "Thomas" "\n"
                                       spc STD_SPACE_4_PER_EM "Pijper," spc "Malcolm" spc "Miller," spc "Will" spc "Rutherdale," spc "Eric" spc "Brown," spc "valdesvj."
                                       "\n"
                                       "Doccers 400+" ":" spc STD_SPACE_4_PER_EM "Robbert" spc "Jan" spc "van" spc "Meenen," spc "Ralf" spc "Ahlbrink." "\n"
                                       "Doccers" spc spc spc spc spc ":" spc STD_SPACE_4_PER_EM "Jaco" spc STD_SPACE_4_PER_EM "Mostert," spc STD_SPACE_4_PER_EM "Walter"
                                       spc STD_SPACE_4_PER_EM "Bonin," spc STD_SPACE_4_PER_EM "Hartmut" spc STD_SPACE_4_PER_EM "Bromkamp," spc "Mike" "\n"
                                       spc STD_SPACE_4_PER_EM "Leffel," spc "Philippe" STD_SPACE_FIGURE "Martens," spc "Marcel" STD_SPACE_FIGURE "Dan," spc
                                       "H" STD_a_RING "kon" STD_SPACE_FIGURE "Hansen," spc "Michael" STD_SPACE_FIGURE "Peter," "\n"
                                       spc STD_SPACE_4_PER_EM "David" spc "Emerson," STD_SPACE_FIGURE "Sviatoslav" spc "Feshchenko," STD_SPACE_FIGURE "Will" spc
                                       "Rutherdale," STD_SPACE_FIGURE "A." STD_SPACE_FIGURE "Vosough," "\n"
                                       spc STD_SPACE_4_PER_EM "Didier" spc STD_SPACE_4_PER_EM "Lachieze," spc STD_SPACE_4_PER_EM "Warren" spc STD_SPACE_4_PER_EM "Young,"
                                       spc STD_SPACE_4_PER_EM "Martin" spc STD_SPACE_4_PER_EM "Lorang," spc STD_SPACE_4_PER_EM "Paul" spc STD_SPACE_4_PER_EM "Dale," spc
                                       STD_SPACE_4_PER_EM "Jonas" "\n"
                                       spc STD_SPACE_4_PER_EM "Rathert," spc STD_SPACE_FIGURE "Bj" STD_o_DIARESIS "rn" spc STD_SPACE_FIGURE "Jadelius," spc
                                       STD_SPACE_FIGURE "Malcolm" spc STD_SPACE_FIGURE "Miller," spc STD_SPACE_FIGURE "Barry" spc STD_SPACE_FIGURE "Mead," spc
                                       STD_SPACE_FIGURE "Antoine" "\n"
                                       spc STD_SPACE_4_PER_EM "Brandt," spc "Dani" spc "Rau." "\n"
                                       "Testers" spc spc spc spc spc ":" spc STD_SPACE_4_PER_EM "Barry" spc "Mead." "\n"
                                       "Porters" spc spc spc spc spc ":" spc STD_SPACE_4_PER_EM "Marcel" spc "Dan" STD_SPACE_FIGURE "(iOS," STD_SPACE_FIGURE "Android,"
                                       spc "Web)," STD_SPACE_FIGURE "paletochen" STD_SPACE_FIGURE "(Android)," "\n"
                                       spc STD_SPACE_4_PER_EM "Pasquale" spc "Pigazzini" spc "(Android)." spc spc spc spc spc spc spc spc spc spc spc spc spc spc spc spc
                                       STD_SPACE_FIGURE "(commits 15Dec2026)";



   char diskInfoStr[256] = "";
   TO_QSPI static const char disclaimerStr[]     = "  " MODELTEXT " firmware is free, open source and \n  neither provided nor supported by \n  SwissMicros. Press a key to continue.";

   TO_QSPI static const char versionStr[]        = "  " MODELTEXT " " VERSION_STRING ".";
  #if defined(PC_BUILD)

    TO_QSPI static const char versionStr2[]     = "  " MODELTEXT " Sim " VERSION1 ", dd ";
  #else // !PC_BUILD
    #if defined(TWO_FILE_PGM)
      TO_QSPI static const char versionStr2[]   = "  " MODELTEXT " QSPI " VERSION1 ", dd ";
    #else // !TWO_FILE_PGM
      #if !defined(TWO_FILE_PGM)
        TO_QSPI static const char versionStr2[] = "  " MODELTEXT " No QSPI " VERSION1 ", dd ";
      #endif // !TWO_FILE_PGM
    #endif // TWO_FILE_PGM
  #endif // PC_BUILD

  // __DATE__ pads a single digit day to two chars; shift left for single spaces
  TO_QSPI static const char versionDateStr[] = {
    __DATE__[0], __DATE__[1], __DATE__[2], ' ',
    __DATE__[4] == ' ' ? __DATE__[5]  : __DATE__[4],
    __DATE__[4] == ' ' ? ' '          : __DATE__[5],
    __DATE__[4] == ' ' ? __DATE__[7]  : ' ',
    __DATE__[4] == ' ' ? __DATE__[8]  : __DATE__[7],
    __DATE__[4] == ' ' ? __DATE__[9]  : __DATE__[8],
    __DATE__[4] == ' ' ? __DATE__[10] : __DATE__[9],
    __DATE__[4] == ' ' ? '.'          : __DATE__[10],
    __DATE__[4] == ' ' ? '\0'         : '.',
    '\0'
  };

  TO_QSPI static const char versionStrX[] = MODELTEXT " " VERSION1 " SHA " VERSION_SHORT;

// Writes the model, release number and 8-hex commit id as a string to register X, lifting the stack.
void versionToRegisterX(void) {
  liftStack();
  reallocateRegister(REGISTER_X, dtString, TO_BLOCKS(stringByteLength(versionStrX) + 1), amNone);
  xcopy(REGISTER_STRING_DATA(REGISTER_X), versionStrX, stringByteLength(versionStrX) + 1);
}

  /* Names of day of week */
typedef struct {
  char     itemName[30];
} nstr;

TO_QSPI static const nstr nameOfWday_en[8] = { {"invalid day of week"},                                   {"Monday"},            {"Tuesday"},                     {"Wednesday"},               {"Thursday"},           {"Friday"},             {"Saturday"},             {"Sunday"}};
/*
TO_QSPI static const char *nameOfWday_de[8] = {"ung" STD_u_DIARESIS "ltiger Wochentag",                 "Montag",            "Dienstag",                    "Mittwoch",                "Donnerstag",         "Freitag",            "Samstag",              "Sonntag"};
TO_QSPI static const char *nameOfWday_fr[8] = {"jour de la semaine invalide",                           "lundi",             "mardi",                       "mercredi",                "jeudi",              "vendredi",           "samedi",               "dimanche"};
TO_QSPI static const char *nameOfWday_es[8] = {"d" STD_i_ACUTE "a inv" STD_a_ACUTE "lido de la semana", "lunes",             "martes",                      "mi" STD_e_ACUTE "rcoles", "jueves",             "viernes",            "s" STD_a_ACUTE "bado", "domingo"};
TO_QSPI static const char *nameOfWday_it[8] = {"giorno della settimana non valido",                     "luned" STD_i_GRAVE, "marted" STD_i_GRAVE,          "mercoled" STD_i_GRAVE,    "gioved" STD_i_GRAVE, "venerd" STD_i_GRAVE, "sabato",               "domenica"};
TO_QSPI static const char *nameOfWday_pt[8] = {"dia inv" STD_a_ACUTE "lido da semana",                  "segunda-feira",     "ter" STD_c_CEDILLA "a-feira", "quarta-feira",            "quinta-feira",       "sexta-feira",        "s" STD_a_ACUTE "bado", "domingo"};
*/

#if defined(PC_BUILD)
  #define CLIPSTR 30000                                         //JMCSV

  /**
   * Returns the bytes copyRegisterToClipboardString needs for a register. A matrix takes the element sizes of copyRegisterToClipboardString2.
   *
   * \param[in] regist Register
   * \return Size in bytes, terminator included
   */
  static uint32_t clipboardBytes(calcRegister_t regist) {
    const uint32_t dataType = getRegisterDataType(regist);

    if(dataType == dtReal34Matrix || dataType == dtComplex34Matrix) {
      const matrixHeader_t *matrixHeader = REGISTER_MATRIX_HEADER(regist);
      return CLIPSTR + (uint32_t)matrixHeader->matrixRows * matrixHeader->matrixColumns * (dataType == dtReal34Matrix ? 46 : 92);
    }
    return CLIPSTR;
  }
#else // !PC_BUILD
  #define CLIPSTR TMP_STR_LENGTH                              //JMCSV
  #define clipboardBytes(regist) CLIPSTR
#endif // PC_BUILD                                            //JMCSV

  static void angularUnitToString(angularMode_t angularMode, char *string) {
    switch(angularMode) {
      case amRadian: strcpy(string, "r");        break;
      case amMultPi: strcpy(string, STD_pi);     break;
      case amGrad:   strcpy(string, "g");        break;
      case amDegree: strcpy(string, STD_DEGREE); break;
      case amDMS:    strcpy(string, "d.ms");     break;
      case amNone:                               break;
      default:       strcpy(string, "?");
    }
  }

  void copyRegisterToClipboardString(calcRegister_t regist, char *clipboardString, bool_t forPrinter) {
    longInteger_t lgInt;
    int16_t base, sign, n;
    uint64_t shortInt;
    char *string = malloc(clipboardBytes(regist));            // off the stack: this runs under stackregister_csv_out, and the pair overran the DM42 stack grant
    if(string == NULL) {
      clipboardString[0] = 0;
      return;
    }

    switch(getRegisterDataType(regist)) {
      case dtLongInteger:
        convertLongIntegerRegisterToLongInteger(regist, lgInt);
        longIntegerToAllocatedString(lgInt, string, CLIPSTR);
        longIntegerFree(lgInt);
        break;

      case dtTime:
        timeToDisplayString(regist, string, false);
        break;

      case dtDate:
        dateToDisplayString(regist, string);
        break;

      case dtString:
        COPY_REGISTER_STRING_TO(string,    regist);
        break;

      case dtReal34Matrix: {
        matrixHeader_t *matrixHeader = REGISTER_MATRIX_HEADER(regist);
        real34_t *real34 = REGISTER_REAL34_MATRIX_ELEMENTS(regist);
        real34_t reduced;
        uint32_t rows, columns, len;

        rows = matrixHeader->matrixRows;
        columns = matrixHeader->matrixColumns;
        sprintf(string, "%" PRIu32 "x%" PRIu32, rows, columns);

        for(uint32_t i=0; i<rows*columns; i++) {
          strcat(string, CLIPBOARD_LINEBREAK);
          len = strlen(string);

          real34Reduce(real34++, &reduced);
          real34ToString(&reduced, string + len);

          if(strchr(string + len, '.') == NULL && strchr(string + len, 'E') == NULL) {
            strcat(string + len, ".");
          }
        }
        break;
      }

      case dtComplex34Matrix: {
        matrixHeader_t *matrixHeader = REGISTER_MATRIX_HEADER(regist);
        complex34_t *complex34 = REGISTER_COMPLEX34_MATRIX_ELEMENTS(regist);
        real34_t reduced;
        uint32_t rows, columns, len;

        rows = matrixHeader->matrixRows;
        columns = matrixHeader->matrixColumns;
        sprintf(string, "%" PRIu32 "x%" PRIu32, rows, columns);

        for(uint32_t i=0; i<rows*columns; i++, complex34++) {
          strcat(string, CLIPBOARD_LINEBREAK);
          len = strlen(string);

          // Real part
          real34Reduce((real34_t *)complex34, &reduced);
          real34ToString(&reduced, string + len);
          if(strchr(string + len, '.') == NULL && strchr(string + len, 'E') == NULL) {
            strcat(string + len, ".");
          }
          len = strlen(string);

          // Imaginary part
          real34Reduce(((real34_t *)complex34) + 1, &reduced);
          if(real34IsNegative(&reduced)) {
            sprintf(string + len, " - %sx", COMPLEX_UNIT);
            len += 5;
            real34SetPositiveSign(&reduced);
            real34ToString(&reduced, string + len);
          }
          else {
            sprintf(string + len + strlen(string + len), " + %sx", COMPLEX_UNIT);
            len += 5;
            real34ToString(&reduced, string + len);
          }
          if(strchr(string + len, '.') == NULL && strchr(string + len, 'E') == NULL) {
            strcat(string + len, ".");
          }
        }
        break;
      }

      case dtShortInteger:
        convertShortIntegerRegisterToUInt64(regist, &sign, &shortInt);
        base = getRegisterShortIntegerBase(regist);

        n = ERROR_MESSAGE_LENGTH - 100;
        if(forPrinter) {
          sprintf(errorMessage + n--, "#%d", base);
        }
        else {
          sprintf(errorMessage + n--, "#%d (word size = %u)", base, shortIntegerWordSize);
        }

        if(shortInt == 0) {
          errorMessage[n--] = '0';
        }
        else {
          while(shortInt != 0) {
            errorMessage[n--] = baseDigits[shortInt % base];
            shortInt /= base;
          }
          if(sign) {
            errorMessage[n--] = '-';
          }
        }
        n++;

        strcpy(string, errorMessage + n);
        break;

      case dtReal34: {
        real34_t reduced;

        real34Reduce(REGISTER_REAL34_DATA(regist), &reduced);
        real34ToString(&reduced, string);
        if(strchr(string, '.') == NULL && strchr(string, 'E') == NULL) {
          strcat(string, ".");
        }
        angularUnitToString(getRegisterAngularMode(regist), string + strlen(string));
        break;
      }

      #if defined(OPTION_UNIT_ALGEBRA)
      case dtUnitReal34: {
        real34_t reduced;

        real34Reduce(REGISTER_REAL34_DATA(regist), &reduced);
        real34ToString(&reduced, string);
        if(strchr(string, '.') == NULL && strchr(string, 'E') == NULL) {
          strcat(string, ".");
        }
        strcat(string, "_");
        unitToAsciiString(REGISTER_UNIT_BLOB(regist), string + strlen(string));  // the plain-letter form travels best on a clipboard
        break;
      }
      #endif // OPTION_UNIT_ALGEBRA

      case dtComplex34: {
        real34_t reduced;
        int len;
        char tmpStr[100];

        // Real part
        real34Reduce(REGISTER_REAL34_DATA(regist), &reduced);
        real34ToString(&reduced, tmpStr);
        if(strchr(tmpStr, '.') == NULL && strchr(tmpStr, 'E') == NULL) {
          strcat(tmpStr, ".");
        }
        len = strlen(tmpStr);

        // Imaginary part
        real34Reduce(REGISTER_IMAG34_DATA(regist), &reduced);
        if(real34IsNegative(&reduced)) {
          sprintf(string, "%s - %sx", tmpStr, COMPLEX_UNIT);
          len += 5;
          real34SetPositiveSign(&reduced);
          real34ToString(&reduced, string + len);
        }
        else {
          sprintf(string, "%s + %sx", tmpStr, COMPLEX_UNIT);
          len += 5;
          real34ToString(&reduced, string + len);
        }
        if(strchr(string + len, '.') == NULL && strchr(string + len, 'E') == NULL) {
          strcat(string + len, ".");
        }
        break;
      }

      case dtConfig:
        if(forPrinter) {
          xcopy(string, "Config. data", 13);
        }
        else {
          xcopy(string, "Configuration data", 19);
        }


        break;

      default:
        sprintf(string, "In function copyRegisterXToClipboard, the data type %" PRIu32 " is unknown! Please try to reproduce and submit a bug.", getRegisterDataType(regist));
    }

    if(forPrinter) {
      strcpy(clipboardString, string);
    }
    else {
      stringToUtf8(string, (uint8_t *)clipboardString);
    }
    free(string);
  }

#define checkHPoffset (checkHP && temporaryInformation == TI_NO_INFO ? 50 : 0)

char letteredRegisterName(calcRegister_t regist) {
  return registerFlagLetters[regist - FIRST_LETTERED_REGISTER];
}


#if defined(PC_BUILD)                                         //JMCSV
  void copyRegisterXToClipboard(void) {
    char *clipboardString = malloc(clipboardBytes(REGISTER_X));

    if(clipboardString == NULL) {
      return;
    }

    copyRegisterToClipboardString(REGISTER_X, clipboardString, false);
    guiSetClipboardText(clipboardString);
    free(clipboardString);
  }


  static uint32_t stackClipboardBytes(void) {
    uint32_t bytes = CLIPSTR;                                 // the register names and the statistical sums

    for(calcRegister_t r = LAST_SPARE_REGISTER; r >= REGISTER_X; r--) {
      bytes += clipboardBytes(r);
    }
    return bytes;
  }


  void copyStackRegistersToClipboardString(char *clipboardString, calcRegister_t lastRegist) {
    char *ptr = clipboardString;
    const char *sep = "";

    for(calcRegister_t r = lastRegist; r >= REGISTER_X; r--) {
      ptr += sprintf(ptr, "%s%c = ", sep, letteredRegisterName(r));
      copyRegisterToClipboardString(r, ptr, false);
      ptr = strchr(ptr, '\0');
      sep = CLIPBOARD_LINEBREAK;
    }
  }


  void copyStackRegistersToClipboard(void) {
    char *clipboardString = malloc(stackClipboardBytes());

    if(clipboardString == NULL) {
      return;
    }

    copyStackRegistersToClipboardString(clipboardString, LAST_SPARE_REGISTER);

    guiSetClipboardText(clipboardString);
    free(clipboardString);
  }


  void copyAllRegistersToClipboard(void) {
    uint32_t bytes = stackClipboardBytes();
    char *clipboardString, *ptr;

    for(int32_t regist=99; regist>=0; --regist) {
      bytes += clipboardBytes(regist);
    }
    for(int32_t regist=currentNumberOfLocalRegisters-1; regist>=0; --regist) {
      bytes += clipboardBytes(FIRST_LOCAL_REGISTER + regist);
    }

    clipboardString = malloc(bytes);
    if(clipboardString == NULL) {
      return;
    }
    ptr = clipboardString;

    copyStackRegistersToClipboardString(ptr, LAST_SPARE_REGISTER);

    for(int32_t regist=99; regist>=0; --regist) {
      ptr += strlen(ptr);
      sprintf(ptr, CLIPBOARD_LINEBREAK "R%02d = ", regist);
      ptr += strlen(ptr);
      copyRegisterToClipboardString(regist, ptr, false);
    }

    for(int32_t regist=currentNumberOfLocalRegisters-1; regist>=0; --regist) {
      ptr += strlen(ptr);
      sprintf(ptr, CLIPBOARD_LINEBREAK "R.%02d = ", regist);
      ptr += strlen(ptr);
      copyRegisterToClipboardString(FIRST_LOCAL_REGISTER + regist, ptr, false);
    }

    if(statisticalSumsPointer != NULL) {
      TO_QSPI const char * const StatSumNames[NUMBER_OF_STATISTICAL_SUMS] = {
        /* 0*/ "n             ",
        /* 1*/ STD_SIGMA "(x)          ",
        /* 2*/ STD_SIGMA "(y)          ",
        /* 3*/ STD_SIGMA "(x" STD_SUP_2 ")         ",
        /* 4*/ STD_SIGMA "(x" STD_SUP_2 "y)        ",
        /* 5*/ STD_SIGMA "(y" STD_SUP_2 ")         ",
        /* 6*/ STD_SIGMA "(xy)         ",
        /* 7*/ STD_SIGMA "(ln(x)" STD_CROSS "ln(y))",
        /* 8*/ STD_SIGMA "(ln(x))      ",
        /* 9*/ STD_SIGMA "(ln" STD_SUP_2 "(x))     ",
        /*10*/ STD_SIGMA "(y ln(x))    ",
        /*11*/ STD_SIGMA "(ln(y))      ",
        /*12*/ STD_SIGMA "(ln" STD_SUP_2 "(y))     ",
        /*13*/ STD_SIGMA "(x ln(y))    ",
        /*14*/ STD_SIGMA "(x" STD_SUP_2 "ln(y))    ",
        /*15*/ STD_SIGMA "(ln(y)/x)    ",
        /*16*/ STD_SIGMA "(x" STD_SUP_2 "/y)       ",
        /*17*/ STD_SIGMA "(1/x)        ",
        /*18*/ STD_SIGMA "(1/x" STD_SUP_2 ")       ",
        /*19*/ STD_SIGMA "(x/y)        ",
        /*20*/ STD_SIGMA "(1/y)        ",
        /*21*/ STD_SIGMA "(1/y" STD_SUP_2 ")       ",
        /*22*/ STD_SIGMA "(x" STD_SUP_3 ")         ",
        /*23*/ STD_SIGMA "(x" STD_SUP_4 ")         ",
        /*24*/ "x min         ",
        /*25*/ "x max         ",
        /*26*/ "y min         ",
        /*27*/ "y max         "
      };

      char sumName[40];
      for(int32_t sum=0; sum<NUMBER_OF_STATISTICAL_SUMS; sum++) {
        ptr += strlen(ptr);
        strcpy(sumName, StatSumNames[sum]);

        sprintf(ptr, CLIPBOARD_LINEBREAK "SR%02d = ", sum);
        ptr += strlen(ptr);
        stringToUtf8(sumName, (uint8_t *)ptr);
        ptr += strlen(ptr);
        strcpy(ptr, " = ");
        ptr += strlen(ptr);
        realToString(statisticalSumsPointer + sum, tmpString);
        if(strchr(tmpString, '.') == NULL && strchr(tmpString, 'E') == NULL) {
          strcat(tmpString, ".");
        }
        strcpy(ptr, tmpString);
      }
    }

    guiSetClipboardText(clipboardString);
    free(clipboardString);
  }
#endif // PC_BUILD


  #define cursorCycle 3                      //JM cursor vv
  int8_t cursorBlinkCounter;                 //JM cursor ^^
  void refreshLcd(void) { // This function is called roughly every SCREEN_REFRESH_PERIOD ms from the main loop
    // Cursor blinking
    static bool_t cursorBlink=true;

    if(cursorEnabled) {
      if(++cursorBlinkCounter > cursorCycle) {         //JM cursor vv
        cursorBlinkCounter = 0;
        if(cursorBlink && !checkHP) {
          showGlyph(STD_CURSOR, cursorFont, xCursor, yCursor - checkHPoffset, vmNormal, true, false, false);
        }                                              //JM cursor ^^
        else {
          hideCursor();
        }
        //cursorBlink = !cursorBlink;
      }
    }

    // Function name display
    if(showFunctionNameCounter>0) {
      showFunctionNameCounter -= FAST_SCREEN_REFRESH_PERIOD;
      if(showFunctionNameCounter <= 0) {
        tmpString[0] = 0;
        showFunctionName(ITM_NOP, 0, "SF:R");   // no hide first: the new name covers the same band, and taking the old one
      }                                         //   down would mark that band for a push in between
    }

    // Update date and time
    if(!screenHoldsDrawnPixels && showDateTime()) {        // if not CLLCD, PIXEL, POINT or AGRAPH painted
      dmcpResetAutoOff();
      fnPollTimerApp();
    }
    #if defined(DMCP_BUILD)
      checkBattery();
    #endif // DMCP_BUILD
  }


void execTimerApp(uint16_t timerType) {
  fnTimerStart(TO_TIMER_APP, TO_TIMER_APP, TIMER_APP_PERIOD);
  fnUpdateTimerApp();
}


  void refreshFn(uint16_t timerType) {                        //vv dr - general timeout handler
    if(timerType == TO_FG_LONG) {
      Shft_handler();
    }
    if(timerType == TO_CL_LONG) {
      LongpressKey_handler();
    }
    if(timerType == TO_FG_TIMR) {
      Shft_stop();
    }
    if(timerType == TO_FN_LONG) {
      FN_handler();
    }
    if(timerType == TO_ASM_ACTIVE) {
      if(catalog) {
        resetAlphaSelectionBuffer();
      }
    }
  }                                                           //^^


  void toggle6UnderLines(int16_t y) {
      if((maxfgLines(y) || (getSystemFlag(FLAG_FGLNFUL)))) {
        underline_softkey(0b111111u, y);
      }
      else {
        underline_softkey(0, 3);
      }
  }


  void show_f_jm(void) {
    if(!FN_timeouts_in_progress && calcMode != CM_ASN_BROWSER) {
        toggle6UnderLines(1);
    }
  }


  void show_g_jm(void) {
    if(!FN_timeouts_in_progress && calcMode != CM_ASN_BROWSER) {
        toggle6UnderLines(2);
    }
  }


  void clear_fg_jm(void) {
    if(!FN_timeouts_in_progress) {        //Cancel lines
      underline_softkey(0, 3);
    }
  }

  static inline uint16_t getLine_buffer_bit(int x) {
    return 415-x;
  }


  /* One LCD line of scratch, shared by every temporary overlay.
   *
   * A line is loaded from lcd_buffer, drawn on, and pushed with LCD_write_line. lcd_buffer itself is never written, so a band refresh puts the screen back.
   * The buffer is not re-entrant: no overlay draws from inside another one.
   */
  #define FUNC_FRAME_MARGIN 8                                  // blank columns between a framed box's left edge and the first glyph

  static uint8_t lcdLineBuf[LCD_LINE_BUF_SIZE];

  static void lineLoad(uint16_t row) {
    memcpy(lcdLineBuf, &lcd_buffer[52 * row], 52);           // 52 and not LCD_LINE_BUF_SIZE: the two bytes beyond are the next line's header
  }

  static inline void lineFlush(void) {
    LCD_write_line(lcdLineBuf);
  }

  static inline void lineSetBlackPixel(uint16_t x) {
    if(x < SCREEN_WIDTH) {
      uint16_t b = getLine_buffer_bit(x);
      lcdLineBuf[b >> 3] &= ~(1u << (b & 7u));
    }
  }


  static inline void lineSetPixelBit(uint16_t x, uint8_t bit) {   // writes a bit value, not a colour: for a pattern defined against the pixels already there
    if(x < SCREEN_WIDTH) {
      uint16_t b = getLine_buffer_bit(x);
      if(bit) {
        lcdLineBuf[b >> 3] |= 1u << (b & 7u);
      }
      else {
        lcdLineBuf[b >> 3] &= ~(1u << (b & 7u));
      }
    }
  }

  static void lineSetWhiteRange(uint16_t x0, uint16_t x1) {
    if(x1 > SCREEN_WIDTH) {
      x1 = SCREEN_WIDTH;
    }
    while(x0 < x1) {
      uint16_t b = getLine_buffer_bit(x0++);
      lcdLineBuf[b >> 3] |= 1u << (b & 7u);
    }
  }


  uint16_t yUnderlined = 3;
  void underline_softkey(uint16_t xSoftkeyMask, uint16_t ySoftkey) {
    if(calcMode == CM_REGISTER_BROWSER || calcMode == CM_FLAG_BROWSER || calcMode == CM_FONT_BROWSER || (!getSystemFlag(FLAG_FGLNFUL) && !getSystemFlag(FLAG_FGLNLIM))  ) {
      return;
    }
    xSoftkeyMask &= (GRAPHMODE ? 0b000011u : 0b111111u);
    bool_t greyType = getSystemFlag(FLAG_FGGR);
    uint8_t lineCount, maxLine;
    lineCount = greyType ? SOFTMENU_HEIGHT - 3 : 3;
    if(yUnderlined <= 2) {
      maxLine = 239 - SOFTMENU_HEIGHT * (yUnderlined);
      // reset display to the buffer without shade
      lcd_refresh_lines (maxLine-lineCount, lineCount);
    }
    yUnderlined = ySoftkey;
    if(ySoftkey > 2) {
      return;
    }
    uint8_t xBg[6], xIndex, line;
    uint16_t j, buff_bit, colIncrease = greyType ? 5 : 2;
    maxLine = 238 - SOFTMENU_HEIGHT * (ySoftkey);
    // Get current background from corner pixels
    for(xIndex = 0;xIndex < 6; xIndex++) {
      buff_bit = getLine_buffer_bit(KEY_X[xIndex]+1);
      xBg[xIndex] = (lcd_buffer[52 * (maxLine+1) + buff_bit/8]>>mod(buff_bit, 8)) & 1u;
    }
    // Draw shade pattern without changing lcd_buffer
    for(line = maxLine - lineCount + 1; line <= maxLine; line++) {
      lineLoad(line);
      for(xIndex = 0; xIndex < 6; xIndex++) {
        if(xSoftkeyMask>>xIndex & 1u) {
          j = KEY_X[xIndex] + 1;
          j += greyType ? mod(2*line-j, 5) : mod(j+line, 2);
          for(; j < KEY_X[xIndex + 1]; j += colIncrease) {
            lineSetPixelBit(j, !xBg[xIndex]);             // the complement of the key face, whichever bit value that is
          }
        }
      }
      lineFlush();
    }
  }


#define FUNC_FRAME_Y (Y_POSITION_OF_REGISTER_T_LINE + 5)


  static void hideFuncName(void) {
    uint16_t line;
    for(line = FUNC_FRAME_Y; line < FUNC_FRAME_Y + STANDARD_FONT_HEIGHT + 1; line++) {
      lcd_line_addr(line);                                   // no push here: the next lcd_refresh takes the band out
    }
  }

  /* Function name, drawn straight to the LCD. */
  void drawFuncName(const char *str) {
    uint16_t xStart = funcNameOffset_x;
    uint16_t y = FUNC_FRAME_Y;
    const glyph_t *ellipsis = standardFont.glyphs + findGlyphExact(&standardFont, charCodeFromString(STD_ELLIPSIS, NULL));
    uint16_t xLimit = SCREEN_WIDTH - FUNC_FRAME_MARGIN - ellipsis->colsBeforeGlyph - ellipsis->colsGlyph;   // an ellipsis starting at or before this fits in the box

    if(y + STANDARD_FONT_HEIGHT >= SCREEN_HEIGHT) {           // the bottom row of the box is the one that has to fit, not the top row
      return;
    }

    for(uint16_t yRel = 0; yRel < STANDARD_FONT_HEIGHT + 1; yRel++) {
      uint16_t offset = 0, xPos = xStart + FUNC_FRAME_MARGIN, lastColsAfter = 0;

      lineLoad(y + yRel);
      while(str[offset] != 0) {
        int16_t glyphId = findGlyphExact(&standardFont, charCodeFromString(str, &offset));
        if(glyphId < 0) {
          continue;                                          // unknown code point: skipped
        }
        const glyph_t *glyph = standardFont.glyphs + glyphId;
        uint16_t advance = glyph->colsBeforeGlyph + glyph->colsGlyph + glyph->colsAfterGlyph;
        if(xPos + advance > xLimit) {                        // no room for this glyph and an ellipsis after it: the ellipsis goes here and ends the name
          glyph = ellipsis;
          advance = glyph->colsBeforeGlyph + glyph->colsGlyph + glyph->colsAfterGlyph;
          offset = stringByteLength(str);
        }
        int16_t row     = yRel - 1 - glyph->rowsAboveGlyph;

        lineSetWhiteRange(xPos, xPos + advance);
        if(row >= 0 && row < (uint16_t)(glyph->rowsGlyph)) {
          const uint8_t *data = (const uint8_t *)glyph->data + row * ((glyph->colsGlyph + 7) >> 3);
          for(uint16_t col = 0; col < glyph->colsGlyph; col++) {
            if(data[col >> 3] & (0x80u >> (col & 7u))) {
              lineSetBlackPixel(xPos + glyph->colsBeforeGlyph + col);
            }
          }
        }
        xPos += advance;
        lastColsAfter = glyph->colsAfterGlyph;
      }
      xPos += FUNC_FRAME_MARGIN - lastColsAfter;                // the last glyph's letter spacing is not part of the box
      if(xPos - xStart < FUNC_FRAME_MIN_WIDTH) {                // a short name keeps the box at the minimum, and the width the name does not cover is blanked here,
        lineSetWhiteRange(xPos - FUNC_FRAME_MARGIN, xStart + FUNC_FRAME_MIN_WIDTH - FUNC_FRAME_MARGIN);   //   because only the glyph cells and the two margins are
        xPos = xStart + FUNC_FRAME_MIN_WIDTH;                   //   cleared to blank part of the register line showing through the widened box
      }
      if(yRel == 0 || yRel == STANDARD_FONT_HEIGHT) {          // the top row and the bottom row
        uint16_t fx;
        for(fx = xStart; fx < xPos; fx++) {
          lineSetBlackPixel(fx);
        }
      }
      else {
        lineSetBlackPixel(xStart);
        lineSetWhiteRange(xStart + 1, xStart + FUNC_FRAME_MARGIN);
        lineSetWhiteRange(xPos - FUNC_FRAME_MARGIN, xPos - 1);
        lineSetBlackPixel(xPos - 1);
      }
      lineFlush();
    }
    functionNameOnScreen = true;
  }


  void FN_handler_StepToF(uint32_t time) {
    shiftF = true;        //S_shF();                  //   New shift state
    shiftG = false;
    showShiftState();
    if(calcMode != CM_PEM) {
      refreshRegisterLineRestoreT(); //clearRegisterLine(Y_POSITION_OF_REGISTER_T_LINE - 4, REGISTER_LINE_HEIGHT); //JM FN clear the previous shift function name
    }
    char *varCatalogItem = "SF:F";
    int16_t Dyn = nameFunction(FN_key_pressed-37, shiftF, shiftG);
    if(dynamicMenuItem > -1 && !DEBUGSFN) {
      varCatalogItem = dynmenuGetLabel(dynamicMenuItem);
    }
    showFunctionName(Dyn, 0, varCatalogItem);
    FN_timed_out_to_RELEASE_EXEC = true;
    underline_softkey(1<<(FN_key_pressed-38), 1);
    fnTimerStart(TO_FN_LONG, TO_FN_LONG, time);          //dr
  }


  void FN_handler_StepToG(uint32_t time) {
    shiftF = false;
    shiftG = true;
    showShiftState();
    if(calcMode != CM_PEM) {
      refreshRegisterLineRestoreT(); //clearRegisterLine(Y_POSITION_OF_REGISTER_T_LINE - 4, REGISTER_LINE_HEIGHT); //JM FN clear the previous shift function name
    }
    char *varCatalogItem = "SF:G";
    int16_t Dyn = nameFunction(FN_key_pressed-37, shiftF, shiftG);
    if(dynamicMenuItem > -1 && !DEBUGSFN) {
      varCatalogItem = dynmenuGetLabel(dynamicMenuItem);
    }
    showFunctionName(Dyn, 0, varCatalogItem);
    FN_timed_out_to_RELEASE_EXEC = true;
    underline_softkey(1<<(FN_key_pressed-38), 2);
    fnTimerStart(TO_FN_LONG, TO_FN_LONG, time);          //dr
  }


  void FN_handler_StepToNOP(void) {
    if(calcMode != CM_PEM) {
      refreshRegisterLineRestoreT(); //clearRegisterLine(Y_POSITION_OF_REGISTER_T_LINE - 4, REGISTER_LINE_HEIGHT); //JM FN clear the previous shift function name
    }
    showFunctionName(ITM_NOP, 0, "SF:N");
    FN_timed_out_to_NOP_or_Executed = true;
    underline_softkey(1<<(FN_key_pressed-38), 3);   //  Purposely select row 3 which does not exist, just to activate the 'clear previous line'
    FN_timeouts_in_progress = false;
    fnTimerStop(TO_FN_LONG);                                      //dr
  }


  void FN_handler(void) {                     //JM FN LONGPRESS vv Handler FN Key shift longpress handler
                                              //   Processing cycles here while the key is pressed, that is, after PRESS #1, waiting for RELEASE #2
    if((FN_state == ST_1_PRESS1 || FN_state == ST_3_PRESS2) && FN_timeouts_in_progress && (FN_key_pressed != 0) && !IS_BASEBLANK_(softmenuStack[0].softmenuId) ) {
      if(fnTimerGetStatus(TO_FN_LONG) == TMR_COMPLETED) {
        FN_handle_timed_out_to_EXEC = false;
        if(!shiftF && !shiftG) {                              //From No_Shift State 1
          if(LongPressF == RBX_F1234) {
            FN_handler_StepToF(TIME_FN_1234_F_TO_G);           //To F State 2
          }
          else if(LongPressF == RBX_F124) {
            FN_handler_StepToF(TIME_FN_124_F_TO_NOP);            //To F State 2
          }
          else if(LongPressF == RBX_F14) {
            FN_handler_StepToNOP();                           //To NOP State 4
          }

          #if defined(FN_TIME_DEBUG1)
            printf("Handler 1, KEY=%d =%i\n", FN_key_pressed, nameFunction(FN_key_pressed-37, shiftF, shiftG));
          #endif // FN_TIME_DEBUG1
        }
        else if(shiftF && !shiftG) {                          //From F State 2
          if(LongPressF == RBX_F1234) {
            FN_handler_StepToG(TIME_FN_1234_G_TO_NOP);            //To G State 3
          }
          else if(LongPressF == RBX_F124) {
            FN_handler_StepToNOP();                           //To NOP State 4
          }
          #if defined(FN_TIME_DEBUG1)
            printf("Handler 2, KEY=%d =%i\n", FN_key_pressed, nameFunction(FN_key_pressed-37, shiftF, shiftG));
          #endif // FN_TIME_DEBUG1
        }
        else if((!shiftF && shiftG) || (shiftF && shiftG)) {  //From G: 3 (or illegal state FG)
          FN_handler_StepToNOP();                             //To NOP State 4
          #if defined(FN_TIME_DEBUG1)
            printf("Handler 3, KEY=%d =%i\n", FN_key_pressed, nameFunction(FN_key_pressed-37, shiftF, shiftG));
          #endif // FN_TIME_DEBUG1
        }
      }
    }
  }


#if defined(OPTION_LONGPRESS_CFG)   // only when allowed by OPTION_LONGPRESS_CFG
  static void _assignLongPressKey(int keyCode) {
    char kc[4] = {};
    kc[0] = (keyCode / 10) + '0';
    kc[1] = (keyCode % 10) + '0';
    kc[2] = 0;
    shiftF = false;
    shiftG = true;
    assignToKey(kc);
    itemToBeAssigned = 0;
    leaveTamModeIfEnabled();
    keyActionProcessed = true;
    calcMode = previousCalcMode;
    shiftF = shiftG = false;
  }

  void _executeItem(int16_t item, int keyCode) {
    char *funcParam = "";

    keyStateCode = (getSystemFlag(FLAG_ALPHA) ? 3 : 0) + 2;
    funcParam = (char *)getUserKeyLabelString(keyCode * 6 + keyStateCode);
    if(item == ITM_RCL && getSystemFlag(FLAG_USER) && funcParam[0] != 0) {
      calcRegister_t var = findNamedVariable(funcParam);
      if(var != INVALID_VARIABLE) {
        if(calcMode == CM_PEM) {  // Insert user variable recall in program
          insertUserItemInProgram(item, funcParam);
        }
        else {                    // Execute item
          reallyRunFunction(item, var);
        }
      }
      else {
        displayCalcErrorMessage(ERROR_UNDEF_SOURCE_VAR, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
           sprintf(errorMessage, "string '%s' is not a named variable", funcParam);
           moreInfoOnError("In function _executeItem:", errorMessage, NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
    }
    else if(item == ITM_XEQ && getSystemFlag(FLAG_USER) && funcParam[0] != 0) {
      calcRegister_t label = findNamedLabel(funcParam, GLOBAL_LABELS);
      if(label != INVALID_VARIABLE) {
        if(calcMode == CM_PEM) {  // Insert user program call in program
          insertUserItemInProgram(item, funcParam);
        }
        else {                    // Execute item
          reallyRunFunction(item, label);
        }
      }
      else {
        displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            sprintf(errorMessage, "string '%s' is not a named label", funcParam);
            moreInfoOnError("In function _executeItem:", errorMessage, NULL, NULL);
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
    }
    #if defined(OPTION_UNIT_ALGEBRA)
    else if(item == ITM_UNITOP && getSystemFlag(FLAG_USER) && funcParam[0] != 0) {
      unitOpRunAssigned(funcParam);
    }
    #endif // OPTION_UNIT_ALGEBRA
    else {
      runFunction(item);
    }
  }
#endif // OPTION_LONGPRESS_CFG


  static void clearShiftTemporaryIndications(bool_t condition) {
    if(isShift(currentKeyCode) && (temporaryInformation != TI_NO_INFO) && condition) {
      temporaryInformation = TI_NO_INFO;
      screenUpdatingMode &= ~(SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_STATUSBAR);
      refreshScreen(1311);
    }
  }

  void Shft_handler() {
    if(Shft_LongPress_f_g) {
      if(fnTimerGetStatus(TO_FG_LONG) == TMR_COMPLETED) {
        Shft_LongPress_f_g = false;
        fnTimerStop(TO_3S_CTFF);
        fnTimerStop(TO_FG_LONG);
      #if defined(OPTION_LONGPRESS_CFG)   // only when allowed by OPTION_LONGPRESS_CFG
        int keyCode;

        int16_t item;
        if((shiftF || shiftG)                                                           // this is for R47 ShiftF or shiftG, adding long press assignments - DL 2025/12/03
            && !GRAPHMODE && (calcMode != CM_EIM) && (calcMode != CM_MIM)) {  // f and g longpress temporarily disabled in EIM and MIM
          //leaveTamModeIfEnabled();
          keyCode = (shiftF ? 10 : 11);  // R47 'f' or 'g' keyCode
          calcKey_t *key = kbd_usr + keyCode;
          item = key->gShifted;
          if((calcMode == CM_ASSIGN) && (itemToBeAssigned !=0)) {
            if(previousCalcMode != CM_AIM) {   // No long press assignments in AIM
              _assignLongPressKey(keyCode);
            }
            shiftF = 0;
            shiftG = 0;
          }
          else if(tam.alpha || !tam.mode){
            if(calcMode == CM_NIM && item != ITM_ms && item != ITM_CC && item != ITM_op_j && item != ITM_op_j_pol && item != ITM_dotD
               && item != ITM_HASH_JM && item != ITM_toINT && item != ITM_BACKSPACE && indexOfItems[item].func != addItemToBuffer) {
              delayCloseNim = false;
              closeNim();
              screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
            }
            //USER mode
            if(getSystemFlag(FLAG_USER) && (calcMode != CM_AIM) && (calcMode != CM_EIM) && !getSystemFlag(FLAG_ALPHA) && (item > 0)) {
              if((calcMode == CM_NIM  || (calcMode == CM_PEM && aimBuffer[0] != 0 && !getSystemFlag(FLAG_ALPHA)))
                  && (item == ITM_HASH_JM || item == ITM_toINT )) {
                clearShiftTemporaryIndications(shiftG || shiftF);
                processKeyAction(item);
              }
              else if(calcMode != CM_PEM && indexOfItems[item].func == addItemToBuffer) {
                clearShiftTemporaryIndications(shiftG || shiftF);
                addItemToNimBuffer(item);
              }
              else {
                clearShiftTemporaryIndications((item != ITM_SNAP) && (shiftG || shiftF));
                _executeItem(item, keyCode);
              }
            }
            else { //non-USER mode
              clearShiftTemporaryIndications(shiftG || shiftF);
              char *funcParam = "";
              keyStateCode = (getSystemFlag(FLAG_ALPHA) ? 3 : 0) + 2;
              funcParam = (char *)getUserKeyLabelString(keyCode * 6 + keyStateCode);
              setCurrentUserMenu(item, funcParam);
              if(shiftF) {
                if(getSystemFlag(FLAG_ALPHA) && ((currentMenu() == -MNU_MyAlpha) || (currentMenu() == -MNU_AIMCATALOG) || isAlphabeticSoftmenu())) {
                  popSoftmenu();
                }
                //showSoftmenu((calcMode == CM_AIM) || ((calcMode == CM_ASSIGN) && (previousCalcMode == CM_AIM)) || tam.alpha ? -MNU_ALPHA :
                //             (getSystemFlag(FLAG_USER) && (key->gShifted != ITM_NULL) ? key->gShifted : -MNU_HOME));

                if(tam.alpha) {
                  showSoftmenu(-MNU_TAMALPHA);
                }
                else if((calcMode == CM_AIM) || getSystemFlag(FLAG_ALPHA) || ((calcMode == CM_ASSIGN) && (previousCalcMode == CM_AIM))) {
                  showSoftmenu(-MNU_ALPHA);
                }
                else if(getSystemFlag(FLAG_USER) && (key->gShifted != ITM_NULL)) {
                  showSoftmenu(key->gShifted);
                }
                else {
                  showSoftmenu(-MNU_HOME);
                }
                showSoftmenuCurrentPart();
              }
              else {
                bool_t baseOverrideOnce = true;
                BASE_OVERRIDEONCE = baseOverrideOnce;
                if((calcMode == CM_AIM) || getSystemFlag(FLAG_ALPHA) || ((calcMode == CM_ASSIGN) && (previousCalcMode == CM_AIM)) || tam.alpha) {
                  showSoftmenu(-MNU_MyAlpha);
                }
                else if(getSystemFlag(FLAG_USER) && (key->gShifted != ITM_NULL)) {
                  showSoftmenu(key->gShifted);
                }
                else if(getSystemFlag(FLAG_BASE_MYM) || getSystemFlag(FLAG_BASE_HOME)) {
                  showSoftmenu(-MNU_MyMenu);
                }
                else {
                  baseOverrideOnce = false;
                  BASE_OVERRIDEONCE = baseOverrideOnce;
                  fnExitAllMenus(0);               // If MyMb and HOMEb are both clear, return to the blank base menu display
                }
                BASE_OVERRIDEONCE = baseOverrideOnce;
                showSoftmenuCurrentPart();
                BASE_OVERRIDEONCE = baseOverrideOnce;            //for upcoming refresh*
              }
            }
          }
          else if(tam.mode && indexOfItems[item].func == addItemToBuffer) {
            addItemToBuffer(item);
          }
          shiftF = 0;
          shiftG = 0;
          screenUpdatingMode = SCRUPD_AUTO;
          refreshScreen(23);
        }
      #endif // OPTION_LONGPRESS_CFG
        shiftF = 0;
        shiftG = 0;
        showShiftState();
        if((calcMode == CM_AIM) || (calcMode == CM_EIM)) {
          calcModeAimGui();
        }
      }
    }
    else if(Shft_timeouts) { //fg longpress
      clearShiftTemporaryIndications(shiftG);                     //clear TI when arriving here, when longpress is timed out, and clear while on g
      if(fnTimerGetStatus(TO_FG_LONG) == TMR_COMPLETED) {
        fnTimerStop(TO_3S_CTFF);
        if(!shiftF && !shiftG) {
          shiftF = true;
          fnTimerStart(TO_FG_LONG, TO_FG_LONG, JM_TO_FG_LONG);
          showShiftState();
        }
        else if(shiftF && !shiftG) {
          shiftG = true;
          shiftF = false;
          fnTimerStart(TO_FG_LONG, TO_FG_LONG, JM_TO_FG_LONG);
          showShiftState();
        }
        else if((!shiftF && shiftG) || (shiftF && shiftG)) {
          Shft_timeouts = false;
          resetShiftState();                                       //force into no shift state, i.e. to wait
          if((calcMode == CM_ASSIGN) && (itemToBeAssigned !=0)) {
            #if defined(OPTION_LONGPRESS_CFG)   // only when allowed by OPTION_LONGPRESS_CFG
              int keyCode = (calcModel == USER_R47bk_fg) ? 11 : (calcModel == USER_R47fg_bk || calcModel == USER_R47fg_g) ? 10 : (calcModel == USER_C47 || calcModel == USER_DM42) ? 27 : 9999;
              //shiftF = 1;
              if(previousCalcMode != CM_AIM) {   // No long press assignments in AIM
                _assignLongPressKey(keyCode);
              }
            #endif // OPTION_LONGPRESS_CFG
            shiftF = 0;
            shiftG = 0;
            screenUpdatingMode = SCRUPD_AUTO;
            refreshScreen(23);
          }
          else {
            openHOMEorMyM(keypress_long_f);
          }
        }
      }
    }
  }


//longpress DOT function during AIM EIM and PEM alpha:

//2.  2025-08-02
//All currentKeyCode checking below should be replaced with last item checking.
//  Although it does not really matter because this section is for non-assignable, i.e. hardware keys

//3. 2025-08-02
// The 'exclude ENTER and BACKSPACE' section below has UP and DN longpress added. This must be checked anyway in PEM.
//   ... || (calcMode == CM_PEM && getSystemFlag(FLAG_ALPHA) && !tam.mode) to be added to 'if((calcMode == CM_AIM || calcMode == CM_EIM) &&'



  void LongpressKey_handler() {
    if(fnTimerGetStatus(TO_CL_LONG) == TMR_COMPLETED) {
      if(JM_auto_longpress_enabled != 0) {
        char *funcParam;
        int keyStateCode = (getSystemFlag(FLAG_ALPHA) ? 3 : 0) + ((LongPressM == RBX_M124) ? 1 : longpressDelayedkey3 ? 1 : 2);
        funcParam = (char *)getUserKeyLabelString(currentKeyCode * 6 + keyStateCode);

#if defined(OPTION_EEX_PREFIX)
        if(JM_auto_longpress_enabled == -MNU_EEXPFX) {   //JM EEX SI prefix menu opens on the timeout, no preview label and no NOP stage, as the R47 f/g key long press
          JM_auto_longpress_enabled = 0;
          longpressDelayedkey2 = 0;
          longpressDelayedkey3 = 0;
          hideFunctionName();
          showSoftmenu(-MNU_EEXPFX);
          screenUpdatingMode = SCRUPD_AUTO;
          refreshScreen(1216);
          return;
        }
#endif // OPTION_EEX_PREFIX

        if(calcMode == CM_NORMAL && programRunStop == PGM_STOPPED && (isArrowUp(currentKeyCode))) {
          aimBuffer[0] = 0;
          fnSkip(0);
          hideFunctionName();
          if(JM_auto_longpress_enabled == ITM_NOP) {
            FN_timeouts_in_progress = false;
            fnTimerStop(TO_FN_LONG);
            return; //do not restart timer
          }
        }
        else if(calcMode == CM_NORMAL && programRunStop == PGM_SINGLE_STEP && (isArrowDown(currentKeyCode))) {
          programRunStop = PGM_STOPPED;
          hideFunctionName();
          if(JM_auto_longpress_enabled == ITM_NOP) {
            FN_timeouts_in_progress = false;
            fnTimerStop(TO_FN_LONG);
            return; //do not restart timer
          }
        }
        else if(calcMode == CM_NORMAL && (programRunStop == PGM_STOPPED || programRunStop == PGM_SINGLE_STEP) && currentKeyCode == 35) { //R/S
          hideFunctionName();
          lastKeyItemDetermined = 0;
          if(JM_auto_longpress_enabled == ITM_NOP) {
            FN_timeouts_in_progress = false;
            fnTimerStop(TO_FN_LONG);
            return; //do not restart timer
          }
        }

        //printf("LongpressKey_handler = %d %s currentKeyCode=%d\n",JM_auto_longpress_enabled, indexOfItems[abs(JM_auto_longpress_enabled)].itemCatalogName, currentKeyCode);
        if((calcMode == CM_AIM || calcMode == CM_EIM || tam.alpha || inNimUnitPart()) && !( (currentKeyCode == 16 || currentKeyCode == 12)) && JM_auto_longpress_enabled != ITM_CLRMOD && JM_auto_longpress_enabled > 0) {  //using keyboard positions, as these cannot be re-assigned. It should not work with re-assigned keys on different places.
                                                                 // Exclude  BACKSP                   ENTER
          if(JM_auto_longpress_enabled == ITM_NOP) {
            return;
          }
          if(isArrowUp(currentKeyCode) || isArrowDown(currentKeyCode)) {
            // stub for code to process on up1/down longpress
            return;
          }

          #if defined(OPTION_UNIT_ALGEBRA)
            if(inNimUnitPart()) {                                                // EXIT, 0 and R/S type nothing on the press, and in PEM a glyph is typed by the program editor
              if(stringByteLength(aimBuffer) > nimUnitLengthWhenPressed) {
                fnKeyBackspace(NOPARAM);
              }
              if(calcMode == CM_PEM) {
                addStepInProgram(JM_auto_longpress_enabled);
              }
              else {
                addItemToBuffer(JM_auto_longpress_enabled);
              }
            }
            else
          #endif // OPTION_UNIT_ALGEBRA
          {
            fnKeyBackspace(NOPARAM);
            addItemToBuffer(JM_auto_longpress_enabled);
          }
          FN_timeouts_in_progress = false;
          fnTimerStop(TO_FN_LONG);
          if(calcMode == CM_AIM) {
            refreshRegisterLine(AIM_REGISTER_LINE);   //TO DISPLAY KEYPRESS DIRECTLY AFTER PRESS, NOT ONLY UPON RELEASE
          }
          else if(calcMode == CM_EIM || tam.alpha || inNimUnitPart()) {                // the unit part: the letter typed on the press gives way to the g-row glyph
            screenUpdatingMode &= ~(SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME);
            refreshScreen(1312);
          }
          return;
        }
        else if((funcParam[0] != 0) && ((JM_auto_longpress_enabled == -MNU_DYNAMIC) || (JM_auto_longpress_enabled == ITM_XEQ) || (JM_auto_longpress_enabled == ITM_RCL) || (JM_auto_longpress_enabled == ITM_UNITOP))) { // For user menu, prog, variable or unit cell a-feirassignment
          showFunctionName(JM_auto_longpress_enabled, JM_TO_CL_LONG + 50, funcParam);     //Add a marginal amout of time to prevent racing of end conditions.
        }
        else if(funcParam[0] == 0 && (JM_auto_longpress_enabled == ITM_XEQ || JM_auto_longpress_enabled == ITM_GTO)) {  //from KEYA-F longpress
          showFunctionName(JM_auto_longpress_enabled, JM_TO_CL_LONG + 50, funcParam);     //Add a marginal amout of time to prevent racing of end conditions.
        }
        else {
          showFunctionName(JM_auto_longpress_enabled, JM_TO_CL_LONG + 50, "SF:LL");     //Add a marginal amout of time to prevent racing of end conditions.
        }
        JM_auto_longpress_enabled = 0;                                       //showFunctionName must not time out longer than the timer that is started below

        //Setup up next long press activation possibility
        if(longpressDelayedkey2) {
          JM_auto_longpress_enabled = longpressDelayedkey2;
          longpressDelayedkey2 = 0;
        }
        else if(longpressDelayedkey3) {
          JM_auto_longpress_enabled = longpressDelayedkey3;
          longpressDelayedkey3 = 0;
        }
        else {
          JM_auto_longpress_enabled = ITM_NOP;
        }
        if(JM_auto_longpress_enabled) {
          fnTimerStart(TO_CL_LONG, TO_CL_LONG, JM_TO_CL_LONG);
        }
      }
    }
  }


  void Shft_stop() {
    Shft_timeouts = false;
    resetShiftState();                        //force into no shift state, i.e. to wait
  }


  //JM: If maxiC is set, then, if a glyph is not found in numericfont, it will be fetched and enlarged from standardfont
  uint8_t  combinationFonts = combinationFontsDefault;
  uint8_t  miniC = 0;                                                              //JM miniature letters
  uint8_t  maxiC = 0;                                                              //JM ENLARGE letters. Use Numericfont & combinationFontsDefault=2;
  bool_t   noShow = false;                                                         //JM
#if defined(OPTION_ATEXT)
  bool_t   allowGramodInShowString = false;                                        // GRMOD sets the glyph cell clear and the pixel operation
  uint32_t lastShowStringY = 0;                                                    // top y of the last line of the last line feed string
#else // !OPTION_ATEXT
  #define allowGramodInShowString false
#endif // OPTION_ATEXT
#if defined(OPTION_ATEXT_FONTS)
  uint8_t  aTextLineHeight = 20;                                                   // y-pixels from one line to the next of the font GRFNT selects
  bool_t   aTextBold = false;                                                      // the bold numeric font GRFNT selects, used in place of the BOLD setting
  #define NUMERIC_BOLD (allowGramodInShowString ? aTextBold : getSystemFlag(FLAG_BOLD))
#else // !OPTION_ATEXT_FONTS
  #define NUMERIC_BOLD getSystemFlag(FLAG_BOLD)
#endif // OPTION_ATEXT_FONTS
  uint8_t  displaymode = stdNoEnlarge;


uint16_t str2dec(char* ch) {
  //uint16_t ll = ch[1], hh = ch[0],
  uint16_t res = (uint8_t)ch[1] + (((uint8_t)ch[0]) << 8);
  //printf("= %u *256+ %u = %u\n", (uint8_t)hh, (uint8_t)ll, (uint16_t)res);
return res;
}

//bool_t ratherUseEnlargement(uint16_t charCode) {
//  return ((bool_t) (
//    ((charCode >= str2dec(STD_SUP_BOLD_f)) && (charCode <= str2dec(STD_SUP_BOLD_h))) ||
//    ( charCode == str2dec(STD_SUP_BOLD_r)) ||
//    ( charCode == str2dec(STD_SUP_BOLD_x)) ||
//
//    ((charCode >= str2dec(STD_SUB_f)) && (charCode <= str2dec(STD_SUB_h))) ||
//    ( charCode == str2dec(STD_SUB_r)) ||
//    ( charCode == str2dec(STD_SUB_t))
//    ));
//}


  uint8_t  boldString = 0;
  uint8_t  compressString = 0;
  uint8_t  raiseString = 0;

  /* Draws the 32 columns of a glyph row, 24 columns to a bitblt24, cut at the right edge of the screen.
   *
   * \param[in] x      uint32_t Screen column of bit 31 of bits
   * \param[in] y      uint32_t Screen row
   * \param[in] bits   uint32_t The pixels, column x in bit 31
   * \param[in] bltOp  int      BLT_OR for black pixels, BLT_ANDN for white ones
   */
  static void _showGlyphRow(uint32_t x, uint32_t y, uint32_t bits, int bltOp) {
    while(bits != 0 && x < SCREEN_WIDTH) {
      uint32_t dx = min(24, SCREEN_WIDTH - x);
      bitblt24(x, dx, y, bits >> (32 - dx), bltOp, BLT_NONE);
      bits <<= 24;
      x += 24;
    }
  }

  uint32_t showGlyphCode(uint16_t charCode, const font_t *font, uint32_t x, uint32_t y, videoMode_t videoMode, bool_t showLeadingCols, bool_t showEndingCols, bool_t noPreClear) {
    uint32_t col, row, xGlyph, endingCols;
    int32_t  glyphId;
    uint8_t  byte;
    int8_t   *data;
    const glyph_t *glyph;

    if(charCode == STD_NOCHAR) {
      return x; //This is special usage of the 01 ASCII code, to ignore the code and return with nothing printed
    }

    uint8_t mini = miniC;                                     //JM 1 while a standard font glyph replaces one the tiny font lacks, which halves it in both axes
    if(font == &tinyFont && findGlyphExact(font, charCode) < 0) {   //findGlyph aliases a tiny font miss to glyph 0, so the exact probe is the one that finds the gap
      int16_t stdId = findGlyphExact(&standardFont, charCode);
      if(stdId >= 0 && standardFont.glyphs[stdId].colsGlyph > 0) {  //only a glyph with ink is worth compressing; leaving blanks alone keeps the number separators
        font = &standardFont;
        mini = 1;
      }
    }

    bool_t enlarge = false;                                   //JM ENLARGE vv
    if(combinationFonts == stdnumEnlarge || combinationFonts == numHalf) {
      if(maxiC == 1 && font == &numericFont) {                //JM allow enlargements
        glyphId = findGlyph(font, charCode);
        //printf("DDDDDD %d %d --- %u\n",glyphId, charCode, ratherUseEnlargement(charCode));
        if(glyphId < 0) {// || ratherUseEnlargement(charCode)) {           //JM if there is not a large glyph, enlarge the small letter
          enlarge = true;
          font = &standardFont;
        }
      }
    }
    else if(combinationFonts == 1) {
      if(maxiC == 1 && font == &standardFont) {                //JM allow enlargements
        enlarge = true;
      }                                                       //JM ENLARGE ^^
    }

    #if !defined(GENERATE_CATALOGS)
      if(checkHP && font == &numericFont && HPFONT) {
        charCodeHPReplacement(&charCode);
      }
    #endif //!GENERATE_CATALOGS

    glyph = NULL;

    if(NUMERIC_BOLD && font == &numericFont) {                             // bold is offered for the numeric font only; standardFont and every other caller path are completely unaffected
      int16_t boldId = findGlyphExact(&numericFontBold, charCode);     // exact probe into the separate bold font; a miss returns -1 so it can never alias glyph index 0
      if(boldId >= 0) {
        glyph = (numericFontBold.glyphs) + boldId;                     // draw from the bold font but keep font == &numericFont so the numDouble / HP logic below reads the right identity
      }
    }

    if(glyph == NULL) {                                                // no bold variant for this code, or bold disabled: the original lookup runs exactly as before
      glyphId = findGlyph(font, charCode);
      if(glyphId >= 0) {
        glyph = (font->glyphs) + glyphId;
      }
      else if(glyphId == -1) {
        generateNotFoundGlyph(-1, charCode);
        glyph = &glyphNotFound;
      }
      else if(glyphId == -2) {
        generateNotFoundGlyph(-2, charCode);
        glyph = &glyphNotFound;
      }
      else {
        glyph = NULL;
      }
    }

    if(glyph == NULL) {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgValueReturnedByFindGlyph], "showGlyphCode", glyphId);
      displayBugScreen(errorMessage);
      return 0;
    }

    int32_t yy = (int32_t)y; //get unsigned integer that was negative, back to signed integer negative
    data = (int8_t *)glyph->data;
    uint32_t y0 = y;                                                   //JMmini 0-reference
    xGlyph      = showLeadingCols ? glyph->colsBeforeGlyph : 0;
    endingCols  = showEndingCols ? glyph->colsAfterGlyph : 0;

    bool_t numDouble = font == &numericFont && checkHP && temporaryInformation == TI_NO_INFO; //&& charCodeFromString(STD_MODE_G, 0)!=charCode && charCodeFromString(STD_MODE_G, 0)!=charCode; //this also triggers the vertical doubling
    uint16_t doubling = numDouble ? DOUBLING : DOUBLINGBASEX;      //this is the horizontal factor, 8 is normal, so 16 is double
    uint32_t xEnd = x + boldString + (((doubling * (xGlyph + glyph->colsGlyph + endingCols)) >> mini) >> 3);        //JMmini
    if(noShow) {
      return xEnd;
    }

    // Clearing the space needed by the glyph
    bool_t rep_enlarge = numDouble || (enlarge && combinationFonts != 0);                //JM ENLARGE
    uint32_t yNewMaxDx = (rep_enlarge ? 2 : 1) * (((glyph->rowsAboveGlyph + glyph->rowsGlyph + glyph->rowsBelowGlyph) >> mini) - (rep_enlarge ? 4 : 0));
    if(!noPreClear && !(allowGramodInShowString && graMod != 1 && graMod != 4)) {
      // a reverse video box also covers the bold column
      lcd_fill_rect(x, max(0, yy), ((uint32_t)(doubling * ((xGlyph + glyph->colsGlyph + endingCols) >> mini)) >> 3) + (videoMode == vmNormal ? 0 : boldString), max(0, (int32_t)(yNewMaxDx) + (yy<0 ? yy : 0)), (videoMode == vmNormal ? LCD_SET_VALUE : LCD_EMPTY_VALUE));  //JMmini
    }
    if(displaymode == numHalf) {
      y += (uint32_t)(glyph->rowsAboveGlyph*REDUCT_A/REDUCT_B*(rep_enlarge ? 2 : 1));
    }
    else {
      y += (glyph->rowsAboveGlyph*(rep_enlarge ? 2 : 1)) >> mini;
    }        //JM REDUCE and DOUBLE
    //x += xGlyph; //JM

    int bltOp = (videoMode == vmNormal) ? BLT_OR : BLT_ANDN;
    if(allowGramodInShowString && graMod != 4) {
      bltOp = (graMod == 2 ? BLT_ANDN : (graMod == 3 ? BLT_XOR : BLT_OR));  // GRMOD 0 and 1 set, 2 clears and 3 inverts the glyph pixels; 4 clears them on the reverse video box
    }
    // Drawing the glyph
    bool_t secondRow = false;
    uint32_t bits = 0;
    uint32_t bits2 = 0;
    uint32_t xOffset = 0;
    uint32_t xRow = 0;
    for(row=0; row<glyph->rowsGlyph; y++) {
      if(!secondRow) {
        if(displaymode == numHalf) {
          if((int)((REDUCT_A*row+REDUCT_OFF)) % REDUCT_B == 0) {
            y--;
          }
        }                           //JM REDUCE
        // The row, its first column in bit 31
        if(bits2 != 0) {
          bits = bits2;                                                 // the HP columns the first word leaves over, drawn 30 columns on
          bits2 = 0;
          xOffset = 30;
        }
        else {
          xOffset = 0;
          bits = 0;
          for(col=0; col<glyph->colsGlyph; col+=8) {
            byte = *(data++);
            bits |= (uint32_t)(uint8_t)byte << (24 - col);
          }
          if(numDouble) {
            bits >>= xGlyph;
            bits2 = bits << 16;                                         // the columns past the first 16, drawn 30 columns on
          }
        }
        xRow = x + xGlyph;
        if(mini != 0) {
          // Half width: a screen column takes a pair of glyph columns
          bits |= (bits << 1) & 0xFEFEFEFEu;                            // each column also takes the next one in its byte
          bits >>= xGlyph;
          bits |= bits << 1;
          for(col=1; col<16; col++) {
            uint32_t right = 0xFFFFFFFFu >> col;
            bits = (bits & ~right) | ((bits << 1) & right);
          }
          xRow = x;
        }
        else if(numDouble) {
          // 15/8 width from x-1: a gap after each glyph column but 0 and 8, then each column doubled; 16 columns fill the word, the next 16 come 30 columns on
          for(col=15; col>0; col--) {
            if(col & 7) {
              uint32_t right = 0xFFFFFFFFu >> (col + 1);
              bits = (bits & ~right) | ((bits & right) >> 1);
            }
          }
          bits |= bits >> 1;
          if(x == 0 && xOffset == 0) {
            bits <<= 1;
            xRow = 0;
          }
          else {
            xRow = x - 1 + xOffset;
          }
        }
      }
      // y is the screen row; a row above the screen, below it or below the cleared box is left out
      if(bits != 0 && y - y0 <= yNewMaxDx && y < SCREEN_HEIGHT) {
        _showGlyphRow(xRow, y, bits | (bits >> (boldString == 1)), bltOp);
      }
      if(rep_enlarge && !secondRow) {
        secondRow = true;
      }
      else if(bits2 != 0) {
        secondRow = false;
        y -= 2;                                                        // the columns left over are drawn on the same two screen rows
      }
      else {
        secondRow = false;
        if(rep_enlarge && (row==3 || row==6 || row==9 || row==12)) {
          y--; //JM ENLARGE vv do not advance the row counter for four rows, to match the row height of the enlarge font
        }
        else if(mini != 0 && !((glyph->rowsAboveGlyph + row) & 1)) {
          y--;
        }
        row++;
      }
    }
    return xEnd;
  }


  uint32_t showGlyph(const char *ch, const font_t *font, uint32_t x, uint32_t y, videoMode_t videoMode, bool_t showLeadingCols, bool_t showEndingCols, bool_t noPreClear) {
    return showGlyphCode(charCodeFromString(ch, 0), font, x, y, videoMode, showLeadingCols, showEndingCols, noPreClear);
  }


  /* Finds the cols and rows for a glyph.
   *
   * \param[in]     ch     const char*   String whose first glyph is to find the bounds for
   * \param[in,out] offset uint16_t*     Offset for string or null if zero should be used
   * \param[in]     font   const font_t* Font to use
   * \param[out]    col    uint32_t*     Number of columns for the glyph
   * \param[out]    row    uint32_t*     Number of rows for the glyph
   */
  static void getGlyphBounds(const char *ch, uint16_t *offset, const font_t *font, uint32_t *col, uint32_t *row) {
    int32_t        glyphId;
    const glyph_t *glyph;

    glyphId = findGlyph(font, charCodeFromString(ch, offset));
    if(glyphId < 0) {
      sprintf(errorMessage, commonBugScreenMessages[bugMsgValueReturnedByFindGlyph], "getGlyphBounds", glyphId);
      displayBugScreen(errorMessage);
      return;
    }
    glyph = (font->glyphs) + glyphId;
    *col = glyph->colsBeforeGlyph + glyph->colsGlyph + glyph->colsAfterGlyph;
    *row = glyph->rowsAboveGlyph + glyph->rowsGlyph + glyph->rowsBelowGlyph;
  }


  /* Finds the cols and rows for a string if showing leading and ending columns.
   *
   * \param[in]  ch   const char*   String to find the bounds of
   * \param[in]  font const font_t* Font to use
   * \param[out] col  uint32_t*     Number of columns for the string
   * \param[out] row  uint32_t*     Number of rows for the string
   */
  void getStringBounds(const char *string, const font_t *font, uint32_t *col, uint32_t *row) {
    uint16_t ch = 0;
    uint32_t lcol, lrow;
    lcol = 0;
    lrow = 0;
    *col = 0;
    *row = 0;

    while(string[ch] != 0) {
      getGlyphBounds(string, &ch, font, &lcol, &lrow);
      *col += lcol;
      if(lrow > *row) {
        *row = lrow;
      }
    }
  }



  static uint32_t _doShowString(const char *string, const font_t *font, uint32_t x, uint32_t y, char **resStr, uint32_t width, videoMode_t videoMode, bool_t showLeadingCols, bool_t showEndingCols, bool_t LF) {
    uint16_t ch, lg;
    bool_t   slc, sec;
    uint32_t prevX = x;
    uint32_t orgX = x;
    uint8_t  lineStep = (font == &tinyFont ? 8 : 20);  // y-pixels from one line to the next
    #if defined(OPTION_ATEXT_FONTS)
      if(allowGramodInShowString) {
        lineStep = aTextLineHeight;
      }
    #endif // OPTION_ATEXT_FONTS

    lg = stringByteLength(string);

    ch = 0;
    while(string[ch] != 0) {
      if(lg == 1 || (lg == 2 && (string[0] & 0x80))) {// The string is 1 glyph long
        slc = showLeadingCols;
        sec = showEndingCols;
      }
      else if(ch == 0) {// First glyph
        slc = showLeadingCols;
        sec = true;
      }
      else if(ch == lg-1 || (ch == lg-2 && (string[ch] & 0x80))) {// Last glyph
        slc = true;
        sec = showEndingCols;
      }
      else {// Glyph between first and last glyph
        slc = true;
        sec = true;
      }

      if(LF && x > SCREEN_WIDTH - 20 && !noShow) {                      //auto LF when line is full
        noShow = true;
        uint16_t tmp = ch;
        if(x + showGlyphCode(charCodeFromString(string, &tmp), font, 0, 0, videoMode, slc, sec, false) - compressString > SCREEN_WIDTH) {
          x = orgX;
          prevX = x;
          y += lineStep;
        }
        noShow = false;
      }

      x = showGlyphCode(charCodeFromString(string, &ch), font, x, y - raiseString, videoMode, slc, sec, false) - compressString;
      if(resStr) { // for stringAfterPixelsC47
        if(x > width) {
          if(!showEndingCols) {
            uint32_t tmpX = x;
            ch = *resStr - string;
            x = showGlyphCode(charCodeFromString(string, &ch), font, prevX, y - raiseString, videoMode, true, false, false) - compressString;
            if(x <= width) {
              *resStr = (char *)(string + ch);
            }
            x = tmpX;
          }
          break;
        }
        else {
          *resStr = (char *)(string + ch);
          prevX = x;
        }
      }
      uint16_t tmp = ch;                                     //LF after 0x0A is recognized (/n)
      uint16_t code;
      while(LF && ((code = charCodeFromString(string, &tmp)) == 0x0A || code == 0xA1B5)) {   //do not touch character pointer; 0xA1B5 = charCodeFromString(STD_CR, NULL), the AVIEW line break, fixed to skip a decode per glyph
        charCodeFromString(string, &ch);                       //increment character pointer to skip 0x0A
        x = orgX;
        prevX = x;
        y += lineStep;
      }
    }
    compressString = 0;        //JM compressString
    raiseString = 0;
    #if defined(OPTION_ATEXT)
      lastShowStringY = y;
    #endif // OPTION_ATEXT
    return x;
  }


  uint32_t showStringEnhanced(const char *string, const font_t *font, uint32_t x, uint32_t y, videoMode_t videoMode, bool_t showLeadingCols, bool_t showEndingCols, uint8_t compress1, uint8_t raise1, uint8_t noShow1, uint8_t boldString1, bool_t lf) {
    boldString = boldString1;
    compressString = compress1;
    raiseString = raise1;
    noShow = noShow1;
    uint32_t tmp = _doShowString(string, font, x, y, NULL, 0, videoMode, showLeadingCols, showEndingCols, lf);
    boldString = 0;
    compressString = 0;
    raiseString = 0;
    noShow = 0;
    return tmp;
  }


  uint32_t showString(const char *string, const font_t *font, uint32_t x, uint32_t y, videoMode_t videoMode, bool_t showLeadingCols, bool_t showEndingCols) {
    return _doShowString(string, font, x, y, NULL, 0, videoMode, showLeadingCols, showEndingCols, NO_LF);
  }


  static char *_stringAfterPixels(const char *string, const font_t *font, uint32_t width, bool_t showLeadingCols, bool_t showEndingCols) {
    char *resStr = (char *)string;
    _doShowString(string, font, 0, 0, &resStr, width, vmNormal, showLeadingCols, showEndingCols, NO_LF);
    return resStr;
  }


  static uint32_t _showStringWithLimit(const char *string, const font_t *font, uint32_t limitWidth, bool_t showLeadingCols, bool_t showEndingCols) {
    char *resStr = (char *)string;
    return _doShowString(string, font, 0, 0, &resStr, limitWidth, vmNormal, showLeadingCols, showEndingCols, NO_LF);
  }


  static void _setStringMode(int mode, int comp, const font_t **fontPtr) {
    compressString = comp;
    displaymode = mode;             // miniC and maxiC to be depreciated in favour of displaymode
    switch(mode) {
      case stdNoEnlarge:  miniC = 0 ; maxiC = 0; combinationFonts = combinationFontsDefault; *fontPtr = &standardFont; break;
      case stdEnlarge:    miniC = 0 ; maxiC = 1; combinationFonts = stdEnlarge;              *fontPtr = &standardFont; break;
      case stdnumEnlarge: miniC = 0 ; maxiC = 1; combinationFonts = stdnumEnlarge;           *fontPtr = &numericFont;  break;
      case numSmall:      miniC = 1 ; maxiC = 0; combinationFonts = combinationFontsDefault; *fontPtr = &numericFont;  break;
      case numHalf:       miniC = 0 ; maxiC = 1; combinationFonts = numHalf;                 *fontPtr = &numericFont;  break;
      default:                                                                               *fontPtr = NULL;
    }
  }


  static void _resetStringMode(void) {
    miniC = 0;
    maxiC = 0;
    compressString = 0;
    noShow = false;
    displaymode = stdNoEnlarge;
  }


  uint32_t showStringC47(const char *string, int mode, int comp, uint32_t x, uint32_t y, videoMode_t videoMode, bool_t showLeadingCols, bool_t showEndingCols ) {
    int combinationFontsM = combinationFonts;
    if(combinationFontsDefault == 0) {
      mode = stdNoEnlarge;
    }

    const font_t *font;
    _setStringMode(mode, comp, &font);
    if(font) {
      x = showString(string, font, x, y, videoMode, showLeadingCols, showEndingCols );
    }
    else {
      x = 0;
    }

    combinationFonts = combinationFontsM;
    _resetStringMode();
    return x;
  }


  // stringAfterPixelsC47: returns pointer to first glyph in string that would exceed `width` px when rendered. Write 0 there to truncate string
  char *stringAfterPixelsC47(const char *string, int mode, int comp, uint32_t width, bool_t withLeadingEmptyRows, bool_t withEndingEmptyRows) {
    int combinationFontsM = combinationFonts;
    char *resStr = (char *)string;
    if(combinationFontsDefault == 0) {
      mode = stdNoEnlarge;
    }

    const font_t *font;
    noShow = true;
    _setStringMode(mode, comp, &font);
    if(font) {
      resStr = _stringAfterPixels(string, font, width, withLeadingEmptyRows, withEndingEmptyRows );
    }
    else {
      resStr = (char *)string;
    }

    combinationFonts = combinationFontsM;
    _resetStringMode();
    return resStr;
  }

  uint32_t stringWidthWithLimitC47(const char *string, int mode, int comp, uint32_t limitWidth, bool_t withLeadingEmptyRows, bool_t withEndingEmptyRows) {
    int combinationFontsM = combinationFonts;
    uint32_t x = 0;
    if(combinationFontsDefault == 0) {
      mode = stdNoEnlarge;
    }

    const font_t *font;
    noShow = true;
    _setStringMode(mode, comp, &font);
    if(font) {
      x = _showStringWithLimit(string, font, limitWidth, withLeadingEmptyRows, withEndingEmptyRows );
    }
    else {
      x = 0;
    }

    combinationFonts = combinationFontsM;
    _resetStringMode();
    return x;
  }


  uint32_t  stringWidthC47(const char *str, int mode, int comp, bool_t withLeadingEmptyRows, bool_t withEndingEmptyRows){
     noShow = true;
     return showStringC47(str, mode, comp, 0, 0, vmNormal, withLeadingEmptyRows, withEndingEmptyRows );
     //noShow = false; //no need to redo
  }

  void drawSinglePixelFullWidthLine(int y) {
    lcd_fill_rect(0, y, SCREEN_WIDTH, 1, LCD_EMPTY_VALUE);
  }


  void showBottomLine(void) {
    int yoff = 0;
    if(overrideShowBottomLine > 0) {                                                 //only a page that prints alternative renderings below the line asks for one:
                                                                                    //real34 sets 30, or 40 with an angular mode, and complex34 sets 20. A long
                                                                                    //integer, an XFN sum and the rest print nothing below it and get no line.
      yoff = SCREEN_HEIGHT - REGISTER_LINE_HEIGHT*(overrideShowBottomLine)/10.0f;    // 40 means 4.0 registers from bottom

      int offs = (temporaryInformation == TI_SHOW_REGISTER_BIG ? - 2 : temporaryInformation == TI_SHOW_REGISTER_SMALL ? 0 : temporaryInformation == TI_SHOW_REGISTER_TINY ? 0 : 0);

      drawSinglePixelFullWidthLine(yoff + offs); //HERE SHOW LINE SMALL & TINY
    }                                            //the override belongs to the page, not to one paint: fnC47Show clears it when it builds the next page
  }


  void showDispSmall(uint16_t offset, uint8_t _h1) {
    #define line_small 21
    #define line_tiny  10
    const uint32_t line_hMultiLineEdOffset = Y_POSITION_OF_REGISTER_T_LINE;
    if(tmpString[offset]) {
      uint32_t w = stringWidth(tmpString + offset, temporaryInformation == TI_SHOW_REGISTER_SMALL ? &standardFont : &tinyFont, true, true);
      showString(tmpString + offset, temporaryInformation == TI_SHOW_REGISTER_SMALL ? &standardFont : &tinyFont, SCREEN_WIDTH - w, line_hMultiLineEdOffset + (temporaryInformation == TI_SHOW_REGISTER_SMALL ? line_small : line_tiny) * _h1, vmNormal, true, true);
      #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
        printf("^^^^NEW SHOW: %s\n", tmpString + offset);
      #endif // VERBOSE_SCREEN && PC_BUILD
    }
  }


  void showDisp(uint16_t offset, uint8_t _h1) {
    #define line_h1 37
    const uint32_t line_hMultiLineEdOffset = Y_POSITION_OF_REGISTER_T_LINE - 3;

    uint32_t w = stringWidthWithLimitC47(tmpString + offset, stdnumEnlarge, nocompress, SCREEN_WIDTH, true, true);
    if(w < SCREEN_WIDTH) {
      showStringC47(tmpString + offset, stdnumEnlarge, nocompress,  SCREEN_WIDTH - w, line_hMultiLineEdOffset + line_h1 * _h1, vmNormal, true, true);
      return;
    }

    w = stringWidthWithLimitC47(tmpString + offset, stdEnlarge, nocompress, SCREEN_WIDTH, true, true);
    if(w < SCREEN_WIDTH) {
      showStringC47(tmpString + offset, stdEnlarge, nocompress,  SCREEN_WIDTH - w, line_hMultiLineEdOffset + line_h1 * _h1, vmNormal, true, true);
      return;
    }

    w = stringWidthWithLimitC47(tmpString + offset, stdNoEnlarge, nocompress, SCREEN_WIDTH, true, true);
    if(w < SCREEN_WIDTH) {
      showStringC47(tmpString + offset, stdNoEnlarge, nocompress,  SCREEN_WIDTH - w, line_hMultiLineEdOffset + line_h1 * _h1, vmNormal, true, true);
      return;
    }

    w = stringWidthWithLimitC47(tmpString + offset, numSmall, nocompress, SCREEN_WIDTH, true, true);
    if(w < SCREEN_WIDTH) {
      showStringC47(tmpString + offset, numSmall, nocompress,  SCREEN_WIDTH - w, line_hMultiLineEdOffset + line_h1 * _h1, vmNormal, true, true);
      return;
    }

    w = stringWidthWithLimitC47(tmpString + offset, numSmall, DO_compress, SCREEN_WIDTH, true, true);
    if(w < SCREEN_WIDTH) {
      showStringC47(tmpString + offset, numSmall, DO_compress,  SCREEN_WIDTH - w, line_hMultiLineEdOffset + line_h1 * _h1, vmNormal, true, true);
      return;
    }

    w = stringWidth(tmpString + offset + 2, &standardFont, true, true);
    if(w < SCREEN_WIDTH) {
      showString(tmpString + offset + 2, &standardFont,  SCREEN_WIDTH - w, line_hMultiLineEdOffset + line_h1 * _h1, vmNormal, true, true);
      return;
    }
  }


  #if defined(TEXT_MULTILINE_EDIT)
    uint32_t showStringEdC47(uint32_t lastline, int16_t offset, int16_t edcursor, const char *string, uint32_t x, uint32_t y, videoMode_t videoMode, bool_t showLeadingCols, bool_t showEndingCols, bool_t noshow1) {
      uint16_t ch, charCode, lg;
      int16_t  glyphId;
      bool_t   slc, sec;
      uint32_t  numPixels, orglastlines, tmpxy;
      const    glyph_t *glyph;
      uint8_t  yincr;
      const    font_t *font;

      //combinationFonts = 0;

      if(combinationFonts == 2) {
        font = &numericFont;                             //JM ENLARGE
      }
      else {
        font = &standardFont;                            //JM ENLARGE
      }

      lg = stringByteLength(string + offset);

      //see original size jumping code: c7de947 108_02 2022-08-31
      yincr         = 35;       //JM ENLARGE 21   distasnce between editing wrapped lines
      xMultiLineEdOffset      = 0;    //pixels 40
      if(stringWidth(string + offset, &numericFont, showLeadingCols, showEndingCols) > SCREEN_WIDTH - 50 ) {  //jump from large letters to small letters
        multiEdLines = 3;
        yMultiLineEdOffset = 1;
        screenUpdatingMode &= ~SCRUPD_MANUAL_STACK;
        last_CM = calcMode; //ignore this method of prioritising refreshes. This method is sunsetting.
      }
      else {
        multiEdLines = 2;              //jump back to small letters
        yMultiLineEdOffset = 3;
        screenUpdatingMode &= ~SCRUPD_MANUAL_STACK;
        last_CM = calcMode; //ignore this method of prioritising refreshes. This method is sunsetting.
      }

      if(checkHP) {
        multiEdLines = 1;
        yMultiLineEdOffset = 1;
        screenUpdatingMode &= ~SCRUPD_MANUAL_STACK;
        last_CM = calcMode; //ignore this method of prioritising refreshes. This method is sunsetting.
        yincr = 1;
      }

      orglastlines = lastline;

      if(lastline > yMultiLineEdOffset) {
        x = xMultiLineEdOffset;
        y = (yincr-1) + yMultiLineEdOffset * (yincr-1);
      }

      //****************************************
      ch = offset;
      while(string[ch] != 0) {
        //printf("%3d:%3d ",ch,(uint8_t)string[ch]);

        if(lg == 1 || (lg == 2 && (string[offset] & 0x80))) {// The string is 1 glyph long
          slc = showLeadingCols;
          sec = showEndingCols;
        }
        else if(ch == 0) {// First glyph
          slc = showLeadingCols;
          sec = true;
        }
        else if(ch == lg-1 || (ch == lg-2 && (string[ch] & 0x80))) {// Last glyph
          slc = true;
          sec = showEndingCols;
        }
        else {// Glyph between first and last glyph
          slc = true;
          sec = true;
        }

        //printf("^^^^ ch=%d edcursor=%d string[ch]=%d \n",ch, edcursor, string[ch]);

        if(ch == edcursor) {                 //draw cursor
          current_cursor_x = x;
          current_cursor_y = y;
          tmpxy = y-1;
          while(tmpxy < y + (yincr+1)) {
            if(!noshow1) {
              setBlackPixel(x, tmpxy);
            }
            if(!noshow1) {
              setBlackPixel(x+1, tmpxy);
            }
            tmpxy++;
          }
          x += 2;
        }

        charCode = (uint8_t)string[ch++];                         //get glyph code
        if(charCode & 0x80) {// MSB set?
          charCode = (charCode<<8) | (uint8_t)string[ch++];
        }
        glyph = NULL;
        glyphId = findGlyph(font, charCode);
        if(glyphId >= 0) {
          glyph = (font->glyphs) + glyphId;
        }
        else if(glyphId == -1) {                   //JMvv
          generateNotFoundGlyph(-1, charCode);
          glyph = &glyphNotFound;
        }
        else if(glyphId == -2) {
          generateNotFoundGlyph(-2, charCode);
          glyph = &glyphNotFound;
        }
        else {
          glyph = NULL;
        }                                         //JM^^

        numPixels = 0;

        numPixels += glyph->colsGlyph + glyph->colsAfterGlyph + glyph->colsBeforeGlyph;    // get width of glyph
        //printf(">>> lastline=%d string[ch]=%d x=%d numPixels=%d", lastline, string[ch], x, numPixels);
        if(string[ch]== 0) {
          numPixels += 8;
        }
        //printf("±±± lastline=%d string[ch]=%d x=%d numPixels=%d\n", lastline, string[ch], x, numPixels);
        #define ALLOW_PIXELS_FOR_CURSOR 12
        if(x + numPixels > SCREEN_WIDTH-1-ALLOW_PIXELS_FOR_CURSOR && lastline == orglastlines) {
          x = xMultiLineEdOffset;
          y += yincr;
          lastline--;
        }
        else if(x + numPixels > SCREEN_WIDTH-1-ALLOW_PIXELS_FOR_CURSOR && lastline > 1) {
          x = 1;
          y += yincr;
          lastline--;
        }
        else if(x + numPixels > SCREEN_WIDTH-1-ALLOW_PIXELS_FOR_CURSOR && lastline <= 1) {
          xCursor = x;
          yCursor = y;
          return x;
        }
        #undef ALLOW_PIXELS_FOR_CURSOR

        maxiC = 1;                                                                            //JM
        if(y!=(uint32_t)(-100)) {
          x = showGlyphCode(charCode, font, x, y - raiseString, videoMode, slc, sec, false) - compressString;        //JM compressString
        }
        maxiC = 0;                                                                            //JM
      }
      //printf("\n");

      xCursor = x;
      yCursor = y;
      compressString = 0;                                                                     //JM compressString
      raiseString = 0;
      return xCursor;
    }
  #endif // TEXT_MULTILINE_EDIT
                                                          //JMCURSOR ^^


  void findOffset(void) {             //C47 JM
    int32_t strWidth = (int32_t)stringWidthC47(aimBuffer, combinationFonts, nocompress, true, true);
    strWidth -= SCREEN_WIDTH * multiEdLines - 45;
    if(strWidth < 0) {
      strWidth = 0;
    }
    char *offset = stringAfterPixelsC47(aimBuffer, combinationFonts, nocompress, strWidth, true, true);
    displayAIMbufferoffset = offset - aimBuffer;
    incOffset();
  }


  void incOffset(void) {             //C47 JM
    if((int32_t)stringWidthC47(aimBuffer + displayAIMbufferoffset, combinationFonts, nocompress, true, true) -
       (int32_t)stringWidthC47(aimBuffer + T_cursorPos, combinationFonts, nocompress, true, true)
        > SCREEN_WIDTH * multiEdLines - 45
      ) {
      displayAIMbufferoffset = stringNextGlyph(aimBuffer, displayAIMbufferoffset);
    }
  }


#define blockForcedRefreshes false

  // 1.024 s slot anchors, owned by the three functions below; RESET zeroes them through resetHalfSecTicks()
  static uint32_t secTick1 = 0;
  static uint32_t halfSecTick2 = 0;
  static uint32_t halfSecTick3 = 0;

  void resetHalfSecTicks(void) {
    secTick1 = 0;
    halfSecTick2 = 0;
    halfSecTick3 = 0;
  }

  static bool_t _force_refresh(uint8_t mode) {
    #if defined(ANALYSE_REFRESH) && defined(PC_BUILD)
      printf("# force = %i", mode == force);
    #endif //ANALYSE_REFRESH
    uint32_t nowMs = 0;
    bool_t itIsTime = false;
    if(mode != force || blockForcedRefreshes) {
      nowMs = getUptimeMs();
      // the 32-bit slot compare costs the same as the old one-bit flip test (the M4 barrel shifter folds the >>10 into the compare) and has no alias period:
      // the bit test went blind on any loop body near an even multiple of 2048 ms and then never fired
      itIsTime = (nowMs >> 10) != secTick1;             // ms/1024 slot number, any change is a crossing, so a slot skipped is still caught
      if(itIsTime) {
        secTick1 = nowMs >> 10;
      }
    }

    if(((mode == force && !blockForcedRefreshes) || itIsTime) && getSystemFlag(FLAG_MONIT)) {  //Restrict refresh to once per period. Use this minimally, due to extreme slow response.
      #if defined(ANALYSE_REFRESH) && defined(PC_BUILD)
        printf("-\n");
      #endif //ANALYSE_REFRESH
      return true;
    }

    else {
      #if defined(ANALYSE_REFRESH) && defined(PC_BUILD)
        printf("not updated =%i %i\n", (uint16_t)(nowMs >> 4), itIsTime);
      #endif //ANALYSE_REFRESH
    }
    return false;
  }


  void force_refresh(uint8_t mode) {
                                        #if defined(ANALYSE_REFRESH)
                                          print_caller(NULL);
                                        #endif //ANALYSE_REFRESH
    if(_force_refresh(mode)) {
      _lcdRefresh();
    }
    return;
  }

  void force_SBrefresh(uint8_t mode) {
                                        #if defined(ANALYSE_REFRESH)
                                          print_caller(NULL);
                                        #endif //ANALYSE_REFRESH
    if(_force_refresh(mode)) {
      _lcdSBRefresh();
    }
    return;
  }


  static bool_t _printHalfSecUpdate_Integer(uint8_t mode, char *txt, int32_t loop, bool_t clearZ, bool_t clearT, bool_t disp) {
    char tmps[100];
    bool_t ret_value = false;

    // the 32-bit slot compare costs the same as the old one-bit flip test (the M4 barrel shifter folds the >>10 into the compare) and has no alias period:
    // the bit test went blind on any loop body near an even multiple of 2048 ms and then never fired
    if((mode != timed && !blockForcedRefreshes) || (getUptimeMs() >> 10) != halfSecTick3) { //1.024 second refresh interval; slot compare catches skipped slots
      halfSecTick3 = getUptimeMs() >> 10;
      ret_value = true;
      dmcpResetAutoOff();

      //refreshScreen();   //to update stack
      if(clearT && !blockMonitoring) {
        clearRegisterLine(REGISTER_T, true, true);
      }
      if(clearZ && !blockMonitoring && mode > force) {   //force = 1
        clearRegisterLine(REGISTER_Z, true, true);
      }

      //lcd_refresh();
      fnTimerStart(TO_KB_ACTV, TO_KB_ACTV, TO_KB_ACTV_ZERO); //PROGRAM_KB_ACTV
      if(disp && !blockMonitoring) {
        snprintf(tmps, sizeof(tmps), "%s %" PRIi32 "  ", txt, loop);
        showString(tmps, &standardFont, 20, /*145-7*/ Y_POSITION_OF_REGISTER_T_LINE + mode * 20, vmNormal, false, false);  //note: displays info 1 line down, if "force" parameter is set
      }

      _lcdRefresh();

    }
    return ret_value;
  }

  bool_t progressHalfSecUpdate_Integer(uint8_t mode, char *txt, int32_t loop, bool_t clearZ, bool_t clearT, bool_t disp) {//further optimisation, not to even set up the 100 byte array or call getUptimeMs if progress monitor is not selected
    if(!getSystemFlag(FLAG_MONIT)) {
      return false;
    }
    return _printHalfSecUpdate_Integer(mode, txt, loop, clearZ, clearT, disp);
  }


  bool_t checkHalfSec(void) {
    if(!getSystemFlag(FLAG_MONIT)) {
      return false;
    }
    // the 32-bit slot compare costs the same as the old one-bit flip test (the M4 barrel shifter folds the >>10 into the compare) and has no alias period:
    // the bit test went blind on any loop body near an even multiple of 2048 ms and then never fired
    const uint32_t halfSecSlot = getUptimeMs() >> 10;
    if(halfSecSlot != halfSecTick2) { //1.024 second refresh interval; slot compare catches skipped slots
      halfSecTick2 = halfSecSlot;
      dmcpResetAutoOff();
      return true;
    }
    return false;
  }



  bool_t monitorExit(int32_t *loop, char* str) {
    (*loop)++;
    if(checkHalfSec()) {
      if(progressHalfSecUpdate_Integer(timed, str, *loop, halfSec_clearZ, halfSec_clearT, halfSec_disp)) { //timed
        //no additional 1 sec monitoring here
      }
    }
    if(exitKeyWaiting()) {
      progressHalfSecUpdate_Integer(force+1, "Interrupted: ", *loop, halfSec_clearZ, halfSec_clearT, halfSec_disp);
      return true;
    }
    return false;
  }


  void hideCursor(void) {
    if(cursorEnabled) {
      if(cursorFont == &standardFont) {
        lcd_fill_rect(xCursor, yCursor + 10,  6,  6, LCD_SET_VALUE);
      }
      else {
        if(checkHP) {
          uint32_t ccol, crow;
          getGlyphBounds(STD_CURSOR, 0, cursorFont, &ccol, &crow);
          lcd_fill_rect(xCursor, yCursor - checkHPoffset, ccol, crow, LCD_SET_VALUE);
          //lcd_fill_rect(xCursor, yCursor + 15 - checkHPoffset, 13*2, 13*2, LCD_SET_VALUE);
        }
        else {
          lcd_fill_rect(xCursor, yCursor + 15, 13, 13, LCD_SET_VALUE);
        }
      }
    }
  }


  static void stats_param_display(const char *name, calcRegister_t reg, char *prefix, char *tmpString, calcRegister_t rowReg) {
    int16_t prefixWidth;
    char regS[16], *p;
    real_t t;
    real34_t u;
    uint32_t angleMode;

    if(name == NULL || !(rowReg == REGISTER_Y || rowReg == REGISTER_Z || rowReg == REGISTER_T)) {
      return;
    }
    clearRegisterLine(rowReg, true, true);

    if(reg == RESERVED_VARIABLE_UEST) {
      sprintf(prefix, "Upper =");
      strcpy(regS, name);
    }
    else if(reg == RESERVED_VARIABLE_LEST) {
      sprintf(prefix, "Lower =");
      strcpy(regS, name);
    }
    else {
        strcpy(regS, "Reg_");
        regS[3] = letteredRegisterName(reg);
        sprintf(prefix, "= %s =", name);
    }
    showString(regS, &standardFont, 19, Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(rowReg - REGISTER_X) + 6, vmNormal, true, true);
    prefixWidth = showString(prefix, &standardFont, 19 + (17+28), Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(rowReg - REGISTER_X) + 6, vmNormal, true, true);

    if(getRegisterAsRealQuiet(reg, &t)) {
      angleMode = getRegisterDataType(reg) == dtReal34 ? getRegisterAngularMode(reg) : amNone;
      realToReal34(&t, &u);
      real34ToDisplayString(&u, angleMode, tmpString, &numericFont, SCREEN_WIDTH - prefixWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, NOIRFRAC);
      p = tmpString;
    }
    else {
      p = "invalid";
    }

    showString(p, &numericFont, SCREEN_WIDTH - stringWidth(p, &numericFont, false, true), Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(rowReg - REGISTER_X), vmNormal, false, true);
  }

  #define PRIORITY_itemCatalogName true
  #define PRIORITY_itemSoftmenuName false
  const char* pickValidItemFromItems(int16_t item, bool_t priority) {
    bool_t takeCat = false;
    if(priority == PRIORITY_itemCatalogName) {
      if((indexOfItems[abs(item)].itemCatalogName)[0] != 0) {
        takeCat = true;
      }
    }
    else { // PRIORITY_itemSoftmenuName
      if((indexOfItems[abs(item)].itemSoftmenuName)[0] == 0) {
        takeCat = true;
      }
    }
    if(takeCat) {
      return indexOfItems[abs(item)].itemCatalogName;
    }
    else {
      return indexOfItems[abs(item)].itemSoftmenuName;
    }
  }

  bool_t showingProbMenu(void) {
    int cur = -softmenu[softmenuStack[0].softmenuId].menuItem;

    return cur >= PROBMENUSTART && cur <= PROBMENUEND;
  }

//#define DEBUG_SHOWNAME
  void showFunctionName(int16_t itm, int16_t delayInMs, const char *arg) {
    int16_t item = (int16_t)itm;
    //printf("---Function par:%4u %4u-- converted %4u--arg:|%s|-=- L=%d\n", itm, (int16_t)itm, item, arg , stringByteLength(arg));
    char functionName[64];
    functionName[0] = 0;
    showFunctionNameArg = NULL;

    #if defined(DEBUG_SHOWNAME)
      if(item < LAST_ITEM && (item == ITM_XEQ || item != ITM_RCL)) {
        stringCopy(functionName + stringByteLength(functionName), pickValidItemFromItems(item, PRIORITY_itemCatalogName));
        stringCopy(functionName + stringByteLength(functionName), ":");
      }
      if(item < LAST_ITEM && (item == ITM_RCL || item != ITM_XEQ)) {
        stringCopy(functionName + stringByteLength(functionName), pickValidItemFromItems(item, PRIORITY_itemSoftmenuName));
        stringCopy(functionName + stringByteLength(functionName), ":");
      }
      if(arg != NULL) {
        stringCopy(functionName + stringByteLength(functionName), arg);
        stringCopy(functionName + stringByteLength(functionName), ":");
      }
      if(dynamicMenuItem > -1) {
        stringCopy(functionName + stringByteLength(functionName), dynmenuGetLabel(dynamicMenuItem));
      }

    #else //DEBUG_SHOWNAME
      if((item == ITM_XEQ) || (item == ITM_RCL)) {
        if(arg != NULL) {
          stringCopy(functionName, arg);
        }
        showFunctionNameArg = (char *)arg;                          // Needed when executing a program or a variable from a long pressed key
        if(functionName[0]==0) {
          stringCopy(functionName, indexOfItems[abs(item)].itemCatalogName);
        }
      }
    #if defined(OPTION_UNIT_ALGEBRA)
      else if(item == ITM_UNITOP) {
        uint16_t opParam;
        if(arg != NULL && unitOpAssignDecode(arg, &opParam)) {      // only a real assignment label: the state machine's SF placeholders fall through
          stringCopy(functionName, arg);
          showFunctionNameArg = (char *)arg;                        // Needed when executing an assigned unit cell from a long pressed key
        }
        else {
          stringCopy(functionName, indexOfItems[ITM_UNITOP].itemCatalogName);
        }
      }
      else if(item >= ASSIGN_UNITS) {                             // A UNITS cell being captured in ASN previews as its own label
        unitOpAssignName((uint16_t)(item - ASSIGN_UNITS), functionName);
      }
    #endif // OPTION_UNIT_ALGEBRA
      else if(item == -MNU_DYNAMIC) {
        if(arg != NULL) {
          stringCopy(functionName, arg);
        }
        showFunctionNameArg = (char *)arg;                        // Needed when executing a user menu from a long pressed key
      }
      else if(item >= FIRST_CONSTANT && item <= LAST_CONSTANT) {
        stringCopy(functionName, pickValidItemFromItems(item, PRIORITY_itemSoftmenuName));
      }
      else if(isItemConversion(item)) {
        executionConversionPartner(item, NULL, functionName);
        expandAbbreviations(functionName);
      }
      else if(item < LAST_ITEM && item != MNU_DYNAMIC) {
        stringCopy(functionName, pickValidItemFromItems(item, PRIORITY_itemCatalogName));
      }
      else if(dynamicMenuItem > -1) {
        stringCopy(functionName, dynmenuGetLabel(dynamicMenuItem));
      }
    #endif //DEBUG_SHOWNAME
      //printf("---|%s|---\n", functionName);

    showFunctionNameItem = item;
    #if defined(OPTION_LP_DP_TIMING)
    showFunctionNameCounter = delayInMs * (10000 + longPressFactor) / 10000;  // LPFCT, so the preview outlasts the TO_CL_LONG stage it follows
    #else // OPTION_LP_DP_TIMING
    showFunctionNameCounter = delayInMs;
    #endif // OPTION_LP_DP_TIMING


    if(tam.alpha && ((item == ITM_BACKSPACE) || (item == ITM_T_LEFT_ARROW) || (item == ITM_T_RIGHT_ARROW))) {               // For smooth display in tam.alpha
      return;
    }
    if(functionName[0] != 0) {
      if(shiftGlyphOnScreen) {                                  // the clear below marks those rows: push it now, so the overlay goes on a clean band
        clearShiftState();
        _lcdRefresh();
      }
      drawFuncName(functionName);
    }
    if(temporaryInformation != TI_NO_INFO) {
      if(item != ITM_SNAP) {            //SNAP captures the screen as it stands, so the long press that runs it keeps the TI
        temporaryInformation = TI_NO_INFO;
      }
      lastErrorCode = 0;
      screenUpdatingMode &= ~SCRUPD_MANUAL_STACK;
    }
  }


  void hideFunctionName(void) {
    if(functionNameOnScreen) {                                                          // lcd_buffer was never touched, so the band refresh is the whole job
      hideFuncName();
      if(calcMode == CM_PEM) {                                                          // the listing was never damaged: only what clearShiftState took is redrawn
        displayShiftAndTamBuffer();
      }
    }
    functionNameOnScreen = false;
    showFunctionNameItem = 0;
    showFunctionNameCounter = 0;
  }


  void clearRect(uint32_t g_line_x, uint32_t g_line_y) {
    uint32_t fcol, frow;
    getGlyphBounds(" ", 0, &standardFont, &fcol, &frow);
    lcd_fill_rect((uint32_t) g_line_x, (uint32_t) g_line_y, SCREEN_WIDTH-g_line_x-1, frow, LCD_SET_VALUE);
  }


  void clearRegisterLine(calcRegister_t regist, bool_t clearTop, bool_t clearBottom) {
    if(REGISTER_X <= regist && regist <= REGISTER_T) {
      uint32_t yStart = Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(regist - REGISTER_X);
      uint32_t height = 32;

      if(clearTop) {
        yStart -= 4;
        height += 4;
      }

      if(clearBottom) {
        height += 4;
        if(regist == REGISTER_X) {
          height += 3;
        }
      }

      lcd_fill_rect(0, yStart, SCREEN_WIDTH, height, LCD_SET_VALUE);
    }
  }


  /* The width a register line's prefix takes, from the left edge of the line to where the value may start.
   *
   * \param[in] prefix const char* The prefix as it is drawn
   * \param[in] indent int16_t     Where the line's text starts, which the shift indicator moves on the T line
   * \return int16_t The width, so that SCREEN_WIDTH less it is the room the value has
   */
  static int16_t prefixWidthAt(const char *prefix, int16_t indent) {
    return stringWidth(prefix, &standardFont, true, true) + indent;
  }

  /* The same width, for a prefix that starts where its own line starts.
   *
   * \param[in] prefix const char*    The prefix as it is drawn
   * \param[in] regist calcRegister_t The line the prefix is drawn on
   * \return int16_t The width, so that SCREEN_WIDTH less it is the room the value has
   */
  static int16_t prefixWidthOn(const char *prefix, calcRegister_t regist) {
    return prefixWidthAt(prefix, lineIndent(regist));
  }

  /* Writes a fixed prefix and returns the width it takes, which is what the value has to fit beside.
   *
   * \param[out] prefix char*       The prefix as it is drawn
   * \param[in]  text   const char* The text to write into it
   * \param[in]  indent int16_t     Where the line's text starts
   * \return int16_t The width, so that SCREEN_WIDTH less it is the room the value has
   */
  static int16_t setPrefix(char *prefix, const char *text, int16_t indent) {
    strcpy(prefix, text);
    return prefixWidthAt(prefix, indent);
  }

  static void do_viewRegName(calcRegister_t regist,  char *prefix, char* endChar) { //using "=" for VIEW; the caller measures the prefix, an empty one giving its line's indent
    if(lastFuncNo() == ITM_AVIEW || lastFuncNo() == ITM_PROMPT) {
      prefix[0] = 0;
      return;
    }

    if(regist < REGISTER_X) {
      sprintf(prefix, "R%02" PRIu16 STD_SPACE_4_PER_EM "%s" STD_SPACE_4_PER_EM, regist, endChar);
    }
    else if(regist <= LAST_SPARE_REGISTER) {
      sprintf(prefix, "%c" STD_SPACE_4_PER_EM "%s" STD_SPACE_4_PER_EM, letteredRegisterName(regist), endChar);
    }
    else if(regist >= FIRST_LOCAL_REGISTER && regist <= LAST_LOCAL_REGISTER) {
      sprintf(prefix, "R.%02" PRIu16 STD_SPACE_4_PER_EM "%s" STD_SPACE_4_PER_EM, (uint16_t)(regist - FIRST_LOCAL_REGISTER), endChar);
    }
    else if(FIRST_NAMED_VARIABLE <= regist && regist <= LAST_NAMED_VARIABLE) {
      strcpy(prefix, STD_LEFT_SINGLE_QUOTE);
      memcpy(prefix + 2, allNamedVariables[regist - FIRST_NAMED_VARIABLE].variableName + 1, allNamedVariables[regist - FIRST_NAMED_VARIABLE].variableName[0]);
      sprintf(prefix + 2 + allNamedVariables[regist - FIRST_NAMED_VARIABLE].variableName[0], STD_RIGHT_SINGLE_QUOTE STD_SPACE_4_PER_EM "%s" STD_SPACE_4_PER_EM, endChar);
    }
    else if(FIRST_RESERVED_VARIABLE <= regist && regist <= LAST_RESERVED_VARIABLE) {
      strcpy(prefix, STD_LEFT_SINGLE_QUOTE);
      memcpy(prefix + 2, allReservedVariables[regist - FIRST_RESERVED_VARIABLE].reservedVariableName + 1, allReservedVariables[regist - FIRST_RESERVED_VARIABLE].reservedVariableName[0]);
      sprintf(prefix + 2 + allReservedVariables[regist - FIRST_RESERVED_VARIABLE].reservedVariableName[0], STD_RIGHT_SINGLE_QUOTE STD_SPACE_4_PER_EM "%s" STD_SPACE_4_PER_EM, endChar);
    }
    else {
      sprintf(prefix, "?" STD_SPACE_4_PER_EM "%s" STD_SPACE_4_PER_EM, endChar);
    }
  }

  static void viewRegName(char *prefix, int16_t *prefixWidth, int16_t indent) { //using "=" for VIEW
    do_viewRegName(currentViewRegister, prefix, "=");
    *prefixWidth = prefixWidthAt(prefix, indent);
  }

  void viewRegName2(char *prefix) { //using ":" for SHOW; the callers that measure the prefix do it themselves
    do_viewRegName(showRegis, prefix, ":");
  }

  static void nameRegis(calcRegister_t regist, char *prefix) {
    do_viewRegName(regist, prefix, "");
  }

  static void viewStoRcl(char *prefix, int16_t *prefixWidth) {
    do_viewRegName(lastSTORCL(), prefix, ":");                        // the X line has no shift indicator on it
    if(prefix[0]=='?') {
      prefix[0] = 0;
      *prefixWidth = 0;
      return;
    }
    *prefixWidth = prefixWidthAt(prefix, noShiftOffset);
  }



//create substrings in tmpString by replacing the separator character with a [0]
void createSubstrings(uint8_t number) {
  if(!(lastFuncNo() == ITM_AVIEW || lastFuncNo() == ITM_PROMPT)) {
    return;
  }
  //printf("\n\ncreateSubstrings(%i): tmpString: %s\n",number, tmpString);
  uint16_t nn = 0;
  uint16_t counter = 0;
  uint16_t mm = stringByteLength(tmpString);
  while(nn <= mm){
    //printf("#%u tmpString[nn]=%u",nn,(uint8_t)(tmpString[nn]));
    if(tmpString[nn] == STD_CR[0] && tmpString[nn+1] == STD_CR[1]) {
      tmpString[nn++] = 32;
      tmpString[nn  ] = 0;
      //printf("ZERO\n");
      if(++counter == number) {
        break;
      }
    }
    else if(tmpString[nn] & 0x80) {
      nn++;
    }
    nn++;
    //printf("\nSSS %u @ %u ; ",counter, nn);
    //printStringToConsole(tmpString,">>","<<\n");
  }
  //printf("TTT %u nn=%u\n",counter,nn);
  tmpString[  nn] = 0;
  while(counter < number && number <= 4) {   //allow up to 5 sub-strings
    tmpString[++nn] = 0;
    counter++;
  }
  //printStringToConsole(tmpString,"String: ","\n");
  //printStringToConsole((char *)getNthString((uint8_t *)tmpString,0),"createSubstrings: substring 0: ","\n");
  //printStringToConsole((char *)getNthString((uint8_t *)tmpString,1),"createSubstrings: substring 1: ","\n");
  //printStringToConsole((char *)getNthString((uint8_t *)tmpString,2),"createSubstrings: substring 2: ","\n");
  //printStringToConsole((char *)getNthString((uint8_t *)tmpString,3),"createSubstrings: substring 3: ","\n");
  return;
}




  static void userTI(int16_t viewRegister, int16_t refreshRegist, char *prefix, int16_t *prefixWidth) {
    if(!(lastFuncNo() == ITM_AVIEW || lastFuncNo() == ITM_PROMPT)) {
      return;
    }
    //printf("TTTT:refreshRegist:%i %i string:%s type:%i\n",viewRegister, refreshRegist, tmpString, getRegisterDataType(viewRegister));
    if(temporaryInformation == TI_VIEW_REGISTER && getRegisterDataType(viewRegister) == dtString) {
      //tmpString[0]=0;
      COPY_REGISTER_STRING_TO(tmpString, viewRegister);
      createSubstrings(4);
      if(refreshRegist == REGISTER_T) {
        char *string1 = "";
        string1 = (char *)getNthString((uint8_t *)tmpString, 0);
        xcopy(tmpString, string1, stringByteLength(string1) + 1);
        //printStringToConsole(tmpString,"--userTI substring 0: ","\n");
      }
      else if(refreshRegist == REGISTER_X) {
        char *string1 = "";
        string1 = (char *)getNthString((uint8_t *)tmpString, 1);
        xcopy(prefix, string1, stringByteLength(string1) + 1);
        //printStringToConsole(prefix,"--userTI substring 1: ","\n");
        *prefixWidth = prefixWidthOn(prefix, refreshRegist);
      }
      else if(refreshRegist == REGISTER_Y) {
        char *string1 = "";
        string1 = (char *)getNthString((uint8_t *)tmpString, 2);
        xcopy(prefix, string1, stringByteLength(string1) + 1);
        //printStringToConsole(prefix,"--userTI substring 2: ","\n");
        *prefixWidth = prefixWidthOn(prefix, refreshRegist);
      }
      else if(refreshRegist == REGISTER_Z) {
        char *string1 = "";
        string1 = (char *)getNthString((uint8_t *)tmpString, 3);
        xcopy(prefix, string1, stringByteLength(string1) + 1);
        //printStringToConsole(prefix,"--userTI substring 3: ","\n");
        *prefixWidth = prefixWidthOn(prefix, refreshRegist);
      }
    }
  }


  static void elecTI(int16_t regist, char *prefix, int16_t *prefixWidth) {
    if(temporaryInformation == TI_ABC) {
      if(regist == REGISTER_X) {
        strcpy(prefix, "c" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
      else if(regist == REGISTER_Y) {
        strcpy(prefix, "b" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
      else if(regist == REGISTER_Z) {
        strcpy(prefix, "a" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
    }
    else if(temporaryInformation == TI_ABBCCA) {
      if(regist == REGISTER_X) {
        strcpy(prefix, "bc" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
      else if(regist == REGISTER_Y) {
        strcpy(prefix, "ab" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
      else if(regist == REGISTER_Z) {
        strcpy(prefix, "ca" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
    }
    else if(temporaryInformation == TI_012) {
      if(regist == REGISTER_X) {
        strcpy(prefix, "sym2" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
      else if(regist == REGISTER_Y) {
        strcpy(prefix, "sym1" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
      else if(regist == REGISTER_Z) {
        strcpy(prefix, "sym0" STD_SPACE_FIGURE ":");
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
    }
  }



  static void inputRegName(char *prefix, int16_t *prefixWidth) {
    if((currentInputVariable & 0x3fff) < REGISTER_X) {
      sprintf(prefix, " R%02" PRIu16 "?", (uint16_t)(currentInputVariable & 0x3fff));
    }
    else if((currentInputVariable & 0x3fff) <= LAST_SPARE_REGISTER) {
      sprintf(prefix, " %c?", letteredRegisterName(currentInputVariable & 0x3fff));
    }
    else if(((currentInputVariable & 0x3fff) >= FIRST_LOCAL_REGISTER) && (currentInputVariable & 0x3fff) <= LAST_LOCAL_REGISTER) {
      sprintf(prefix, " R.%02" PRIu16 "?", (uint16_t)((currentInputVariable & 0x3fff) - FIRST_LOCAL_REGISTER));
    }
    else if(FIRST_NAMED_VARIABLE <= (currentInputVariable & 0x3fff) && (currentInputVariable & 0x3fff) <= LAST_NAMED_VARIABLE) {
      memcpy(prefix, allNamedVariables[(currentInputVariable & 0x3fff) - FIRST_NAMED_VARIABLE].variableName + 1, allNamedVariables[(currentInputVariable & 0x3fff) - FIRST_NAMED_VARIABLE].variableName[0]);
      strcpy(prefix + allNamedVariables[(currentInputVariable & 0x3fff) - FIRST_NAMED_VARIABLE].variableName[0], "?");
    }
    else if(FIRST_RESERVED_VARIABLE <= (currentInputVariable & 0x3fff) && (currentInputVariable & 0x3fff) <= LAST_RESERVED_VARIABLE) {
      memcpy(prefix, allReservedVariables[(currentInputVariable & 0x3fff) - FIRST_RESERVED_VARIABLE].reservedVariableName + 1, allReservedVariables[(currentInputVariable & 0x3fff) - FIRST_RESERVED_VARIABLE].reservedVariableName[0]);
      strcpy(prefix + allReservedVariables[(currentInputVariable & 0x3fff) - FIRST_RESERVED_VARIABLE].reservedVariableName[0], "?");
    }
    else {
      sprintf(prefix, "??");
    }
    *prefixWidth = prefixWidthAt(prefix, noShiftOffset);
  }


  static void _fnShowRModeTI2(char * prefix, int16_t *prefixWidth, uint16_t mode) {
    prefix[0] = 0;
    stringCopy(prefix, getRoundModeName(mode, abbreviation));
    stringCopy(prefix + stringByteLength(prefix), ": ");
    stringCopy(prefix + stringByteLength(prefix), getRoundModeName(mode, !abbreviation));
    *prefixWidth = stringWidth(prefix, &standardFont, true, true) + 1;
    screenUpdatingMode |= SCRUPD_SKIP_STACK_ONE_TIME;
  }


  static void _fnShowRecallTI(char * prefix, int16_t *prefixWidth) {
    viewRegName2(prefix + sprintf(prefix, "SHOW RCL"));
    *prefixWidth = prefixWidthAt(prefix, noShiftOffset);
    temporaryInformation = TI_NO_INFO;
    screenUpdatingMode |= SCRUPD_SKIP_STACK_ONE_TIME;
  }


  static void _fnShowRModeTI(char * prefix, int16_t *prefixWidth) {
    prefix[0] = 0;
    stringCopy(prefix, getRoundModeName(roundingMode, abbreviation));
    stringCopy(prefix + stringByteLength(prefix), ": ");
    stringCopy(prefix + stringByteLength(prefix), getRoundModeName(roundingMode, !abbreviation));
    *prefixWidth = stringWidth(prefix, &standardFont, true, true) + 1;
    screenUpdatingMode |= SCRUPD_SKIP_STACK_ONE_TIME;
  }


  #if defined(OPTION_SERCON)
    static void _fnShowUsbModeTI(char *prefix, int16_t *prefixWidth) {  // Shows S.MOD in front of X for S.MOD, S.MOD# and the USB menu check boxes, highest bit first
      sprintf(prefix, "IR%u PRT%u KEY%u LCD%u", (usbMode & USBMOD_IR) ? 1u : 0u, (usbMode & USBMOD_PRINTF) ? 1u : 0u, (usbMode & USBMOD_KEYS) ? 1u : 0u,
              (usbMode & USBMOD_LCD) ? 1u : 0u);
      *prefixWidth = stringWidth(prefix, &standardFont, true, true) + 1;
      screenUpdatingMode |= SCRUPD_SKIP_STACK_ONE_TIME;
    }
  #endif // OPTION_SERCON


  static const char grModWords[] = "set pixels\0set pixels on cleared box\0clear pixels\0invert pixels\0clear pixels on filled box";  // GRMOD 0 to 4


  static const char *_nthWord(const char *words, uint32_t n) {  // the word after n terminating zeros
    while(n-- > 0) {
      words += strlen(words) + 1;
    }
    return words;
  }


  #if defined(OPTION_ATEXT_FONTS)
    #define ATF_SIZE      0x0f  // aTextFont_t attr: the aTextFontWords index of the size word, 0 for none
    #define ATF_BASE      0x30  // aTextFont_t attr: the base word, 0 tiny, 1 standard, 2 numeric
    #define ATF_STANDARD  0x10
    #define ATF_NUMERIC   0x20
    #define ATF_BOLD      0x40  // aTextFont_t attr: every glyph column doubled
    #define ATF_BOLDNUM   0x80  // aTextFont_t attr: the bold numeric font
    #define ATF_TINY      5     // aTextFont_t mode of the tiny font, which has no display mode of its own

    typedef struct {
      uint8_t code;
      uint8_t mode;  // display mode of _setStringMode, or ATF_TINY
      uint8_t attr;
    } aTextFont_t;

    static const char aTextFontWords[] = "\0compressed \0enlarged \0reduced height \0small \0tiny\0standard\0numeric";
    static const uint8_t aTextLineHeights[] = {20, 32, 32, 16, 24, 8};  // y-pixels from one line to the next, by mode: stdNoEnlarge to numHalf, then ATF_TINY

    TO_QSPI static const aTextFont_t aTextFonts[] = {
      {10, ATF_TINY,      0},
      {20, stdNoEnlarge,  ATF_STANDARD},
      {21, stdNoEnlarge,  ATF_STANDARD | 1},
      {22, stdNoEnlarge,  ATF_STANDARD | ATF_BOLD},
      {23, stdEnlarge,    ATF_STANDARD | 2},
      {30, stdnumEnlarge, ATF_NUMERIC},
      {31, numHalf,       ATF_NUMERIC | 3},
      {32, numSmall,      ATF_NUMERIC | 4},
      {40, stdnumEnlarge, ATF_NUMERIC | ATF_BOLDNUM},
      {41, numHalf,       ATF_NUMERIC | ATF_BOLDNUM | 3},
    };


    static const aTextFont_t *_aTextFont(uint32_t code) {
      for(uint32_t i = 0; i < nbrOfElements(aTextFonts); i++) {
        if(aTextFonts[i].code == code) {
          return aTextFonts + i;
        }
      }
      return NULL;
    }


    bool_t graFontValid(uint32_t code) {
      return _aTextFont(code) != NULL;
    }
  #endif // OPTION_ATEXT_FONTS


  static void _fnShowSettingTI(char * prefix, int16_t *prefixWidth) {  // the rounding mode, GRMOD, GRFNT, LP% and DP% TIs, written in front of the value in X
    if(temporaryInformation == TI_ROUNDING_MODE) {
      _fnShowRModeTI(prefix, prefixWidth);
      return;
    }
    if(temporaryInformation == TI_GRMOD) {
      sprintf(prefix, "GRMOD: %s", _nthWord(grModWords, graMod));
    }
    #if defined(OPTION_ATEXT_FONTS)
      else if(temporaryInformation == TI_GRFNT) {
        uint8_t attr = _aTextFont(graFont)->attr;
        sprintf(prefix, "GRFNT: %s%s%s", (attr & (ATF_BOLD | ATF_BOLDNUM)) ? "bold " : "", _nthWord(aTextFontWords, attr & ATF_SIZE),
                _nthWord(aTextFontWords, 5 + ((attr & ATF_BASE) >> 4)));
      }
    #endif // OPTION_ATEXT_FONTS
    #if defined(OPTION_LP_DP_TIMING)
      else {
        sprintf(prefix, "%s: %s press time in %%", (temporaryInformation == TI_LPFCT ? "LP%" : "DP%"), (temporaryInformation == TI_LPFCT ? "long" : "double"));
      }
    #endif // OPTION_LP_DP_TIMING
    *prefixWidth = stringWidth(prefix, &standardFont, true, true) + 1;
    screenUpdatingMode |= SCRUPD_SKIP_STACK_ONE_TIME;
  }


  void updateMatrixHeightCache(void) {
    int16_t prefixWidth = 0;
    char prefix[200];

    cachedDisplayStack = 4;

    if(getRegisterDataType(REGISTER_X) == dtReal34Matrix || (calcMode == CM_MIM && getRegisterDataType(matrixIndex) == dtReal34Matrix)) {
      real34Matrix_t matrix;

      if(temporaryInformation == TI_VIEW_REGISTER) {
        viewRegName(prefix, &prefixWidth, noShiftOffset);                     // the matrix height cache measures the X line
      }
      if(temporaryInformation == TI_NO_INFO && currentInputVariable != INVALID_VARIABLE) {
        inputRegName(prefix, &prefixWidth);
      }
      if(calcMode == CM_MIM) {
        matrix = openMatrixMIMPointer.realMatrix;
      }
      else {
        linkToRealMatrixRegister(REGISTER_X, &matrix);
      }
      const uint16_t rows = matrix.header.matrixRows;
      const uint16_t cols = matrix.header.matrixColumns;
      bool_t smallFont = (rows >= 5);
      int16_t dummyVal[MATRIX_MAX_COLUMNS * (MATRIX_MAX_ROWS_ON_SHOW + 1) + 1] = {};   // the width call fills ON_SHOW rows

      bool_t allElementsInColAreIntegers[MATRIX_MAX_COLUMNS] = {};
      getRealMatrixIntegerColumns(&matrix, displayFormat, cols, 0, 0, rows, min(cols, MATRIX_MAX_COLUMNS), allElementsInColAreIntegers);
      // same rule as showRealMatrix, else the height cache reserves stack lines for a width the viewer does not draw

      const int16_t mtxWidth = getRealMatrixColumnWidths(&matrix, prefixWidth, true, &numericFont, dummyVal, dummyVal + MATRIX_MAX_COLUMNS, dummyVal + (MATRIX_MAX_ROWS_ON_SHOW + 1) * MATRIX_MAX_COLUMNS, cols > MATRIX_MAX_COLUMNS ? MATRIX_MAX_COLUMNS : cols, allElementsInColAreIntegers);
      if(abs(mtxWidth) > MATRIX_LINE_WIDTH) {
        smallFont = true;
      }
      if(rows == 2 && cols > 1 && !smallFont) {
        cachedDisplayStack = 3;
      }
      if(rows == 3 && cols > 1) {
        cachedDisplayStack = smallFont ? 3 : 2;
      }
      if(rows == 4 && cols > 1) {
        cachedDisplayStack = smallFont ? 2 : 1;
      }
      if(rows >= 5 && cols > 1) {
        cachedDisplayStack = 2;
      }
      if(calcMode == CM_MIM) {
        cachedDisplayStack -= 2;
      }
      if(cachedDisplayStack > 4) { // in case of overflow
        cachedDisplayStack = 0;
      }
    }
    else if(getRegisterDataType(REGISTER_X) == dtComplex34Matrix || (calcMode == CM_MIM && getRegisterDataType(matrixIndex) == dtComplex34Matrix)) {
      complex34Matrix_t matrix;
      if(temporaryInformation == TI_VIEW_REGISTER) {
        viewRegName(prefix, &prefixWidth, noShiftOffset);                     // the matrix height cache measures the X line
      }
      if(temporaryInformation == TI_NO_INFO && currentInputVariable != INVALID_VARIABLE) {
        inputRegName(prefix, &prefixWidth);
      }
      if(calcMode == CM_MIM) {
        matrix = openMatrixMIMPointer.complexMatrix;
      }
      else {
        linkToComplexMatrixRegister(REGISTER_X, &matrix);
      }
      const uint16_t rows = matrix.header.matrixRows;
      const uint16_t cols = matrix.header.matrixColumns;
      bool_t smallFont = (rows >= 5);
      int16_t dummyVal[MATRIX_MAX_COLUMNS * (MATRIX_MAX_ROWS_ON_SHOW * 2 + 3) + 1] = {};   // the width call fills ON_SHOW rows
      const int16_t mtxWidth = getComplexMatrixColumnWidths(&matrix, prefixWidth, true, &numericFont, dummyVal, dummyVal + MATRIX_MAX_COLUMNS, dummyVal + MATRIX_MAX_COLUMNS * 2, dummyVal + MATRIX_MAX_COLUMNS * 3, dummyVal + MATRIX_MAX_COLUMNS * (MATRIX_MAX_ROWS_ON_SHOW + 3), dummyVal + MATRIX_MAX_COLUMNS * (MATRIX_MAX_ROWS_ON_SHOW * 2 + 3), cols > MATRIX_MAX_COLUMNS ? MATRIX_MAX_COLUMNS : cols,  getComplexRegisterAngularMode(REGISTER_X), getComplexRegisterPolarMode(REGISTER_X) == amPolar);
      if(mtxWidth > MATRIX_LINE_WIDTH) {
        smallFont = true;
      }
      if(rows == 2 && cols > 1 && !smallFont) {
        cachedDisplayStack = 3;
      }
      if(rows == 3 && cols > 1) {
        cachedDisplayStack = smallFont ? 3 : 2;
      }
      if(rows == 4 && cols > 1) {
        cachedDisplayStack = smallFont ? 2 : 1;
      }
      if(rows >= 5 && cols > 1) {
        cachedDisplayStack = 2;
      }
      if(calcMode == CM_MIM) {
        cachedDisplayStack -= 2;
      }
      if(cachedDisplayStack > 4) { // in case of overflow
        cachedDisplayStack = 0;
      }
    }

    if(calcMode == CM_MIM && matrixIndex == REGISTER_X) {
      cachedDisplayStack += 1;
    }
  }


  void displayTemporaryInformationOnX(char *prefix) {
    int16_t       w, prefixWidth;
    uint8_t       savedTempInformation;

    prefixWidth = prefixWidthAt(prefix, noShiftOffset);
    savedTempInformation = temporaryInformation;
    temporaryInformation = TI_NO_INFO;
    refreshRegisterLine(REGISTER_T);
    refreshRegisterLine(REGISTER_Z);
    refreshRegisterLine(REGISTER_Y);
    refreshRegisterLine(REGISTER_X);
    temporaryInformation = savedTempInformation;

    if(getRegisterDataType(REGISTER_X) == dtReal34) {
      clearRegisterLine(REGISTER_X, true, true);
      #if defined(OPTION_DRG_CFG)
        if(getSystemFlag(FLAG_FRACT) && getRegisterAngularMode(REGISTER_X) != amDMS) {
      #else // !OPTION_DRG_CFG
        if(getSystemFlag(FLAG_FRACT)) {
      #endif // OPTION_DRG_CFG
        fractionToDisplayString(REGISTER_X, tmpString);
      }
      else {
        real34ToDisplayString(REGISTER_REAL34_DATA(REGISTER_X), getRegisterAngularMode(REGISTER_X), tmpString, &numericFont, SCREEN_WIDTH - prefixWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, LIMITIRFRAC);
      }
      w = stringWidth(tmpString, &numericFont, false, true);
      showString(prefix, &standardFont, noShiftOffset, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      showString(tmpString, &numericFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE, vmNormal, false, true);
    }
    else if(getRegisterDataType(REGISTER_X) == dtComplex34) {
      clearRegisterLine(REGISTER_X, true, true);
      complex34ToDisplayString(REGISTER_COMPLEX34_DATA(REGISTER_X), tmpString, &numericFont, SCREEN_WIDTH - prefixWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, LIMITIRFRAC, getComplexRegisterAngularMode(REGISTER_X),  getComplexRegisterPolarMode(REGISTER_X) == amPolar, getRegisterExpStep(REGISTER_X));
      w = stringWidth(tmpString, &numericFont, false, true);
      showString(prefix, &standardFont, noShiftOffset, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      showString(tmpString, &numericFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE, vmNormal, false, true);
    }
    else if(getRegisterDataType(REGISTER_X) == dtLongInteger) {
      clearRegisterLine(REGISTER_X, true, true);
      longIntegerRegisterToDisplayString(REGISTER_X, tmpString, TMP_STR_LENGTH, SCREEN_WIDTH - prefixWidth, 50, true);
      w = stringWidth(tmpString, &numericFont, false, true);
      showString(prefix, &standardFont, noShiftOffset, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      if(w <= SCREEN_WIDTH-prefixWidth) {
        showString(tmpString, &numericFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE, vmNormal, false, true);
      }
      else {
        w = stringWidth(tmpString, &standardFont, false, true);
        if(w > SCREEN_WIDTH-prefixWidth) {
          //errorMoreInfo("Long integer representation too wide!\n%s", tmpString);
          strcpy(tmpString, "Long integer representation too wide!");
        }
        w = stringWidth(tmpString, &standardFont, false, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, false, true);
      }
    }
    else {
      showString(prefix, &standardFont, noShiftOffset, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
    }
  }


  void _displayIJ(calcRegister_t regist, char *prefix, int16_t *prefixWidth) {
    if(lastErrorCode != 0) {
      return;
    }
    real_t iir, jjr;

    int32_t iii, jji;
    bool_t bb;
    // uses errorMessage string to store old I & J
    iii = lastI;
    jji = lastJ;
    if(iii == 0xFFFF || jji == 0xFFFF) {
      bb  = getRegisterAsRealQuiet(REGISTER_I, &iir) && getRegisterAsRealQuiet(REGISTER_J, &jjr);
      if(bb) {                                            // a refused I stops the && before the second call, so jjr is unwritten too
        iii = realToUint32C47(&iir, NULL);
        jji = realToUint32C47(&jjr, NULL);
      }
    }
    else {
      bb = true;
    }


    if(bb) {
      if(0 <= iii && iii < 200 && 0 <= jji && jji < 200) {
        prefix[0] = 0;
        *prefixWidth = 0;
        char tmp[16];
        nameRegis(matrixIndex, tmp);
// M[Ir Jc]=INDEXname[1, 2]=
        if(regist == REGISTER_X && temporaryInformation == TI_MIJEQ) {
          sprintf(prefix, STD_MU "[I" STD_SUB_r STD_SPACE_4_PER_EM "J" STD_SUB_c "]=%s[%u" STD_SPACE_3_PER_EM "%u]%s", tmp, (uint8_t)iii, (uint8_t)jji, (temporaryInformation == TI_MIJEQ ? "=" : ""));
        }
// M[Ir Jc]=INDEXname[1, 2]
        else if(regist == REGISTER_X && temporaryInformation == TI_MIJ) {
          sprintf(prefix, STD_MU "[I" STD_SUB_r STD_SPACE_4_PER_EM "J" STD_SUB_c "]=%s[%u" STD_SPACE_3_PER_EM "%u]", tmp, (uint8_t)iii, (uint8_t)jji);
        }
//R00 [Ir=1 Jc=1]: Jc=
        else if(regist == REGISTER_X && ((iii != 0 && temporaryInformation == TI_I) || (jji != 0 && temporaryInformation == TI_J))) {
         sprintf(prefix, "%s[I" STD_SUB_r "=%u" STD_SPACE_4_PER_EM "J" STD_SUB_c "=%u]%s", tmp, (uint8_t)iii, (uint8_t)jji, temporaryInformation == TI_I ? ": I" STD_SUB_r "=" : ": J" STD_SUB_c "=");
        }
//R00: Ir=
//R00: Jr=
        else if(iii != 0 && jji != 0) {
          if(regist == REGISTER_Y) {
            sprintf(prefix, STD_MU STD_SPACE_4_PER_EM "%s:I" STD_SUB_r "=", tmp);
          }
          else if(regist == REGISTER_X) {
            sprintf(prefix, STD_MU STD_SPACE_4_PER_EM "%s:J" STD_SUB_c "=", tmp);
          }
        }
        *prefixWidth = prefixWidthOn(prefix, regist);
      }
    }
  }


#if defined(OPTION_VECTOR)
  #define compact true
  static inline const char  *e0(void) { return getSystemFlag(FLAG_3DXYZ) ? "x"       : "i";       }
  static inline const char  *e1(void) { return getSystemFlag(FLAG_3DXYZ) ? "y"       : "j";       }
  static inline const char  *e2(void) { return getSystemFlag(FLAG_3DXYZ) ? "z"       : "k";       }
  static inline const char *_e0(void) { return getSystemFlag(FLAG_3DXYZ) ? STD_SUB_x : STD_SUB_i; }
  static inline const char *_e1(void) { return getSystemFlag(FLAG_3DXYZ) ? STD_SUB_y : STD_SUB_j; }
  static inline const char *_e2(void) { return getSystemFlag(FLAG_3DXYZ) ? STD_SUB_z : STD_SUB_k; }
  #define  interspace STD_SPACE_HAIR
  void tiVector(calcRegister_t regist, char *prefix, int16_t *prefixWidth, bool_t shrt) {
    prefix[0] = 0;
    *prefixWidth = 0;
    if(temporaryInformation == TI_VECTORCOMP_3DSPH && getRegisterDataType(regist) == dtReal34 && regist >= REGISTER_X && regist <= REGISTER_Z) {   //3D Components SPH
      if(getSystemFlag(FLAG_3DPHYS)) {
        switch(regist) {
          case REGISTER_Z: {snprintf(prefix, 50, "[r  ] =");                                           break;}
          case REGISTER_Y: {snprintf(prefix, 50, "[ %s%s ] =",      STD_theta_m, _e2());               break;}
          case REGISTER_X: {snprintf(prefix, 50, "[  %s%s%s] =",    STD_phi_m, _e0(), _e1());          break;}
          default:;
        }
      } else {
        switch(regist) {
          case REGISTER_Z: {snprintf(prefix, 50, "[%s  ] =",        STD_rho);                          break;}
          case REGISTER_Y: {snprintf(prefix, 50, "[ %s%s%s ] =",    STD_theta_m, _e0(), _e1());        break;}
          case REGISTER_X: {snprintf(prefix, 50, "[  %s%s] =",      STD_phi_m, _e2());                 break;}
          default:;
        }
      }
    }

    else if(temporaryInformation == TI_VECTORCOMP_3DCYL && getRegisterDataType(regist) == dtReal34 && regist >= REGISTER_X && regist <= REGISTER_Z) {   //3D Components CYL
      if(getSystemFlag(FLAG_3DPHYS)) {
        switch(regist) {
          case REGISTER_Z: {snprintf(prefix, 50, "[%s  ] =",     STD_rho);                             break;}
          case REGISTER_Y: {snprintf(prefix, 50, "[ %s%s%s ] =", STD_phi_m, _e0(), _e1());             break;}
          case REGISTER_X: {snprintf(prefix, 50, "[  %s] =",     e2());                                break;}
          default:;
        }
      } else {
        switch(regist) {
          case REGISTER_Z: {snprintf(prefix, 50, "[r  ] =");                                           break;}
          case REGISTER_Y: {snprintf(prefix, 50, "[ %s%s%s ] =", STD_theta_m, _e0(), _e1());           break;}
          case REGISTER_X: {snprintf(prefix, 50, "[  %s] =",     e2());                                break;}
          default:;
        }
      }
    }

    else if(temporaryInformation == TI_VECTORCOMP_3DRECT && getRegisterDataType(regist) == dtReal34 && regist >= REGISTER_X && regist <= REGISTER_Z) {   //3D Components RECT
      switch(regist) {
        case REGISTER_Z: {snprintf(prefix, 50, "[%s  ] =",  e0());                                     break;}
        case REGISTER_Y: {snprintf(prefix, 50, "[ %s ] =",  e1());                                     break;}
        case REGISTER_X: {snprintf(prefix, 50, "[  %s] =",  e2());                                     break;}
        default:;
      }
    }

    else if(temporaryInformation == TI_VECTORCOMP_2DPOLAR && getRegisterDataType(regist) == dtReal34 && regist >= REGISTER_X && regist <= REGISTER_Y) {   //2D Components POLAR
      switch(regist) {
        case REGISTER_Y: {snprintf(prefix, 50, "[r ] =");                                             break;}
        case REGISTER_X: {snprintf(prefix, 50, "[ %s%s%s] =", STD_theta_m, _e0(), _e1());             break;}
        default:;
      }
    }

    else if(temporaryInformation == TI_VECTORCOMP_2DRECT && getRegisterDataType(regist) == dtReal34 && regist >= REGISTER_X && regist <= REGISTER_Y) {   //2D Components RECT
      switch(regist) {
        case REGISTER_Y: {snprintf(prefix, 50, "[%s ] =", e0());                                      break;}
        case REGISTER_X: {snprintf(prefix, 50, "[ %s] =", e1());                                      break;}
        default:;
      }
    }

    else if(isRegisterMatrix3dVector(regist)) {
      if(getVectorRegisterPolarMode(regist) == amPolarSPH) {  //3D
        if(getSystemFlag(FLAG_3DPHYS)) {
          if(shrt) {
            snprintf(prefix, 50, "%s%s%s", "r", STD_theta_m, STD_phi_m);   // [r th_z phi_xy] PHYS
          }
          else {
            snprintf(prefix, 50, "[%s%s%s%s%s%s%s%s]" STD_SUB_P, "r", interspace, STD_theta_m, _e2(), interspace, STD_phi_m, _e0(), _e1());   // [r th_z phi_xy] PHYS
          }
        }
        else {
          if(shrt) {
            snprintf(prefix, 50, "%s%s%s", STD_rho, STD_theta_m, STD_phi_m);   // [rho th_xy phi_z]
          }
          else {
            snprintf(prefix, 50, "[%s%s%s%s%s%s%s%s]" STD_SUB_M, STD_rho, interspace, STD_theta_m, _e0(), _e1(), interspace, STD_phi_m, _e2());   // [rho th_xy phi_z]
          }
        }
      }
      else if(getVectorRegisterPolarMode(regist) == amPolarCYL) {
        if(getSystemFlag(FLAG_3DPHYS)) {
          if(shrt) {
            snprintf(prefix, SCREEN_WIDTH, "%s%s%s", STD_rho, STD_phi_m, e2());                       // [rho phi_xy z] PHYS
          }
          else {
            snprintf(prefix, SCREEN_WIDTH, "[%s%s%s%s%s%s%s]" STD_SUB_P, STD_rho, interspace, STD_phi_m, _e0(), _e1(), interspace, e2());                       // [rho phi_xy z] PHYS
          }
        }
        else {
          if(shrt) {
            snprintf(prefix, SCREEN_WIDTH, "%s%s%s", "r", STD_theta_m, e2());                       // [r th_xy z]
          }
          else {
            snprintf(prefix, SCREEN_WIDTH, "[%s%s%s%s%s%s%s]" STD_SUB_M, "r", interspace, STD_theta_m, _e0(), _e1(), interspace, e2());                       // [r th_xy z]
          }
        }
      }
      else {
        if(shrt) {
          snprintf(prefix, SCREEN_WIDTH, "%s%s%s", e0(), e1(), e2());                                               // [x y z]
        }
        else {
          snprintf(prefix, SCREEN_WIDTH, "[%s%s%s%s%s]", e0(), interspace, e1(), interspace, e2());                                               // [x y z]
        }
      }
    }

    else if(isRegisterMatrix2dVector(regist)) {               //2D
      if(getVectorRegisterPolarMode(regist) != amPolar) {
        if(shrt) {
          snprintf(prefix, SCREEN_WIDTH, "%s%s", e0(), e1());
        }
        else {
          snprintf(prefix, SCREEN_WIDTH, "[%s%s%s]", e0(), interspace, e1());
        }
      }
      else {
        if(shrt) {
          snprintf(prefix, SCREEN_WIDTH, "%s%s", "r", STD_theta_m);
        }
        else {
          snprintf(prefix, SCREEN_WIDTH, "[%s%s%s%s%s]", "r", interspace, STD_theta_m, _e0(), _e1());
        }
      }
    }

    else {
      return;
    }

    *prefixWidth = prefixWidthOn(prefix, regist);
  }
#endif //OPTION_VECTOR



  static void __displaySolver(calcRegister_t regist, char *prefix, int16_t *prefixWidth, int16_t no) {
      char noo[32];
      real_t t;
      uint16_t variableNo = currentSolverVariable - FIRST_RESERVED_VARIABLE;
      switch(no) {
        case  2: strcpy(noo, STD_SUB_p STD_SUB_r STD_SUB_e STD_SUB_v " =");
                   break;
        case  1: strcpy(noo, " =" );
                   if(getRegisterAsRealQuiet(REGISTER_T, &t)) {
                     if(!realIsSpecial(&t) && realIsAnInteger(&t) && realToInt32C47(&t, NULL) == 200) {
                      strcat(noo, " (conjugates)");
                     }
                   }
                   break;
        default: strcpy(noo, " =" );
                   break;
      }
      if(currentSolverVariable >= FIRST_RESERVED_VARIABLE) {
        memcpy(prefix, allReservedVariables[variableNo].reservedVariableName + 1, allReservedVariables[variableNo].reservedVariableName[0]);
        strcpy(prefix + allReservedVariables[variableNo].reservedVariableName[0], noo);
        strcat(prefix + allReservedVariables[variableNo].reservedVariableName[0], &varDescr[variableNo].Desc[0]);
      }
      else {
        memcpy(prefix, allNamedVariables[currentSolverVariable - FIRST_NAMED_VARIABLE].variableName + 1, allNamedVariables[currentSolverVariable - FIRST_NAMED_VARIABLE].variableName[0]);
        strcpy(prefix + allNamedVariables[currentSolverVariable - FIRST_NAMED_VARIABLE].variableName[0], noo);
      }
      *prefixWidth = prefixWidthOn(prefix, regist);
  }

  void _displaySolverOutput(calcRegister_t regist, char *prefix, int16_t *prefixWidth) {
    if(regist == REGISTER_X || regist == REGISTER_Y) {
      __displaySolver(regist, prefix, prefixWidth, regist - REGISTER_X +1);
    }
    else if(regist == REGISTER_Z) {
      strcpy(prefix, "Accuracy " STD_ALMOST_EQUAL);
      *prefixWidth = prefixWidthAt(prefix, noShiftOffset);
    }
    if(regist == REGISTER_T) {
      strcpy(prefix, "Result Code =");
      *prefixWidth = prefixWidthOn(prefix, regist);
    }
  }

  void _displaySolverInput(calcRegister_t regist, char *prefix, int16_t *prefixWidth) {
    if(regist == REGISTER_X) {
      __displaySolver(regist, prefix, prefixWidth, -1);
    }
  }

  // The derivative's step key. It stores into its own variable and leaves the selection alone, so the line names the step and not currentSolverVariable.
  void _displayDerivStep(calcRegister_t regist, char *prefix, int16_t *prefixWidth) {
    if(regist == REGISTER_X) {
      strcpy(prefix, STD_delta STD_SUB_d " =");
      *prefixWidth = prefixWidthAt(prefix, noShiftOffset);
    }
  }

  #define noLine false
  static void _displaySigmaPlus(calcRegister_t regist, char *prefix, int16_t *prefixWidth, bool_t doLine) {
    int32_t w = realToInt32C47(SIGMA_N, NULL);
    if(regist == REGISTER_X) {
      sprintf(prefix, "%03" PRId32 " data point", w);
      if(w > 1) {
        stringCopy(prefix + stringByteLength(prefix), "s");
      }
      *prefixWidth = prefixWidthOn(prefix, regist);
      if(doLine) {
        drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_Y_LINE - 2);
      }
    }
  }



void _displayRegType(calcRegister_t regist, char *prefix, int16_t *prefixWidth) {
  TO_QSPI static const char typeName[][14]    = { "LongInteger", "Real", "Complex", "Time", "Date", "String", "RealMatrix", "ComplexMatrix", "ShortInteger", "Config", "UnitReal" };
  TO_QSPI static const char angleSuffix[][10] = { (", MUL" STD_pi), ", DMS", ", Degree", ", Grad", ", Radian" };
  TO_QSPI static const char vecDim[][3]       = { "", "", "2D", "3D", "3D", "" };
  TO_QSPI static const char coordMode[][6]    = { "RECT", "POLAR", "RECT", "RECT", "SPH", "CYL" };
  if(regist == REGISTER_X) {
    real_t t;
    if(!getRegisterAsRealQuiet(REGISTER_X, &t)) {         // the decode below needs t, and a type the conversion refuses, a date or a string, leaves it unwritten
      return;
    }
    int32_t typeIdx = realToInt32C47(&t, NULL);           // integer part: data type
    realMultiply(&t, const_1000, &t, &ctxtReal34);
    int32_t subCode = realToInt32C47(&t, NULL) - 1000*typeIdx;
    int angSub  = subCode / 100;                          // angle: 0=RECT 1=MulPi 2=DMS 3=Deg 4=Grad 5=Rad
    int polRec  = (subCode / 10) % 10;                    // type6: 0=1Dvec 2=2Dvec 3=3DSPH/RECT 4=3DCYL; type7: 0=RECT 1=POLAR
    int vecType = subCode % 10;                           // 0=non-vector 1=row 2=col
    char typeStr[40];
    strcpy(typeStr, (typeIdx >= 0 && typeIdx < (int32_t)(sizeof(typeName) / sizeof(typeName[0]))) ? typeName[typeIdx] : "?");
    if(typeIdx == 8) {                                    // ShortInteger: angSub*10+polRec = base
      char baseSuffix[24];
      sprintf(baseSuffix, ", base %d", angSub*10 + polRec);
      strcat(typeStr, baseSuffix);
    }
    else if(typeIdx == 6) {                             // RealMatrix
      if(polRec == 0 && vecType > 0) {                    // 1D row/col vector
        strcat(typeStr, vecType == 2 ? ", col vector" : ", row vector");
      }
      else if(polRec == 0 && vecType == 0) {            // plain non-vector matrix
        // no suffix
      }
      else if(polRec >= 2 && polRec <= 4) {             // 2D/3D vector
        int modeIdx = polRec == 4 ? 5 : polRec == 3 ? (angSub == 0 ? 3 : 4) : (angSub == 0 ? 2 : 1);
        strcat(typeStr, ", ");
        strcat(typeStr, vecDim[polRec]);
        strcat(typeStr, " ");
        strcat(typeStr, coordMode[modeIdx]);
        if(angSub >= 1 && angSub <= 5) {
          strcat(typeStr, angleSuffix[angSub - 1]);
        }
        if(vecType == 2) {
          strcat(typeStr, ", col");
        }
      }
    }
    else if(typeIdx == 7) {                             // ComplexMatrix: polRec 0=RECT 1=POLAR only
      strcat(typeStr, ", ");
      strcat(typeStr, polRec == 0 ? coordMode[0] : coordMode[1]);
      if(angSub >= 1 && angSub <= 5) {
        strcat(typeStr, angleSuffix[angSub - 1]);
      }
      if(vecType == 1) {
        strcat(typeStr, ", row");
      }
      else if(vecType == 2) {
        strcat(typeStr, ", col");
      }
    }
    else if(typeIdx == 2) {                             // Complex: RECT or POLAR + angle
      strcat(typeStr, ", ");
      strcat(typeStr, angSub == 0 ? coordMode[0] : coordMode[1]);
      if(angSub >= 1 && angSub <= 5) {
        strcat(typeStr, angleSuffix[angSub - 1]);
      }
    }
    else {                                              // Real and others: angle suffix only
      if(angSub >= 1 && angSub <= 5) {
        strcat(typeStr, angleSuffix[angSub - 1]);
      }
    }
    sprintf(prefix, "%s", typeStr);
    *prefixWidth = prefixWidthOn(prefix, regist);
  }
}


/*
#ifdef PC_BUILD
void testDisplayRegType(uint16_t aaa) {
  typedef struct {
    uint32_t   val;        // code * 1000 as integer
    const char *intended;
  } testCase_t;

  static const testCase_t cases[] = {
    // Long Integer
    {     0, "LongInteger"                                    },
    // Real
    {  1000, "Real"                                           },
    {  1100, "Real" ", MUL" STD_pi                            },
    {  1200, "Real, DMS"                                      },
    {  1300, "Real, Degree"                                   },
    {  1400, "Real, Grad"                                     },
    {  1500, "Real, Radian"                                   },
    // Complex
    {  2000, "Complex, RECT"                                  },
    {  2100, "Complex, POLAR" ", MUL" STD_pi                  },
    {  2200, "Complex, POLAR, DMS"                            },
    {  2300, "Complex, POLAR, Degree"                         },
    {  2400, "Complex, POLAR, Grad"                           },
    {  2500, "Complex, POLAR, Radian"                         },
    // Time Date String Config
    {  3000, "Time"                                           },
    {  4000, "Date"                                           },
    {  5000, "String"                                         },
    {  9000, "Config"                                         },
    // RealMatrix plain
    {  6000, "RealMatrix"                                     },
    // RealMatrix 1D
    {  6001, "RealMatrix, row vector"                         },
    {  6002, "RealMatrix, col vector"                         },
    // RealMatrix 2D
    {  6020, "RealMatrix, 2D RECT"                            },
    {  6022, "RealMatrix, 2D RECT, col"                       },
    {  6120, "RealMatrix, 2D POLAR" ", MUL" STD_pi            },
    {  6122, "RealMatrix, 2D POLAR" ", MUL" STD_pi ", col"    },
    {  6220, "RealMatrix, 2D POLAR, DMS"                      },
    {  6320, "RealMatrix, 2D POLAR, Degree"                   },
    {  6420, "RealMatrix, 2D POLAR, Grad"                     },
    {  6520, "RealMatrix, 2D POLAR, Radian"                   },
    {  6522, "RealMatrix, 2D POLAR, Radian, col"              },
    // RealMatrix 3D RECT
    {  6030, "RealMatrix, 3D RECT"                            },
    {  6032, "RealMatrix, 3D RECT, col"                       },
    // RealMatrix 3D SPH
    {  6130, "RealMatrix, 3D SPH" ", MUL" STD_pi              },
    {  6230, "RealMatrix, 3D SPH, DMS"                        },
    {  6330, "RealMatrix, 3D SPH, Degree"                     },
    {  6430, "RealMatrix, 3D SPH, Grad"                       },
    {  6530, "RealMatrix, 3D SPH, Radian"                     },
    {  6532, "RealMatrix, 3D SPH, Radian, col"                },
    // RealMatrix 3D CYL
    {  6140, "RealMatrix, 3D CYL" ", MUL" STD_pi              },
    {  6240, "RealMatrix, 3D CYL, DMS"                        },
    {  6340, "RealMatrix, 3D CYL, Degree"                     },
    {  6440, "RealMatrix, 3D CYL, Grad"                       },
    {  6540, "RealMatrix, 3D CYL, Radian"                     },
    {  6542, "RealMatrix, 3D CYL, Radian, col"                },
    // ComplexMatrix RECT
    {  7000, "ComplexMatrix, RECT"                            },
    {  7001, "ComplexMatrix, RECT, row"                       },
    {  7002, "ComplexMatrix, RECT, col"                       },
    // ComplexMatrix POLAR
    {  7110, "ComplexMatrix, POLAR" ", MUL" STD_pi            },
    {  7210, "ComplexMatrix, POLAR, DMS"                      },
    {  7310, "ComplexMatrix, POLAR, Degree"                   },
    {  7410, "ComplexMatrix, POLAR, Grad"                     },
    {  7510, "ComplexMatrix, POLAR, Radian"                   },
    {  7511, "ComplexMatrix, POLAR, Radian, row"              },
    {  7512, "ComplexMatrix, POLAR, Radian, col"              },
    // ShortInteger
    {  8020, "ShortInteger, base 2"                           },
    {  8160, "ShortInteger, base 16"                          }
  };

  int      n = sizeof(cases) / sizeof(cases[0]);
  int      fails = 0;
  char     actual[60];
  int16_t  w;
  char     codeStr[12];

  printf("\n%-7s  %-44s  %-44s  %s\n",
    "Code", "Intended", "Actual", "");
  printf("%-7s  %-44s  %-44s  %s\n",
    "-------", "--------------------------------------------",
    "--------------------------------------------", "------");

  for(int i = 0; i < n; i++) {
    reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
    real34Zero(REGISTER_REAL34_DATA(REGISTER_X));
    uInt32ToReal34(cases[i].val, REGISTER_REAL34_DATA(REGISTER_X));
    real34Divide(REGISTER_REAL34_DATA(REGISTER_X), const34_1000, REGISTER_REAL34_DATA(REGISTER_X));
    actual[0] = 0; w = 0;
    _displayRegType(REGISTER_X, actual, &w);

    uint32_t v = cases[i].val;
    if(v % 1000 == 0) {
      sprintf(codeStr, "%u",     v/1000);
    }
    else {
      sprintf(codeStr, "%u.%03u", v/1000, v%1000);
    }

    int ok = strcmp(actual, cases[i].intended) == 0;
    if(!ok) {
      fails++;
    }

    char sss[100], ttt[100];
    stringToASCII(cases[i].intended, sss);
    stringToASCII(actual, ttt);
    printf("%-7s  %-44s  %-44s  %s\n", codeStr, sss, ttt, ok ? "OK" : "FAIL");
  }
  printf("\n%d/%d passed\n", n - fails, n);
}
#endif // PC_BUILD
*/




static bool_t displayTrueFalse(calcRegister_t regist) {
      char sss[10];
      #define clearOffset -2
      if(temporaryInformation == TI_FALSE) {
        if(clearOffset != 0) {
          sprintf(sss, "     ");
          showString(sss, &standardFont, 1, Y_POSITION_OF_TRUE_FALSE_LINE + 6 + clearOffset, vmNormal, true, true); //blank a little higher, 2 pixel
        }
        sprintf(sss, "false");
        showString(sss, &standardFont, 1, Y_POSITION_OF_TRUE_FALSE_LINE + 6, vmNormal, true, true);
        return true;
      }

      else if(temporaryInformation == TI_TRUE) {
        if(clearOffset != 0) {
          sprintf(sss, "    ");
          showString(sss, &standardFont, 1, Y_POSITION_OF_TRUE_FALSE_LINE + 6 + clearOffset, vmNormal, true, true); //blank a little higher, 2 pixel
        }
        sprintf(sss, "true");
        showString(sss, &standardFont, 1, Y_POSITION_OF_TRUE_FALSE_LINE + 6, vmNormal, true, true);
        return true;
      }
      return false;
  }



  #define BASEMODE_OFFSET_X 2
  #define BASEMODE_OFFSET_Y 2

  static void _showBaseModeLine(calcRegister_t rowReg, const char *text, const char *prefix, bool_t enhanced) {
    const int32_t lineY      = Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(rowReg - REGISTER_X) + (fontForShortInteger == &standardFont ? 6 : 0);
    const int32_t indent     = lineIndent(rowReg);
    const int32_t rightEdge  = enhanced ? SCREEN_WIDTH - indent : SCREEN_WIDTH;
    const bool_t  firstCol   = enhanced ? fontForShortInteger == &tinyFont : false;
    const int32_t textWidth  = stringWidth(text, fontForShortInteger, firstCol, true);
    const bool_t  prefixFits = textWidth + stringWidth(prefix, &standardFont, false, true) <= rightEdge;

    if(lastErrorCode == 0 && prefixFits) {
      showString(prefix, &standardFont, indent, lineY + (rowReg == REGISTER_T ? BASEMODE_OFFSET_Y : 0), vmNormal, false, true);
    }
    if(enhanced) {
      showStringEnhanced(text, fontForShortInteger, prefixFits ? rightEdge - textWidth - 3 : indent, lineY, vmNormal, firstCol, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
    }
    else {
      showString(text, fontForShortInteger, SCREEN_WIDTH - textWidth, lineY, vmNormal, false, true);
    }
  }


  static uint8_t _baseModeBaseT(void) {
    return dispBase == 0 ? (!getSystemFlag(FLAG_BCD) ? 16 : 1) : dispBase;        // base 1 is BCD, #10
  }


  static uint8_t _baseModeNextBase(uint8_t skip) {
    static const uint8_t order[3] = {10, 16, 2};
    const uint8_t baseX = getRegisterShortIntegerBase(calcMode == CM_NIM ? REGISTER_Y : REGISTER_X);
    const uint8_t baseT = _baseModeBaseT();
    uint8_t i;

    for(i = 0; i < 3; i++) {
      if(order[i] != skip && order[i] != baseX && order[i] != baseT) {
        return order[i];
      }
    }
    return 0;
  }


  static uint8_t _baseModeBaseZ(void) {
    const uint8_t baseX = getRegisterShortIntegerBase(calcMode == CM_NIM ? REGISTER_Y : REGISTER_X);

    if(_baseModeBaseT() != 16) {                                                  // base 16 always shows, on T where dBASE puts it there and on Z otherwise
      return 16;
    }
    if(displayStackSHOIDISP == 3 && baseX != 2) {                                 // with T on 16 and three rows, Z takes base 2 and the Y line below it takes the value base
      return 2;
    }
    return _baseModeNextBase(0);
  }


  static uint8_t _baseModeBaseY(void) {
    return _baseModeNextBase(_baseModeBaseZ());
  }


  static uint8_t _baseModeLinesBelowT(void) {
    if(displayStackSHOIDISP <= 1 || _baseModeBaseZ() == 0) {
      return 0;
    }
    if(displayStackSHOIDISP == 2 || _baseModeBaseY() == 0) {                      // the Y row has no base of its own to show, so it goes back to the stack
      return 1;
    }
    return 2;
  }


  void displayBaseMode(calcRegister_t regist) {
     calcRegister_t Register_X = calcMode == CM_NIM ? REGISTER_Y : REGISTER_X;

     //JM SHOIDISP // use the top part of the screen for HEX and BIN    //JM vv SHOIDISP

//OLD !!!
     //  screen row     dSI=1         dSI=2                  dSI=3
     //  T              dBASE or 16   dBASE or 16            dBASE or 16
     //  Z              stack Z       10, or 16 with dBASE   2
     //  Y              stack Y       stack Y                10, or 16 with dBASE
     //  X              own base      own base               own base
     //  No row looks at what any other row shows, so a base appears twice whenever dBASE or the register's own base lands on one that is already up.

//CURRENT !!!
     //  screen row     dSI=1         dSI=2                  dSI=3
     //  T              dBASE or 16   dBASE or 16            dBASE or 16
     //  Z              stack Z       16, else 10, else 2    16, else 2, else 10
     //  Y              stack Y       stack Y                10, else 16, else 2
     //  X              own base      own base               own base
     //  Base 16 always shows, on T where dBASE puts it there and on Z otherwise. Every other row skips a base that X, that T, or that the row above it shows,
     //  and goes back to the stack where 10, 16 and 2 are all shown already.
     if(BASEMODEREGISTERX && regist == REGISTER_X && lastErrorCode == 0) {


       if(getRegisterDataType(REGISTER_X) == dtShortInteger) {

         //handle Reg Pos Y
         if(displayStack == 1 && calcMode != CM_NIM) {
           shortIntegerToDisplayString(Register_X, tmpString, true, _baseModeBaseY(), SCREEN_WIDTH);
           _showBaseModeLine(REGISTER_Y, tmpString, "X: ", false);
         }


         //handle reg pos Z
         if((displayStack == 1 && calcMode != CM_NIM) || displayStack == 2){
           shortIntegerToDisplayString(Register_X, tmpString, true, _baseModeBaseZ(), SCREEN_WIDTH);
           _showBaseModeLine(REGISTER_Z, tmpString, "X: ", false);
         }


         //handle reg pos T
         if(((displayStack == 1 && calcMode != CM_NIM) || displayStack == 2 || displayStack == 3) && temporaryInformation != TI_VIEW_REGISTER) {   // a VIEW line owns the T row while it is up
           shortIntegerToDisplayString(Register_X, tmpString, true,  _baseModeBaseT(), SCREEN_WIDTH);
           _showBaseModeLine(REGISTER_T, tmpString, "X: ", false);
         }

       }
       else if(getRegisterDataType(REGISTER_X) == dtLongInteger && !solverEstimatesUsed) {
         //handle longinteger in pos T
         if(((displayStack == 1 && calcMode != CM_NIM) || displayStack == 2 || displayStack == 3) && temporaryInformation != TI_VIEW_REGISTER) {   // a VIEW line owns the T row while it is up
           longIntegerToHexDisplayString(REGISTER_X, tmpString, true,  _baseModeBaseT(), SCREEN_WIDTH - lineIndent(REGISTER_T));
           _showBaseModeLine(REGISTER_T, tmpString, "X:" STD_INTEGER_Z ": ", true);
         }
       }

       if(displayStack == 3) {
         drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_Z_LINE - 2);
       }
       else if(displayStack == 2) {
         drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_Y_LINE - 2);
       }
       else if(displayStack == 1) {
         drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_X_LINE - 2);
       }
     }                                                                 //JM ^^
  }


  // Calculates a shortened real, using only reaal34
  bool_t registerFMA(calcRegister_t regist, real_t *tmp1, real_t *tmp2, real_t *tmp4, real34_t *tmp3, angularMode_t *angle, realContext_t *c) {
    if(getRegisterDataType(regist) == dtShortInteger || getRegisterDataType(regist+1) == dtShortInteger || getRegisterDataType(regist+2) == dtShortInteger) {  //check for SI, because getRegisterAsRealQuiet will accept SI as leagl number.
      return false;
    }
    if(!getRegisterAsRealQuiet(regist, tmp1)) {
      return false;
    }
    if(getRegisterDataType(regist) == dtReal34) {
      *angle = getRegisterAngularMode(regist);
    } else {
      *angle = amNone;
    }
    if(!getRegisterAsRealQuiet(regist+1, tmp2)) {
      return false;
    }
    if(!getRegisterAsRealQuiet(regist+2, tmp4)) {
      return false;
    }
    realContext_t fmaContext = *c;
    fmaContext.round = roundingModeTable[displayRoundingMode];         // X x Y + Z is rounded once to the digits of c by DRM
    #if defined(OPTION_XFN_1000)
      if(isXFNregisterValid3r(regist)) {
        return registerMultiplyAddToReal34(regist, tmp3, &fmaContext);         // a long integer is converted in full, not at 75 digits
      }
    #endif // OPTION_XFN_1000
    realFMA(tmp1, tmp2, tmp4, tmp1, &fmaContext);
    realToReal34(tmp1, tmp3);
    return true;
  }

#define LRWidth 140

static void displayLRtemporaryInformation(char *prefix1, char *prefix2, char *prefix, const char *label, bool_t prefixPre, bool_t prefixPost,
                                          int16_t *prefixWidth, int16_t indent) {
   strcpy(prefix, prefix1);
   strcat(prefix, getCurveFitModeFormula(lrChosen));
   strcat(prefix, prefix2);
     while(stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent < LRWidth) {
    strcat(prefix, STD_SPACE_6_PER_EM);
  }
  strcat(prefix, label);
  strcat(prefix, STD_SPACE_4_PER_EM "=" STD_SPACE_HAIR);
  *prefixWidth = stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent;
}

  #define RESTORE_T true

  static void _refreshRegisterLine(calcRegister_t regist, bool_t restoreRegisterT) {
    int32_t w = 0;
    int16_t wLastBaseNumeric, wLastBaseStandard, prefixWidth = 0, lineWidth = 0;
    bool_t prefixPre = true;
    bool_t prefixPost = true;
    const uint8_t origDisplayStack = displayStack;
    bool_t distModeActive = false;

    char prefix[200], lastBase[20];

    const int pendingKey = key_tail();                          // peek the DMCP buffer before the pop empties it: >0 a press, 0 a release, -1 nothing
    keyBuffer_pop();                                            // This causes key updates while the longer time processing register updates happen
    if( !skippedStackLines && (calcMode == CM_NORMAL || calcMode == CM_MIM) &&
        !(regist == REGISTER_X)&&// || regist == REGISTER_Y) &&
        !runningOnSimOrUSB &&                                   // Not on USB: a polar complex or polar vector line takes a rectangular to polar conversion per draw, so defer it and reach the X line and the waiting key sooner: See timer.c fnTimerEndOfActivity()
        pendingKey > 0 &&                                       // a press, not a release: the file chooser returns without waiting for the release of the key that closed it, and deferring a line does nothing for a release
        !emptyKeyBuffer() &&
        key_empty() == 1
        ) {
      skippedStackLines = true;
      return;
    }

    /* The function name is drawn over the T line, and nothing draws it a second time: showFunctionName runs from the key handling, never from a composition. A T
     * register drawn into that band would overwrite the name, and the next push would take it off the screen early. The register refresh returns instead, and
     * hideFuncName marks the band when the name comes down.
     */
    if(functionNameOnScreen && regist == REGISTER_T) {
      return;
    }

                                      #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
                                        printf(">>> refreshRegisterLine   register=%u screenUpdatingMode=%d temporaryInformation=%u BASEMODEACTIVE=%u, lastIntegerBase=%u\n", regist, screenUpdatingMode, temporaryInformation, BASEMODEACTIVE, lastIntegerBase);
                                        #if defined(ANALYSE_REFRESH)
                                          print_caller(NULL);
                                        #endif //ANALYSE_REFRESH
                                      #endif // PC_BUILD &&MONITOR_CLRSCR

    if(BASEMODEREGISTERX && !SHOWMODE && displayStack != 4-displayStackSHOIDISP) { //JMSHOI
      if(getRegisterDataType(REGISTER_X) == dtShortInteger) {
        fnDisplayStack(3 - _baseModeLinesBelowT());
      }
      else if(DBASEMODE) {                                                          // the long integer base line is drawn only under DBASEMODE, so give up the T row only then
        fnDisplayStack(3);
      }
    } else {
      if(xxfnActive) {
        fnDisplayStack(3);
      }
    }


    if((temporaryInformation == TI_SHOW_REGISTER || SHOWMODE) && regist == REGISTER_X) {     //JM top frame of the SHOW window  //HERE SHOW LINE
      drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_T_LINE-4);
    }

    if((calcMode != CM_BUG_ON_SCREEN) && !GRAPHMODE && (calcMode != CM_LISTXY)) {               //JM
      if(temporaryInformation != TI_SHOW_REGISTER_BIG) {                        //JMSHOW
        clearRegisterLine(regist, true, (regist != REGISTER_Y));
      }                                                                         //JMSHOW

      #if defined(VERBOSE_SCREEN) && defined(PC_BUILD)
        printf("^^^^Display Register: %d temporaryInformation: %d\n", regist, temporaryInformation);
      #endif //VERBOSE_SCREEN

      if(getRegisterDataType(REGISTER_X) == dtReal34Matrix || (calcMode == CM_MIM && getRegisterDataType(matrixIndex) == dtReal34Matrix)) {
        displayStack = cachedDisplayStack;
      }
      else if(getRegisterDataType(REGISTER_X) == dtComplex34Matrix || (calcMode == CM_MIM && getRegisterDataType(matrixIndex) == dtComplex34Matrix)) {
        displayStack = cachedDisplayStack;
      }

      if(temporaryInformation == TI_STATISTIC_LR && (getRegisterDataType(REGISTER_X) != dtReal34)) {
        if(regist == REGISTER_X) {
          if(orOrtho(lrSelection) == CF_ORTHOGONAL_FITTING) {
            sprintf(tmpString, "L.R. selected to OrthoF");
          }
          else {
            sprintf(tmpString, "L.R. selected to %03" PRIu16 ".", (uint16_t)((lrSelection) & 0x01FF));
          }
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            sprintf(errorMessage, "BestF is set, but will not work until REAL data points are used.");
            moreInfoOnError("In function _refreshRegisterLine:", errorMessage, errorMessageOf(ERROR_INVALID_DATA_TYPE_FOR_OP), NULL);
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
          w = stringWidth(tmpString, &standardFont, true, true);
          showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
        }
      }

      else if(temporaryInformation == TI_ROUNDING_MODE_ONLY && regist == REGISTER_X) {
        _fnShowRModeTI(prefix, &prefixWidth);
        showString(prefix, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET + 6, vmNormal, true, true);
      }

      #if defined(OPTION_SERCON)
        else if(temporaryInformation == TI_USB_MODE_ONLY && regist == REGISTER_X) {
          _fnShowUsbModeTI(prefix, &prefixWidth);
          showString(prefix, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET + 6, vmNormal, true, true);
        }
      #endif // OPTION_SERCON

      else if(temporaryInformation == TI_BATTV && regist == REGISTER_X) {
        sprintf(prefix, "V" STD_SPACE_FIGURE "=");
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_DISPLAY_ROUNDING_MODE_ONLY && regist == REGISTER_X) {
        _fnShowRModeTI2(prefix, &prefixWidth, displayRoundingMode);
        showString(prefix, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_DISK_INFO) {
        if(regist == REGISTER_X) {
          clearScreenOld(!clrStatusBar, clrRegisterLines, clrSoftkeys);
          showSoftmenu(-MNU_SHOW);
          showStringEnhanced(diskInfoStr, &standardFont, 1, Y_POSITION_OF_REGISTER_T_LINE + 10, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
          screenUpdatingMode |= SCRUPD_MANUAL_MENU;
        }
      }

      else if(temporaryInformation == TI_BYTES && regist == REGISTER_X) {
        sprintf(prefix, "Bytes" STD_SPACE_FIGURE "=");
        displayTemporaryInformationOnX(prefix);
      }
      else if(temporaryInformation == TI_BITS && regist == REGISTER_X) {
        sprintf(prefix, "Bits" STD_SPACE_FIGURE "=");
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_ARE_YOU_SURE && regist == REGISTER_X) {
        uint16_t id = getConfirmationTiId();
        showString(confirmationTI[id].string, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

//      else if(temporaryInformation == TI_WHO) {
//        if(regist == REGISTER_Z || regist == REGISTER_Y || regist == REGISTER_X) { //Force repainting it 3 times to get it painted properly over three lines
//          showStringEnhanced(whoStr1, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*2 + 6, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
//        }
//      }

      else if(temporaryInformation == TI_WHO) {
        if(regist == REGISTER_X) {
          clearScreenExcludingStatusBar(203);   // the region guards in _selectiveClearScreen leave part of the menu strip uncleared
          showSoftmenu(-MNU_SHOW);
          showStringEnhanced(whoStr1, &standardFont, 1, Y_POSITION_OF_REGISTER_T_LINE +30 -33, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
          showStringEnhanced(whoStr2, &tinyFont,     1, Y_POSITION_OF_REGISTER_X_LINE +50 -82, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
          screenUpdatingMode |=  SCRUPD_MANUAL_MENU;
        }
        if(regist == REGISTER_T || regist == REGISTER_Z || regist == REGISTER_Y || regist == REGISTER_X) {
          return;
        }
      }

      else if(temporaryInformation == TI_VERSION && regist == REGISTER_X) {
        clearRegisterLine(REGISTER_T, true, true);
        clearRegisterLine(REGISTER_Z, true, true);
        clearRegisterLine(REGISTER_Y, true, true);
        clearRegisterLine(REGISTER_X, true, true);
        sprintf(prefix, "%s%s", versionStr2, versionDateStr);
        showStringEnhanced(prefix,         &standardFont, 1, Y_POSITION_OF_REGISTER_T_LINE + 6, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
        showStringEnhanced(versionStr,     &standardFont, 1, Y_POSITION_OF_REGISTER_Z_LINE + 6, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
        showStringEnhanced(disclaimerStr,  &standardFont, 1, Y_POSITION_OF_REGISTER_Y_LINE + 6, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
      }

      else if(temporaryInformation == TI_DISP_JULIAN) {
        real34_t j;
        char tmpStr2[20];
        uInt32ToReal34(firstGregorianDay, &j);
        julianDayToInternalDate(&j, REGISTER_REAL34_DATA(TEMP_REGISTER_1));
        dateToDisplayString(TEMP_REGISTER_1, tmpStr2);
        sprintf(tmpString, "First Gregorian day set: %s", tmpStr2);
        //sprintf(tmpString, "1st Gregorian day set: %s (JD %" PRId32 ")", tmpStr2, firstGregorianDay);
        showString(tmpString, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_DISP_WOY) {
        sprintf(tmpString, "Week of Year rule set: %s.%s",
          nameOfWday_en[firstDayOfWeek].itemName,
          nameOfWday_en[firstWeekOfYearDay].itemName);
        showString(tmpString, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_DISP_JULIAN_WOY) {
        real34_t j;
        char tmpStr2[20];
        uInt32ToReal34(firstGregorianDay, &j);
        julianDayToInternalDate(&j, REGISTER_REAL34_DATA(TEMP_REGISTER_1));
        dateToDisplayString(TEMP_REGISTER_1, tmpStr2);
        sprintf(tmpString, "First Gregorian day set: %s", tmpStr2);
        //sprintf(tmpString, "1st Gregorian day set: %s (JD %" PRId32 ")", tmpStr2, firstGregorianDay);
        showString(tmpString, &standardFont, 1, Y_POSITION_OF_REGISTER_Y_LINE + TEMPORARY_INFO_OFFSET + 6, vmNormal, true, true);
        sprintf(tmpString, "Week of Year rule set: %s.%s",
          nameOfWday_en[firstDayOfWeek].itemName,
          nameOfWday_en[firstWeekOfYearDay].itemName);
        showString(tmpString, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_WOY && regist == REGISTER_X) {
        sprintf(prefix, "Week of Year" STD_SPACE_FIGURE "=");
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_WOY_RULE && regist == REGISTER_X) {
        sprintf(prefix, "%s.%s",
          nameOfWday_en[firstDayOfWeek].itemName,
          nameOfWday_en[firstWeekOfYearDay].itemName);
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_KEYS && regist == REGISTER_X) {
        showString(errorMessage, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      else if(regist == TRUE_FALSE_REGISTER_LINE && displayTrueFalse(regist)) {
      }

      else if(temporaryInformation == TI_RESET && regist == REGISTER_X) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_data_prgms_cleared));
        w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_SAVED && regist == REGISTER_X) {
        sprintf(prefix, "Saved");
        displayTemporaryInformationOnX(prefix);
      }

    #if defined(OPTION_IR_PRINTING)
      else if(temporaryInformation == TI_PRINT_COMPLETE && regist == REGISTER_X) {
        sprintf(prefix, "Print completed");
        displayTemporaryInformationOnX(prefix);
      }
    #endif //OPTION_IR_PRINTING

      else if(temporaryInformation == TI_DEL_ALL_PRGMS && regist == REGISTER_X) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_user_prgms_deleted));
        w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_CLEAR_ALL_FLAGS && regist == REGISTER_X) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_user_flags_cleared));
        w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      #if FINISH_LOCATION_TI
      else if(temporaryInformation == TI_FINISH && regist == REGISTER_X) {        // the message sits at the TI line on X, right-aligned
        w = stringWidth(errorMessage, &standardFont, true, true);
        showString(errorMessage, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }
      #else
      else if(temporaryInformation == TI_FINISH && regist == ERR_REGISTER_LINE) { // the message sits at the ERR line, left-aligned, the way a calc error does
        const int16_t errorY = Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(ERR_REGISTER_LINE - REGISTER_X) + 6;
        showString(errorMessage, &standardFont, 1, errorY, vmNormal, true, true);
        // showStringEnhanced(errorMessage, &standardFont, 1, errorY, vmNormal, true, true, 0, 0, 0, 0, true);  // lf: break the line on STD_CR and wrap when the line fills; Note, it works but needs the Y-line to be cleared if used, so not in service right now.
      }
      #endif // FINISH_LOCATION_TI

      else if(temporaryInformation == TI_CLEAR_ALL_MENUS && regist == REGISTER_X) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_user_menus_cleared));
        w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_CLEAR_ALL_VARIABLES && regist == REGISTER_X) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_user_vars_cleared));
        w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_DEL_ALL_MENUS && regist == REGISTER_X) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_user_menus_deleted));
        w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_DEL_ALL_VARIABLES && regist == REGISTER_X) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_user_vars_deleted));
        w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }

      #if defined(PC_BUILD)
      else if(temporaryInformation == TI_NOT_AVAILABLE && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Not_on_simulator));
        displayTemporaryInformationOnX(prefix);
      }
      #elif defined(DMCP_BUILD)
      else if(temporaryInformation == TI_NOT_AVAILABLE && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Only_on_simulator));
        displayTemporaryInformationOnX(prefix);
      }
      #endif // PC_BUILD/DMCP_BUILD

      else if(temporaryInformation == TI_BACKUP_RESTORED && regist == REGISTER_X) {
        clearRegisterLine(REGISTER_X, true, true);
        clearRegisterLine(REGISTER_Y, true, true);
        clearRegisterLine(REGISTER_Z, true, true);
        clearRegisterLine(REGISTER_T, true, true);
        showString(errorMessageOf(TI_Backup_restored), &standardFont, 1, Y_POSITION_OF_REGISTER_Z_LINE + 6, vmNormal, true, true);
        showStringEnhanced(versionStr,  &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
        sprintf(prefix, "%s%s", versionStr2, versionDateStr);
        showStringEnhanced(prefix,      &standardFont, 1, Y_POSITION_OF_REGISTER_Y_LINE + 6, vmNormal, true, true, NO_compress, NO_raise, DO_Show, NO_Bold, DO_LF);
      }

      else if(temporaryInformation == TI_STATEFILE_RESTORED && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_State_file_restored));
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_PROGRAMS_RESTORED && regist == REGISTER_X) {
        sprintf(prefix, "                                ");
        displayTemporaryInformationOnX(prefix);
        sprintf(prefix, "%s", errorMessageOf(TI_Saved_programs_and_equations));
        showString(prefix, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE - 3, vmNormal, true, true);
        sprintf(prefix, "%s", errorMessageOf(TI_appended));
        showString(prefix, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 17, vmNormal, true, true);
     }

      else if(temporaryInformation == TI_REGISTERS_RESTORED && regist == REGISTER_X) {
        sprintf(prefix, "                                  ");
        displayTemporaryInformationOnX(prefix);
        sprintf(prefix, "%s", errorMessageOf(TI_Saved_global_and_local_registers));
        showString(prefix, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE - 3, vmNormal, true, true);
        sprintf(prefix, "%s", errorMessageOf(TI_w_local_flags_restored));
        showString(prefix, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 17, vmNormal, true, true);
      }

      else if(temporaryInformation == TI_SETTINGS_RESTORED && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Saved_system_settings_restored));
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_SUMS_RESTORED && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Saved_statistic_data_restored));
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_VARIABLES_RESTORED && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Saved_user_variables_restored));
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_PROGRAM_LOADED && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Program_file_loaded));
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_DATA_SAVED && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Data_file_saved));
        displayTemporaryInformationOnX(prefix);
      }

      else if(temporaryInformation == TI_DATA_LOADED && regist == REGISTER_X) {
        sprintf(prefix, "%s", errorMessageOf(TI_Data_file_loaded));
        displayTemporaryInformationOnX(prefix);
      }

      #if defined(OPTION_ALGDEP)
        // The relation reads as a polynomial rather than a column of coefficients; the coefficients themselves are in X.
        else if(temporaryInformation == TI_ALGDEP_POLY && regist == REGISTER_X) {
          // Holds the X line until the next keypress clears the temporary information and the coefficient vector reappears. displayTemporaryInformationOnX is
          // not usable here: it draws only when X holds a real34, and the matrix form is exactly the case where reading the relation as a polynomial matters.
          showString(algdepPolynomialString(), &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
        }
      #endif // OPTION_ALGDEP

      else if(temporaryInformation == TI_UNDO_DISABLED && regist == REGISTER_X) {
        showString(errorMessageOf(ERROR_TI_UNDO_FAILED), &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }



      // NEW SHOW                                                                  //JMSHOW vv
      else if(temporaryInformation == TI_SHOW_REGISTER_SMALL || temporaryInformation == TI_SHOW_REGISTER) {
        switch(regist) {
          case REGISTER_X:{
              clearScreenOld(!clrStatusBar, clrRegisterLines, clrSoftkeys);
              int16_t nn = 0;
              while(nn <= 9) {
                showDispSmall( nn * SHOWLineSize, nn);          // L1
                nn++;
              }
              showBottomLine();
              break;
            }
            default: ;
          }
        }


      else if(temporaryInformation == TI_SHOW_REGISTER_TINY) {
        switch(regist) {
          case REGISTER_X:{
              clearScreenOld(!clrStatusBar, clrRegisterLines, clrSoftkeys);
              int16_t nn = 0;
              while(nn<=SCREEN_HEIGHT/line_tiny && nn<SHOWLineMax) {
                showDispSmall( nn * SHOWLineSize, nn);          // L1
                nn++;
              }
              showBottomLine();
              break;
            }
            default: ;
          }
        }


      else if(temporaryInformation == TI_SHOW_REGISTER_BIG) {
        if(regist == REGISTER_T) {
            int16_t nn = 0;
            while(nn<=5) {
              showDisp( nn * SHOWLineSize, nn);
              nn++;
            }
            showBottomLine();
          }
      }

//Keepin original until tested, for easy of putting back:
//      else if((!checkHP && restoreRegisterT == RESTORE_T && regist == REGISTER_T) ||
//               regist < REGISTER_X + min(displayStack, origDisplayStack) ||
//               (lastErrorCode != 0 && regist == errorMessageRegisterLine) ||
//               (temporaryInformation == TI_VIEW_REGISTER && regist == REGISTER_T)) {
//Cautiously removing the first condition above, as it should only be active when display stack allows; and this AND condition will be overridden by the second OR condition.

      else if( (regist < REGISTER_X + min(displayStack, origDisplayStack)) ||
               (lastErrorCode != 0 && regist == errorMessageRegisterLine) ||
               (temporaryInformation == TI_VIEW_REGISTER && regist == REGISTER_T) ) {
        prefixWidth = 0;
        const int16_t baseY = Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(regist - REGISTER_X + ((restoreRegisterT == RESTORE_T) ? 0 : ((temporaryInformation == TI_VIEW_REGISTER && regist == REGISTER_T) ? 0 : (getRegisterDataType(REGISTER_X) == dtReal34Matrix || getRegisterDataType(REGISTER_X) == dtComplex34Matrix) ? 4 - displayStack : 0)));
                                        #if defined(PC_BUILD)
                                        if(baseY < 0 && lastErrorCode != 0) {
                                          // do not report position error if an error is bein displayed, as no line prining is done then
                                          printf("ILLEGAL BASE VALUE baseY<0 : baseY=%i regist=%u regist-REGISTER_X=%u cachedDisplayStack=%u displayStack=%u\n",  baseY, regist, regist-REGISTER_X, cachedDisplayStack, displayStack);
                                          #if defined(ANALYSE_REFRESH)
                                            print_caller(NULL);
                                          #endif //ANALYSE_REFRESH
                                        }
                                        #endif //PC_BUILD
        calcRegister_t origRegist = regist;
        const int16_t indent = SHOWMODE ? noShiftOffset : lineIndent(origRegist);   // the T line leaves room for the shift indicator, except under a SHOW screen, drawn over it
        if(temporaryInformation == TI_VIEW_REGISTER && regist == REGISTER_T) {
          if(FIRST_RESERVED_VARIABLE <= currentViewRegister && currentViewRegister < LAST_RESERVED_VARIABLE && allReservedVariables[currentViewRegister - FIRST_RESERVED_VARIABLE].header.pointerToRegisterData == C47_NULL) {
            copySourceRegisterToDestRegister(currentViewRegister, TEMP_REGISTER_1);
            regist = TEMP_REGISTER_1;
          }
          else {
            regist = currentViewRegister;
          }
        }

        if(regist == REGISTER_X && currentInputVariable != INVALID_VARIABLE) {
          inputRegName(prefix, &prefixWidth);
        }


        // STATISTICAL DISTR & SOLVER
        if(origRegist == REGISTER_X && lastErrorCode == 0 && calcMode != CM_PEM &&
            ((PROBMENU) ||
             (currentMenu() == -MNU_Solver_TOOL && solverEstimatesUsed && temporaryInformation != TI_SOLVER_VARIABLE_RESULT)
            )) {
          const char *r_i = NULL, *r_j = NULL, *r_k = NULL;
          calcRegister_t register_i = REGISTER_X, register_j = REGISTER_X, register_k = REGISTER_X;

          switch(currentMenu()) {
            case -MNU_Solver_TOOL:
              r_i = indexOfItems[VAR_UEST].itemCatalogName; register_i = RESERVED_VARIABLE_UEST;
              r_j = indexOfItems[VAR_LEST].itemCatalogName; register_j = RESERVED_VARIABLE_LEST;
              break;
            case -MNU_PARETO:
              r_i = STD_mu;                 register_i = REGISTER_M;
              r_j = STD_sigma;              register_j = REGISTER_S;
              r_k = STD_alpha;              register_k = REGISTER_Q;
              break;
            case -MNU_GEV:
              r_i = STD_mu;                 register_i = REGISTER_M;
              r_j = STD_sigma;              register_j = REGISTER_S;
              r_k = STD_xi;                 register_k = REGISTER_Q;
              break;
            case -MNU_BINOM:
              r_i = STD_p;                  register_i = REGISTER_P;
              r_j = STD_n;                  register_j = REGISTER_N;
              break;
            case -MNU_CAUCH:
              r_i = STD_x STD_SUB_0;        register_i = REGISTER_M;
              r_j = STD_gamma;              register_j = REGISTER_S;
              break;
            case -MNU_WEIBL:
              r_i = STD_k;                  register_i = REGISTER_Q;
              r_j = STD_lambda;             register_j = REGISTER_S;
              break;
            case -MNU_CHI2:
            case -MNU_T:
              r_i = STD_nu;                 register_i = REGISTER_M;
              break;
            case -MNU_EXPON:
            case -MNU_POISS:
              r_i = STD_lambda;             register_i = REGISTER_R;
              break;
            case -MNU_F:
              r_i = STD_d STD_SUB_1;        register_i = REGISTER_M;
              r_j = STD_d STD_SUB_2;        register_j = REGISTER_N;
              break;
            case -MNU_GEOM:
              r_i = STD_p;                  register_i = REGISTER_P;
              break;
            case -MNU_HYPER:
              r_i = STD_N;                  register_i = REGISTER_M;
              r_j = STD_n;                  register_j = REGISTER_N;
              r_k = STD_K;                  register_k = REGISTER_Q;
              break;
            case -MNU_LOGIS:
              r_j = STD_s;                  register_j = REGISTER_S;
              r_i = STD_mu;                 register_i = REGISTER_M;
              break;
            case -MNU_NORML:
              r_j = STD_sigma;              register_j = REGISTER_S;
              r_i = STD_mu;                 register_i = REGISTER_M;
              break;
            case -MNU_UNIFORM:
            case -MNU_DISUNIFORM:
              r_i = STD_a;                  register_i = REGISTER_M;
              r_j = STD_b;                  register_j = REGISTER_N;
              break;
            default: ;
          }

          if(r_i != NULL || r_j != NULL || r_k != NULL) {
            stats_param_display(r_i, register_i, prefix, tmpString, REGISTER_T);
            stats_param_display(r_j, register_j, prefix, tmpString, REGISTER_Z);
            stats_param_display(r_k, register_k, prefix, tmpString, REGISTER_Y);

            prefix[0]=0;
            tmpString[0]=0;
            uint8_t ii = 255;
            if(r_i != NULL) {
              ii = Y_POSITION_OF_REGISTER_Z_LINE;
              fnDisplayStack(3);
              distModeActive = true;
            }
            if(r_j != NULL) {
              ii = Y_POSITION_OF_REGISTER_Y_LINE;
              fnDisplayStack(2);
              distModeActive = true;
            }
            if(r_k != NULL) {
              ii = Y_POSITION_OF_REGISTER_X_LINE;
              fnDisplayStack(1);
              distModeActive = true;
            }
            if(distModeActive) {
              drawSinglePixelFullWidthLine(ii - 2);
              if(displayStack != origDisplayStack) {
//                refreshScreen(81);                                //recurse into refreshScreen
              }
            }
          }
        }

        // XXFN DISPLAY
        if(origRegist == REGISTER_X && xxfnActive) {
          int tmpY = Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(REGISTER_T - REGISTER_X);

          angularMode_t angle;
          real_t tmp1, tmp2, tmp4;
          real34_t tmp3;
          #define FMA_X 19-3
          #define FMA_T -1-3
          const int16_t indentFMA = lineIndent(REGISTER_T);                                               // both lines are drawn over the T line, where the shift indicator can be
          uint8_t savedDisplayFormat = displayFormat, savedDisplayFormatDigits = displayFormatDigits;
          displayFormat = DF_ALL;
          displayFormatDigits = 19;

          {
            sprintf(tmpString, "X%sY+Z=", PRODUCT_SIGN);
            int xx = showString(tmpString, &standardFont, indentFMA, tmpY + FMA_X, vmNormal, false, true);
              if(isXFNregisterValid3r(REGISTER_X + (calcMode == CM_NIM ? 1 : 0)) && registerFMA(REGISTER_X + (calcMode == CM_NIM ? 1 : 0), &tmp1, &tmp2, &tmp4, &tmp3, &angle, &ctxtReal34)) {
                tmpString[0] = 0;
                real34ToDisplayString(&tmp3, angle, tmpString, &standardFont, SCREEN_WIDTH - indentFMA - xx, 34, LIMITEXP, FRONTSPACE, NOIRFRAC);
              } else {
                sprintf(tmpString, "%s ", errorMessageOf(ERROR_INVALID_TYPE_XFN));
              }
              showString(tmpString, &standardFont, SCREEN_WIDTH - stringWidth(tmpString, &standardFont, false, true), tmpY + FMA_X, vmNormal, false, true);
          }
          if(getSystemFlag(FLAG_SSIZE8)) {
            sprintf(tmpString, "T%sA+B=", PRODUCT_SIGN);
            int xx = showString(tmpString, &standardFont, indentFMA, tmpY + FMA_T, vmNormal, false, true);
              if(isXFNregisterValid3r(REGISTER_T + (calcMode == CM_NIM ? 1 : 0)) && registerFMA(REGISTER_T + (calcMode == CM_NIM ? 1 : 0), &tmp1, &tmp2, &tmp4, &tmp3, &angle, &ctxtReal34)) {
                tmpString[0] = 0;
                real34ToDisplayString(&tmp3, angle, tmpString, &standardFont, SCREEN_WIDTH - indentFMA - xx, 34, LIMITEXP, FRONTSPACE, NOIRFRAC);
              } else {
                sprintf(tmpString, "%s ", errorMessageOf(ERROR_INVALID_TYPE_XFN));
              }
              showString(tmpString, &standardFont, SCREEN_WIDTH - stringWidth(tmpString, &standardFont, false, true), tmpY + FMA_T , vmNormal, false, true);
          }
          displayFormat = savedDisplayFormat;
          displayFormatDigits = savedDisplayFormatDigits;
          drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_Z_LINE - 2);
          fnDisplayStack(3);
          xxfnOnScreen = true;
        }





        // printf("=================================\n\ntemporaryInformation=%d \n",temporaryInformation);
        // printf("   regist=%d getRegisterDataType(regist)=%d dtReal34=%d\n",regist, getRegisterDataType(regist), dtReal34);
        // printf("   errorMessage=%s\n", errorMessage);


        if(lastErrorCode != 0 && regist == errorMessageRegisterLine) {
          if(stringWidth(errorMessageOf(lastErrorCode), &standardFont, true, true) <= SCREEN_WIDTH - 1) {
            const int16_t errorY = Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(regist - REGISTER_X) + 6;
            const bool_t overLapPossible = (calcMode == CM_PEM);  // the message lands on the program listing, so it is spaced and boxed like the function name
            const char * const pad = overLapPossible ? " " : "";

            if(lastErrorCode == ERROR_RESERVED_VARIABLE_NAME) {
              sprintf(tmpString, "%s%s: %s%s", pad, errorMessageOf(lastErrorCode), errorMessage, pad);
            }
            else {
              sprintf(tmpString, "%s%s%s", pad, errorMessageOf(lastErrorCode), pad);
            }
            w = showString(tmpString, &standardFont, 1, errorY, vmNormal, true, true);
            if(overLapPossible) {
              plotrect(1, errorY, w, errorY + STANDARD_FONT_HEIGHT - 1);
            }
          }
          else {
            #if (EXTRA_INFO_ON_CALC_ERROR == 1)
              sprintf(errorMessage, "Error message %" PRIu8 " is too wide!", lastErrorCode);
              moreInfoOnError("In function _refreshRegisterLine:", errorMessage, errorMessageOf(lastErrorCode), NULL);
            #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
            sprintf(tmpString, "Error message %" PRIu8 " is too wide!", lastErrorCode);
            w = stringWidth(tmpString, &standardFont, true, true);
            showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE - REGISTER_LINE_HEIGHT*(regist - REGISTER_X) + 6, vmNormal, true, true);
          }
        }

        else if(regist == NIM_REGISTER_LINE && calcMode == CM_NIM) {
          nimHint(lastBase);
          wLastBaseNumeric  = stringWidth(lastBase, &numericFont,  true, true);
          wLastBaseStandard = stringWidth(lastBase, &standardFont, true, true);

          displayBaseMode(regist);
          //printStringToConsole(nimBufferDisplay,"XX: nimBufferDisplay:","\n");
          //printStringToConsole(lastBase,        "YY: lastBase:","\n");
          displayNim(nimBufferDisplay, lastBase, wLastBaseNumeric, wLastBaseStandard);
        }

        else if(regist == AIM_REGISTER_LINE && calcMode == CM_AIM && !tam.mode) {
          //JMCURSOR vv
          #if defined(TEXT_MULTILINE_EDIT)
            int16_t tmplen = stringByteLength(aimBuffer);
            if(T_cursorPos > tmplen) { //Do range checking in case the cursor starts off outside of range
              T_cursorPos = tmplen;
            }
            if(T_cursorPos < 0) { //Do range checking in case the cursor starts off outside of range
              T_cursorPos = tmplen;
            }
            showStringEdC47(multiEdLines, displayAIMbufferoffset, T_cursorPos, aimBuffer, 1, Y_POSITION_OF_NIM_LINE - 3 - checkHPoffset, vmNormal, true, true, false);  //display up to the cursor

            if(T_cursorPos == tmplen) {
              cursorEnabled = true;
            }
            else {
              cursorEnabled = false;
            }
            if(combinationFonts == 2) {
              cursorFont = &numericFont;                             //JM ENLARGE
            }
            else {
              cursorFont = &standardFont;                            //JM ENLARGE
            }
            //JMCURSOR  ^^
          #else // !TEXT_MULTILINE_EDIT

            // JM Removed and replaced with JMCURSOR vv
            if(stringWidth(aimBuffer, &standardFont, true, true) < SCREEN_WIDTH - 8) { // 8 is the standard font cursor width
              xCursor = showString(aimBuffer, &standardFont, 1, Y_POSITION_OF_NIM_LINE + 6, vmNormal, true, true);
              yCursor = Y_POSITION_OF_NIM_LINE + 6;
              cursorFont = &standardFont;
            }
            else {
              char *aimw;
              w = stringByteLength(aimBuffer) + 1;
              xcopy(tmpString,        aimBuffer, w);
              xcopy(tmpString + 1500, aimBuffer, w);
              aimw = stringAfterPixels(tmpString, &standardFont, SCREEN_WIDTH - 2, true, true);
              w = aimw - tmpString;
              *aimw = 0;

              if(stringWidth(tmpString + 1500 + w, &standardFont, true, true) >= SCREEN_WIDTH - 8) { // 8 is the standard font cursor width
                fnKeyBackspace(0); // back space
              }
              else {
                showString(tmpString, &standardFont, 1, Y_POSITION_OF_NIM_LINE - 3, vmNormal, true, true);

                xCursor = showString(tmpString + 1500 + w, &standardFont, 1, Y_POSITION_OF_NIM_LINE + 18, vmNormal, true, true);
                yCursor = Y_POSITION_OF_NIM_LINE + 18;
                cursorFont = &standardFont;
              }
            }
            // JM Removed and replaced with JMCURSOR ^^
          #endif // TEXT_MULTILINE_EDIT
        }




/*Main type dtReal34 FLAG_FRACT*/
        else if(getSystemFlag(FLAG_FRACT)
                    && (    getRegisterDataType(regist) == dtReal34
                         #if defined(OPTION_DRG_CFG)
                           && getRegisterAngularMode(regist) != amDMS            // a D.MS angle keeps its degrees, minutes and seconds
                         #endif // OPTION_DRG_CFG
                         && (
                                real34CompareAbsLessThan(REGISTER_REAL34_DATA(regist), const34_1e6)
                             || real34IsZero(REGISTER_REAL34_DATA(regist))
                            )
                       )
               ) {

          if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }

          fractionToDisplayString(regist, tmpString);

          w = stringWidth(tmpString, &numericFont, false, true);
          lineWidth = w;

          if(prefixWidth > 0) {
            if(temporaryInformation == TI_INTEGRAL && regist == REGISTER_X) {
              showString(prefix, &numericFont, indent, baseY - checkHPoffset, vmNormal, prefixPre, prefixPost);
            }
            else {
              showString(prefix, &standardFont, indent, baseY - checkHPoffset + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
            }
          }

          if(w <= SCREEN_WIDTH) {
            showString(tmpString, &numericFont, SCREEN_WIDTH - w, baseY - checkHPoffset, vmNormal, false, true);
          }
          else {
            w = stringWidth(tmpString, &standardFont, false, true);
            lineWidth = w;
            if(w > SCREEN_WIDTH) {
              #if (EXTRA_INFO_ON_CALC_ERROR == 1)
                moreInfoOnError("In function _refreshRegisterLine:", "Fraction representation too wide!", tmpString, NULL);
              #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
              strcpy(tmpString, "Fraction representation too wide!");
              w = stringWidth(tmpString, &standardFont, false, true);
              lineWidth = w;
            }
            showString(tmpString, &standardFont, SCREEN_WIDTH - w, baseY, vmNormal, false, true);
          }
        }





/*Main type dtReal34*/
        else if(getRegisterDataType(regist) == dtReal34
          #if defined(OPTION_UNIT_ALGEBRA)
                || getRegisterDataType(regist) == dtUnitReal34                   // rendered as the real with the unit expression as a suffix
          #endif // OPTION_UNIT_ALGEBRA
               ) {
          if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }

          else if(temporaryInformation >= TI_ROUNDING_MODE && temporaryInformation <= TI_DPFCT && temporaryInformation != TI_ROUNDING_MODE_ONLY && regist == REGISTER_X) {
            _fnShowSettingTI(prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_DISPLAY_ROUNDING_MODE && regist == REGISTER_X) {
            _fnShowRModeTI2(prefix, &prefixWidth, displayRoundingMode);
          }
          #if defined(OPTION_SERCON)
            else if(temporaryInformation == TI_USB_MODE && regist == REGISTER_X) {
              _fnShowUsbModeTI(prefix, &prefixWidth);
            }
          #endif // OPTION_SERCON

          else if(temporaryInformation == TI_THETA_RADIUS) {
            if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "r =", indent);
            }
            else if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_theta_m " =", indent);
            }
          }

          else if(temporaryInformation == TI_RADIUS_THETA) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "r =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_theta_m " =", indent);
            }
          }

          else if(temporaryInformation == TI_RADIUS_THETA_SWAPPED) {
            if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "r =", indent);
            }
            else if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_theta_m " =", indent);
            }
          }

          else if(temporaryInformation == TI_PERC) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, " % :", indent);
            }
          }

          else if(temporaryInformation == TI_MRR) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "%MRR=CAGR=", indent);
            }
          }

          else if(temporaryInformation == TI_HPR) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "%HPR=CUM%=", indent);
            }
          }

          else if(temporaryInformation == TI_MG) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "%MG=MARGIN%=", indent);
            }
          }

          else if(temporaryInformation == TI_PMG) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "%+MG=SELLP=", indent);
            }
          }

          else if(temporaryInformation == TI_AER) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "%AER=Annual%=", indent);
            }
          }

          else if(temporaryInformation == TI_PERCD) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_DELTA "% :", indent);
            }
          }

          else if(temporaryInformation == TI_PERCD2) {
            if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, " % :", indent);
            }
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_DELTA "% :", indent);
            }
          }

          else if(temporaryInformation == TI_X_Y) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "x : Re =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "y : Im =", indent);
            }
          }

          else if(temporaryInformation == TI_X_Y_SWAPPED) {
            if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "x : Re =", indent);
            }
            else if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "y : Im =", indent);
            }
          }

          else if(temporaryInformation == TI_RE_IM) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "Im" STD_SPACE_FIGURE "=", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "Re" STD_SPACE_FIGURE "=", indent);
            }
          }

          else if(temporaryInformation == TI_SUMX_SUMY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_SIGMA "x =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_SIGMA "y =", indent);
            }
          }

          else if(temporaryInformation == TI_XMIN_YMIN) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "x" STD_SUB_m STD_SUB_i STD_SUB_n " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "y" STD_SUB_m STD_SUB_i STD_SUB_n " =", indent);
            }
          }

          else if(temporaryInformation == TI_XMAX_YMAX) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "x" STD_SUB_m STD_SUB_a STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "y" STD_SUB_m STD_SUB_a STD_SUB_x " =", indent);
            }
          }

          else if(temporaryInformation == TI_SA) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "s(a" STD_SUB_0 ") =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "s(a" STD_SUB_1 ") =", indent);
            }
          }

          else if(temporaryInformation == TI_MEANX_MEANY || temporaryInformation == TI_MEANX) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_x_BAR " =", indent);
            }
            else if(regist == REGISTER_Y && temporaryInformation != TI_MEANX) {
              prefixWidth = setPrefix(prefix, STD_y_BAR " =", indent);
            }
           }

          else if(temporaryInformation == TI_PCTILEX_PCTILEY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "pctile" STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "pctile" STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_MEDIANX_MEDIANY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "md" STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "md" STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_Q1X_Q1Y) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "Q" STD_SUB_1 STD_SPACE_3_PER_EM STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "Q" STD_SUB_1 STD_SPACE_3_PER_EM STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_Q3X_Q3Y) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "Q" STD_SUB_3 STD_SPACE_3_PER_EM STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "Q" STD_SUB_3 STD_SPACE_3_PER_EM STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_MADX_MADY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "mad" STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "mad" STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_IQRX_IQRY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "iqr" STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "iqr" STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_RANGEX_RANGEY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "rg" STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "rg" STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_SAMPLSTDDEV) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "s" STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "s" STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_POPLSTDDEV) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_sigma STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_sigma STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_STDERR) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "s" STD_SUB_m STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "s" STD_SUB_m STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_GEOMMEANX_GEOMMEANY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_x_BAR STD_SUB_G " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_y_BAR STD_SUB_G " =", indent);
            }
          }

          else if(temporaryInformation == TI_GEOMSAMPLSTDDEV) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_epsilon STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_epsilon STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_GEOMPOPLSTDDEV) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_epsilon STD_SUB_p STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_epsilon STD_SUB_p STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_GEOMSTDERR) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_epsilon STD_SUB_m STD_SUB_x " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_epsilon STD_SUB_m STD_SUB_y " =", indent);
            }
          }

          else if(temporaryInformation == TI_WEIGHTEDMEANX) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_x_BAR STD_SUB_w " =", indent);
            }
          }

          else if(temporaryInformation == TI_WEIGHTEDSAMPLSTDDEV) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "s" STD_SUB_w " =", indent);
            }
          }

          else if(temporaryInformation == TI_WEIGHTEDPOPLSTDDEV) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_sigma STD_SUB_w " =", indent);
            }
          }

          else if(temporaryInformation == TI_WEIGHTEDSTDERR) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "s" STD_SUB_m STD_SUB_w " =", indent);
            }
          }

          else if(temporaryInformation == TI_STATISTIC_HISTO) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_UP_ARROW "BIN" STD_SPACE_FIGURE ":", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_DOWN_ARROW "BIN" STD_SPACE_FIGURE ":", indent);
            }
            else if(regist == REGISTER_Z) {
              prefixWidth = setPrefix(prefix, "nBINS" STD_SPACE_FIGURE ":", indent);
            }
          }

          else if(temporaryInformation == TI_ROOTS3) {
            if(regist == REGISTER_X || regist == REGISTER_Y || regist == REGISTER_Z) {
              prefixWidth = setPrefix(prefix, "Root" STD_SPACE_FIGURE ":", indent);
            }
            #if defined(DISCRIMINANT)
            if(regist == REGISTER_T) {
              prefixWidth = setPrefix(prefix, STD_UP_ARROW "  Discr." STD_SPACE_FIGURE ":", indent);
            }
            #endif //DISCRIMINANT
          }

          else if(temporaryInformation == TI_ROOTS2) {
            if(regist == REGISTER_X || regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "Root" STD_SPACE_FIGURE ":", indent);
            }
            #if defined(DISCRIMINANT)
            if(regist == REGISTER_Z) {
              prefixWidth = setPrefix(prefix, STD_UP_ARROW "Discr." STD_SPACE_FIGURE ":", indent);
            }
            #endif //DISCRIMINANT
          }
          else if(temporaryInformation == TI_LR_A0) {
            if(regist == REGISTER_X) {
              displayLRtemporaryInformation("y" STD_SPACE_4_PER_EM "=" STD_SPACE_4_PER_EM, ":" STD_SPACE_4_PER_EM, prefix, "a" STD_SUB_0,
                                            prefixPre, prefixPost, &prefixWidth, indent);
            }
          }
          else if(temporaryInformation == TI_LR_A1) {
            if(regist == REGISTER_X) {
              displayLRtemporaryInformation("y" STD_SPACE_4_PER_EM "=" STD_SPACE_4_PER_EM, ":" STD_SPACE_4_PER_EM, prefix, "a" STD_SUB_1,
                                            prefixPre, prefixPost, &prefixWidth, indent);
            }
          }
          else if(temporaryInformation == TI_LR_A2) {
            if(regist == REGISTER_X) {
              displayLRtemporaryInformation("y" STD_SPACE_4_PER_EM "=" STD_SPACE_4_PER_EM, ":" STD_SPACE_4_PER_EM, prefix, "a" STD_SUB_2,
                                            prefixPre, prefixPost, &prefixWidth, indent);
            }
          }
          //L.R. Display
          else if(temporaryInformation == TI_LR && lrChosen != 0) {
            bool_t prefixPre = false;
            bool_t prefixPost = false;

            if(lrChosen == CF_CAUCHY_FITTING || lrChosen == CF_GAUSS_FITTING || lrChosen == CF_PARABOLIC_FITTING){
              if(regist == REGISTER_X) {
                displayLRtemporaryInformation("", "", prefix, "a" STD_SUB_0, prefixPre, prefixPost, &prefixWidth, indent);
              }
              else if(regist == REGISTER_Y) {
                strcpy(prefix, "y" STD_SPACE_4_PER_EM "=" STD_SPACE_4_PER_EM);
                while(stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent < LRWidth) {
                  strcat(prefix, STD_SPACE_6_PER_EM);
                }
                strcat(prefix, "a" STD_SUB_1 STD_SPACE_4_PER_EM "=" STD_SPACE_HAIR);
                prefixWidth = stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent;
              }
              else if(regist == REGISTER_Z) {
                strcpy(prefix, eatSpacesEnd(getCurveFitModeName(lrChosen)));
                if(lrCountOnes(lrSelection)>1) {
                  strcat(prefix, lrChosen == 0 ? "" : STD_SUP_ASTERISK);
                }
                while(stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent < LRWidth) {
                  strcat(prefix, STD_SPACE_6_PER_EM);
                }
                strcat(prefix, "a" STD_SUB_2 STD_SPACE_4_PER_EM "=" STD_SPACE_HAIR);
                prefixWidth = stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent;
              }
            }
            else {
                if(regist == REGISTER_X) {
                  displayLRtemporaryInformation("y" STD_SPACE_4_PER_EM "=" STD_SPACE_4_PER_EM, "", prefix, "a" STD_SUB_0, prefixPre, prefixPost, &prefixWidth, indent);
                }
                else if(regist == REGISTER_Y) {
                strcpy(prefix, eatSpacesEnd(getCurveFitModeName(lrChosen)));
                if(lrCountOnes(lrSelection)>1) {
                  strcat(prefix, lrChosen == 0 ? "" : STD_SUP_ASTERISK);
                }
                while(stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent < LRWidth) {
                  strcat(prefix, STD_SPACE_6_PER_EM);
                }
                strcat(prefix, "a" STD_SUB_1 STD_SPACE_4_PER_EM "=" STD_SPACE_HAIR);
                prefixWidth = stringWidth(prefix, &standardFont, prefixPre, prefixPost) + indent;
              }
            }
          }

          //else if(temporaryInformation == TI_SXY) {
          //  if(regist == REGISTER_X) {
          //    strcpy(prefix, "s" STD_SUB_x STD_SUB_y " =");
          //    prefixWidth = stringWidth(prefix, &standardFont, true, true) + 1;
          //  }
          //}

          //else if(temporaryInformation == TI_COV) {
          //  if(regist == REGISTER_X) {
          //    strcpy(prefix, "s" STD_SUB_m STD_SUB_w " =");
          //    prefixWidth = stringWidth(prefix, &standardFont, true, true) + 1;
          //  }
          //}

          else if(temporaryInformation == TI_CALCY) {
            if(regist == REGISTER_X) {
              prefix[0] = 0;
              if(lrChosen != 0) {
                strcpy(prefix, eatSpacesEnd(getCurveFitModeName(lrChosen)));
                if(lrCountOnes(lrSelection)>1) {
                  strcat(prefix, STD_SUP_ASTERISK);
                }
                strcat(prefix, STD_SPACE_FIGURE);
              }
              strcat(prefix, STD_y_CIRC " =");
              prefixWidth = stringWidth(prefix, &standardFont, false, false) + indent;
            }
          }

          else if(temporaryInformation == TI_CALCX) {
            if(regist == REGISTER_X) {
              prefix[0] = 0;
              if(lrChosen != 0) {
                strcpy(prefix, eatSpacesEnd(getCurveFitModeName(lrChosen)));
                if(lrCountOnes(lrSelection)>1) {
                  strcat(prefix, STD_SUP_ASTERISK);
                }
                strcat(prefix, STD_SPACE_FIGURE);
              }
              strcat(prefix, STD_x_CIRC " =");
              prefixWidth = stringWidth(prefix, &standardFont, false, false) + indent;
            }
          }

          else if(temporaryInformation == TI_CALCX2) {
            if(regist == REGISTER_X) {
              prefix[0] = 0;
              if(lrChosen != 0) {
                strcpy(prefix, eatSpacesEnd(getCurveFitModeName(lrChosen)));
                if(lrCountOnes(lrSelection)>1) {
                  strcat(prefix, STD_SUP_ASTERISK);
                }
                strcat(prefix, STD_SPACE_FIGURE);
              }
              strcat(prefix, STD_x_CIRC STD_SUB_1 " =" );
              prefixWidth = stringWidth(prefix, &standardFont, false, false) + indent;
            }
            else {
              if(regist == REGISTER_Y) {
                prefix[0] = 0;
                if(lrChosen != 0) {
                  strcpy(prefix, eatSpacesEnd(getCurveFitModeName(lrChosen)));
                  if(lrCountOnes(lrSelection)>1) {
                    strcat(prefix, STD_SUP_ASTERISK);
                  }
                  strcat(prefix, STD_SPACE_FIGURE);
                }
                strcat(prefix, STD_x_CIRC STD_SUB_2 " =");
                prefixWidth = stringWidth(prefix, &standardFont, false, false) + indent;
              }
            }
          }

          else if(temporaryInformation == TI_CORR) {
            if(regist == REGISTER_X) {
              prefix[0] = 0;
              if(lrChosen != 0) {
                strcpy(prefix, eatSpacesEnd(getCurveFitModeName(lrChosen)));
                if(lrCountOnes(lrSelection)>1) {
                  strcat(prefix, STD_SUP_ASTERISK);
                }
                strcat(prefix, STD_SPACE_FIGURE);
              }
              strcat(prefix, "r =");
              prefixWidth = stringWidth(prefix, &standardFont, false, false) + indent;
            }
          }

          else if(temporaryInformation == TI_SMI) {
            if(regist == REGISTER_X) {
              strcpy(prefix, "s" STD_SUB_m STD_SUB_i " =");
              prefixWidth = stringWidth(prefix, &standardFont, false, false) + indent;
            }
          }
          //L.R. Display

          else if(temporaryInformation == TI_HARMMEANX_HARMMEANY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_x_BAR STD_SUB_H " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_y_BAR STD_SUB_H " =", indent);
            }
          }

          else if(temporaryInformation == TI_RMSMEANX_RMSMEANY) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, STD_x_BAR STD_SUB_R STD_SUB_M STD_SUB_S " =", indent);
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, STD_y_BAR STD_SUB_R STD_SUB_M STD_SUB_S " =", indent);
            }
          }

          else if(temporaryInformation == TI_STATISTIC_SUMS) {
            _displaySigmaPlus(regist, prefix, &prefixWidth, !noLine);
          }

          else if(temporaryInformation == TI_STATISTIC_LR) {
             if(regist == REGISTER_X) {
               if(orOrtho(lrSelection) == CF_ORTHOGONAL_FITTING) {
                 sprintf(prefix, "L.R. selected to OrthoF");
               }
               else {
                 sprintf(prefix, "L.R. selected to %03" PRIu16, (uint16_t)((lrSelection) & 0x01FF));
               }
               prefixWidth = prefixWidthAt(prefix, indent);
               //drawSinglePixelFullWidthLine(Y_POSITION_OF_REGISTER_Y_LINE - 2);
             }
           }

          else if(temporaryInformation == TI_SOLVER_VARIABLE_RESULT) {
            _displaySolverOutput(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_SOLVER_VARIABLE) {
            _displaySolverInput(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_DERIV_STEP) {
            _displayDerivStep(regist, prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_ELLIPSE_K) {
            if(regist == REGISTER_X) {
              sprintf(prefix, "eccentricity e=k=" STD_SQUARE_ROOT "m" STD_SPACE_FIGURE ":");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_ELLIPSE_M) {
            if(regist == REGISTER_X) {
              sprintf(prefix, "modulus m=k" STD_SUP_2 STD_SPACE_FIGURE ":");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_ELLIPSE_Theta) {
            if(regist == REGISTER_X) {
              sprintf(prefix, "eccentricity angle " STD_theta_m STD_SPACE_FIGURE ":");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_ACC) {
            if(regist == REGISTER_X) {
              sprintf(prefix, "ACC" STD_SPACE_FIGURE ":");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_ULIM) {
            if(regist == REGISTER_X) {
              sprintf(prefix, STD_UP_ARROW " Upper limit" STD_SPACE_FIGURE ":");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_LLIM) {
            if(regist == REGISTER_X) {
              sprintf(prefix, STD_DOWN_ARROW " Lower limit" STD_SPACE_FIGURE ":");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_INTEGRAL) {
            if(regist == REGISTER_X) {
              sprintf(prefix, STD_INTEGRAL STD_ALMOST_EQUAL);
              prefixWidth = stringWidth(prefix, &numericFont, true, true) + indent;
            }
            else if(regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "Accuracy " STD_ALMOST_EQUAL, indent);
            }
          }

          else if(temporaryInformation == TI_FUNCTION) {
            if(regist == REGISTER_X) {
              sprintf(prefix, "f =");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_1ST_DERIVATIVE) {
            if(regist == REGISTER_X) {
              sprintf(prefix, "%sf'" STD_ALMOST_EQUAL, errorMessage);
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_2ND_DERIVATIVE) {
            if(regist == REGISTER_X) {
              sprintf(prefix, "%sf\"" STD_ALMOST_EQUAL, errorMessage);
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
          }

          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_CONV_MENU_STR && regist == REGISTER_X) {    //convert menu
                strcpy(prefix, " ");
                strcat(prefix, errorMessage);
                strcat(prefix, ":");
                prefixWidth = prefixWidthAt(prefix, indent);
          }

          else if(temporaryInformation == TI_ABC || temporaryInformation == TI_ABBCCA || temporaryInformation == TI_012) {                             //JM EE \/
            elecTI(regist, prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_FROM_DMS) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "decimal" STD_DEGREE ":", indent);
            }
          }

          else if(temporaryInformation == TI_FROM_HMS) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "decimal h:", indent);
            }
          }

          else if(temporaryInformation == TI_FROM_MS_TIME) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "hh.mmss:", indent);
            }
          }

          else if(temporaryInformation == TI_FROM_MS_DEG) {
            if(regist == REGISTER_X) {
              prefixWidth = setPrefix(prefix, "dd.mmss:", indent);
            }
          }



#if defined(OPTION_TVM_AMORT)
          else if(temporaryInformation == TI_AMORT_BAL && regist == REGISTER_X) {
            prefixWidth = setPrefix(prefix, "Balance remaining =", indent);
          }

          else if(temporaryInformation == TI_AMORT_PRN && regist == REGISTER_X) {
            sprintf(prefix, "%s", STD_SIGMA);
            strcat(prefix, " of principal to P2 =");
            prefixWidth = prefixWidthAt(prefix, indent);
          }

          else if(temporaryInformation == TI_AMORT_INT && regist == REGISTER_X) {
            sprintf(prefix, "%s", STD_SIGMA);
            strcat(prefix, " of interest to P2 =");
            prefixWidth = prefixWidthAt(prefix, indent);
          }

          else if(temporaryInformation == TI_AMORT_P1 && regist == REGISTER_X) {
            prefixWidth = setPrefix(prefix, "From period P1:", indent);
          }

          else if(temporaryInformation == TI_AMORT_P2 && regist == REGISTER_X) {
            prefixWidth = setPrefix(prefix, "To period P2:", indent);
          }
#endif //OPTION_TVM_AMORT

          else if(temporaryInformation == TI_TVM_EFF && regist == REGISTER_X) {
            prefixWidth = setPrefix(prefix, "EFF%/a = EFF%YR = EAR =", indent);
          }

          else if(temporaryInformation == TI_TVM_IA && regist == REGISTER_X) {
            prefixWidth = setPrefix(prefix, "I%/a = I%YR = NAR =", indent);
          }

          else if(temporaryInformation == TI_FROM_DATEX) {
            if(regist == REGISTER_X) {
              if(getSystemFlag(FLAG_DMY)) {
                strcpy(prefix, "dd.mmyyyy:");
              }
              else if(getSystemFlag(FLAG_MDY)) {
                strcpy(prefix, "mm.ddyyyy:");
              }
              else { // YMD
                strcpy(prefix, "yyyy.mmdd:");
              }
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

          else if(temporaryInformation == TI_LAST_CONST_CATNAME || temporaryInformation == TI_SCATTER_SMI) {
            if(regist == REGISTER_X) {
              strcpy(prefix, lastFuncSoftmenuName());
              if(prefix[0] != 0) {
                strcat(prefix,  " ");
                if(compareString(lastFuncSoftmenuName(), lastFuncCatalogName(), CMP_BINARY) != 0) {
                  char prefix_[16];
                  prefix_[0]=0;
                  strcat(prefix_, lastFuncCatalogName());
                  if(prefix_[0] != 0) {
                    strcat(prefix, prefix_);
                  }
                }
                if(prefix[0] != 0) {
                  strcat(prefix,  " = ");
                }
                prefixWidth = prefixWidthAt(prefix, indent);
              }
            }
          }
          else if((regist == REGISTER_X && (temporaryInformation == TI_MIJ || temporaryInformation == TI_MIJEQ)) || ((regist == REGISTER_X || regist == REGISTER_Y) && temporaryInformation == TI_IJ) || (regist == REGISTER_X && (temporaryInformation == TI_I || temporaryInformation == TI_J))) {
            _displayIJ(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_STORCL && regist == REGISTER_X) {
            viewStoRcl(prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_REGTYPE) {
            _displayRegType(regist, prefix, &prefixWidth);
          }
#if defined(OPTION_VECTOR)
          else if(temporaryInformation >= TI_VECTORCOMP_3DSPH && temporaryInformation <= TI_VECTORCOMP_2DRECT) {
            tiVector(regist, prefix, &prefixWidth, !compact);
          }
#endif //OPTION_VECTOR

          else if(getRegisterExpFixed(regist)) {                     // temporary ENG active on this register: TE on the left, a permanent label that any fleeting TI above overrides
            prefixWidth = setPrefix(prefix, "TE", indent);
          }

          if(prefixWidth > 0 && temporaryInformation != TI_VIEW_REGISTER) {
            if(regist == REGISTER_X) {
              showString(prefix, &standardFont, indent, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET, vmNormal, true, true);
            }
            else if(regist == REGISTER_Y) {
              showString(prefix, &standardFont, indent, Y_POSITION_OF_REGISTER_Y_LINE + TEMPORARY_INFO_OFFSET, vmNormal, true, true);
            }
            else if(regist == REGISTER_Z) {
              showString(prefix, &standardFont, indent, Y_POSITION_OF_REGISTER_Z_LINE + TEMPORARY_INFO_OFFSET, vmNormal, true, true);
            }
          }
                                                                      //JM EE ^

          #if defined(OPTION_UNIT_ALGEBRA)
            char unitSuffix[160];                                                // eight long symbols with exponents and parentheses need over a hundred bytes
            int16_t unitSuffixWidth = 0;
            unitSuffix[0] = 0;
            const uint8_t savedFormat = displayFormat;
            if(getRegisterDataType(regist) == dtUnitReal34) {                    // the suffix width comes off the digit budget; the shrink loop absorbs it
              unitBlob_t shown = *REGISTER_UNIT_BLOB(regist);                    // the unit as displayed: under the PFX format the number's SI letter moves onto it
              unitSuffix[0] = '_';                                               // 1._m is one metre, where 1. m under PFX is one milli
              unitToDisplayString(&shown, unitSuffix + 1);
              unitSuffixWidth = stringWidth(unitSuffix, &numericFont, false, true);
              if(displayFormat == DF_UN) {
                if(getSystemFlag(FLAG_2TO10)) {                                  // a binary prefix names no unit
                  displayFormat = DF_ENG;
                }
                else {
                  unitRealToDisplayString(REGISTER_REAL34_DATA(regist), getRegisterTag(regist), tmpString, &numericFont, SCREEN_WIDTH - prefixWidth - unitSuffixWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, FULLIRFRAC);
                  if(!unitDisplayMovePrefix(tmpString, &shown)) {                // ft, psi or a power take no prefix: the exponent shows the ENG way
                    displayFormat = DF_ENG;
                  }
                  else {                                                         // 123 000 mV shows 123. V
                    unitToDisplayString(&shown, unitSuffix + 1);
                    unitSuffixWidth = stringWidth(unitSuffix, &numericFont, false, true);
                  }
                }
              }
              if(unitSuffixWidth > (2 * SCREEN_WIDTH) / 3) {                     // an extreme expression must leave room for the digits, and what is left
                const int16_t markWidth = stringWidth("~", &numericFont, false, true);  // must not read as a shorter valid expression: mol^0.5 cut short
                while(unitSuffixWidth + markWidth > (2 * SCREEN_WIDTH) / 3 && unitSuffix[1] != 0) {  // is not mol^0 (superscript on screen). The numeric font has no ellipsis glyph
                  char *lastGlyph = unitSuffix;
                  for(char *g = unitSuffix; *g != 0; g += (*g & 0x80) ? 2 : 1) {
                    lastGlyph = g;
                  }
                  *lastGlyph = 0;
                  unitSuffixWidth = stringWidth(unitSuffix, &numericFont, false, true);
                }
                stringCopy(unitSuffix + stringByteLength(unitSuffix), "~");
                unitSuffixWidth += markWidth;
              }
            }
            if(!(getRegisterDataType(regist) == dtUnitReal34 && savedFormat == DF_UN && displayFormat == DF_UN)) {  // the PFX number is already written, letter removed
              unitRealToDisplayString(REGISTER_REAL34_DATA(regist), getRegisterTag(regist), tmpString, &numericFont, SCREEN_WIDTH - prefixWidth - unitSuffixWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, FULLIRFRAC);
            }
            displayFormat = savedFormat;
            strcat(tmpString, unitSuffix);
          #else // !OPTION_UNIT_ALGEBRA
            real34ToDisplayString(REGISTER_REAL34_DATA(regist), getRegisterTag(regist), tmpString, &numericFont, SCREEN_WIDTH - prefixWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, FULLIRFRAC);
          #endif // OPTION_UNIT_ALGEBRA

          const font_t *font = dmsToScreenLine(regist, tmpString, SCREEN_WIDTH - prefixWidth);

          w = stringWidth(tmpString, font, false, true);
          lineWidth = w;
          if(prefixWidth > 0) {
            if(temporaryInformation == TI_INTEGRAL && regist == REGISTER_X) {
              showString(prefix, &numericFont, indent, baseY - checkHPoffset, vmNormal, prefixPre, prefixPost);
            }
            else {
              showString(prefix, &standardFont, indent, baseY - checkHPoffset + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
            }
          }
          showString(tmpString, font, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY - checkHPoffset + (font == &standardFont ? TEMPORARY_INFO_OFFSET : 0), vmNormal, false, true);
        }



/*Main type dtComplex34*/
          //JM else if(getRegisterDataType(regist) == dtComplex34) {                                                                                                      //JM EE Removed and replaced with the below
          //JM complex34ToDisplayString(REGISTER_COMPLEX34_DATA(regist), tmpString, &numericFont, SCREEN_WIDTH, NUMBER_OF_DISPLAY_DIGITS, true, STD_SPACE_PUNCTUATION);   //JM EE Removed and replaced with the below
        else if(getRegisterDataType(regist) == dtComplex34) {
          if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_SOLVER_VARIABLE_RESULT) {
            _displaySolverOutput(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_SOLVER_VARIABLE) {
            _displaySolverInput(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_DERIV_STEP) {
            _displayDerivStep(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
              viewRegName(prefix, &prefixWidth, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_ABC || temporaryInformation == TI_ABBCCA || temporaryInformation == TI_012) {                             //JM EE \/
            elecTI(regist, prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_ROOTS3) {
            if(regist == REGISTER_X || regist == REGISTER_Y || regist == REGISTER_Z) {
              prefixWidth = setPrefix(prefix, "Root" STD_SPACE_FIGURE ":", indent);
            }
            #if defined(DISCRIMINANT)
            if(regist == REGISTER_T) {
              prefixWidth = setPrefix(prefix, STD_UP_ARROW "Discr." STD_SPACE_FIGURE ":", indent);
            }
            #endif //DISCRIMINANT
          }
          else if(temporaryInformation == TI_ROOTS2) {
            if(regist == REGISTER_X || regist == REGISTER_Y) {
              prefixWidth = setPrefix(prefix, "Root" STD_SPACE_FIGURE ":", indent);
            }
            #if defined(DISCRIMINANT)
            if(regist == REGISTER_Z) {
              prefixWidth = setPrefix(prefix, STD_UP_ARROW "Discr." STD_SPACE_FIGURE ":", indent);
            }
            #endif //DISCRIMINANT
          }
          else if((regist == REGISTER_X && (temporaryInformation == TI_MIJ || temporaryInformation == TI_MIJEQ)) || ((regist == REGISTER_X || regist == REGISTER_Y) && temporaryInformation == TI_IJ) || (regist == REGISTER_X && (temporaryInformation == TI_I || temporaryInformation == TI_J))) {
            _displayIJ(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_STORCL && regist == REGISTER_X) {
            viewStoRcl(prefix, &prefixWidth);
          }
          else if(getRegisterExpFixed(regist)) {                     // temporary ENG active on this register: TE on the left, a permanent label that any fleeting TI above overrides
            prefixWidth = setPrefix(prefix, "TE", indent);
          }

          if(prefixWidth > 0) {
            if(regist == REGISTER_X) {
              showString(prefix, &standardFont, indent, Y_POSITION_OF_REGISTER_X_LINE + TEMPORARY_INFO_OFFSET, vmNormal, true, true);
            }
            else if(regist == REGISTER_Y) {
              showString(prefix, &standardFont, indent, Y_POSITION_OF_REGISTER_Y_LINE + TEMPORARY_INFO_OFFSET, vmNormal, true, true);
            }
            else if(regist == REGISTER_Z) {
              showString(prefix, &standardFont, indent, Y_POSITION_OF_REGISTER_Z_LINE + TEMPORARY_INFO_OFFSET, vmNormal, true, true);
            }
          }
                                                                       //JM EE ^
          complex34ToDisplayString(REGISTER_COMPLEX34_DATA(regist), tmpString, &numericFont, SCREEN_WIDTH - prefixWidth, NUMBER_OF_DISPLAY_DIGITS, LIMITEXP, FRONTSPACE, FULLIRFRAC, getComplexRegisterAngularMode(regist),  getComplexRegisterPolarMode(regist) == amPolar, getRegisterExpStep(regist));

          w = stringWidth(tmpString, &numericFont, false, true);
          lineWidth = w;
          if(prefixWidth > 0) {
            showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
          }
          showString(tmpString, &numericFont, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY - checkHPoffset, vmNormal, false, true);
        }




/*Main type dtString*/
        else if(getRegisterDataType(regist) == dtString) {
          if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_STORCL && regist == REGISTER_X) {
            viewStoRcl(prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_LASTSTATEFILE) {
               clearRegisterLine(REGISTER_Y, true, false);
               strcpy(prefix, "Last full state file loaded:");
               showString(prefix, &standardFont, indent, Y_POSITION_OF_REGISTER_Y_LINE, vmNormal, prefixPre, prefixPost);
               prefix[0]=0;
               prefixWidth = 0;
          }
          else if(regist == REGISTER_T) {
             prefix[0]=0;
             prefixWidth = indent;
          }


          if(prefixWidth > 0) {
            showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
          }

          //JM REGISTER STRING LARGE FONTS
          #if defined(STACK_X_STR_LRG_FONT)
            //This is for X
            w = stringWidthWithLimitC47(REGISTER_STRING_DATA(regist), stdnumEnlarge, nocompress, SCREEN_WIDTH - prefixWidth, false, true);
            if(origRegist != REGISTER_T && regist == REGISTER_X && w < SCREEN_WIDTH - prefixWidth) {
              lineWidth = w; //slighly incorrect if special characters are there as well.
              showStringC47(REGISTER_STRING_DATA(regist), stdnumEnlarge, nocompress, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6 - checkHPoffset, vmNormal, false, true);
            }
            else                                                                  //JM
          #endif // STACK_X_STR_LRG_FONT

          #if defined(STACK_X_STR_MED_FONT)
            //This is for X
            if(origRegist != REGISTER_T && regist == REGISTER_X && (w = stringWidthWithLimitC47(REGISTER_STRING_DATA(regist), numHalf, nocompress, SCREEN_WIDTH - prefixWidth, false, true)) < SCREEN_WIDTH - prefixWidth) {
              lineWidth = w;
              showStringC47(REGISTER_STRING_DATA(regist), numHalf, nocompress, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6 - checkHPoffset, vmNormal, false, true);
            }
            else                                                                  //JM
          #endif //STACK_X_STR_MED_FONT

          #if defined(STACK_X_STR_LRG_FONT)
            //This is for the VIEW line, drawn after the register name and not at the right margin
            if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T && (w = stringWidthWithLimitC47(REGISTER_STRING_DATA(regist), stdnumEnlarge, nocompress, SCREEN_WIDTH - prefixWidth, false, true)) < SCREEN_WIDTH - prefixWidth) {
              lineWidth = w;
              COPY_REGISTER_STRING_TO(tmpString, regist);
              createSubstrings(1);
              showStringC47(tmpString, stdnumEnlarge, nocompress, prefixWidth, baseY + 2 - checkHPoffset, vmNormal, false, true);
            }
            else                                                                  //JM
          #endif // STACK_X_STR_LRG_FONT

          #if defined(STACK_STR_MED_FONT)
            //This is for Y, Z & T
            if(regist >= REGISTER_Y && regist <= REGISTER_T && (w = stringWidthWithLimitC47(REGISTER_STRING_DATA(regist), numHalf, nocompress, SCREEN_WIDTH - prefixWidth, false, true)) < SCREEN_WIDTH - prefixWidth) {
              lineWidth = w;
              if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
                COPY_REGISTER_STRING_TO(tmpString, regist);
                createSubstrings(1);
                showStringC47(tmpString, numHalf, nocompress, prefixWidth, baseY + 6 - checkHPoffset, vmNormal, false, true);
              }
              else {
                showStringC47(REGISTER_STRING_DATA(regist), numHalf, nocompress, SCREEN_WIDTH - w, baseY + 6 - checkHPoffset, vmNormal, false, true);
              }
            }
            else                                                                  //JM
          #endif // STACK_STR_MED_FONT
          {
            //JM ^^ large fonts


            //printf("^^^^#### combinationFonts=%d maxiC=%d miniC=%d displaymode=%d\n", combinationFonts, maxiC, miniC, displaymode);
            w = stringWidth(REGISTER_STRING_DATA(regist), &standardFont, false, true);
            if(w >= SCREEN_WIDTH - prefixWidth) {
              char *tmpStrW;
              if(regist == REGISTER_X || (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T)) {
                COPY_REGISTER_STRING_TO(tmpString, regist);
                if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
                  createSubstrings(1);
                }
                tmpStrW = stringAfterPixels(tmpString, &standardFont, SCREEN_WIDTH - prefixWidth - 1, false, true);
                *tmpStrW = 0;
                w = stringWidth(tmpString, &standardFont, false, true);
                if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
                  showString(tmpString, &standardFont, prefixWidth     , Y_POSITION_OF_REGISTER_T_LINE - 3, vmNormal, false, true);
                }
                else {
                  showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE - 3 - checkHPoffset, vmNormal, false, true);
                }
                w = stringByteLength(tmpString);
                COPY_REGISTER_STRING_TO(tmpString, regist);
                if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
                  createSubstrings(1);
                }
                xcopy(tmpString, tmpString + w, stringByteLength(tmpString + w) + 1);
                w = stringWidth(tmpString, &standardFont, false, true);
                if(w >= SCREEN_WIDTH - prefixWidth) {
                  tmpStrW = stringAfterPixels(tmpString, &standardFont, SCREEN_WIDTH - prefixWidth - 14 - 1, false, true); // 14 is the width of STD_ELLIPSIS
                  xcopy(tmpStrW, STD_ELLIPSIS, 3);
                  w = stringWidth(tmpString, &standardFont, false, true);
                }
                if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
                  showString(tmpString, &standardFont, prefixWidth     , Y_POSITION_OF_REGISTER_T_LINE + 18, vmNormal, false, true);
                }
                else {
                  showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 18 - checkHPoffset, vmNormal, false, true);
                }
              }
              else {
                COPY_REGISTER_STRING_TO(tmpString, regist);
                tmpStrW = stringAfterPixels(tmpString, &standardFont, SCREEN_WIDTH - prefixWidth - 14 - 1, false, true); // 14 is the width of STD_ELLIPSIS
                xcopy(tmpStrW, STD_ELLIPSIS, 3);
                w = stringWidth(tmpString, &standardFont, false, true);
                lineWidth = w;
                showString(tmpString, &standardFont, SCREEN_WIDTH - w, baseY + 6 - checkHPoffset, vmNormal, false, true);
              }
            }
            else {
              lineWidth = w;
              COPY_REGISTER_STRING_TO(tmpString, regist);
              if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
                createSubstrings(1);
              }
              if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
                showString(tmpString, &standardFont, prefixWidth     , baseY + TEMPORARY_INFO_OFFSET, vmNormal, false, true);
              }
              else {
                showString(tmpString, &standardFont, SCREEN_WIDTH - w, baseY + 6                    - checkHPoffset, vmNormal, false, true);
              }
            }
          }
        }


/*Main type dtShortInteger*/
        else if(getRegisterDataType(regist) == dtShortInteger) {
          if(!(temporaryInformation == TI_NO_INFO && currentInputVariable != INVALID_VARIABLE)) {
            prefix[0] = 0;
          }
          tmpString[0]=0;
          if(regist == REGISTER_X && (temporaryInformation == TI_DATA_LOSS || temporaryInformation == TI_DATA_NEG_OVRFL)) {
            // show Overflow indication for current X register operation
            shortIntegerToDisplayString(regist, tmpString, true, noBaseOverride, SCREEN_WIDTH);
            if(temporaryInformation == TI_DATA_LOSS) {
              sprintf(prefix, "Ovrfl>%ubits:", shortIntegerWordSize);
            }
            else if(temporaryInformation == TI_DATA_NEG_OVRFL) {
              sprintf(prefix, "Ovrfl<0:");
            }
            prefixWidth = prefixWidthAt(prefix, indent);
            if(prefixWidth + stringWidth(tmpString, fontForShortInteger, true, true) + 1 > SCREEN_WIDTH) {
              sprintf(prefix, "OF");
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }
          else if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_STATISTIC_SUMS) {
            _displaySigmaPlus(regist, prefix, &prefixWidth, !noLine);
          }
          else if(temporaryInformation == TI_STORCL && regist == REGISTER_X) {
            viewStoRcl(prefix, &prefixWidth);
          }
          #if defined(OPTION_SERCON)
            else if(temporaryInformation == TI_USB_MODE && regist == REGISTER_X) {
              _fnShowUsbModeTI(prefix, &prefixWidth);
            }
          #endif // OPTION_SERCON
          {
            shortIntegerToDisplayString(regist, tmpString, true, noBaseOverride, SCREEN_WIDTH - prefixWidth);
            if(stringWidth(tmpString, fontForShortInteger, false, false) >= SCREEN_WIDTH - prefixWidth) {   // no font fits beside the temporary information, so the digits take the line and the prefix goes
              prefixWidth = 0;
            }
            if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
              lcd_fill_rect(0, Y_POSITION_OF_REGISTER_T_LINE, 50, REGISTER_LINE_HEIGHT, LCD_SET_VALUE);
            }
            showString(tmpString, fontForShortInteger, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - stringWidth(tmpString, fontForShortInteger, false, true), baseY + (fontForShortInteger == &standardFont ? 6 : 0) - (fontForShortInteger == &numericFont ? checkHPoffset : 0), vmNormal, false, true);

            if(regist == REGISTER_X) {
              displayBaseMode(regist);
              displayTrueFalse(regist);
            }
          }
          if(prefixWidth > 0) {
            showString(prefix, &standardFont, indent,
            baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
          }
      }

/*Main type dtLongInteger*/
        else if(getRegisterDataType(regist) == dtLongInteger) {
          if(!(temporaryInformation == TI_NO_INFO && currentInputVariable != INVALID_VARIABLE)) {
            prefix[0] = 0;
          }

          if(DBASEMODE) {
            displayBaseMode(regist);
          }

          if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }

          else if(temporaryInformation >= TI_ROUNDING_MODE && temporaryInformation <= TI_DPFCT && temporaryInformation != TI_ROUNDING_MODE_ONLY && regist == REGISTER_X) {
            _fnShowSettingTI(prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_DISPLAY_ROUNDING_MODE && regist == REGISTER_X) {
            _fnShowRModeTI2(prefix, &prefixWidth, displayRoundingMode);
          }
          #if defined(OPTION_SERCON)
            else if(temporaryInformation == TI_USB_MODE && regist == REGISTER_X) {
              _fnShowUsbModeTI(prefix, &prefixWidth);
            }
          #endif // OPTION_SERCON

          else if(temporaryInformation == TI_SOLVER_VARIABLE) {
            _displaySolverInput(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_DERIV_STEP) {
            _displayDerivStep(regist, prefix, &prefixWidth);
          }
          else if((regist == REGISTER_X && (temporaryInformation == TI_MIJ || temporaryInformation == TI_MIJEQ)) || ((regist == REGISTER_X || regist == REGISTER_Y) && temporaryInformation == TI_IJ) || (regist == REGISTER_X && (temporaryInformation == TI_I || temporaryInformation == TI_J))) {
            _displayIJ(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_STORCL && regist == REGISTER_X) {
            viewStoRcl(prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_REGTYPE) {
            _displayRegType(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_ABC || temporaryInformation == TI_ABBCCA || temporaryInformation == TI_012) {                             //JM EE \/
            elecTI(regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_STATISTIC_SUMS) {
            _displaySigmaPlus(regist, prefix, &prefixWidth, !noLine);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }
          else if(temporaryInformation == TI_DAY_OF_WEEK || temporaryInformation == TI_DAY_OF_WEEK_42) {
            if(regist == REGISTER_X) {
              int day;
              longInteger_t li;
              getRegisterAsLongInt(REGISTER_X, li, NULL); // Cannot fail as REGISTER_X is a dtLongInteger
              longIntegerToInt32(li, day);
              longIntegerFree(li);
              if(temporaryInformation == TI_DAY_OF_WEEK_42) {
                if(day >= 0 && day <= 6) {
                  if(day == 0) {
                    day = 7;  // 0=Sun...6=Sat -> ISO 1=Mon...7=Sun, the indexing of nameOfWday_en
                  }
                }
                else {
                  day = 0;
                }
              }
              else if(day < 1 || day > 7) {
                day = 0;
              }
              if(temporaryInformation == TI_DAY_OF_WEEK) {
                strcpy(prefix, "[ISO day] ");
              }
              strcat(prefix, nameOfWday_en[day].itemName);
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }

#if defined(OPTION_TVM_AMORT)
          else if(temporaryInformation == TI_AMORT_P1 && regist == REGISTER_X) {
            prefixWidth = setPrefix(prefix, "From period P1:", indent);
          }

          else if(temporaryInformation == TI_AMORT_P2 && regist == REGISTER_X) {
            prefixWidth = setPrefix(prefix, "To period P2:", indent);
          }
#endif //OPTION_TVM_AMORT



          if(regist == REGISTER_T && prefixWidth < indent) {
            prefixWidth = indent;                                 // an empty prefix still leaves the shift indicator its room
          }

        //This section to display long integers as reals
          if(getSystemFlag(FLAG_DREAL)) {
            strcpy(tmpString, STD_INTEGER_Z_SMALL ": "); // STD_SPACE_4_PER_EM);
            w = stringWidth(tmpString, getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont, false, true);
            int16_t tlen =stringByteLength(tmpString);
            longIntegerRegisterToRealDisplayString(regist, tmpString+tlen, TMP_STR_LENGTH-tlen, SCREEN_WIDTH - prefixWidth - w, 0, toRemoveTrailingRadix);
            tmpString[TMP_STR_LENGTH-1] = tmpString[tlen];
          }

        //for the 2^10 UNIT diplay, display long integers in real string, with the Ti suffic
          else if(getSystemFlag(FLAG_2TO10) && displayFormat == DF_UN) {
            strcpy(tmpString, STD_INTEGER_Z_SMALL ": "); // STD_SPACE_4_PER_EM);
            w = stringWidth(tmpString, &standardFont, false, true);
            int16_t tlen =stringByteLength(tmpString);
            longIntegerRegisterToRealDisplayString(regist, tmpString+tlen, TMP_STR_LENGTH-tlen, SCREEN_WIDTH - prefixWidth - w, 1024, !toRemoveTrailingRadix);
            tmpString[TMP_STR_LENGTH-1] = tmpString[tlen];
          }

        //normal longinteger handling
          else {
            longIntegerRegisterToDisplayString(regist, tmpString, TMP_STR_LENGTH, SCREEN_WIDTH - prefixWidth, 50, getSystemFlag(FLAG_LARGELI));
            tmpString[TMP_STR_LENGTH-1] = tmpString[0];

            {
              //This section to display too long integers as reals, re-doing the above string in Real. The wastage is minor compared to the Real processing that will follow
              uint16_t pos;
              if(findTwoChars(tmpString, (uint8_t)PRODUCT_SIGN[0], (uint8_t)PRODUCT_SIGN[1], &pos)) {
                strcpy(tmpString, STD_INTEGER_Z_SMALL ": "); // STD_SPACE_4_PER_EM);
                w = stringWidth(tmpString, getSystemFlag(FLAG_LARGELI) ? &numericFont : &standardFont, false, true);
                int16_t tlen =stringByteLength(tmpString);
                uint8_t savedDisplayFormat = displayFormat, savedDisplayFormatDigits = displayFormatDigits;
                displayFormatDigits = 42; // fill the screen with LI, with no seps
                displayFormat = DF_ALL;
                longIntegerRegisterToRealDisplayString(regist, tmpString+tlen, TMP_STR_LENGTH-tlen, SCREEN_WIDTH - prefixWidth - w, 0, toRemoveTrailingRadix);
                displayFormat = savedDisplayFormat;
                displayFormatDigits = savedDisplayFormatDigits;
                tmpString[TMP_STR_LENGTH-1] = tmpString[tlen];
              }
            }

          }




          w = stringWidth(tmpString, &numericFont, false, true);
          lineWidth = w;
          if(prefixWidth > 0) {
            showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
          }
          if(w <= SCREEN_WIDTH - prefixWidth) {
            showString(tmpString, &numericFont, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY - checkHPoffset, vmNormal, false, true);
          }
          else {
            w = stringWidth(tmpString, &standardFont, false, true);
            if(w > SCREEN_WIDTH - prefixWidth) {
              #if (EXTRA_INFO_ON_CALC_ERROR == 1)
                moreInfoOnError("In function _refreshRegisterLine:", "Long integer representation too wide!", tmpString, NULL);
              #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
              strcpy(tmpString, "Long integer representation too wide!");
            }
            w = stringWidth(tmpString, &standardFont, false, true);
            lineWidth = w;
            showString(tmpString, &standardFont, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY + 6, vmNormal, false, true);
          }
        }

/*Main type dtTime*/
        else if(getRegisterDataType(regist) == dtTime) {
          if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }

          else if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }
          timeToDisplayString(regist, tmpString, false);
          w = stringWidth(tmpString, &numericFont, false, true);
          if(prefixWidth > 0) {
            showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
          }
          if(w <= SCREEN_WIDTH - prefixWidth) {
            showString(tmpString, &numericFont, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY - checkHPoffset, vmNormal, false, true);
          }
          else {
            w = stringWidth(tmpString, &standardFont, false, true);
            showString(tmpString, &standardFont, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY + 6, vmNormal, false, true);
          }
        }

/*Main type dtDate*/
        else if(getRegisterDataType(regist) == dtDate) {
          if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }
          else if(temporaryInformation != TI_VIEW_REGISTER /*== TI_DAY_OF_WEEK*/) { // Change to ignore TI_DAY_OF_WEEK as TI, and permanently display the weekday on registers X, Y & Z
            if(regist >= REGISTER_X && regist <= REGISTER_T) {
              if(!(temporaryInformation == TI_NO_INFO && currentInputVariable != INVALID_VARIABLE) || regist != REGISTER_X) {
                prefix[0] = 0;
              }
              strcat(prefix, nameOfWday_en[getJulianDayOfWeek(regist)].itemName);
              prefixWidth = prefixWidthAt(prefix, indent);
            }
          }
          else if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
            strcat(prefix, nameOfWday_en[getJulianDayOfWeek(regist)].itemName);
            strcat(prefix, " ");
            prefixWidth = prefixWidthAt(prefix, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }

          dateToDisplayString(regist, tmpString);
          w = stringWidth(tmpString, &numericFont, false, true);
          if(prefixWidth > 0) {
            showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
          }
          showString(tmpString, &numericFont, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY - checkHPoffset, vmNormal, false, true);
        }

/*Main type dtConfig*/
        else if(getRegisterDataType(regist) == dtConfig) {
          if(temporaryInformation == TI_COPY_FROM_SHOW && regist == REGISTER_X) {
            _fnShowRecallTI(prefix, &prefixWidth);
          }
          if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
            viewRegName(prefix, &prefixWidth, indent);
          }
          else if(temporaryInformation == TI_VIEW_REGISTER) {          //X, Y, & Z, not T
            userTI(currentViewRegister, regist, prefix, &prefixWidth);
          }
          xcopy(tmpString, "Configuration data", 19);
          w = stringWidth(tmpString, &numericFont, false, true);
          lineWidth = w;
          if(prefixWidth > 0) {
            showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
          }
          showString(tmpString, &numericFont, (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) ? prefixWidth : SCREEN_WIDTH - w, baseY - checkHPoffset, vmNormal, false, true);
        }

/*Main type dtReal34Matrix*/
        else if(getRegisterDataType(regist) == dtReal34Matrix) {
          bool_t displayVector = (origRegist == REGISTER_X && calcMode != CM_MIM) && temporaryInformation != TI_VIEW_REGISTER && lastErrorCode == 0 && temporaryInformation != TI_MIJ && temporaryInformation != TI_IJ && temporaryInformation != TI_I && temporaryInformation != TI_J && temporaryInformation != TI_STORCL && temporaryInformation != TI_TRUE && temporaryInformation != TI_FALSE;
          if((origRegist == REGISTER_X && calcMode != CM_MIM) || (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) || displayVector){
            real34Matrix_t matrix;
            prefixWidth = 0;
            prefix[0] = 0;
            linkToRealMatrixRegister(regist, &matrix);
            if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
              viewRegName(prefix, &prefixWidth, indent);
            }
            else if((regist == REGISTER_X && (temporaryInformation == TI_MIJ || temporaryInformation == TI_MIJEQ)) || ((regist == REGISTER_X || regist == REGISTER_Y) && temporaryInformation == TI_IJ) || (regist == REGISTER_X && (temporaryInformation == TI_I || temporaryInformation == TI_J))) {
              _displayIJ(regist, prefix, &prefixWidth);
            }
            else if(temporaryInformation == TI_STORCL && regist == REGISTER_X) {
              viewStoRcl(prefix, &prefixWidth);
            }
            else if(temporaryInformation == TI_VIEW_REGISTER && regist == REGISTER_X) {          //X, not T
              userTI(currentViewRegister, regist, prefix, &prefixWidth);
            }
            else if(temporaryInformation == TI_STATISTIC_SUMS) {
              _displaySigmaPlus(regist, prefix, &prefixWidth, noLine);
            }
            else if(temporaryInformation == TI_NO_INFO && currentInputVariable != INVALID_VARIABLE) {
              inputRegName(prefix, &prefixWidth);
            }


#if defined(OPTION_VECTOR)
            //alternative not permanantly displayed
            //            else if(temporaryInformation == TI_VECTOR && displayVector && isRegisterMatrixVector(regist)) {
            //              tiVector(regist, prefix,  &prefixWidth);
            //            }

            //else if(displayVector && isRegisterMatrixVector(regist)) {   //permanently display vector TI in X
            //  tiVector(regist, prefix,  &prefixWidth);
            //}

            //combined
            else if(displayVector && isRegisterMatrixVector(regist)) {
              tiVector(regist, prefix,  &prefixWidth, temporaryInformation != TI_VECTOR);
            }
#endif //OPTION_VECTOR

            showRealMatrix(&matrix, prefixWidth, !(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T), NULL);
            if(lastErrorCode != 0) {
              refreshRegisterLine(errorMessageRegisterLine);
            }

            if(temporaryInformation == TI_TRUE || temporaryInformation == TI_FALSE) {
              refreshRegisterLine(TRUE_FALSE_REGISTER_LINE);
            }
            if(prefixWidth > 0) {
              showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
            }
          }
          else {
            if(temporaryInformation == TI_VIEW_REGISTER) {          // Y, & Z, not T
              userTI(currentViewRegister, regist, prefix, &prefixWidth);
            }

            if(prefixWidth > 0) {
              showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
            }


            if((regist == REGISTER_Z || regist == REGISTER_T) && !runningOnSimOrUSB) {
              real34MatrixToDisplayString(regist, tmpString);
            }
            else if(!vectorToDisplayString(regist, tmpString)) {
              real34MatrixToDisplayString(regist, tmpString);
            }



            w = stringWidth(tmpString, &numericFont, false, true);
            lineWidth = w;
            if(w > SCREEN_WIDTH - 1) {
              w = stringWidth(tmpString, &standardFont, false, true);
              //Iteration to place ellipsis by eating away the left hand digtis not needed. This will be needed, if the maximum vector digits is increased to more than 9 fixed digits
              showString(tmpString, &standardFont, SCREEN_WIDTH - w - 0 + 2, baseY, vmNormal, false, true);
            }
            else {
              showString(tmpString, &numericFont, SCREEN_WIDTH - w - 1, baseY, vmNormal, false, true);
            }
          }

          if(temporaryInformation == TI_INACCURATE && regist == REGISTER_X) {
            showString("This result may be inaccurate", &standardFont, 1, Y_POSITION_OF_ERR_LINE, vmNormal, true, true);
          }
        }

/*Main type dtComplex34Matrix*/
        else if(getRegisterDataType(regist) == dtComplex34Matrix) {
          if((origRegist == REGISTER_X && calcMode != CM_MIM) || (temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T)) {
            complex34Matrix_t matrix;
            prefixWidth = 0;
            prefix[0] = 0;
            linkToComplexMatrixRegister(regist, &matrix);
            if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T) {
              viewRegName(prefix, &prefixWidth, indent);
            }
            else if((regist == REGISTER_X && (temporaryInformation == TI_MIJ || temporaryInformation == TI_MIJEQ)) || ((regist == REGISTER_X || regist == REGISTER_Y) && temporaryInformation == TI_IJ) || (regist == REGISTER_X && (temporaryInformation == TI_I || temporaryInformation == TI_J))) {
              _displayIJ(regist, prefix, &prefixWidth);
            }
            else if(temporaryInformation == TI_STORCL && regist == REGISTER_X) {
              viewStoRcl(prefix, &prefixWidth);
            }
            else if(temporaryInformation == TI_VIEW_REGISTER && regist == REGISTER_X) {          //X, not T
              userTI(currentViewRegister, regist, prefix, &prefixWidth);
            }
            else if(temporaryInformation == TI_NO_INFO && currentInputVariable != INVALID_VARIABLE) {
              inputRegName(prefix, &prefixWidth);
            }

            showComplexMatrix(&matrix, prefixWidth, getComplexRegisterAngularMode(regist), getComplexRegisterPolarMode(regist) == amPolar, !(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_T));
            if(lastErrorCode != 0) {
              refreshRegisterLine(errorMessageRegisterLine);
            }
            if(temporaryInformation == TI_TRUE || temporaryInformation == TI_FALSE) {
              refreshRegisterLine(TRUE_FALSE_REGISTER_LINE);
            }
            if(prefixWidth > 0) {
              showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
            }
          }
          else {
            if(temporaryInformation == TI_VIEW_REGISTER) {          // Y, & Z, not T
              userTI(currentViewRegister, regist, prefix, &prefixWidth);
            }

            if(prefixWidth > 0) {
              showString(prefix, &standardFont, indent, baseY + TEMPORARY_INFO_OFFSET, vmNormal, prefixPre, prefixPost);
            }
            complex34MatrixToDisplayString(regist, tmpString);
            w = stringWidth(tmpString, &numericFont, false, true);
            lineWidth = w;
            showString(tmpString, &numericFont, SCREEN_WIDTH - w - 2, baseY, vmNormal, false, true);
          }

          if(temporaryInformation == TI_INACCURATE && regist == REGISTER_X) {
            showString("This result may be inaccurate", &standardFont, 1, Y_POSITION_OF_ERR_LINE, vmNormal, true, true);
          }
        }

        else {
          sprintf(tmpString, "Displaying %s: to be coded!", getRegisterDataTypeName(regist, true, false));
          showString(tmpString, &standardFont, SCREEN_WIDTH - stringWidth(tmpString, &standardFont, false, true), baseY + 6, vmNormal, false, true);
        }

        if(temporaryInformation == TI_VIEW_REGISTER && origRegist == REGISTER_X) {
          regist = REGISTER_X;
        }
      }

      if(regist == REGISTER_T) {
        lineTWidth = lineWidth;
      }
    }

    if(getRegisterDataType(REGISTER_X) == dtReal34Matrix || getRegisterDataType(REGISTER_X) == dtComplex34Matrix || calcMode == CM_MIM || distModeActive || BASEMODEACTIVE || xxfnActive) {
      displayStack = origDisplayStack;
    }
  }

  void refreshRegisterLine(calcRegister_t regist) {
    _refreshRegisterLine(regist, !RESTORE_T);
  }

  static void refreshRegisterLineRestoreT(void) {
    _refreshRegisterLine(REGISTER_T, RESTORE_T);
  }

  static void _showAngularModeGlyph(angularMode_t angularMode, const font_t *font, uint32_t x, uint32_t y) {
    #if defined(OPTION_DRG_CFG)
      showString(angularMode == amDMS ? nimDmsMark() : angularUnitGlyph(angularMode), font, x, y, vmNormal, true, true);  // a D.MS entry shows the mark the next digit takes
    #else // !OPTION_DRG_CFG
      showString(angularUnitGlyph(angularMode), font, x, y, vmNormal, true, true);
    #endif // OPTION_DRG_CFG
  }


  void displayNim(const char *nim, const char *lastBase, int16_t wLastBaseNumeric, int16_t wLastBaseStandard) {
    int16_t w;
    bool_t showLastBase = lastIntegerBase != 0 || (aimBuffer[0] != 0 && aimBuffer[strlen(aimBuffer)-1] == '/' && !inNimUnitPart());  // a quotient typed into a unit part is not a fraction
    angularMode_t xangularMode = (getRegisterDataType(REGISTER_X) == dtReal34) ? getRegisterAngularMode(REGISTER_X) : amNone;
    #if defined(OPTION_DRG_CFG)
      if(nimPolarAngularMode != amNone && nimComplexPart()) {
        xangularMode = nimPolarAngularMode;  // a polar entry shows the unit DRG chose for its angle
      }
      if(xangularMode < amNone) {  // the unit after the cursor takes room on the line as well
        const char *unit = (xangularMode == amDMS ? nimDmsMark() : angularUnitGlyph(xangularMode));
        wLastBaseNumeric  += stringWidth(unit, &numericFont,  true, true);
        wLastBaseStandard += stringWidth(unit, &standardFont, true, true);
      }
    #else // !OPTION_DRG_CFG
      if(showLastBase) {
        xangularMode = amNone;  // the base or the denominator takes the place of the unit
      }
    #endif // OPTION_DRG_CFG
    if(stringWidth(nim, &numericFont, true, true) + wLastBaseNumeric <= SCREEN_WIDTH - 16) { // 16 is the numeric font cursor width
      xCursor = showString(nim, &numericFont, 0, Y_POSITION_OF_NIM_LINE - checkHPoffset, vmNormal, true, true);
      yCursor = Y_POSITION_OF_NIM_LINE;
      cursorFont = &numericFont;

      uint32_t xUnit = xCursor + 16;
      if(showLastBase) {
        xUnit = showString(lastBase, &numericFont, xCursor + 16, Y_POSITION_OF_NIM_LINE - checkHPoffset, vmNormal, true, true);
      }
      if(xangularMode < amNone) {
        _showAngularModeGlyph(xangularMode, &numericFont, xUnit, Y_POSITION_OF_NIM_LINE - checkHPoffset);
      }
    }
    else if(stringWidth(nim, &standardFont, true, true) + wLastBaseStandard <= SCREEN_WIDTH - 8) { // 8 is the standard font cursor width
      xCursor = showString(nim, &standardFont, 0, Y_POSITION_OF_NIM_LINE + 6, vmNormal, true, true);
      yCursor = Y_POSITION_OF_NIM_LINE + 6;
      cursorFont = &standardFont;

      uint32_t xUnit = xCursor + 8;
      if(showLastBase) {
        xUnit = showString(lastBase, &standardFont, xCursor + 8, Y_POSITION_OF_NIM_LINE + 6, vmNormal, true, true);
      }
      if(xangularMode < amNone) {
        _showAngularModeGlyph(xangularMode, &standardFont, xUnit, Y_POSITION_OF_NIM_LINE + 6);
      }
    }
    else {
      char *nimw;
      w = stringByteLength(nim) + 1;
      xcopy(tmpString,        nim, w);
      xcopy(tmpString + 1500, nim, w);
      nimw = stringAfterPixels(tmpString, &standardFont, SCREEN_WIDTH - 1, true, true);
      w = nimw - tmpString;
      *nimw = 0;

      if(stringWidth(tmpString + 1500 + w, &standardFont, true, true) + wLastBaseStandard > SCREEN_WIDTH - 8) { // 8 is the standard font cursor width
        addItemToNimBuffer(ITM_BACKSPACE);
      }
      else {
        showString(tmpString, &standardFont, 0, Y_POSITION_OF_NIM_LINE - 3, vmNormal, true, true);

        xCursor = showString(tmpString + 1500 + w, &standardFont, 0, Y_POSITION_OF_NIM_LINE + 18, vmNormal, true, true);
        yCursor = Y_POSITION_OF_NIM_LINE + 18;
        cursorFont = &standardFont;

        uint32_t xUnit = xCursor + 8;
        if(showLastBase) {
          xUnit = showString(lastBase, &standardFont, xCursor + 8, Y_POSITION_OF_NIM_LINE + 18, vmNormal, true, true);
        }
        if(xangularMode < amNone) {
          _showAngularModeGlyph(xangularMode, &standardFont, xUnit, Y_POSITION_OF_NIM_LINE + 18);
        }
      }
    }
  }


  void clearTamBuffer(void) {
    if(temporaryInformation == TI_SHOWNOTHING) {
      return; //to allow a matrix being dispayed without clearing the tam line through it
    }

    if(shiftF || shiftG) {
      //lcd_fill_rect(18, Y_POSITION_OF_TAM_LINE, 120, 32, LCD_SET_VALUE);
      lcd_fill_rect(funcNameOffset_x, Y_POSITION_OF_TAM_LINE, SCREEN_WIDTH - funcNameOffset_x, 32, LCD_SET_VALUE); //JM Clear the whole t-register instead of only 120+18 oixels
    }
    else {
      //lcd_fill_rect(0, Y_POSITION_OF_TAM_LINE, 138, 32, LCD_SET_VALUE);
      lcd_fill_rect(0, Y_POSITION_OF_TAM_LINE, SCREEN_WIDTH, 32, LCD_SET_VALUE); //JM Clear the whole t-register instead of 138
    }
  }

  //conditions where an extra space in T register display is not possible, to prevent for the f/g indicator to clash, we reduce the size of the f/g indicator
  static bool_t smallShifts(void) {
    return (shiftOnTline && !SHOWMODE && calcMode == CM_NORMAL
                                       &&  ( ((!BASEMODEACTIVE || displayStackSHOIDISP == 0) &&  getRegisterDataType(REGISTER_T) == dtShortInteger && getRegisterShortIntegerBase(REGISTER_T) < 4)       ||
                                              ((dispBase > 0)                               && (getRegisterDataType(REGISTER_X) == dtShortInteger || getRegisterDataType(REGISTER_X) == dtLongInteger))
                                           ) );
  }
  #define useSmallShifts (smallShifts())
  #define displayF (useSmallShifts ? STD_f : STD_MODE_F)
  #define displayG (useSmallShifts ? STD_g : STD_MODE_G)

  void clearShiftState(void) {
    uint32_t fcol, frow, gcol, grow;
    if(!shiftGlyphOnScreen) {                                                                                //no shift was drawn, no clear is needed
      return;
    }
    shiftGlyphOnScreen = false;
    getGlyphBounds(displayF, 0, &standardFont, &fcol, &frow);
    getGlyphBounds(displayG, 0, &standardFont, &gcol, &grow);
    lcd_fill_rect(X_SHIFT, Y_SHIFT, (fcol > gcol ? fcol : gcol), (frow > grow ? frow : grow), LCD_SET_VALUE);//clear shift glyph area
    if(calcMode == CM_MIM && matrixIndex != INVALID_VARIABLE && shiftOnTline ) {                                  //in Mx editor, top left border is also cleared
      showMatrixEditor();
    }
  }

  static void showShiftGlyph(const char *glyph) {
        if(functionNameOnScreen) {                               // a function name is displayed: it is what the glyph was taken off for
          return;
        }
        shiftGlyphOnScreen = true;
        showGlyph(glyph, &standardFont, X_SHIFT, Y_SHIFT, vmNormal, true, true, false); // f is pixel 4+8+3 wide, g 4+10+1
  }

  void showShiftStateF(void) {
        showShiftGlyph(displayF);
  }

  void showShiftStateG(void) {
        showShiftGlyph(displayG);
  }


  void displayShiftAndTamBuffer(void) {
    if(calcMode == CM_ASSIGN) {
      updateAssignTamBuffer();
    }

    if(calcMode != CM_ASSIGN || itemToBeAssigned == 0 || tam.alpha) {
      if(shiftF) {
        showShiftStateF();
      }
      else if(shiftG) {
        showShiftStateG();
      }
    }

    if(tam.mode || calcMode == CM_ASSIGN) {
      if(calcMode == CM_PEM) { // Variable line to display TAM informations
        lcd_fill_rect(45+20, tamOverPemYPos, 168, 20, LCD_SET_VALUE);
        showString(tamBuffer, &standardFont, 75+20, tamOverPemYPos, vmNormal,  false, false);
      }
      else { // Fixed line to display TAM informations, and ASSIGN preview information
        clearTamBuffer();
        showString(tamBuffer, &standardFont, funcNameOffset_x, Y_POSITION_OF_TAM_LINE + 6, vmNormal, true, true);
      }
    }
  }



  void closeShowMenu(void) {
    if(currentMenu() == -MNU_SHOW) {
      popSoftmenu();
    }
    showRegis = 9999;
    calcMode = CM_NORMAL;
    screenUpdatingMode = SCRUPD_AUTO;
    temporaryInformation = TI_NO_INFO;
    refreshScreen(137);
  }


  void reallyClearStatusBar(uint8_t info) {
    lcd_fill_rect(0, 0, (GRAPHMODE ? SCREEN_WIDTH / 3 : SCREEN_WIDTH), Y_POSITION_OF_REGISTER_T_LINE, LCD_SET_VALUE);
    force_SBrefresh(force);
    forceSBupdate();
    refreshStatusBar();
  }


  static void _selectiveClearScreen(void) {
    if(screenUpdatingMode == SCRUPD_AUTO) {
      #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
        printf("   >>> _selectiveClearScreen: lcd_fill_rect clear all\n");
      #endif // PC_BUILD && MONITOR_CLRSCR
      clearScreen(6);
      refreshStatusBar();
      refreshNIMdone = false;
    }
    else {
      if(!(screenUpdatingMode & (SCRUPD_MANUAL_STATUSBAR | SCRUPD_SKIP_STATUSBAR_ONE_TIME))) {
        #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
          printf("   >>> _selectiveClearScreen: SCRUPD_MANUAL_STATUSBAR\n");
        #endif // PC_BUILD &&MONITOR_CLRSCR
        clearScreenStatusBar(7);
      }
      else if(!(screenUpdatingMode & SCRUPD_MANUAL_STATUSBAR)) {
        refreshStatusBar();
      }


      //now clear stack area, first the left graph info area, then the actual area covered by the graph if not in graph mode
      if(!(screenUpdatingMode & (SCRUPD_MANUAL_STACK | SCRUPD_SKIP_STACK_ONE_TIME))) {
        #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
          printf("   >>> _selectiveClearScreen: lcd_fill_rect SCRUPD_MANUAL_STACK | SCRUPD_SKIP_STACK_ONE_TIME\n");
        #endif // PC_BUILD && MONITOR_CLRSCR
        lcd_fill_rect(  LeftGraphInfoX,    topLeftGraphInfoY,          widthGraphInfoBox,    heightGraphInfoBox,   LCD_SET_VALUE);
        refreshNIMdone = false;
        if(!GRAPHMODE) {                                                                                                                   // in GRAPHMODE, protect the square graph area
          lcd_fill_rect(widthGraphInfoBox, topLeftGraphInfoY,          widthGraphInclBorder, heightGraphInfoBox,   LCD_SET_VALUE);
        }
      }


      //now clear menu area, first the left graph info area, then the actual area covered by the graph if not in graph mode
      if(!(screenUpdatingMode & (SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME))) {
        #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
          printf("   >>> _selectiveClearScreen: lcd_fill_rect SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME\n");
        #endif // PC_BUILD && MONITOR_CLRSCR
        lcd_fill_rect(  LeftGraphInfoX,    topLeftMenuInclBorderY,     widthGraphInfoBox,    menuHeightInclBorder, LCD_SET_VALUE);
        if((!GRAPHMODE || menu(0) == -MNU_PLOT_FUNC) && temporaryInformation != TI_WHO) {                                                                                  // not in GRAPHMODE, clear the little triangle area indicating more menus
          lcd_fill_rect(LeftGraphInfoX,    topLeftMenuInclBorderY - 3, 20,                   6,                    LCD_SET_VALUE);
        }
        if(!GRAPHMODE && temporaryInformation != TI_WHO) {                                                                                                               // in GRAPHMODE, protect the square graph area
          lcd_fill_rect(widthGraphInfoBox, topLeftMenuInclBorderY,     widthGraphInclBorder, menuHeightInclBorder, LCD_SET_VALUE);
        }
      }
    }
  }


//  void clearScreenOld(bool_t clearStatusBar, bool_t clearRegisterLines, bool_t clearSoftkeys) {      //JMOLD
//    if(clearStatusBar) {
//      lcd_fill_rect(0, 0, SCREEN_WIDTH, 20, 0);
//    }
//    if(clearRegisterLines) {
//      lcd_fill_rect(0, 20, SCREEN_WIDTH, 151, 0);
//    }
//    if(clearSoftkeys) {
//      clear_ul(); //JMUL
//      lcd_fill_rect(0, 171, SCREEN_WIDTH, 69, 0);
//      lcd_fill_rect(0, 171-5, 20, 5, 0);
//    }
//  }                                                       //JM ^^


    void clearScreenOld(bool_t clearStatusBar, bool_t clearRegisterLines, bool_t clearSoftkeys) {  //clrStatusBar, clrRegisterLines, clrSoftkeys
                                        #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
                                          printf("       clearScreenOld calcMode=%u clearStatusBar=%u, clearRegisterLines=%u, clearSoftkeys=%u\n", calcMode, clearStatusBar, clearRegisterLines, clearSoftkeys);
                                        #endif // PC_BUILD &&MONITOR_CLRSCR
                                        #if defined(ANALYSE_REFRESH)
                                          print_caller(NULL);
                                        #endif //ANALYSE_REFRESH
      uint8_t origScreenUpdatingMode = screenUpdatingMode;
      screenUpdatingMode = SCRUPD_AUTO;
      if(clearStatusBar) {
        screenUpdatingMode &= ~SCRUPD_MANUAL_STATUSBAR;
        screenUpdatingMode |=  SCRUPD_MANUAL_STACK;
        screenUpdatingMode |=  SCRUPD_MANUAL_MENU;
        _selectiveClearScreen();
      }
      if(clearRegisterLines) {
        screenUpdatingMode |=  SCRUPD_MANUAL_STATUSBAR;
        screenUpdatingMode &= ~SCRUPD_MANUAL_STACK;
        screenUpdatingMode |=  SCRUPD_MANUAL_MENU;
        _selectiveClearScreen();
      }
      if(clearSoftkeys) {
        screenUpdatingMode |=  SCRUPD_MANUAL_STATUSBAR;
        screenUpdatingMode |=  SCRUPD_MANUAL_STACK;
        screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
        _selectiveClearScreen();
      }
      screenUpdatingMode = origScreenUpdatingMode;
    }



    void clearScreenGraphs(uint8_t source, bool_t clearTextArea, bool_t clearGraphArea) {
      #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
        printf("       clearScreenGraphs(%u) clearTextArea=%u, clearGraphArea=%u \n", source, clearTextArea, clearGraphArea);
      #endif // PC_BUILD &&MONITOR_CLRSCR
      uint8_t origCalcMode = calcMode;
      if(clearTextArea) {
        calcMode = CM_GRAPH; //in GRAPHMODE, protect the square graph area
      }
      if(clearGraphArea) {
        reDraw = true;
        calcMode = CM_NORMAL;
      }
      clearScreenOld(clrStatusBar, clrRegisterLines, clrSoftkeys);
      screenUpdatingMode |= SCRUPD_MANUAL_MENU;
      screenUpdatingMode |= SCRUPD_MANUAL_STACK;
      screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR;
      calcMode = origCalcMode;
    }


  static void _refreshPemScreen(void) {
      #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
        printf(">>> BEGIN _refreshPemScreen calcMode=%d previousCalcMode=%d screenUpdatingMode=%d skippedStackLines=%u\n", calcMode, previousCalcMode, screenUpdatingMode, skippedStackLines);    //JMYY
      #endif // PC_BUILD &&MONITOR_CLRSCR
      skippedStackLines = false;                                    // See timer.c skippedStackLines
      keyBuffer_pop();                                            // This causes key updates while the longer time processing register updates happen
      if(!runningOnSimOrUSB &&                             // Automatically, when on battery (hence low processor), change to skip long processing register printing, recovering the fragmented screen here: See timer.c fnTimerEndOfActivity()
         !emptyKeyBuffer() &&
         key_empty() == 1
        ) {
        skippedStackLines = true;
        return;
      }

      if(functionNameOnScreen) {     // nothing under the name changes while it is up, and the listing redraw would mark those rows and push the name off the screen
        return;
      }

      #if defined(DMCP_BUILD)
        if(!runningOnSimOrUSB) {
          // partial clearscreen, no menu update, no statusbar update on battery
          if(doRefreshSoftMenu || !(screenUpdatingMode & (SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME))) {  // battery powered
            clearScreenOld(!clrStatusBar, !clrRegisterLines, clrSoftkeys);                // battery powered
            showSoftmenuCurrentPart();                                                    // battery powered
          }                                                                               // battery powered

          clearScreenOld(!clrStatusBar, clrRegisterLines, !clrSoftkeys);                  // battery powered
          fnPem(NOPARAM);                                                                 // battery powered
          displayShiftAndTamBuffer();                                                     // battery powered

          if(!(screenUpdatingMode & SCRUPD_MANUAL_STATUSBAR)) {                           // battery powered
            clearScreenOld(clrStatusBar, !clrRegisterLines, !clrSoftkeys);                // battery powered
            refreshStatusBar();                                                           // battery powered
          }                                                                               // battery powered
        }
        else {
          clearScreen(7);                                                                 // USB powered
          showSoftmenuCurrentPart();                                                      // USB powered
          fnPem(NOPARAM);                                                                 // USB powered
          displayShiftAndTamBuffer();                                                     // USB powered
          refreshStatusBar();                                                             // USB powered
        }
      #elif defined(PC_BUILD)
          #define TEST_BATTERY_POWERED_SIMULATION
          #if defined(TEST_USB_POWERED_SIMULATION)
            clearScreen(8);                                                               // this tests the USB powered option on sim
            showSoftmenuCurrentPart();                                                    // this tests the USB powered option on sim
            fnPem(NOPARAM);                                                               // this tests the USB powered option on sim
            displayShiftAndTamBuffer();                                                   // this tests the USB powered option on sim
            refreshStatusBar();                                                           // this tests the USB powered option on sim

          #elif defined(TEST_BATTERY_POWERED_SIMULATION)
            if(doRefreshSoftMenu || !(screenUpdatingMode & (SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME))) {  // this tests the battery powered option on sim
              clearScreenOld(!clrStatusBar, !clrRegisterLines, clrSoftkeys);              // this tests the battery powered option on sim
              showSoftmenuCurrentPart();                                                  // this tests the battery powered option on sim
            }                                                                             // this tests the battery powered option on sim
            clearScreenOld(!clrStatusBar, clrRegisterLines, !clrSoftkeys);                // this tests the battery powered option on sim
            fnPem(NOPARAM);                                                               // this tests the battery powered option on sim
            displayShiftAndTamBuffer();                                                   // this tests the battery powered option on sim
            if(!(screenUpdatingMode & SCRUPD_MANUAL_STATUSBAR)) {                         // this tests the battery powered option on sim
              clearScreenOld(clrStatusBar, !clrRegisterLines, !clrSoftkeys);              // this tests the battery powered option on sim
              refreshStatusBar();                                                         // this tests the battery powered option on sim
            }                                                                             // this tests the battery powered option on sim
          #endif //TEST_BATTERY_POWERED_SIMULATION

      #endif//!DMCP_BUILD PC_BUILD

      if(temporaryInformation == TI_ARE_YOU_SURE) {
        uint16_t id = getConfirmationTiId();
        showString(confirmationTI[id].string, &standardFont, 1, Y_POSITION_OF_MENU_TOP + 6, vmNormal, true, true);
      }
      else if(temporaryInformation == TI_DEL_ALL_PRGMS) {
        sprintf(tmpString, "%s", errorMessageOf(TI_All_user_prgms_deleted));
        int32_t w = stringWidth(tmpString, &standardFont, true, true);
        showString(tmpString, &standardFont, SCREEN_WIDTH - w, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
      }
    doRefreshSoftMenu = false;

    force_refresh(force);
  }


  static void _refreshNormalScreen(void) {
                              #if defined(PC_BUILD) && defined(ANALYSE_REFRESH)
                                printf(">>> BEGIN _refreshNormalScreen calcMode=%d previousCalcMode=%d screenUpdatingMode=%d\n", calcMode, previousCalcMode, screenUpdatingMode);    //JMYY
                                print_caller(NULL);
                              #endif // PC_BUILD && ANALYSE_REFRESH
        graphToRemainOnScreen = false;
        if(calcMode != CM_NIM) {
          refreshNIMdone = false;
        }

        if(calcMode == CM_NORMAL && screenUpdatingMode != SCRUPD_AUTO && temporaryInformation == TI_SHOWNOTHING) {
          goto RETURN_NORMAL;
        }

        if(BASEMODEREGISTERX) {
          screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
          screenUpdatingMode &= ~(SCRUPD_MANUAL_STACK | SCRUPD_SKIP_STACK_ONE_TIME);
          if(calcMode == CM_NIM) {
            refreshNIMdone = false;
          }
        }

        if(xxfnOnScreen && !xxfnActive) {
          xxfnOnScreen = false;
          refreshRegisterLine(REGISTER_T);                                             // the XFN rows and their line are drawn over the T line, and leaving the menu redraws nothing there
        }

        if(BASEMODEACTIVE) {
          showFracMode();
//          screenUpdatingMode &= ~SCRUPD_MANUAL_STATUSBAR;
        }
        if(calcMode == CM_CONFIRMATION) {
          screenUpdatingMode = SCRUPD_AUTO;
          screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
        }
        else if(calcMode == CM_MIM) {
          screenUpdatingMode = (aimBuffer[0] == 0) ? SCRUPD_AUTO : (SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_SHIFT_STATUS);
          screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
        }
        else if(calcMode == CM_TIMER) {
          screenUpdatingMode = SCRUPD_AUTO; //SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_SHIFT_STATUS;
        }
        else if(calcMode == CM_EIM) {
          screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
          screenUpdatingMode |= SCRUPD_MANUAL_STACK;
        }
        else if(SHOWMODE) {
          screenUpdatingMode &= ~(SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_MENU);
        }
        else if(calcMode == CM_PEM) {
          screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR;
        }
        //else if(temporaryInformation == TI_SHOWNOTHING) {
        //  screenUpdatingMode |= (SCRUPD_MANUAL_MENU | SCRUPD_MANUAL_STACK);
        //}
        else if((calcMode == CM_NORMAL) && ((getRegisterDataType(REGISTER_X) == dtReal34Matrix) || getRegisterDataType(REGISTER_X) == dtComplex34Matrix) ) {
          screenUpdatingMode &= ~(SCRUPD_MANUAL_STACK | SCRUPD_SKIP_STACK_ONE_TIME);
        }

        _selectiveClearScreen();
        //printf("##> AAAA screenUpdatingMode  MANUAL STACK=%u SKIP MENU ONCE=%u \n",screenUpdatingMode & SCRUPD_MANUAL_STACK, screenUpdatingMode & SCRUPD_SKIP_STACK_ONE_TIME);

        // The ordering of the 4 lines below is important for SHOW (temporaryInformation == TI_SHOW_REGISTER)
        if((calcMode != CM_NIM || (skippedStackLines && calcMode == CM_NIM)) && !(screenUpdatingMode & (SCRUPD_MANUAL_STACK | SCRUPD_SKIP_STACK_ONE_TIME))) {
          if(calcMode != CM_AIM) {
            if(calcMode != CM_TIMER && !tam.alpha && temporaryInformation != TI_VIEW_REGISTER) {
              refreshRegisterLine(REGISTER_T);
            }
            //printf("##> BBBB 4lines Normal Mode\n");
            refreshRegisterLine(REGISTER_Z);
            refreshRegisterLine(REGISTER_Y);
            refreshRegisterLine(REGISTER_X);
            if(temporaryInformation == TI_VIEW_REGISTER) {
              clearRegisterLine(REGISTER_T, true, true);
              refreshRegisterLine(REGISTER_T);
            }
            if(SHOWMODE) {
              screenUpdatingMode |= SCRUPD_MANUAL_MENU; //done with clearing and printing over the menu area, now protecting the menu area
            }
          }
          else {
            //printf("##> CCCC 4lines ALPHA Mode\n");
            if(yMultiLineEdOffset == 3) {
              refreshRegisterLine(REGISTER_T);
              refreshRegisterLine(REGISTER_Z);
              refreshRegisterLine(REGISTER_Y);
            }
            refreshRegisterLine(REGISTER_X);
          }

        }
        else if(calcMode == CM_NIM) {
          #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
            printf(">>>>      _refreshNormalScreen NIM_LINE: calcMode=%u  programRunStop=%d lastErrorCode=%u screenUpdatingMode=%u\n", calcMode, programRunStop, lastErrorCode, screenUpdatingMode);
          #endif // PC_BUILD &&MONITOR_CLRSCR
          if(!refreshNIMdone) {
            #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
              printf(">>>>      _refreshNormalScreen NIM: FULL\n");
            #endif // PC_BUILD &&MONITOR_CLRSCR
            refreshRegisterLine(REGISTER_T);
            refreshRegisterLine(REGISTER_Z);
            refreshRegisterLine(REGISTER_Y);
            refreshNIMdone = true;
          }

          refreshRegisterLine(NIM_REGISTER_LINE);
        }
        //printf("##><\n");


        if(calcMode == CM_ASN_BROWSER) {
          cursorEnabled = false;                                             // the stale alpha cursor box overlaps the viewer keys, and the hideCursor in calcModeNormal clears it over the drawn grid
          fnAsnViewer(NOPARAM);
          calcModeNormal();
          calcMode = CM_ASN_BROWSER;
        }

        if(calcMode == CM_MIM) {
          showMatrixEditor();
        }
        if(calcMode == CM_TIMER) {
          fnShowTimerApp();
        }

        if(currentSolverStatus & SOLVER_STATUS_INTERACTIVE) {
          bool_t mvarMenu = false;
          for(int i = 0; i < SOFTMENU_STACK_SIZE; i++) {
            if(menu(i) == -MNU_MVAR) {
              mvarMenu = true;
              break;
            }
          }
          if(!mvarMenu) {
            if(currentSolverStatus & SOLVER_STATUS_USES_FORMULA) {
              if((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_INTEGRATE) {
                showSoftmenu(-MNU_Sf);
              }
              else {
                showSoftmenu(-MNU_Solver);
              }
            }
            else {
              currentMvarLabel = INVALID_VARIABLE;
              showSoftmenu(-MNU_MVAR);
            }
          }
        }
        if(calcMode == CM_EIM) {
          bool_t mvarMenu = false;
          for(int i = 0; i < SOFTMENU_STACK_SIZE; i++) {
            if(menu(i) == -MNU_EQ_EDIT) {
              mvarMenu = true;
              break;
            }
          }
          if(!mvarMenu) {
            showSoftmenu(-MNU_EQ_EDIT);
          }
        }

        if(!(screenUpdatingMode & SCRUPD_MANUAL_SHIFT_STATUS)) {
          if(screenUpdatingMode & (SCRUPD_MANUAL_STACK | SCRUPD_SKIP_STACK_ONE_TIME)) {
            clearShiftState();
          }
          displayShiftAndTamBuffer();
        }
        if(!(screenUpdatingMode & (SCRUPD_MANUAL_MENU | SCRUPD_SKIP_MENU_ONE_TIME))) {
          showSoftmenuCurrentPart();
        }
        else {
          showMenuTopLine();               //the stack clear and the X line take the top rows of the menu, so draw them again when the menu itself is not drawn
        }
        if(programRunStop == PGM_STOPPED || programRunStop == PGM_WAITING) {
          hourGlassIconEnabled = false;
        }

        //if(!(screenUpdatingMode & SCRUPD_MANUAL_STATUSBAR)) {
        //  refreshStatusBar();
        //}
        refreshStatusBar();

        lcd_refresh_dma();               //the whole repaint reaches the display, not only the menu: a screen drawn with the menu suppressed never left the buffer


//2023-07-26 this is new and to be tested for stability
        RETURN_NORMAL:
        screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR | SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_MENU;

        #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
          printf(">>> END of _refreshNormalScreen calcMode=%d previousCalcMode=%d screenUpdatingMode=%d\n", calcMode, previousCalcMode, screenUpdatingMode);    //JMYY
        #endif // PC_BUILD &&MONITOR_CLRSCR
  }

  #if defined(PC_BUILD)
    char* get_binary_bits(uint64_t n, int bits) {
      static char buffer[80]; // 64 bits + 15 spaces + null terminator
      if(bits <= 0 || bits > 64) {
          return NULL;
      }
      int pos = 0;
      for(int i = bits - 1; i >= 0; i--) {
          buffer[pos++] = (n & (1ULL << i)) ? '1' : '0';
          if(i % 4 == 0 && i != 0) {
              buffer[pos++] = ' ';
          }
      }
      buffer[pos] = '\0';
      return buffer;
    }
  #endif //PC_BUILD


  int16_t refreshScreenCounter = 0;        //JM

  void refreshScreen(uint16_t source) {
    updateShiftOnTline();             // LOADST, a reset and UNDO put the flags back without going through setSystemFlag
    xxfnActive = XXFNMODEACTIVE;
    screenHoldsDrawnPixels = false;   // this repaint is what destroys anything CLLCD, PIXEL, POINT or AGRAPH drew
                              #if defined(ANALYSE_REFRESH)
                                print_caller(NULL);
                              #endif

                              #if defined(DMCP_BUILD) && defined(CLICK_REFRESHSCR)
                                powerMarkerMsF(3, 10000);
                              #endif // DMCP_BUILD && CLICK_REFRESHSCR

    if(calcMode!=CM_AIM && calcMode!=CM_NIM && calcMode!=CM_PLOT_STAT && calcMode!=CM_GRAPH && calcMode!=CM_LISTXY && last_CM != 240) {  //240 specifically to prefent this
      last_CM = 254;  //JM Force NON-CM_AIM and NON-CM_NIM to refresh to be compatible to 43S
    }
    else {
      if(last_CM == 240) {
        last_CM = calcMode;
      }
    }
                             #if defined(PC_BUILD) && defined(MONITOR_CLRSCR)
                               jm_show_calc_state("refreshScreen");
                             #endif // PC_BUILD

                             #if defined(PC_BUILD) && defined(VERBOSE_MINIMUM)
                               char ttt[500] = "";
                               char sss[500] = "";
                               strcpy(sss, get_binary_bits(screenUpdatingMode, 8));
                               convertUInt64ToShortIntegerRegister(0, screenUpdatingMode, 2, TEMP_REGISTER_1 );
                               shortIntegerToDisplayString(TEMP_REGISTER_1, ttt, false, noBaseOverride, SCREEN_WIDTH);
                               stringToASCII(ttt, sss);
                               strcpy(ttt, "");
                               if(screenUpdatingMode == 0) {
                                strcat(ttt, "AUTO ");
                               }
                               else {
                                 if((screenUpdatingMode & 0x40)) strcat(ttt, "SkpMEN ");
                                 if((screenUpdatingMode & 0x20)) strcat(ttt, "SkpSTK ");

                                 if(!(screenUpdatingMode & 0x08)) strcat(ttt, "SHFT ");
                                 if(!(screenUpdatingMode & 0x04)) strcat(ttt, "MENU ");
                                 if(!(screenUpdatingMode & 0x02)) strcat(ttt, "STK ");
                                 if(!(screenUpdatingMode & 0x01)) strcat(ttt, "STS ");
                               }
                               int16_t m = softmenuStack[0].softmenuId;
                               char uuu[100];
                               stringToASCII(indexOfItems[currentMenu() > 0 ? currentMenu() : -currentMenu()].itemSoftmenuName, uuu);
                               //print_caller("refreshScreen ...");
                               printf("   refrsh(%5u): Cnt=%3d %s CM=%2d scr..upd:%3d=%12s=>%26s TI=%4u CL=%s tam:%5i MENUid=%2d:%4i:%s\n",
                                  source, refreshScreenCounter++,
                                  (last_CM != calcMode) ? "OVR" : "   ",
                                  calcMode,
                                  screenUpdatingMode, sss, ttt,
                                  temporaryInformation,
                                  alphaCase == AC_LOWER ? "LO" : "UP",
                                  tam.mode,
                                  m, currentMenu(), uuu);
                               fflush(stdout);
                             #endif // PC_BUILD


    switch(currentMenu()) {
      case -MNU_PARETO:
      case -MNU_UNIFORM:
      case -MNU_DISUNIFORM:
      case -MNU_GEV:
      case -MNU_BINOM:
      case -MNU_CAUCH:
      case -MNU_WEIBL:
      case -MNU_CHI2:
      case -MNU_T:
      case -MNU_EXPON:
      case -MNU_POISS:
      case -MNU_F:
      case -MNU_GEOM:
      case -MNU_HYPER:
      case -MNU_LOGIS:
      case -MNU_NORML: screenUpdatingMode = SCRUPD_AUTO;
                       screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
                       break;
      default: ;
    }

    switch(calcMode) {
      case CM_FLAG_BROWSER:
        last_CM = calcMode;
        clearScreen(9);
        flagBrowser(NOPARAM);
        refreshStatusBar();
        force_refresh(force);
        break;

      case CM_FONT_BROWSER:
        last_CM = calcMode;
        clearScreen(10);
        fontBrowser(NOPARAM);
        refreshStatusBar();
        force_refresh(force);
        break;

      case CM_REGISTER_BROWSER:
        last_CM = calcMode;
        clearScreen(11);
        registerBrowser(NOPARAM);
        refreshStatusBar();
        force_refresh(force);
        break;

      case CM_PEM:
        screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
        _refreshPemScreen();
        break;


      case CM_CONFIRMATION: {
        if(previousCalcMode == CM_PEM) {
          _refreshPemScreen();
        }
        else {
          _refreshNormalScreen();
        }
        break;
      }

      case CM_ASN_BROWSER:
      case CM_NORMAL:
      case CM_AIM:
      case CM_NIM:
      case CM_MIM:
      case CM_EIM:
      case CM_ASSIGN:
      case CM_ERROR_MESSAGE:
      case CM_TIMER:
//printf("screenUpdatingMode1=%u\n",screenUpdatingMode);
        if((doRefreshSoftMenu && !SHOWMODE) || calcMode == CM_ASSIGN) {
          screenUpdatingMode &= ~SCRUPD_MANUAL_MENU ;
        }


        ////printf("screenUpdatingMode2=%u calcmode=%u last_CM=%u\n",screenUpdatingMode, calcMode, last_CM);
        //if(last_CM != calcMode) {
        //  if(!SHOWMODE) {
        //    screenUpdatingMode &= ~SCRUPD_MANUAL_MENU ;
        //  }
        //  screenUpdatingMode &= ~SCRUPD_MANUAL_STACK ;
        //  //printf("screenUpdatingMode3=%u calcmode=%u last_CM=%u\n",screenUpdatingMode, calcMode, last_CM);
        //}

        else if(calcMode == CM_MIM) {
          screenUpdatingMode = (aimBuffer[0] == 0) ? SCRUPD_AUTO : (SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_SHIFT_STATUS);
          screenUpdatingMode |= SCRUPD_SKIP_STATUSBAR_ONE_TIME;
        }
        else if(calcMode == CM_TIMER) {
          screenUpdatingMode = SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_SHIFT_STATUS;
        }
//printf("screenUpdatingMode4=%u calcmode=%u last_CM=%u\n",screenUpdatingMode, calcMode, last_CM);


        _refreshNormalScreen();
        break;

      case CM_LISTXY:
          doRefreshSoftMenu = false;
          displayShiftAndTamBuffer();
          refreshStatusBar();
          fnStatList();
          hourGlassIconEnabled = false;
          refreshStatusBar();
          force_refresh(force);
        break;

      case CM_GRAPH:
          doRefreshSoftMenu = false;
          graph_plotmem();
          graphToRemainOnScreen = true;   // a graph is now the on-screen content
          displayShiftAndTamBuffer();
          if(!(programRunStop == PGM_RUNNING || programRunStop == PGM_PAUSED)) {
            showSoftmenuCurrentPart();
          }
          else {
            // Programmed graph: paint the current menu too, so a programmed SNAP captures the same view the interactive UI shows (e.g. PLTFCNS after Draw).
            showSoftmenuCurrentPart();
            calcMode = CM_NORMAL;
          }
          hourGlassIconEnabled = true;
          refreshStatusBar();
          hourGlassIconEnabled = false;
          showHideHourGlass();
          refreshStatusBar();
          force_refresh(force);
        break;

      case CM_PLOT_STAT:
          doRefreshSoftMenu = false;
          graphPlotstat(plotSelection);
          displayShiftAndTamBuffer();
          showSoftmenuCurrentPart();
          hourGlassIconEnabled = true;
          refreshStatusBar();
          graphDrawLRline(plotSelection);
          if(lastErrorCode != ERROR_NONE) {
            if(currentMenu() == -MNU_HPLOT || currentMenu() == -MNU_PLOT_ASSESS || currentMenu() == -MNU_HPLOT || currentMenu() == -MNU_PLOT_SCATR) {
              popSoftmenu();
              calcMode = CM_NORMAL;
              refreshScreen(84);
            }
          }
          hourGlassIconEnabled = false;
          showHideHourGlass();
          refreshStatusBar();
          force_refresh(force);
        break;

      default: ;
    }

    doRefreshSoftMenu = false;

    #if defined(REFRESH_ON_SCREEN_MONITOR)
      char aaa[111];
      sprintf(aaa, "Refresh #%d", source);
      print_linestr(aaa, false);
    #endif //REFRESH_ON_SCREEN_MONITOR

  }


#if defined(PC_BUILD)
  static int32_t snapRowFirst = 0;                    // the band fnScreenDump() writes, in screen rows, the whole screen unless SNAPMENU or SNAPX sets the pair,
  static int32_t snapRowLast  = SCREEN_HEIGHT - 1;    // and consumes it there, as it consumes _ioFileNameOverride, so the capture after a banded one is the whole screen
#endif // PC_BUILD


// SNAP details compiled during the rationalization of TI, and DAT prints on SNAP
// ACCESS FROM:   Ctrl+S, SNAP key, SNAP softkey, R47 longpress EXIT, DSL snap, PRLCD with PRTACT clear.
// WRITERS:       fnScreenDump on PC, standardScreenDump on DMCP. The GTK mockup calls fnScreenDump too.
// f+DISP:        key 44 (c47.c) and the PSE key loop (input.c) call standardScreenDump direct: no refresh, live screen.
// TI:            survives a capture. SNAP is excluded in runProgram, processKeyAction and showFunctionName.
// CLOCK:         date and time paint on a minute change only, and never while a program runs.
// ERASE:         a graph draw or a program screen clear wipes the field, and the throttle then skips the repaint.
// REPAINT:       paintDateTimeForCapture() forces one paint, in both writers, so f-DISP gets it too.
// PIXEL etc.:    screenHoldsDrawnPixels keeps a CLLCD, PIXEL, POINT or AGRAPH screen blank. snapSkipRefresh keeps the raw screen.
// testSuite:     TESTSUITE_BUILD freezes the clock across fnSNAP (testClockFrozen) so stored capture hashes hold.
void fnSNAP(uint16_t unusedButMandatoryParameter) {
  const bool_t showPage = (currentMenu() == -MNU_SHOW && temporaryInformation != TI_WHO && !screenHoldsDrawnPixels);  //the WHO screen uses the SHOW menu as well

  if(!SNAP_PROPER_OK) {
    return;
  }
  #if defined(PC_BUILD)
    printf("fnSNAP!\n");
  #endif // PC_BUILD
  #if defined(PC_BUILD)
    if(!snapKeepShift) {
      resetShiftState();              //JM To avoid f or g top left of the screen, clear to make sure
    }
  #else // !PC_BUILD
    resetShiftState();                  //JM To avoid f or g top left of the screen, clear to make sure
  #endif // PC_BUILD
  #if defined(TESTSUITE_BUILD)
    testClockFrozen = true;           // the capture carries the date and time, so the test build reads a fixed clock and the stored hashes stay put
  #endif // TESTSUITE_BUILD
  if(!snapSkipRefresh && !screenHoldsDrawnPixels) {   //--snapskiprefresh, or a screen a program drew, keeps the raw graphic screen
    if(showPage) {                                    //a SHOW page: repaint the page on screen so the capture keeps its top line, as f+DISP does; the longpress preview clears the SHOW TI, so test the menu, not SHOWMODE
      recallShowStatus();
      fnC47Show(ITM_NOP);
    }
    else {
      if(temporaryInformation != TI_SHOWNOTHING) {    //not a SHOW page: keep the original capture refresh, with SCRUPD_AUTO for the normal screen
        screenUpdatingMode = SCRUPD_AUTO;
      }
      refreshScreen(80);
    }
  }

  #if defined(PC_BUILD)  //added the xcopy commands needed for hardware, to better duplicate the hardware standardScreenDump
    xcopy(tmpString, errorMessage, ERROR_MESSAGE_LENGTH + AIM_BUFFER_LENGTH + NIM_BUFFER_LENGTH + TAM_BUFFER_LENGTH);       //backup portion of the "message buffer" area in DMCP used by ERROR..AIM..NIM buffers, to the tmpstring area in DMCP. DMCP uses this area during create_screenshot.
    fnScreenDump(0);
    xcopy(errorMessage, tmpString, ERROR_MESSAGE_LENGTH + AIM_BUFFER_LENGTH + NIM_BUFFER_LENGTH + TAM_BUFFER_LENGTH);        //   This total area must be less than the tmpString storage area, which it is.
  #elif defined(DMCP_BUILD)
    standardScreenDump();
  #endif // DMCP_BUILD

  char ss[TAM_BUFFER_LENGTH];
  xcopy(ss, tamBuffer, TAM_BUFFER_LENGTH);      //Backup the TamBuffer, in case we are in a TAM screen when doing screenshot
  if(calcMode == CM_AIM) {
    fnP_Alpha(NOPARAM);     //print alpha
  }
  else {
    fnP_All_Regs(PRN_STK); //print stack
  }
  xcopy(tamBuffer, ss, TAM_BUFFER_LENGTH);      //Backup the TamBuffer, in case we are in a TAM screen when doing screenshot
  if(showPage) {                                    //fnP_All_Regs above formats the registers through the SHOW display buffer; repaint the page so the screen the release refresh leaves is the clean SHOW page, not the register print's TSV text
    recallShowStatus();
    fnC47Show(ITM_NOP);
  }
  #if defined(TESTSUITE_BUILD)
    testClockFrozen = false;
  #endif // TESTSUITE_BUILD
}


#if defined(PC_BUILD)
  // SNAPMENU writes the softkey menu band alone, rows 171 to 239, the band fnMenuDump() writes for --dumpMenus1. Everything else is SNAP, the file names included.
  void fnSNAPMENU(uint16_t unusedButMandatoryParameter) {
    if(SNAP_MENUS_OK) {
      snapRowFirst = Y_POSITION_OF_MENU_TOP;
      snapRowLast  = SCREEN_HEIGHT - 1;
      fnSNAP(unusedButMandatoryParameter);
      printf("Menu snapped.\n");
    } else {
      printf("Menu not snapped. Snap not active in this mode.\n");
    }
  }


  // SNAPX writes the band above the menu, the register X line in the big bold numericFont, rows 132 to 170. Everything else is SNAP, the file names and the TSV included.
  void fnSNAPX(uint16_t new) {
    if(SNAP_REGISTERS_OK) {
      bool_t boldWasSet = getSystemFlag(FLAG_BOLD);                                 // X line is the bold numericFont band, so force BOLD for the capture and put the flag back after
      if(new) {
        setSystemFlag(FLAG_BOLD);
        snapRowFirst = Y_POSITION_OF_REGISTER_X_LINE - (getRegisterDataType(REGISTER_X) == dtString ? 0 : 0+3);
        snapRowLast  = Y_POSITION_OF_MENU_TOP        - (getRegisterDataType(REGISTER_X) == dtString ? 1 : 1+3);
      } else {
        snapRowFirst = Y_POSITION_OF_REGISTER_X_LINE;
        snapRowLast  = Y_POSITION_OF_MENU_TOP - 1;
      }
      fnSNAP(new);
      printf("X snapped.\n");
      if(!boldWasSet) {
        clearSystemFlag(FLAG_BOLD);
        screenUpdatingMode = SCRUPD_AUTO;                                          // force a full repaint, else refreshScreen keeps the skip-stack mode fnSNAP left and the X line stays bold on screen
        refreshScreen(164);
      }
    } else {
      printf("X not snapped. Snap not active in this mode.\n");
    }
  }

  void fnSNAPXBold(uint16_t unusedButMandatoryParameter) {
    fnSNAPX(1); // 1 iis new bold
  }
  void fnSNAPXNonBold(uint16_t unusedButMandatoryParameter) {
    fnSNAPX(0); // 0 iis old non-bold
  }

#endif // PC_BUILD


void fnScreenDump(uint16_t unusedButMandatoryParameter) {
  #if defined(PC_BUILD) || defined(ANDROID_BUILD)
    if(!snapSkipRefresh) {
      lcd_refresh();                  // the capture is taken from the pushed screen, and --snapskiprefresh takes it as it is
    }
    FILE *bmp = NULL;
    char bmpFileName[C47_PATH_MAX];   // holds whatever _ioFileNameOverride holds; fnMenuDump uses 1024 for the same job
    time_t rawTime;
    struct tm *timeInfo;
    int32_t x, y;
    #if defined(ANDROID_BUILD)
      int32_t yFirst = 0;
      int32_t yLast  = SCREEN_HEIGHT - 1;
      int32_t yRows  = SCREEN_HEIGHT;
    #elif defined(PC_BUILD)
      int32_t yFirst = snapRowFirst;                    // the band this capture writes, taken before the reset that follows, so every fwrite here uses the one pair of rows
      int32_t yLast  = snapRowLast;
      int32_t yRows  = yLast - yFirst + 1;
      snapRowFirst = 0;
      snapRowLast  = SCREEN_HEIGHT - 1;
    #endif // defined(ANDROID_BUILD) / defined(PC_BUILD)
    uint32_t uint32;
    uint16_t uint16;
    uint8_t  uint8 = 0;

    #if defined(ANDROID_BUILD)
      time(&rawTime);
      timeInfo = localtime(&rawTime);
      strftime(bmpFileName, sizeof(bmpFileName), "SNAP_%Y%m%d_%H%M%S.bmp", timeInfo);

      int fd = requestAndroidFile(1, bmpFileName, 3); // 3 = SCREENS category
      if(fd < 0) {
        return;
      }

      bmp = fdopen(fd, "wb");
      if(!bmp) {
        close(fd);
        return;
      }
    #elif defined(PC_BUILD)
      paintDateTimeForCapture();
      extern char _ioFileNameOverride[];

      time(&rawTime);
      timeInfo = localtime(&rawTime);

      if(_ioFileNameOverride[0] != '\0') {
        strncpy(bmpFileName, _ioFileNameOverride, sizeof(bmpFileName) - 1);
        bmpFileName[sizeof(bmpFileName) - 1] = '\0';
        _ioFileNameOverride[0] = '\0';
      }
      else {
        strftime(bmpFileName, sizeof(bmpFileName), "%Y%m%d-%H%M%S00.bmp", timeInfo);
        for(int i = 0; i < 100; i++) {    //if the name clashes, increment the trailing 00..99 until free; 99 overwrites
          FILE *existing;
          bmpFileName[15] = '0' + i / 10;
          bmpFileName[16] = '0' + i % 10;
          existing = fopen(bmpFileName, "rb");
          if(existing == NULL) {
            break;
          }
          fclose(existing);
        }
      }
      bmp = fopen(bmpFileName, "wb");
    #endif // defined(ANDROID_BUILD) / defined(PC_BUILD)

    if(bmp == NULL) {               //a name whose folder does not exist: report and leave, the writes below take no NULL
      #if defined(PC_BUILD)
        printf(">>> SNAP: cannot open %s\n", bmpFileName);
      #endif // defined(PC_BUILD)
      return;
    }

    fwrite("BM", 1, 2, bmp);        // Offset 0x00  0  BMP header

    uint32 = ((SCREEN_WIDTH/8 + 2) * yRows) + 0x82;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x02  2  File size

    uint32 = 0;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x06  6  unused

    uint32 = 0x00000082;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x0a 10  Offset where the bitmap data can be found

    uint32 = 0x0000006c;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x0e 14  Number of bytes in DIB header

    uint32 = SCREEN_WIDTH;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x12 18  Bitmap width

    uint32 = yRows;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x16 22  Bitmap height

    uint16 = 0x0001;
    fwrite(&uint16, 1, 2, bmp);     // Offset 0x1a 26  Number of planes

    uint16 = 0x0001;
    fwrite(&uint16, 1, 2, bmp);     // Offset 0x1c 28  Number of bits per pixel

    uint32 = 0;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x1e 30  Compression

    uint32 = (SCREEN_WIDTH/8 + 2) * yRows;   // 0x30c0 for the whole screen, the literal this replaces; the row is 50 bytes of pixels and 2 of padding, 52 in all
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x22 34  Size of bitmap data (including padding)

    uint32 = 0x00000b13; // 2835 pixels/m (72 dpi), same as DMCP standardScreenDump so sim and hardware BMPs compare identical. Was 0x1a7c = 6780 pixels/m, chosen for life-size printing: 400 px / 6780 px/m = 59.0 mm, the physical LCD width
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x26 38  Horizontal print resolution

    uint32 = 0x00000b13; // 2835 pixels/m (72 dpi), same as DMCP standardScreenDump so sim and hardware BMPs compare identical. Was 0x1a7c = 6780 pixels/m, chosen for life-size printing: 400 px / 6780 px/m = 59.0 mm, the physical LCD width
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x2a 42  Vertical print resolution

    uint32 = 0x00000002;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x2e 46  Number of colors in the palette

    uint32 = 0x00000002;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x32 50  Number of important colors

    uint32 = 0x73524742;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x36  ???

    uint32 = 0;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x3a  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x3e  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x42  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x46  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x4a  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x4e  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x52  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x56  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x5a  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x5e  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x62  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x66  ???

    uint32 = 0x00000002;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x6a  ???

    uint32 = 0;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x6e  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x72  ???
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x76  ???

    uint32 = 0x00dff5cc; // light green
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x7a  RGB color for 0

    uint32 = 0;
    fwrite(&uint32, 1, 4, bmp);     // Offset 0x7e  RGB color for 1

    // Offset 0x82  bit map data
    uint16 = 0;
    uint32 = 0;
    for(y=yLast; y>=yFirst; y--) {
      for(x=0; x<SCREEN_WIDTH; x++) {
        uint8 <<= 1;
        if(lcd_buffer_pixel_on((uint32_t)x, (uint32_t)y)) {
          uint8 |= 1;
        }

        if((x % 8) == 7) {
          fwrite(&uint8, 1, 1, bmp);
          uint8 = 0;
        }
      }
      fwrite(&uint16, 1, 2, bmp); // Padding
    }


    fclose(bmp);
  #endif // defined(PC_BUILD) || defined(ANDROID_BUILD)
}


  static int32_t _getPositionFromRegister(calcRegister_t regist, int16_t maxValuePlusOne) {
    int32_t value;
    real_t x;

    if(getRegisterDataType(regist) == dtReal34) {
      real34_t maxValue34;
      real34_t minValue34;

      int32ToReal34(maxValuePlusOne, &maxValue34);
      int32ToReal34(-maxValuePlusOne, &minValue34);
      if(real34CompareLessThan(REGISTER_REAL34_DATA(regist), &minValue34) || real34CompareLessEqual(&maxValue34, REGISTER_REAL34_DATA(regist))) {
        displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          real34ToString(REGISTER_REAL34_DATA(regist), errorMessage);
          sprintf(tmpString, "x %" PRId16 " = %s:", regist, errorMessage);
          moreInfoOnError("In function _getPositionFromRegister:", tmpString, "this value is too big!", NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        return -1;
      }
      real34ToReal(REGISTER_REAL34_DATA(regist), &x);
      if(realIsNegative(&x) && realIsZero(&x)) {    // for -0. return -maxValuePlusOne as there is no -0 for int32_t
        value = -maxValuePlusOne;
      }
      else {
        value = real34ToInt32(REGISTER_REAL34_DATA(regist));
      }
    }

    else if(getRegisterDataType(regist) == dtLongInteger) {
      longInteger_t lgInt;

      convertLongIntegerRegisterToLongInteger(regist, lgInt);
      if(longIntegerCompareInt(lgInt, -maxValuePlusOne) < 0 || longIntegerCompareInt(lgInt, maxValuePlusOne) >= 0) {
        displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          longIntegerToAllocatedString(lgInt, errorMessage, ERROR_MESSAGE_LENGTH);
          sprintf(tmpString, "register %" PRId16 " = %s:", regist, errorMessage);
          moreInfoOnError("In function _getPositionFromRegister:", tmpString, "this value is too big!", NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        longIntegerFree(lgInt);
        return -1;
      }
      longIntegerToInt32(lgInt, value);
      longIntegerFree(lgInt);
    }

    else {
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "register %" PRId16 " is %s:", regist, getRegisterDataTypeName(regist, true, false));
        moreInfoOnError("In function _getPositionFromRegister:", errorMessage, "not suited for addressing!", NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return -1;
    }

    return value;
  }

  static void getPixelPos(int32_t *x, int32_t *y) {
    *x = _getPositionFromRegister(REGISTER_X, SCREEN_WIDTH);
    *y = _getPositionFromRegister(REGISTER_Y, SCREEN_HEIGHT);
  }

void fnClLcd(uint16_t clear_mode) {
    int32_t x, y;
    if(clear_mode == CLLCD_XY) {
      getPixelPos(&x, &y);
      x= abs(x);
      y= abs(y);
    }
    else {
      x = 0;
      y = 0;
    }
    if(lastErrorCode == ERROR_NONE) {
      screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR | SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_MENU | SCRUPD_MANUAL_SHIFT_STATUS;
      screenHoldsDrawnPixels = true;
      lcd_fill_rect(x, 0, SCREEN_WIDTH - x, SCREEN_HEIGHT - y, LCD_SET_VALUE);
    }
    #if defined(REFRESH_ON_SCREEN_MONITOR)
      print_linestr("Start Refresh monitoring", true);
    #endif //REFRESH_ON_SCREEN_MONITOR
}


void fnClDisplay(uint16_t unusedButMandatoryParameter) {  // same the 42S CLD
  temporaryInformation = TI_NO_INFO;
  if(programRunStop == PGM_RUNNING) {
    screenUpdatingMode &= ~(SCRUPD_MANUAL_STATUSBAR | SCRUPD_SKIP_STATUSBAR_ONE_TIME);
    refreshScreen(151);
  }
}


void fnPixel(uint16_t unusedButMandatoryParameter) {
    int32_t x, y;
    getPixelPos(&x, &y);
    if(lastErrorCode == ERROR_NONE) {
      screenUpdatingMode |= SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_MENU | SCRUPD_MANUAL_SHIFT_STATUS;
      screenHoldsDrawnPixels = true;
      if((SCREEN_HEIGHT - abs(y) - 1) <= Y_POSITION_OF_REGISTER_T_LINE) {
        screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR;
      }

      if((x >= 0) && (y >= 0)) {   // Set pixel at (x,y)
        setBlackPixel(x, SCREEN_HEIGHT - y - 1);
      }
      if(x < 0) {                  // Draw a vertical line at |x|
        x = (x > -SCREEN_WIDTH ? -x : 0);   // -400 is mapped to x=0
        lcd_fill_rect(x, 0, 1, SCREEN_HEIGHT, LCD_EMPTY_VALUE);
      }
      if(y < 0) {                  // Draw a horizontal line at |y|
        y = (y > -SCREEN_HEIGHT ? -y : 0);   // -240 is mapped to y=0
        lcd_fill_rect(0, SCREEN_HEIGHT - y -1, SCREEN_WIDTH, 1, LCD_EMPTY_VALUE);
      }
    }
}

void fnPoint(uint16_t unusedButMandatoryParameter) {
    int32_t x, y, a, b;
    getPixelPos(&x, &y);
    if(lastErrorCode == ERROR_NONE) {
      screenUpdatingMode |= SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_MENU | SCRUPD_MANUAL_SHIFT_STATUS;
      screenHoldsDrawnPixels = true;
      if((SCREEN_HEIGHT - y - 2) <= Y_POSITION_OF_REGISTER_T_LINE) {
        screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR;
      }

      if((x >= 0) && (y >= 0)) {   // Set point at (x,y)
        lcd_fill_rect(x - 1, SCREEN_HEIGHT - y - 2, 3, 3, LCD_EMPTY_VALUE);
      }
      if(x < 0) {                  // Draw a vertical line at |x|
        x = (x > -SCREEN_WIDTH ? -x : 0);       // -400 is mapped to x=0
        a = (x == 0 ? 0 : 1);                   // to clip x
        b = (x == 0 ? 0 : (x == 399 ? 0 : 1));  // to clip width on borders
        lcd_fill_rect(x - a, 0, 2 + b, SCREEN_HEIGHT, LCD_EMPTY_VALUE);
      }
      if(y < 0) {                  // Draw a horizontal line at |y|
        y = (y > -SCREEN_HEIGHT ? -y : 0);      // -240 is mapped to y=0
        a = (y == 239 ? 1 : 2);                 // to clip y
        b = (y == 0 ? 0 : (y == 239 ? 0 : 1));  // to clip width on borders
        lcd_fill_rect(0, SCREEN_HEIGHT - y - a, SCREEN_WIDTH, 2 + b, LCD_EMPTY_VALUE);
      }
    }
}

void fnAGraph(uint16_t regist) {
    int32_t x, y;
    uint32_t gramod = graMod;
    getPixelPos(&x, &y);
    bool_t negativeX = (x < 0);
    x= abs(x);
    y= abs(y);
    if(lastErrorCode == ERROR_NONE) {
      if(getRegisterDataType(regist) == dtShortInteger) {
        uint64_t val;
        int16_t sign;
        const uint8_t savedShortIntegerMode = shortIntegerMode;

        screenUpdatingMode |= SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_MENU | SCRUPD_MANUAL_SHIFT_STATUS;
        screenHoldsDrawnPixels = true;
        if((SCREEN_HEIGHT - y - 1 - (int)shortIntegerWordSize) <= Y_POSITION_OF_REGISTER_T_LINE) {
          screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR;
        }
        shortIntegerMode = SIM_UNSIGN;
        convertShortIntegerRegisterToUInt64(regist, &sign, &val);
        shortIntegerMode = savedShortIntegerMode;
        for(uint32_t i = 0; i < shortIntegerWordSize; ++i) {
          switch(gramod) {
            case 1: if(!(val & 1)) setWhitePixel(x, SCREEN_HEIGHT - y - 1 - i); /* fallthrough */
            case 0: if(val & 1)    setBlackPixel(x, SCREEN_HEIGHT - y - 1 - i); break;
            case 2: if(val & 1)    setWhitePixel(x, SCREEN_HEIGHT - y - 1 - i); break;
            case 3: if(val & 1)    flipPixel(x, SCREEN_HEIGHT - y - 1 - i);     break;
            case 4: if(val & 1) {
                      setWhitePixel(x, SCREEN_HEIGHT - y - 1 - i);
                    }
                    else {
                      setBlackPixel(x, SCREEN_HEIGHT - y - 1 - i);
                    }
                    break;
          }
          val >>= 1;
        }

        (negativeX ? fnDec : fnInc)(REGISTER_X);  // a negative X keeps its sign and grows in magnitude
      }

      else {
        displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          sprintf(errorMessage, "register %" PRId16 " is %s:", regist, getRegisterDataTypeName(regist, true, false));
          moreInfoOnError("In function fnAGraph:", errorMessage, "not suited for addressing!", NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
    }
}

#if defined(OPTION_ATEXT_FONTS)
void graFontCheck(void) {  // a stored GRFNT code missing from the font table becomes 20, the standard font
  if(!graFontValid(graFont)) {
    graFont = 20;
  }
}
#endif // OPTION_ATEXT_FONTS


#if defined(OPTION_ATEXT)

void fnAText(uint16_t regist) {  // without OPTION_ATEXT_FONTS only the standard font is supported: every line is 20 y-pixels
  int32_t x, y, top, nextX, nextY;
  longInteger_t lgInt;
  const font_t *font = &standardFont;
  uint8_t lineHeight = 20, compress = NO_compress, bold = NO_Bold;

  getPixelPos(&x, &y);
  bool_t negativeX = (x < 0), negativeY = (y < 0);
  x = abs(x);
  y = abs(y);
  if(lastErrorCode != ERROR_NONE) {
    return;
  }
  if(getRegisterDataType(regist) != dtString) {
    displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
    return;
  }
  if(!saveLastX()) {
    return;
  }
  #if defined(OPTION_ATEXT_FONTS)
    const aTextFont_t *f = _aTextFont(graFont);
    int combinationFontsM = combinationFonts;
    aTextBold = f->attr >> 7;  // the BOLD setting is ignored: GRFNT alone selects the bold numeric font
    bold = (f->attr >> 6) & 1;
    compress = ((f->attr & ATF_SIZE) == 1 ? DO_compress : NO_compress);
    _setStringMode(f->mode == ATF_TINY ? stdNoEnlarge : f->mode, compress, &font);
    if(f->mode == ATF_TINY) {
      font = &tinyFont;
    }
    lineHeight = aTextLineHeights[f->mode];
    aTextLineHeight = lineHeight;
  #endif // OPTION_ATEXT_FONTS
  top = SCREEN_HEIGHT - y - lineHeight;

  screenUpdatingMode |= SCRUPD_MANUAL_STACK | SCRUPD_MANUAL_MENU | SCRUPD_MANUAL_SHIFT_STATUS;
  screenHoldsDrawnPixels = true;
  if(top <= Y_POSITION_OF_REGISTER_T_LINE) {
    screenUpdatingMode |= SCRUPD_MANUAL_STATUSBAR;
  }
  allowGramodInShowString = true;
  nextX = showStringEnhanced(REGISTER_STRING_DATA(regist), font, x, top, (graMod == 4 ? vmReverse : vmNormal), true, true, compress, NO_raise, DO_Show, bold, DO_LF);
  allowGramodInShowString = false;
  #if defined(OPTION_ATEXT_FONTS)
    combinationFonts = combinationFontsM;
    _resetStringMode();
  #endif // OPTION_ATEXT_FONTS
  nextY = SCREEN_HEIGHT - lastShowStringY - lineHeight;
  if(nextX > SCREEN_WIDTH - 20) {  // the full line test of _doShowString
    nextX = x;
    nextY -= lineHeight;
  }
  if(nextY < 0) {  // a next line below the screen hands back y 0, as a negative Y takes the other sign convention
    nextY = 0;
  }

  copySourceRegisterToDestRegister(REGISTER_Z, TEMP_REGISTER_1);  // X and Y take the offset to nextX and nextY added in their own data type, as AGRAPH does; Z is scratch and is restored
  copySourceRegisterToDestRegister(REGISTER_Y, REGISTER_Z);
  longIntegerInit(lgInt);
  int32ToLongInteger(negativeX ? x - nextX : nextX - x, lgInt);  // a negative X or Y keeps its sign and grows in magnitude
  convertLongIntegerToLongIntegerRegister(lgInt, REGISTER_Y);
  addition[getRegisterDataType(REGISTER_X)][getRegisterDataType(REGISTER_Y)]();
  copySourceRegisterToDestRegister(REGISTER_Z, REGISTER_Y);
  copySourceRegisterToDestRegister(REGISTER_X, REGISTER_Z);
  int32ToLongInteger(negativeY ? y - nextY : nextY - y, lgInt);
  convertLongIntegerToLongIntegerRegister(lgInt, REGISTER_X);
  addition[getRegisterDataType(REGISTER_X)][getRegisterDataType(REGISTER_Y)]();
  longIntegerFree(lgInt);
  copySourceRegisterToDestRegister(REGISTER_X, REGISTER_Y);
  copySourceRegisterToDestRegister(REGISTER_Z, REGISTER_X);
  copySourceRegisterToDestRegister(TEMP_REGISTER_1, REGISTER_Z);
}
#endif // OPTION_ATEXT


void insertAlphaCursor(uint16_t startAt) {
    char       *bufPtr = tmpString + startAt;
    const char *strPtr = aimBuffer;
    uint16_t    strLength = 0;
//    int16_t     strWidth = 0;
//    int16_t     glyphWidth = 0;

    *bufPtr       = 0;

    if(alphaCursor == 0) {
      *bufPtr       = STD_CURSOR[0];
      *(bufPtr + 1) = STD_CURSOR[1];
      *(bufPtr + 2) = 0;
//      glyphWidth = stringWidth(bufPtr, &standardFont, true, true);
//      strWidth += glyphWidth;
      bufPtr += 2;
    }

    while((*strPtr) != 0) {
      ++strLength;
      *bufPtr = *strPtr;

      /* Double-byte characters */
      if((*strPtr) & 0x80) {
        *(bufPtr + 1) = *(strPtr + 1);
        *(bufPtr + 2) = 0;
        bufPtr += 2;
      }

      /* Single-byte characters */
      else {
      *(bufPtr + 1) = 0;
      bufPtr += 1;
      }

      /* Cursor */
      if(strLength == alphaCursor) {
        *bufPtr       = STD_CURSOR[0];
        *(bufPtr + 1) = STD_CURSOR[1];
        *(bufPtr + 2) = 0;
//        glyphWidth = stringWidth(bufPtr, &standardFont, true, true);
//        strWidth += glyphWidth;
        bufPtr += 2;
      }

      /* Next character */
      strPtr += ((*strPtr) & 0x80) ? 2 : 1;
    }
}
