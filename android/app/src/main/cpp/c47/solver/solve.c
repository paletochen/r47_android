// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors


/********************************************//**
 * \file solve.c
 ***********************************************/

#include "c47.h"


// This mdule as two control defines, controlled from defines.h:
//   OPTION_TVM_FORMULAS
//   OPTION_TVM_NEWTON


#define  SOLVERDEBUG // only progress indicators
#undef  SOLVERDEBUG
#define SOLVERDEBUG2 // more details
#undef SOLVERDEBUG2

#if defined(TESTSUITE_BUILD)
  #undef SOLVERDEBUG
  #undef SOLVERDEBUG2
#endif // TESTSUITE_BUILD

//The main real solver is converted to 39 digit operation internally, with a 39-digit interface to TVM, and the legacy 34-digit interface to the other legacy callers
#define ctxtSolver   ctxtReal39
#define ctxtSolverHi ctxtReal39
//The 39-digit solver tolerances must be lower in order to leverage the guard digits
#define solverTvmTol 34
#define solverTvmZer (solverTvmTol + 1)




// Stops the engines already running and records that a refusal is the reason. Returns true, the answer of engineNestingRefused.
static bool_t refuseEngineNesting(void) {
  programRunStop = PGM_WAITING;
  lastErrorCode = ERROR_SOLVER_ABORT;
  engineNestingWasRefused = true;
  return true;
}


// True when a further PLOT, INT or SOLVE may not start. INT and SOLVE nest to MAX_ENGINE_NESTING_DEPTH. PLOT runs only as the outermost engine, because the draw
// matrix DrwMX, its register regStatsXY and the screen are single, and where PLOT_NESTING_ALLOWED is 0 nothing at all runs inside a plot. Each engine calls this at
// its entry, ahead of that engine's own saveForUndo: the undo buffer is one global, and an engine refused after saving over it leaves the engine one level out
// restoring an image that no longer matches its registers. PGM_WAITING carries the stop across the unwind and engineNestingWasRefused carries the reason, both of
// them durable where lastErrorCode is not: FLAG_IGN1ER wipes it, so an error raised here never reaches the engine that reports the abort. The engines end as
// after R/S, and reallyRunFunction displays "Nesting too deep" when the outermost one has ended.
bool_t engineNestingRefused(bool_t isPlot) {
  if(isPlot ? (engineNestingDepth == 0)
            : (engineNestingDepth < MAX_ENGINE_NESTING_DEPTH && (PLOT_NESTING_ALLOWED || plotEngineActive == 0))) {
    engineNestingWasRefused = false;
    return false;
  }
  return refuseEngineNesting();
}


// Counts a solver in: one engine level, one solver level, and FLAG_SOLVING in place of FLAG_INTING. Returns FLAG_INTING as it was, which leaveSolver takes.
bool_t enterSolver(void) {
  #if (MAX_ENGINE_NESTING_DEPTH > 1)
    const bool_t wasInting = getSystemFlag(FLAG_INTING);
  #else // (MAX_ENGINE_NESTING_DEPTH <= 1)
    const bool_t wasInting = false;   // no solver runs inside an integral
  #endif // (MAX_ENGINE_NESTING_DEPTH > 1)
  ++engineNestingDepth;
  ++currentSolverNestingDepth;
  setSystemFlag(FLAG_SOLVING);
  clearSystemFlag(FLAG_INTING);
  return wasInting;
}


// Counts the solver level out and gives the engine flags back to the engine one level out.
static void _leaveSolverLevel(bool_t wasInting) {
  if((--currentSolverNestingDepth) == 0) {
    clearSystemFlag(FLAG_SOLVING);
  }
  #if (MAX_ENGINE_NESTING_DEPTH > 1)
  else if(wasInting) {
    clearSystemFlag(FLAG_SOLVING);
    setSystemFlag(FLAG_INTING);
  }
  #endif // (MAX_ENGINE_NESTING_DEPTH > 1)
}


void leaveSolver(bool_t wasInting) {
  --engineNestingDepth;
  _leaveSolverLevel(wasInting);
}


// Runs the program currentSolverProgram names for one sample. The program, the variable and the status are put back after it, because an engine inside that program
// sets all three. A TVM key sets the variable and the status without an engine, so they are saved where only one engine can run as well.
void execSolverProgram(void) {
  const uint16_t savedCurrentSolverProgram = currentSolverProgram;
  const uint16_t savedCurrentSolverVariable = currentSolverVariable;
  const uint16_t savedCurrentSolverStatus = currentSolverStatus;
  dynamicMenuItem = -1;
  execProgram(currentSolverProgram + FIRST_LABEL);
  currentSolverProgram = savedCurrentSolverProgram;
  currentSolverVariable = savedCurrentSolverVariable;
  currentSolverStatus = savedCurrentSolverStatus;
}


void fnPgmSlv(uint16_t label) {
  label = findProgramLabel(label, "In function fnPgmSlv:");
  if(label != INVALID_VARIABLE) {
    currentSolverProgram = label - FIRST_LABEL;
    currentSolverStatus &= ~SOLVER_STATUS_USES_FORMULA;
  }
}


// ====== === temporarily / permanently use the PGMSOLVE's "currentSolverProgram" for plotting
void fnPgmPlt(uint16_t label) {
  fnPgmSlv(label);
}

// The formula evaluator feeds variables through fnToReal onto its real/complex stack; any other type turns
// every residual into NaN inside _executeSolver and the hunt fails long after the cause is out of sight.
static bool_t _evaluatorTakesType(calcRegister_t regist) {
  switch(getRegisterDataType(regist)) {
    case dtLongInteger:
    case dtShortInteger:
    case dtReal34:
    case dtComplex34:
    case dtTime:
    case dtDate: {
      return true;
    }
    default: {
      return false;
    }
  }
}

// Refuses the solve while a variable the formula uses contains a type the evaluator cannot take: the named
// variable list comes from the MVAR parse, the variable being solved for is exempt (it gets overwritten).
static bool_t _formulaVariablesReadable(uint16_t labelOrVariable) {
  if(!(currentSolverStatus & SOLVER_STATUS_USES_FORMULA)) {
    return true;
  }
  parseEquation(currentFormula, EQUATION_PARSER_MVAR, tmpString + TMP_STR_LENGTH - AIM_BUFFER_LENGTH, tmpString);
  for(const char *name = tmpString; *name != 0; name += stringByteLength(name) + 1) {
    const calcRegister_t ref = findNamedVariable(name);
    if(ref != INVALID_VARIABLE && ref != (calcRegister_t)labelOrVariable && !_evaluatorTakesType(ref)) {
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "variable %s contains a %s,", name, getRegisterDataTypeName(ref, false, false));
        moreInfoOnError("In function fnSolve:", errorMessage, "which the equation evaluator does not take.", "");
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }
  }
  return true;
}

// Takes the operand of SOLVE, PLT f and CSOLVE. A label, or a stack register that contains one, selects the program, and menuStatus opens the MVAR menu of that program.
// Returns true for a variable, which the caller executes with the program selected before, or with the formula. Any other operand is an error.
bool_t solverOperandIsVariable(uint16_t labelOrVariable, uint16_t menuStatus) {
  if((FIRST_UC_LOCAL_LABEL <= labelOrVariable && labelOrVariable <= LAST_LOCAL_LABEL) || (FIRST_LABEL <= labelOrVariable && labelOrVariable <= LAST_LABEL) || (REGISTER_X <= labelOrVariable && labelOrVariable <= REGISTER_T)) {
    fnPgmSlv(labelOrVariable);
    if(lastErrorCode == ERROR_NONE) {
      currentSolverStatus = menuStatus;
    }
    return false;
  }
  const bool_t isVariable = FIRST_NAMED_VARIABLE <= labelOrVariable && labelOrVariable <= LAST_NAMED_VARIABLE;
  if(isVariable && ((currentSolverStatus & SOLVER_STATUS_USES_FORMULA) || currentSolverProgram < numberOfLabels)) {
    return true;
  }
  displayCalcErrorMessage(isVariable ? ERROR_NO_PROGRAM_SPECIFIED : ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
  #if (EXTRA_INFO_ON_CALC_ERROR == 1)
    sprintf(errorMessage, isVariable ? "no program for variable %u" : "unexpected parameter %u", labelOrVariable);
    moreInfoOnError("In function solverOperandIsVariable:", errorMessage, NULL, NULL);
  #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  return false;
}


void fnSolve(uint16_t labelOrVariable) {
  if(solverOperandIsVariable(labelOrVariable, SOLVER_STATUS_INTERACTIVE)) {
    // Execute
    real34_t z, y, x;
    real_t tmp;
    int resultCode = 0;

    if(engineNestingRefused(false)) {
      return;
    }
    if(!_formulaVariablesReadable(labelOrVariable)) {
      adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
      return;
    }
    if(getRegisterAsReal34Quiet(REGISTER_Y, &y) && getRegisterAsReal34Quiet(REGISTER_X, &x)) {
      fnDrop(NOPARAM);
      fnDrop(NOPARAM);
      #if (MAX_ENGINE_NESTING_DEPTH > 1)
        undoImage_t *outerImage = keepUndoImage();
      #endif // (MAX_ENGINE_NESTING_DEPTH > 1)
      saveForUndo(); //repeat after dropping the input parameters
      currentSolverVariable = labelOrVariable;
      screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
      refreshScreen(0);
      resultCode = solver(labelOrVariable, &y, &x, &z, &y, &x);
      const uint8_t evaluationErrorCode = lastErrorCode;   // a syntax error in the formula fails the first evaluation and is reported as itself
      if(engineNestingWasRefused) {
        resultCode = SOLVER_RESULT_ABORTED;
      }

      fnUndo(0);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      liftStack();
      setSystemFlag(FLAG_ASLIFT);
      liftStack();
      real34ToReal(&z, &tmp), convertRealToReal34ResultRegister(&tmp, REGISTER_Z);
      real34ToReal(&y, &tmp), convertRealToReal34ResultRegister(&tmp, REGISTER_Y);
      real34ToReal(&x, &tmp), convertRealToReal34ResultRegister(&tmp, REGISTER_X);
      int32ToReal34(resultCode, REGISTER_REAL34_DATA(REGISTER_T));
      #if (defined PC_BUILD) && (defined SOLVERDEBUG2)
        printf("Close ");
        printRegisterToConsole(REGISTER_X, "X=", " ");
        printRegisterToConsole(REGISTER_Y, "Xold=", "\n");
      #endif
      switch(resultCode) {
        case SOLVER_RESULT_NORMAL: {
          copySourceRegisterToDestRegister(REGISTER_X, labelOrVariable);
          temporaryInformation = TI_SOLVER_VARIABLE_RESULT;
          lastErrorCode = ERROR_NONE;
          break;
        }
        case SOLVER_RESULT_SIGN_REVERSAL: {
          temporaryInformation = TI_SOLVER_FAILED;
          displayCalcErrorMessage(ERROR_LARGE_DELTA_AND_OPPOSITE_SIGN, ERR_REGISTER_LINE);
          break;
        }
        case SOLVER_RESULT_EXTREMUM: {
          temporaryInformation = TI_SOLVER_FAILED;
          displayCalcErrorMessage(ERROR_SOLVER_REACHED_LOCAL_EXTREMUM, ERR_REGISTER_LINE);
          break;
        }
        case SOLVER_RESULT_BAD_GUESS: {
          temporaryInformation = TI_SOLVER_FAILED;
          displayCalcErrorMessage(evaluationErrorCode == ERROR_SYNTAX_ERROR_IN_EQUATION ? ERROR_SYNTAX_ERROR_IN_EQUATION : ERROR_INITIAL_GUESS_OUT_OF_DOMAIN, ERR_REGISTER_LINE);
          break;
        }
        case SOLVER_RESULT_CONSTANT: {
          temporaryInformation = TI_SOLVER_FAILED;
          displayCalcErrorMessage(ERROR_FUNCTION_VALUES_LOOK_CONSTANT, ERR_REGISTER_LINE);
          break;
        }
        case SOLVER_RESULT_OTHER_FAILURE: {
          temporaryInformation = TI_SOLVER_FAILED;
          displayCalcErrorMessage(ERROR_NO_ROOT_FOUND, ERR_REGISTER_LINE);
          break;
        }
        case SOLVER_RESULT_ABORTED: {
          temporaryInformation = TI_SOLVER_FAILED;
          displayCalcErrorMessage(ERROR_SOLVER_ABORT, ERR_REGISTER_LINE);
          programRunStop = PGM_WAITING;   // R/S halts the whole program on the SOLVE step
          break;
        }
      }
      adjustResult(REGISTER_X, false, false, REGISTER_X, REGISTER_Y, -1);
      #if (MAX_ENGINE_NESTING_DEPTH > 1)
        restoreUndoImage(outerImage);
      #endif // (MAX_ENGINE_NESTING_DEPTH > 1)
    }
    else {
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "DataType %" PRIu32, getRegisterDataType(REGISTER_X));
        moreInfoOnError("In function fnSolve:", errorMessage, "is not a real number.", "");
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
    }
  }
  else {
    adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
  }
}


// ====== === temporarily / permanently use the SOLVE's "currentSolverVariable" for plotting

void fnMvarPlot(uint16_t labelOrVariable) {
  if(solverOperandIsVariable(labelOrVariable, SOLVER_STATUS_INTERACTIVE | SOLVER_STATUS_RPN_GRAPHER)) {
    // Execute
    real34_t xl, xh;
    if(engineNestingRefused(true)) {
      return;
    }
    if(getRegisterAsReal34Quiet(REGISTER_Y, &xl) && getRegisterAsReal34Quiet(REGISTER_X, &xh)) {
      saveForUndo(); //repeat after dropping the input parameters
      currentSolverVariable = labelOrVariable;
      screenUpdatingMode &= ~SCRUPD_MANUAL_MENU;
      refreshScreen(0);
      currentSolverStatus |= SOLVER_STATUS_RPN_GRAPHER;// | SOLVER_STATUS_INTERACTIVE | SOLVER_STATUS_READY_TO_EXECUTE;
      currentSolverStatus &= ~(SOLVER_STATUS_EQUATION_GRAPHER);
      #if defined(GRAPHDEBUG_MIN)
        printf("LAUNCH PLOT, currentSolverProgram:%d currentSolverVariable=%d currentSolverStatus=%d\n", currentSolverProgram, currentSolverVariable, currentSolverStatus);
      #endif //GRAPHDEBUG_MIN
      fnPlotf(NOPARAM); // uses currentSolverVariable=labelOrVariable & 

      //printf("DONE calcMode=%d\n",calcMode);
      //fnSNAP(NOPARAM);                // !!! NOT PUTTING IT HERE: BEST NOT FOR PROGRAMABILITY. USER CAN SNAP.
      //showSoftmenu(-MNU_PLOT_FUNC);   // !!! NOT PUTTING IT HERE: BEST NOT FOR PROGRAMABILITY. USER TO OPEN INTERACTIVE MODE MENU 'PLFUNC'.
      fnUndo(0);

    }
    else {
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        sprintf(errorMessage, "DataType %" PRIu32, getRegisterDataType(REGISTER_X));
        moreInfoOnError("In function fnMvarPlot:", errorMessage, "is not a real number.", "");
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
    }
  }
  else if(lastErrorCode != ERROR_NONE) {
    adjustResult(REGISTER_X, false, false, REGISTER_X, -1, -1);
  }
}



void fnSolveVar(uint16_t unusedButMandatoryParameter) {
    printStatus(1, errorMessageOf(REAL_SOLVER), force);
    const dynamicSoftmenu_t *dynamic = currentDynamicSoftmenu();
    if(dynamic == NULL || dynamicMenuItem < 0 || dynamicMenuItem >= dynamic->numItems) {
      return;
    }
    const char *var = (char *)getNthString(dynamic->menuContent, dynamicMenuItem);
    const uint16_t regist = findOrAllocateNamedVariable(var);
    const uint16_t nameLength = stringByteLength(var) + 1;
    if(currentMvarLabel != INVALID_VARIABLE) {
      if(currentSolverStatus & SOLVER_STATUS_INTERACTIVE) { // MNU_MVAR was displayed by the Solver
        reallyRunFunction(ITM_STO, regist);
      }
      else {  // MNU_MVAR was displayed by VARMNU
        if(entryStatus & 0x01) { // MVAR menu key pressed after a user entry: save the value in the variable
          entryStatus &= 0xfe;
          currentSolverVariable = regist;
          reallyRunFunction(ITM_STO, regist);
          temporaryInformation = TI_SOLVER_VARIABLE;
        }
        else { // MVAR menu key pressed without a a user entry: store the variable name in the alpha register and continue program execution
          const uint16_t alpha_register = (varMenu42 ? alphaRegister : REGISTER_K);
          reallocateRegister(alpha_register, dtString, TO_BLOCKS(nameLength) , amNone);
          xcopy(REGISTER_STRING_DATA(alpha_register), var, nameLength);
          dynamicMenuItem = -1;
          runProgram(false, INVALID_VARIABLE);
        }
      }
    }
    else if((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_1ST_DERIVATIVE || (currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_2ND_DERIVATIVE) {
      if(compareString(var, STD_delta STD_SUB_d, CMP_NAME) == 0) {   // the step key: it takes a value like any other, but it is not what the derivative is taken against
        real_t given;

        if(getRegisterAsRealQuiet(REGISTER_X, &given) && realIsInfinite(&given)) {
          entryStatus &= 0xfe;
          fnDeleteVariable(regist);   // an infinite step is no step: the variable goes, which is the only way to be rid of it, and the engine picks the step again
        }
        else if(entryStatus & 0x01) {
          entryStatus &= 0xfe;
          reallyRunFunction(ITM_STO, regist);
        }
        temporaryInformation = TI_DERIV_STEP;   // names the step itself: the selection is untouched, so TI_SOLVER_VARIABLE would name the variable last chosen
        return;
      }
      currentSolverVariable = regist;
      if(entryStatus & 0x01) { // MVAR menu key pressed after a user entry: save the value in the variable
        entryStatus &= 0xfe;
        reallyRunFunction(ITM_STO, regist);
        temporaryInformation = TI_SOLVER_VARIABLE;
      }
      else { // MVAR menu key pressed without a user entry: the value stands, so differentiate with respect to this variable
        if((currentSolverStatus & SOLVER_STATUS_EQUATION_MODE) == SOLVER_STATUS_EQUATION_1ST_DERIVATIVE) {
          fn1stDerivEq(NOPARAM);
        }
        else {
          fn2ndDerivEq(NOPARAM);
        }
      }
    }
    else if(currentSolverStatus & SOLVER_STATUS_READY_TO_EXECUTE) {
      if(currentSolverStatus & SOLVER_STATUS_RPN_GRAPHER) {
        reallyRunFunction(ITM_PLTf, regist);
      } else {
        reallyRunFunction(currentSolverStatus & SOLVER_STATUS_COMPLEX ? ITM_CSOLVE : ITM_SOLVE, regist);
      }
    }
    else {
      currentSolverVariable = regist;
      reallyRunFunction(ITM_STO, regist);
      currentSolverStatus |= SOLVER_STATUS_READY_TO_EXECUTE;
      temporaryInformation = TI_SOLVER_VARIABLE;
    }
}

static void _executeSolver(calcRegister_t variable, const real34_t *val, real34_t *res) {
  const uint8_t engineRoundingMode = roundingMode;  // RM_ENGINE inside solver(), RM for a plot sample
  convertReal34ToReal34Register(val, REGISTER_X);
  if(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) {
    copySourceRegisterToDestRegister(REGISTER_X, variable);
  }
  else {
    reallyRunFunction(ITM_STO, variable);
    fnFillStack(NOPARAM);
  }
  if(lastErrorCode == ERROR_SOLVER_ABORT) {
    realToReal34(const_NaN, res);
    return;
  }
  if(currentSolverStatus & SOLVER_STATUS_USES_FORMULA) {
    parseEquation(currentFormula, EQUATION_PARSER_XEQ, tmpString, tmpString + AIM_BUFFER_LENGTH);
  }
  else {
    execSolverProgram();   // a nested SOLVE cannot leak into the outer point (enables PLOT(SOLVE), SOLVE(SOLVE))
  }
  setRoundingMode(engineRoundingMode);  // a mode the function sets does not reach the engine
  if(lastErrorCode == ERROR_OVERFLOW_PLUS_INF) {
    realToReal34(const_plusInfinity, res);
    lastErrorCode = ERROR_NONE;
  }
  else if(lastErrorCode == ERROR_OVERFLOW_MINUS_INF) {
    realToReal34(const_minusInfinity, res);
    lastErrorCode = ERROR_NONE;
  }
  else if(lastErrorCode != ERROR_NONE) {
    realToReal34(const_NaN, res);
  }
  else if(getRegisterAsReal34Quiet(REGISTER_X, res)) {
    ;
  }
  else if(getRegisterDataType(REGISTER_X) == dtComplex34 && real34IsZero(REGISTER_REAL34_DATA(REGISTER_X))) {
    real34Copy(REGISTER_IMAG34_DATA(REGISTER_X), res);
    real34ChangeSign(res);
  }
  else {
    realToReal34(const_NaN, res);
  }
}

void _executeSolverReal(calcRegister_t variable, const real_t *val, real_t *res, real_t *deriv) {
  if(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) {
    // pass real_t value via ioVal, result comes back in same variable as real_t
    realCopy(val, res);
    tvmEquation(variable, res, deriv);
  }
  else {
    real34_t val34, res34;
    realToReal34(val, &val34);
    _executeSolver(variable, &val34, &res34);
    real34ToReal(&res34, res);
  }
}


  static void _linearInterpolation(const real_t *a, const real_t *b, const real_t *fa, const real_t *fb, real_t *res, real_t *slope, realContext_t *realContext) {
    real_t amb, famfb;
    realSubtract(a, b, &amb, realContext);
    realSubtract(fa, fb, &famfb, realContext);
    if(slope) {
      realDivide(&famfb, &amb, slope, realContext);
    }
    if(res) {
      realDivide(&amb, &famfb, &amb, realContext);
      realMultiply(&amb, fb, &amb, realContext);
      realSubtract(b, &amb, res, realContext);
    }
  }

  static void _inverseQuadraticInterpolation(const real_t *a, const real_t *b, const real_t *c, const real_t *fa, const real_t *fb, const real_t *fc, real_t *res, realContext_t *realContext) {
    real_t val, num, den, tmp;

    realMultiply(fb, fc, &num, realContext);
    realMultiply(&num, a, &num, realContext);
    realSubtract(fa, fb, &den, realContext);
    realSubtract(fa, fc, &tmp, realContext);
    realMultiply(&den, &tmp, &den, realContext);
    realDivide(&num, &den, &val, realContext);

    realMultiply(fa, fc, &num, realContext);
    realMultiply(&num, b, &num, realContext);
    realSubtract(fb, fa, &den, realContext);
    realSubtract(fb, fc, &tmp, realContext);
    realMultiply(&den, &tmp, &den, realContext);
    realDivide(const_1, &den, &den, realContext);
    realFMA(&num, &den, &val, &val, realContext);

    realMultiply(fa, fb, &num, realContext);
    realMultiply(&num, c, &num, realContext);
    realSubtract(fc, fa, &den, realContext);
    realSubtract(fc, fb, &tmp, realContext);
    realMultiply(&den, &tmp, &den, realContext);
    realDivide(const_1, &den, &den, realContext);
    realFMA(&num, &den, &val, res, realContext);
  }



  static void _showProgress(const real34_t *a, const real34_t *b, const real34_t *fa, const real34_t *fb) {
    #if ENABLE_SOLVER_PROGRESS == 1
        const real34_t *c;
        if((currentSolverStatus & (SOLVER_STATUS_TVM_APPLICATION & SOLVER_STATUS_USES_FORMULA)) == 0 && currentSolverNestingDepth == 1 ) { // programRunStop != PGM_RUNNING) { //proposed omission to make progress monitoring while in program running, it can be switched off with MONIT. Not final.
          uint8_t savedDisplayFormatDigits = displayFormatDigits;

          if(real34CompareGreaterThan(a, b)) {
            c = a;
            a  = b;
            b  = c;
            c = fa;
            fa = fb;
            fb = c;
          }

          clearRegisterLine(REGISTER_Z, true, true);
          clearRegisterLine(REGISTER_Y, true, true);
          clearRegisterLine(REGISTER_X, true, true);

          displayFormatDigits = displayFormat == DF_ALL ? 0 : 33;
          real34ToDisplayString(a, amNone, tmpString, &standardFont, 9999, 34, !LIMITEXP, FRONTSPACE, NOIRFRAC);
          showString(tmpString, &standardFont, 1, Y_POSITION_OF_REGISTER_Y_LINE + 6, vmNormal, true, true);
          showString(real34IsSpecial(fa) ? "?" : real34IsZero(fa) ? "" : real34IsPositive(fa) ? "+" : "-", &standardFont, SCREEN_WIDTH - 10 /* width of '+' */, Y_POSITION_OF_REGISTER_Y_LINE + 6, vmNormal, true, true);
          real34ToDisplayString(b, amNone, tmpString, &standardFont, 9999, 34, !LIMITEXP, FRONTSPACE, NOIRFRAC);
          showString(tmpString, &standardFont, 1, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
          showString(real34IsSpecial(fb) ? "?" : real34IsZero(fb) ? "" : real34IsPositive(fb) ? "+" : "-", &standardFont, SCREEN_WIDTH - 10 /* width of '+' */, Y_POSITION_OF_REGISTER_X_LINE + 6, vmNormal, true, true);
          displayFormatDigits = savedDisplayFormatDigits;

        lcd_refresh();
      }
    #endif // ENABLE_SOLVER_PROGRESS == 1
  }




#if defined(OPTION_TVM_NEWTON)
  #define SOLVER_WORK_TVM(REAL, VALUE, ARRAY) \
    REAL(newton_x,      75) \
    REAL(prev_fx,       75) \
    REAL(prev_x,        75) \
    REAL(brent_best_x,  75) \
    REAL(brent_best_fx, 75) \
    REAL(relativeWidth, 75) \
    REAL(fullBracket,   75) \
    REAL(newton_trial,  75) \
    REAL(newton_fx,     75) \
    REAL(newton_deriv,  75) \
    REAL(newton_step,   75) \
    REAL(tol_converged, 75)
#else
  #define SOLVER_WORK_TVM(REAL, VALUE, ARRAY)
#endif //OPTION_TVM_NEWTON
#define SOLVER_WORK(REAL, VALUE, ARRAY) \
  REAL(aa,                75) \
  REAL(bb,                75) \
  REAL(bb1,               75) \
  REAL(bb2,               75) \
  REAL(faa,               75) \
  REAL(fbb,               75) \
  REAL(fbb1,              75) \
  REAL(mm,                75) \
  REAL(ss,                75) \
  REAL(secantSlopeA,      75) \
  REAL(secantSlopeB,      75) \
  REAL(deltaB,            75) \
  REAL(smb,               75) \
  REAL(fbp1,              75) \
  REAL(tmp,               75) \
  REAL(tolAlmostZero,     75) \
  REAL(tol1,              75) \
  REAL(minBracketSpacing, 75) \
  REAL(antiLevel,         75) \
  REAL(bracketWidth,      75) \
  REAL(resXr,             75) \
  REAL(resZr,             75) \
  REAL(poleLimit,         75) \
  SOLVER_WORK_TVM(REAL, VALUE, ARRAY)

// cp/a and pp/a solves run the inward seed scan below when both seeds take the same sign, so Brent gets a bracket instead of marching the top end onto the asymptote;
// tvmScanOtherModes extends the scan to other solver variables and stays off, because their roots can take a negative value the positive inward step cannot reach.
static bool_t tvmScanOtherModes = false;

int solver(calcRegister_t variable, const real34_t *y, const real34_t *x, real34_t *resZ, real34_t *resY, real34_t *resX) {
  currentKeyCode = 255;
  const uint8_t userRoundingMode = roundingMode;
  setRoundingMode(RM_ENGINE);                                                  // the iteration takes no mode from RM

    typedef enum {
      SOLVER_METHOD_BRENT,
      SOLVER_METHOD_NEWTON
    } solverMethod_t;
    solverMethod_t currentMethod = SOLVER_METHOD_BRENT;
    #if defined(OPTION_TVM_NEWTON)
      bool_t newton_polish_mode = false;
      int newton_polish_count = 0;
      bool_t first_newton_iter = true;
      int stall_count = 0;
      int newton_iter_count = 0;
      bool_t newtonDisabled = false;
    #endif //OPTION_TVM_NEWTON
    bool_t newtonInitialized = false;
    int result = SOLVER_RESULT_NORMAL;

    real34_t antiLevel34;
    // The working reals come from the heap, not the frame: thirty-five decNumbers at 60 bytes, and the frame remains allocated throughout the solve while every evaluation of the user
    // program or formula runs below it. Measured on the DM42 build the frame falls from 1952 bytes to 552. The reals declared inside the iteration loop are taken here as
    // well, so the loop allocates nothing; each is still written before it is read on every pass. Freed on every exit through freeWork.
    WORK_BLOCK(SOLVER_WORK);

    if(work == NULL) {
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      result = SOLVER_RESULT_OTHER_FAILURE;
      goto freeWork;
    }

    #if defined(OPTION_TVM_NEWTON)
      realSetNaN(brent_best_x);
      realSetNaN(brent_best_fx);
    #endif //OPTION_TVM_NEWTON
    real_t *bp1 = mm;
    bool_t extendRange = false;
    bool_t originallyLevel = false;
    bool_t extremum = false;
    bool_t was_inting;
    int loop = 0;
    int32_t tolExponent;
    int16_t getOutOfLevel = 17;
    bool_t fbIsAlmostZero = false;
    bool_t zeroSampled = false;
    int32_t halvings = 0;
    if(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) {
      tolExponent = -((significantDigits == 0 || significantDigits == 34) ? solverTvmTol : significantDigits);

      realSetOne(tolAlmostZero);
      tolAlmostZero->exponent -= (significantDigits == 0 || significantDigits == 34) ? solverTvmZer : (significantDigits + 1);

      realSetOne(minBracketSpacing);
      minBracketSpacing->exponent -= (significantDigits == 0 || significantDigits == 34) ? solverTvmTol : significantDigits;
    }
    else if(graphAccActive) {
      // graphAccActive (true only inside execute_rpn_function_graphAcc) means contexts are narrowed to significantDigitsForEqnGraphs+3.
      // follow the grapher: converge to graph precision. Set/cleared with the reduction.
      tolExponent = -significantDigitsForEqnGraphs;
      realSetOne(minBracketSpacing);
      minBracketSpacing->exponent -= significantDigitsForEqnGraphs;
      realCopy(const_1e_34, tolAlmostZero);   // residual floor stays at real34 precision
    }
    else {
      tolExponent = (significantDigits == 0 || significantDigits >= 34) ? -37 : -significantDigits;
      realCopy(const_1e_34, tolAlmostZero);
      realCopy(const_1e_32, minBracketSpacing);
    }
    realSetOne(tol1);
    tol1->exponent = -120;

    if(engineNestingRefused(false)) {                            // ahead of the flags and both depth counters
      result = SOLVER_RESULT_ABORTED;
      goto freeWork;
    }
    was_inting = enterSolver();

    real34ToReal(y, aa);
    real34ToReal(y, bb1);
    real34ToReal(x, bb);
    realSetNaN(bb2);


    //determine the tolerance (ULP) with which levelness will be detected
    real34NextPlus(x, &antiLevel34);
    if(real34IsInfinite(&antiLevel34)) {
      real34NextMinus(x, &antiLevel34);
      real34Subtract(x, &antiLevel34, &antiLevel34);
    }
    else {
      real34Subtract(x, &antiLevel34, &antiLevel34);
    }


    const bool_t initialGuessesEqual = realCompareEqual(bb, aa);
    if(initialGuessesEqual) {                                  //try solve the originallyLevel problem by forcing the inputs marginally not equal, causing the originallyLevel flag not to be set.
retryLevel:
      if(--getOutOfLevel >= 0) {
        #if (defined PC_BUILD) && (defined SOLVERDEBUG2)
          printf("Solver retry Level:%2i ", getOutOfLevel);
          printReal34ToConsole(&antiLevel34, " antiLevel34:", "\n");
        #endif //PC_BUILD
        real34Multiply(&antiLevel34, const34_153, &antiLevel34);  //increase it for the next round so long
        real34Minus(&antiLevel34, &antiLevel34);                  //let the increment be 2 orders of magnitude larger, and flip sign so we can cover negatives equally well.
        real34ToReal(&antiLevel34, antiLevel);
        if(real34IsPositive(&antiLevel34)) {
          realAdd(bb, antiLevel, bb, &ctxtSolver);            //Add this value to the right hand starting value
        }
        else {
          realAdd(aa, antiLevel, aa, &ctxtSolver);            //Add this value to the left hand starting value
          realAdd(bb1, antiLevel, bb1, &ctxtSolver);          //Add this value to the left hand starting value
        }
      }
    }
    #if (defined PC_BUILD) && (defined SOLVERDEBUG2)
      printf("Start %d  ", loop);
      printRealToConsole(aa, "  a=", " ");
      printRealToConsole(bb, "b=", "\n");
    #endif

    realSubtract(bb, aa, ss, &ctxtSolver);
    if(initialGuessesEqual && realCompareAbsLessThan(ss, minBracketSpacing)) {
      realCopy(minBracketSpacing, ss);
      if(realCompareLessThan(bb, aa)) {
        realSetNegativeSign(ss);
      }
      realSubtract(aa, ss, aa, &ctxtSolver);
      realAdd(bb, ss, bb, &ctxtSolver);
      realCopy(aa, bb1);
    }

    _executeSolverReal(variable, bb1, fbb1, NULL);
    if(lastErrorCode != ERROR_NONE) {
      result = SOLVER_RESULT_BAD_GUESS;
    }
    realCopy(fbb1, faa);

    // calculation
    _executeSolverReal(variable, bb, fbb, NULL);
    //printRealToConsole(bb1, "JJ2: f(&b1=",")  ");
    //printRealToConsole(fbb1, "", "\n");
    //printRealToConsole(bb, "JJ2: f(&b=", ")  ");
    //printRealToConsole(fbb, "", "\n");

    if(lastErrorCode != ERROR_NONE) {
      result = SOLVER_RESULT_BAD_GUESS;
    }

    // a function value of a million times the larger one of the two guesses is not the value at a root
    realCopyAbs(realCompareAbsLessThan(fbb, fbb1) ? fbb1 : fbb, poleLimit);
    poleLimit->exponent += 6;

    if(realIsSpecial(fbb) || realIsSpecial(fbb1)) {
      result = SOLVER_RESULT_BAD_GUESS;
    }
    else if(realIsNegative(fbb) == realIsNegative(fbb1)) {
      extendRange = true;
    }

    // Staged scan for cp/a and pp/a, driven by an integer schedule.  Each row is {step numerator, step denominator, start numerator, start denominator, limit exponent}.
    // The step is the ratio a sample moves by, the start the ratio pp/a is first divided (low bound) or multiplied (high bound) by, and the limit 10^exponent where a stage stops.
    // Each stage advances both bounds outward from pp/a together, the low bound down and the high bound up, one sample each per round on one shared budget, and brackets at the
    // first sign change between two consecutive defined samples on either bound, f at pp/a the first.  A sample whose rate term is undefined is skipped and the previous one dropped.
    // The two schedules are separate so they can differ later; for now the upper is the lower inverted, so both bounds take the step and start ratios of the lower row and their own limit.
    // ss, scanPrev, scanFprev and scanLimit are the low bound's sample, previous sample, its value and its floor; scanHiPos, scanHiPrev, scanHiFprev and scanHiLimit are the high bound's.
    // mm, tmp, smb, bracketWidth, scanCentre and scanFcentre are scratch here.
    // clang-format off
    static const int32_t tvmScanLower[3][5] = {{ 200, 100, 110, 100,  -6},   // step /2.00, first sample pp/a / 1.1 , descend to 1e-6
                                               { 110, 100, 101, 100,  -3},   // step /1.10, first sample pp/a / 1.01, descend to 1e-3
                                               {1000, 100, 101, 100, -10}};  // step /10.0, first sample pp/a / 1.01, descend to 1e-10
    static const int32_t tvmScanUpper[3][5] = {{ 200, 100, 110, 100,   6},   // step *2.00, first sample pp/a * 1.1 , ascend to 1e6
                                               { 110, 100, 101, 100,   3},   // step *1.10, first sample pp/a * 1.01, ascend to 1e3
                                               {1000, 100, 101, 100,  10}};  // step *10.0, first sample pp/a * 1.01, ascend to 1e10
    // clang-format on
    // The scan allocates no reals of its own.  It runs before the iteration, so the iteration's work reals, each written before it is read below, are free here and the scan
    // borrows them under its own names.  tmp and smb are free inside the while once the stage ratios are built, so they take the two stage limits.  The names are released at the scan end.
    #define scanCentre   secantSlopeA
    #define scanFcentre  secantSlopeB
    #define scanPrev     deltaB
    #define scanFprev    fbp1
    #define scanLimit    tmp
    #define scanHiPos    tol1
    #define scanHiPrev   resXr
    #define scanHiFprev  resZr
    #define scanHiLimit  smb
    bool_t scanBracketed = false;
    bool_t scanAborted = false;                                                    // the EXIT key, or a nested engine that already aborted, stops the bracket search; the solve then returns through the no-root exit below
    int32_t scanSamples = 0;                                                       // the whole bracket search gives up after this many samples; a cp/a or pp/a solve with no bracket by then has no root to iterate on
    const int32_t scanSampleLimit = 100;
    if(variable == RESERVED_VARIABLE_CPERONA || variable == RESERVED_VARIABLE_PPERONA || tvmScanOtherModes) {
      real34ToReal(REGISTER_REAL34_DATA(RESERVED_VARIABLE_PPERONA), scanCentre);   // the user's pp/a, the scan centre
      if(!realIsNegative(scanCentre) && !realIsZero(scanCentre)) {
        _executeSolverReal(variable, scanCentre, scanFcentre, NULL);               // f at pp/a, the first sample each arm compares against
        scanSamples++;
        bool_t centreDefined = (lastErrorCode == ERROR_NONE && !realIsSpecial(scanFcentre));
        if(lastErrorCode != ERROR_NONE) {
          lastErrorCode = ERROR_NONE;
        }
        // Straddle of the user's pp/a takes priority: samples a 1.1 step either side of pp/a with opposite signs bracket the root between them before either arm sweeps outward.
        int32ToReal(110, tmp);
        int32ToReal(100, smb);
        realDivide(tmp, smb, bracketWidth, &ctxtSolver);                           // 1.1
        realDivide(scanCentre, bracketWidth, ss, &ctxtSolver);                     // pp/a / 1.1, the lower end
        realMultiply(scanCentre, bracketWidth, scanPrev, &ctxtSolver);             // pp/a * 1.1, the upper end
        _executeSolverReal(variable, ss, mm, NULL);                                // f at the lower end
        scanSamples++;
        if(lastErrorCode != ERROR_NONE) {
          lastErrorCode = ERROR_NONE;
          realSetNaN(mm);
        }
        _executeSolverReal(variable, scanPrev, scanFprev, NULL);                   // f at the upper end
        scanSamples++;
        if(lastErrorCode != ERROR_NONE) {
          lastErrorCode = ERROR_NONE;
          realSetNaN(scanFprev);
        }
        if(!realIsSpecial(mm) && !realIsSpecial(scanFprev) && (realIsNegative(mm) != realIsNegative(scanFprev))) {
          realCopy(ss, bb);
          realCopy(mm, fbb);
          realCopy(scanPrev, aa);
          realCopy(scanFprev, faa);
          realCopy(aa, bb1);
          realCopy(faa, fbb1);
          extendRange = false;
          scanBracketed = true;
        }
        for(int32_t stage = 0; stage < 3 && !scanBracketed && !scanAborted && scanSamples < scanSampleLimit; stage++) {
          int32ToReal(tvmScanLower[stage][0], tmp);
          int32ToReal(tvmScanLower[stage][1], smb);
          realDivide(tmp, smb, bracketWidth, &ctxtSolver);                          // the stage step ratio, shared by both bounds
          int32ToReal(tvmScanLower[stage][2], tmp);
          int32ToReal(tvmScanLower[stage][3], smb);
          realDivide(tmp, smb, mm, &ctxtSolver);                                    // the stage start ratio, shared by both bounds
          realDivide(scanCentre, mm, ss, &ctxtSolver);                              // low bound first sample is pp/a / start ratio
          realMultiply(scanCentre, mm, scanHiPos, &ctxtSolver);                     // high bound first sample is pp/a * start ratio
          realSetOne(scanLimit);
          scanLimit->exponent = tvmScanLower[stage][4];                             // 10^exponent, the low floor
          realSetOne(scanHiLimit);
          scanHiLimit->exponent = tvmScanUpper[stage][4];                           // 10^exponent, the high ceiling
          realCopy(scanCentre, scanPrev);                                           // each bound's previous sample starts at pp/a
          realCopy(scanFcentre, scanFprev);
          realCopy(scanCentre, scanHiPrev);
          realCopy(scanFcentre, scanHiFprev);
          bool_t loPrevDefined = centreDefined;
          bool_t hiPrevDefined = centreDefined;
          bool_t loDone = false;
          bool_t hiDone = false;
          while(scanSamples < scanSampleLimit && !scanBracketed && !scanAborted && !(loDone && hiDone)) {
            if(checkHalfSec()) {
              progressHalfSecUpdate_Integer(timed, "Scan: ", scanSamples, halfSec_clearZ, halfSec_clearT, halfSec_disp);
            }
            if(exitKeyWaiting() || (programRunStop == PGM_WAITING)) {              // EXIT key, or a nested engine already aborted: stop the search the same way the iteration below does
              progressHalfSecUpdate_Integer(force+1, "Interrupted Scan:", scanSamples, halfSec_clearZ, halfSec_clearT, halfSec_disp);
              programRunStop = PGM_WAITING;
              displayCalcErrorMessage(ERROR_SOLVER_ABORT, REGISTER_T);
              scanAborted = true;
              break;
            }
            if(!loDone) {
              if(!realCompareLessThan(scanLimit, ss)) {                             // low bound reached the floor
                loDone = true;
              }
              else {
                _executeSolverReal(variable, ss, mm, NULL);                         // f at the low bound
                scanSamples++;
                if(lastErrorCode == ERROR_NONE && !realIsSpecial(mm)) {
                  if(loPrevDefined && (realIsNegative(mm) != realIsNegative(scanFprev))) {
                    realCopy(ss, bb);                                               // the current sample is the lower end of the bracket
                    realCopy(mm, fbb);
                    realCopy(scanPrev, aa);
                    realCopy(scanFprev, faa);
                    realCopy(aa, bb1);
                    realCopy(faa, fbb1);
                    extendRange = false;
                    scanBracketed = true;
                  }
                  else {
                    realCopy(ss, scanPrev);                                         // the current sample becomes the previous sample
                    realCopy(mm, scanFprev);
                    loPrevDefined = true;
                  }
                }
                else {
                  lastErrorCode = ERROR_NONE;
                  loPrevDefined = false;
                }
                realDivide(ss, bracketWidth, ss, &ctxtSolver);                      // the low bound descends by the stage step
              }
            }
            if(!hiDone && !scanBracketed && scanSamples < scanSampleLimit) {
              if(!realCompareLessThan(scanHiPos, scanHiLimit)) {                    // high bound reached the ceiling
                hiDone = true;
              }
              else {
                _executeSolverReal(variable, scanHiPos, mm, NULL);                  // f at the high bound
                scanSamples++;
                if(lastErrorCode == ERROR_NONE && !realIsSpecial(mm)) {
                  if(hiPrevDefined && (realIsNegative(mm) != realIsNegative(scanHiFprev))) {
                    realCopy(scanHiPrev, bb);                                       // the previous sample is the lower end of the bracket
                    realCopy(scanHiFprev, fbb);
                    realCopy(scanHiPos, aa);
                    realCopy(mm, faa);
                    realCopy(aa, bb1);
                    realCopy(faa, fbb1);
                    extendRange = false;
                    scanBracketed = true;
                  }
                  else {
                    realCopy(scanHiPos, scanHiPrev);                                // the current sample becomes the previous sample
                    realCopy(mm, scanHiFprev);
                    hiPrevDefined = true;
                  }
                }
                else {
                  lastErrorCode = ERROR_NONE;
                  hiPrevDefined = false;
                }
                realMultiply(scanHiPos, bracketWidth, scanHiPos, &ctxtSolver);      // the high bound ascends by the stage step
              }
            }
          }
        }
      }
    }

    #undef scanCentre
    #undef scanFcentre
    #undef scanPrev
    #undef scanFprev
    #undef scanLimit
    #undef scanHiPos
    #undef scanHiPrev
    #undef scanHiFprev
    #undef scanHiLimit

    realSetOne(tol1);                                                              // the scan used tol1 for its high bound: back to 1e-120 for the iteration
    tol1->exponent = -120;

    if(scanBracketed) {
      result = SOLVER_RESULT_NORMAL;
    }

    if(result == SOLVER_RESULT_BAD_GUESS) {
      realToReal34(fbb, resZ);
      realToReal34(bb1, resY);
      realToReal34(bb, resX);
      leaveSolver(was_inting);
      goto freeWork;
    }

    if(realCompareEqual(fbb, fbb1)) {
      if(getOutOfLevel >= 0) {             //try solve the originallyLevel problem by forcing the inputs marginally not equal, causing the originallyLevel flag not to be set.
        goto retryLevel;
      }
      else {
        originallyLevel = true;
      }
    }

    if(realCompareAbsLessThan(faa, fbb)) {
      realCopy(bb, tmp);
      realCopy(aa, bb);
      realCopy(tmp, aa);
      realCopy(tmp, bb1);
      realCopy(fbb, tmp);
      realCopy(faa, fbb);
      realCopy(tmp, faa);
      realCopy(tmp, fbb1);
    }

    if(realIsZero(faa) || realIsZero(fbb)) { // already is a root?
      leaveSolver(was_inting);
      real34SetZero(resZ);
      real34SetZero(resY);
      realToReal34(realIsZero(faa) ? aa : bb, resX);

      convertReal34ToReal34Register(resX, REGISTER_X);
      copySourceRegisterToDestRegister(REGISTER_X, variable);

      result = SOLVER_RESULT_NORMAL;
      goto freeWork;
    }




    if((variable == RESERVED_VARIABLE_CPERONA || variable == RESERVED_VARIABLE_PPERONA) && !scanBracketed) {   // the bracket search found no sign change within its sample budget: no root, so return without running the iteration
      leaveSolver(was_inting);
      realToReal34(fbb, resZ);
      realToReal34(bb1, resY);
      realToReal34(bb, resX);
      reallocateRegister(REGISTER_X, dtReal34, 0, amNone);
      real34Copy(resX, REGISTER_REAL34_DATA(REGISTER_X));
      copySourceRegisterToDestRegister(REGISTER_X, variable);
      result = SOLVER_RESULT_OTHER_FAILURE;
      goto freeWork;
    }

    // =========== ITERATION START =============
    do {

      #if (defined PC_BUILD) && ((defined SOLVERDEBUG) || (defined SOLVERDEBUG2))
        const char* methodName[] = {"BRENT", "NEWTON"};
        if(currentMethod == SOLVER_METHOD_NEWTON && newtonInitialized) {
          #if defined(OPTION_TVM_NEWTON)
            char str_x[200];
            realToString(newton_x, str_x);
            printf("Iter %-4d (%-6s)  x=%s\n", loop, methodName[currentMethod], str_x);
          #endif //OPTION_TVM_NEWTON
        }
        else {
          char str_a[200], str_b[200];
          #if defined(SOLVERDEBUG2)
            char str_fa[200], str_fb[200];
            realToString(faa, str_fa);
            realToString(fbb, str_fb);
          #endif
          realToString(aa, str_a);
          realToString(bb, str_b);

          printf("Iter %-4d (%-6s)  a=%-50s b=%s", loop, methodName[currentMethod], str_a, str_b);
          #if defined(SOLVERDEBUG2)
            printf("\n%65sfa=%-50s fb=%s", "", str_fa, str_fb);
          #endif
          printf("\n");
        }
      #endif // PC_BUILD && (SOLVERDEBUG || SOLVERDEBUG2)

      loop++;
      if(checkHalfSec()) {
        char ss[10];
        strcpy(ss, "Iter: ");
        ss[4] = currentMethod == SOLVER_METHOD_BRENT ? ':' : '=';
        if(progressHalfSecUpdate_Integer(timed, ss, loop, halfSec_clearZ, halfSec_clearT, halfSec_disp)) { //timed
          real34_t a34, b34, fa34, fb34;
          realToReal34(aa, &a34);
          realToReal34(bb, &b34);
          realToReal34(faa, &fa34);
          realToReal34(fbb, &fb34);
          _showProgress(&a34, &b34, &fa34, &fb34);
        }
      }

      if(exitKeyWaiting() || (programRunStop == PGM_WAITING)) {   // key/EXIT, or a nested engine already aborted (PGM_WAITING survives, lastErrorCode does not)
          progressHalfSecUpdate_Integer(force+1, "Interrupted Iter:", loop, halfSec_clearZ, halfSec_clearT, halfSec_disp);
          programRunStop = PGM_WAITING;
          displayCalcErrorMessage(ERROR_SOLVER_ABORT, REGISTER_T);
        break;
      }

      // No relative width test ends at a root at zero. The first time aa and bb have opposite signs, zero is sampled, and an exact zero there is the root.
      if(!zeroSampled && realIsNegative(aa) != realIsNegative(bb)) {
        const uint8_t errorCode = lastErrorCode;
        zeroSampled = true;
        realSetZero(ss);
        _executeSolverReal(variable, ss, tmp, NULL);
        lastErrorCode = errorCode;  // an error of the function at zero is discarded with the sample
        if(realIsZero(tmp)) {
          realSetZero(bb);
          fbIsAlmostZero = true;
          break;
        }
      }

      // pre-calculation
      if(realIsSpecial(bb2)) {
        realSubtract(bb, bb1, deltaB, &ctxtSolverHi);
      }
      else {
        realSubtract(bb1, bb2, deltaB, &ctxtSolverHi);
      }
      realSetPositiveSign(deltaB);

      _linearInterpolation(aa, bb, faa, fbb, NULL, secantSlopeA, &ctxtSolverHi);

      // interpolation
      if(!(realCompareEqual(faa, fbb) || realCompareEqual(faa, fbb1) || realCompareEqual(fbb, fbb1))) { // inverse quadratic interpolation
        _linearInterpolation(bb, bb1, fbb, fbb1, NULL, secantSlopeB, &ctxtSolverHi);
        _inverseQuadraticInterpolation(aa, bb, bb1, faa, fbb, fbb1, ss, &ctxtSolverHi);
      }
      else { // linear interpolation
        _linearInterpolation(bb, bb1, fbb, fbb1, ss, secantSlopeB, &ctxtSolverHi);
      }

      realSubtract(ss, bb, smb, &ctxtSolverHi);
      realMultiply(smb, const_2, smb, &ctxtSolverHi);
      realSetPositiveSign(smb);


      realSubtract(bb, bb1, bracketWidth, &ctxtSolver);
      realSetPositiveSign(bracketWidth);

      if(currentMethod != SOLVER_METHOD_NEWTON || !newtonInitialized) {
        // bisection
        realAdd(aa, bb, mm, &ctxtSolver);
        realMultiply(mm, const_1on2, mm, &ctxtSolver);
      }


      #if defined(OPTION_TVM_NEWTON)
      // Method selection: switch to Newton when bracket is tight enough (relative)
      if((currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) &&
         (variable == RESERVED_VARIABLE_IPONA ||
          variable == RESERVED_VARIABLE_NPPER ||
          variable == RESERVED_VARIABLE_PV ||
          variable == RESERVED_VARIABLE_PMT ||
          variable == RESERVED_VARIABLE_FV) &&
         currentMethod != SOLVER_METHOD_NEWTON && loop >= 5) {

        // Check relative bracket width: |bb - aa| / |bb| < see below %
        realSubtract(bb, aa, fullBracket, &ctxtSolver);
        realSetPositiveSign(fullBracket);
        realDivide(fullBracket, bb, relativeWidth, &ctxtSolver);
        realSetPositiveSign(relativeWidth);

        // Hand off to Newton when bracket is tight enough:
        // Path 1 (bb >= -25): Normal case - use relative bracket width
        //   - Condition A: Very tight bracket (<= 10% relative)
        //   - Condition B: Moderate bracket (<= 1000% relative) AND tiny residual (<= 1e-10)
        // Path 2 (bb < -25): Near-zero root - use absolute bracket width
        //   - Absolute bracket must be <= 1e-35
        bool_t handoff = false;
        if(realGetExponentComp(bb) >= -25) {
          // Normal case: use relative width
          if(realGetExponentComp(relativeWidth) <= -2) {
            handoff = true;  // Very tight relative bracket (<= 10%)
          }
          else if(realGetExponentComp(relativeWidth) <= 1 && realGetExponentComp(fbb) <= -10) {
            handoff = true;  // Moderate bracket (<= 1000%) + tiny residual
          }
        }
        else {
          // Near-zero root (bb < -25): use absolute bracket
          if(realGetExponentComp(bracketWidth) <= -35) {
            handoff = true;  // Absolute bracket tight enough for Newton
          }
        }

        //printf("realGetExponent(relativeWidth) = %d  realGetExponent(fbb)= %d handoff = %d\n",realGetExponent(relativeWidth), realGetExponent(fbb), handoff);
        if(handoff && !newtonDisabled) {
          currentMethod = SOLVER_METHOD_NEWTON;
          realCopy(bb, newton_x);  // Use best point (smallest residual), not midpoint
          newtonInitialized = true;
        }
      }


      // next point - select based on current method
      if(currentMethod == SOLVER_METHOD_NEWTON && newtonInitialized) {
        // Newton step: x_new = x - f(x)/f'(x)
        realCopy(newton_x, newton_trial);
        _executeSolverReal(variable, newton_trial, newton_fx, newton_deriv);

        // Check for Newton failure conditions
        if(realIsZero(newton_deriv) || realIsSpecial(newton_fx)) {
          currentMethod = SOLVER_METHOD_BRENT;
          newtonInitialized = false;
          bp1 = mm;  // Fall back to bisection
        }
        else {
          realDivide(newton_fx, newton_deriv, newton_step, &ctxtSolver);
          realSubtract(newton_x, newton_step, newton_x, &ctxtSolver);
          newton_iter_count++;
          if(newton_iter_count > 12) {
            // Newton oscillating at precision limit - accept current best and exit
            realToReal34(newton_fx, resZ);
            realToReal34(newton_x, resY);
            realToReal34(newton_x, resX);
            convertReal34ToReal34Register(resX, REGISTER_X);
            copySourceRegisterToDestRegister(REGISTER_X, variable);
            --engineNestingDepth;
            if((--currentSolverNestingDepth) == 0) {
              clearSystemFlag(FLAG_SOLVING);
            }
            first_newton_iter = true;
            result = SOLVER_RESULT_NORMAL;
            goto freeWork;
          }

          // Evaluate f at new point for convergence check
          realCopy(newton_x, newton_trial);
          _executeSolverReal(variable, newton_trial, newton_fx, NULL);
          bp1 = newton_x;
        }
      }
      else
      #endif //OPTION_TVM_NEWTON

      {
        if(extendRange) {
          realSubtract(bb, aa, tmp, &ctxtSolver);
          realMultiply(tmp, originallyLevel && loop > 100 && !(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) && !graphAccActive ? const_1e32 : const_2, tmp, &ctxtSolver);
          realAdd(bb, tmp, ss, &ctxtSolver);  // Use ss instead of b
          bp1 = ss;
        }
        else if(realCompareEqual(bb, ss)) {
          bp1 = mm;
        }
        else if(((realCompareLessThan(aa, ss) && realCompareLessThan(ss, bb)) ||
                 (realCompareLessThan(bb, ss) && realCompareLessThan(ss, aa))) &&
                realCompareLessThan(smb, deltaB)) {
          bp1 = ss;
        }
        else {
          bp1 = mm;
        }
      }


      // calculation
      _executeSolverReal(variable, bp1, fbp1, NULL);

      // An extended point outside the domain of the function comes back towards bb by half the distance until the function has a value there: LN(X) from 2 and 3 extends to 0.
      while(extendRange && realIsSpecial(fbp1) && !realIsSpecial(bp1) && halvings < 60 && lastErrorCode != ERROR_SOLVER_ABORT && programRunStop != PGM_WAITING
            && !(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) && !graphAccActive) {
        halvings++;
        lastErrorCode = ERROR_NONE;
        realAdd(bb, bp1, bp1, &ctxtSolver);
        realMultiply(bp1, const_1on2, bp1, &ctxtSolver);
        _executeSolverReal(variable, bp1, fbp1, NULL);
      }

      #if defined(OPTION_TVM_NEWTON)
      // Newton convergence check and divergence detection
        if(currentMethod == SOLVER_METHOD_NEWTON && newtonInitialized) {
          if(newton_polish_mode) {
            newton_polish_count++;
            if(newton_polish_count > 2) {
              // Polish complete: one Newton step was taken, now compare against saved Brent result and keep better
              newton_polish_mode = false;
              if(realCompareAbsLessThan(fbp1, fbb)) {
                // Newton improved - use Newton's result
                realToReal34(fbp1, resZ);
                realToReal34(newton_x, resY);
                realToReal34(newton_x, resX);
                convertReal34ToReal34Register(resX, REGISTER_X);
                copySourceRegisterToDestRegister(REGISTER_X, variable);
                --engineNestingDepth;
                if((--currentSolverNestingDepth) == 0) {
                  clearSystemFlag(FLAG_SOLVING);
                }
                result = SOLVER_RESULT_NORMAL;
                goto freeWork;
              }
              else {
                // Newton made it worse - revert to Brent's saved result
                realToReal34(brent_best_fx, resZ);
                realToReal34(brent_best_x, resY);
                realToReal34(brent_best_x, resX);
                convertReal34ToReal34Register(resX, REGISTER_X);
                copySourceRegisterToDestRegister(REGISTER_X, variable);
                --engineNestingDepth;
                if((--currentSolverNestingDepth) == 0) {
                  clearSystemFlag(FLAG_SOLVING);
                }
                result = SOLVER_RESULT_NORMAL;
                goto freeWork;
              }
            }
          }


        // Is Newton diverging
        if(!first_newton_iter && realCompareAbsLessThan(prev_fx, fbp1)) {
          // got worse - fall back to Brent permanently
          currentMethod = SOLVER_METHOD_BRENT;
          newtonInitialized = false;
          newtonDisabled = true;
          newton_iter_count = 0;
          first_newton_iter = true;
          stall_count = 0;
        }
        else if(!first_newton_iter && realCompareEqual(newton_x, prev_x)) {
          // x stopped changing - is it converged or stalled?
          realSetOne(tol_converged);
          tol_converged->exponent = -37;

          if(realCompareAbsLessThan(fbp1, tol_converged)) {
            // Converged - exit now
            realToReal34(fbp1, resZ);
            realToReal34(newton_x, resY);
            realToReal34(newton_x, resX);
            convertReal34ToReal34Register(resX, REGISTER_X);
            copySourceRegisterToDestRegister(REGISTER_X, variable);
            --engineNestingDepth;
            if((--currentSolverNestingDepth) == 0) {
              clearSystemFlag(FLAG_SOLVING);
            }
            first_newton_iter = true;
            stall_count = 0;
            result = SOLVER_RESULT_NORMAL;
            goto freeWork;
          }
          else {
            // Real stall - residual still large
            stall_count++;
            if(stall_count >= 3) {
              currentMethod = SOLVER_METHOD_BRENT;
              newtonInitialized = false;
              first_newton_iter = true;
              stall_count = 0;
            }
          }
        }
        else {
          // Save current residual for next iteration
          realCopy(fbp1, prev_fx);
          realCopy(newton_x, prev_x);
          stall_count = 0;
          // Check convergence only if Newton has actually run
          if(!first_newton_iter && realCompareAbsLessThan(fbp1, tolAlmostZero)) {
            realToReal34(fbp1, resZ);
            realToReal34(newton_x, resY);
            realToReal34(newton_x, resX);
            convertReal34ToReal34Register(resX, REGISTER_X);
            copySourceRegisterToDestRegister(REGISTER_X, variable);
            --engineNestingDepth;
            if((--currentSolverNestingDepth) == 0) {
              clearSystemFlag(FLAG_SOLVING);
            }
            first_newton_iter = true;  // Reset for next solve
            #if (defined PC_BUILD) && (defined SOLVERDEBUG2)
              printf("  Newton end Iter %d (%s)  ", loop, methodName[currentMethod]);
              printRealToConsole(newton_x, "x=", "\n");
            #endif
            result = SOLVER_RESULT_NORMAL;
            goto freeWork;
          }
          first_newton_iter = false;  // Mark that Newton has now run
        }
      }
      #endif //OPTION_TVM_NEWTON


      // Calculate convergence flags (needed for exit conditions)
      bool_t bb_bb1_converged;
      if((currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) || graphAccActive) {
        bb_bb1_converged = WP34S_RelativeError(bb, bb1, tolExponent, &ctxtSolver);
      }
      else if(realCompareAbsLessThan(bb, bb1)) {
        bb_bb1_converged = WP34S_RelativeError(bb1, bb, tolExponent, &ctxtSolver);
      }
      else {
        bb_bb1_converged = WP34S_RelativeError(bb, bb1, tolExponent, &ctxtSolver);
      }
      bool_t b1_b2_Equal = realCompareEqual(bb1, bb2);
      bool_t b_b1_Equal  = realCompareEqual(bb,  bb1);

      // Bracket update - only for Brent method
      if(currentMethod != SOLVER_METHOD_NEWTON || !newtonInitialized) {
        // Continue Brent
        if(extendRange && (realIsNegative(secantSlopeA) != realIsNegative(secantSlopeB)) && !realIsZero(secantSlopeA) && !realIsZero(secantSlopeB)) {
          extendRange = false;
          extremum = (realIsNegative(fbb) == realIsNegative(fbp1));
        }

        if(!realIsSpecial(bp1) && !realIsSpecial(fbp1)) {
          if(extendRange) {
            if((realIsNegative(fbb) != realIsNegative(fbp1)) || (realIsNegative(fbb) != realIsNegative(faa))) {
              extendRange = false;
              originallyLevel = false;
            }
            if((realIsNegative(faa) == realIsNegative(fbp1)) && realCompareAbsLessThan(fbb, fbp1)) {
              extendRange = false;
              originallyLevel = false;
              extremum = true;
            }
          }
          else if(realIsNegative(faa) == realIsNegative(fbp1)) {
            realCopy(bb, aa);
            realCopy(fbb, faa);
          }
          else {
            extendRange = false;
            extremum = false;
            if(!realCompareEqual(fbb, faa)) {
              originallyLevel = false;
            }
          }

          if(realCompareAbsLessThan(faa, fbp1)) {
            realCopy(bp1, tmp);
            realCopy(aa, bp1);
            realCopy(tmp, aa);
            realCopy(fbp1, tmp);
            realCopy(faa, fbp1);
            realCopy(tmp, faa);
            realCopy(aa, bb);
            realCopy(faa, fbb);
          }

          if(bp1 == ss) {
            realSetNaN(bb2);
          }
          else {
            realCopy(bb1, bb2);
          }
          realCopy(bb, bb1);
          realCopy(fbb, fbb1);
          realCopy(bp1, bb);
          realCopy(fbp1, fbb);
          //printRealToConsole(bb1, "PP: &b1=", "  ");
          //printRealToConsole(bb, "&b=", "\n");
        }

        else if(originallyLevel && (realIsInfinite(bb) || realIsInfinite(aa))) {
          result = SOLVER_RESULT_CONSTANT;
        }
        else if(extendRange) {
          extendRange = false;
          originallyLevel = false;
          extremum = true;
        }
        else if(realIsNegative(faa) != realIsNegative(fbb)) {
          result = SOLVER_RESULT_SIGN_REVERSAL;
        }
        else {
          result = SOLVER_RESULT_EXTREMUM;
        }


        // Stricter residual tolerance near zero
        if((currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) || graphAccActive) {
          fbIsAlmostZero = realCompareAbsLessThan(fbb, realCompareAbsLessThan(bb, const_1e_16) ? tol1 : tolAlmostZero);
        }
        else {
          fbIsAlmostZero = realIsZero(fbb);
        }

        //printf("\nSOLVER_RESULT_NORMAL:%i\n",result == SOLVER_RESULT_NORMAL);
        //printf("   bb_bb1_converged:%i b1_b2_Equal:%i b_b1_Equal:%i originallyLevel:%i, extremum=%d\n", bb_bb1_converged, b1_b2_Equal, b_b1_Equal, originallyLevel, extremum);
        //printRealToConsole(bb, "  bb=", " ");
        //printRealToConsole(fbb, "fbb=", " ");
        //printRealToConsole(tolAlmostZero, "tolAlmostZero=", "\n");

        if(result != SOLVER_RESULT_NORMAL) {
          break;
        }
      }

      bool_t positionConverged = bb_bb1_converged;
      if(!(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) && !graphAccActive && !extendRange) {
        if(realCompareAbsLessThan(bb, aa)) {
          positionConverged = WP34S_RelativeError(aa, bb, tolExponent, &ctxtSolver);
        }
        else {
          positionConverged = WP34S_RelativeError(bb, aa, tolExponent, &ctxtSolver);
        }
      }


      // End conditions

      if( (!realIsSpecial(bb2) && b1_b2_Equal ) &&
        ( (extendRange || positionConverged) || extremum )  ) {
        #if (defined OPTION_TVM_NEWTON) && (defined PC_BUILD) && (defined SOLVERDEBUG2)
          printf("  Exit via first end-condition, newton_polish_mode=%d\n", newton_polish_mode);
        #endif

        break;
      }
      if(!originallyLevel && ((!extendRange && positionConverged) ||
          (((currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) || graphAccActive) && b_b1_Equal) || fbIsAlmostZero) ) {
        #if defined(OPTION_TVM_NEWTON)
          if(currentMethod == SOLVER_METHOD_BRENT &&
             (currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) &&
             (variable == RESERVED_VARIABLE_IPONA ||
              variable == RESERVED_VARIABLE_NPPER ||
              variable == RESERVED_VARIABLE_PV ||
              variable == RESERVED_VARIABLE_PMT ||
              variable == RESERVED_VARIABLE_FV)) {
            currentMethod = SOLVER_METHOD_NEWTON;
            realCopy(bb, newton_x);
            newtonInitialized = true;
            newton_polish_mode = true;
            newton_polish_count = 0;
            // Save Brent's best result before polish in case Newton makes it worse
            realCopy(bb, brent_best_x);
            realCopy(fbb, brent_best_fx);
            // Don't break - do Newton polish

            }
            else if(newton_polish_mode && newton_polish_count > 0) {
            // Polish done - compare Newton result against saved Brent result
            newton_polish_mode = false;
            newton_polish_count = 0;
            if(realCompareAbsLessThan(fbp1, brent_best_fx)) {
              // Newton improved - use Newton's result
              realToReal34(fbp1, resZ);
              realToReal34(newton_x, resY);
              realToReal34(newton_x, resX);
            }
            else {
              // Newton made it worse - revert to saved Brent result
              realToReal34(brent_best_fx, resZ);
              realToReal34(brent_best_x, resY);
              realToReal34(brent_best_x, resX);
            }
            goto solver_polish_exit;

          }
          else {
            break;
          }
        #else
          break;
        #endif // OPTION_TVM_NEWTON
      }
      if(originallyLevel && !(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) && !graphAccActive && !realIsSpecial(bb) && realGetExponent(bb) > 6100) {
        result = SOLVER_RESULT_CONSTANT;                         // one value from the guesses to the end of the range of real34
        break;
      }
      if(loop > (currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION ? 2000 : 10000)) {
        result = SOLVER_RESULT_OTHER_FAILURE;
        break;
      }

    } while(true);
   //==== ITER END ====




    #if (defined PC_BUILD) && (defined SOLVERDEBUG)
      printf("Ended iter %d  ", loop);
      printRealToConsole(aa, "a=", " ");
      printRealToConsole(bb, "b=", "\n");
    #endif

    _executeSolverReal(variable, bb, tmp, NULL);
    realToReal34(tmp, resZ);
    realToReal34(bb1, resY);
    realToReal34(bb, resX);
    convertReal34ToReal34Register(resX, REGISTER_X);
    copySourceRegisterToDestRegister(REGISTER_X, variable);
    goto solver_final_print;


#if defined(OPTION_TVM_NEWTON)
    solver_polish_exit:
#endif //OPTION_TVM_NEWTON

    convertReal34ToReal34Register(resX, REGISTER_X);
    copySourceRegisterToDestRegister(REGISTER_X, variable);

solver_final_print:;
    #if (defined PC_BUILD) && ((defined SOLVERDEBUG) || (defined SOLVERDEBUG2))
      printReal34ToConsole(REGISTER_REAL34_DATA(REGISTER_X), "Final real34  =", "\n");
    #endif


    if((extendRange && !originallyLevel) || extremum) {
      result = SOLVER_RESULT_EXTREMUM;
    }

    _leaveSolverLevel(was_inting);

    if(fbIsAlmostZero) {  //    if(real34IsZero(&fb)) {
      result = SOLVER_RESULT_NORMAL;
    }

    if(result == SOLVER_RESULT_EXTREMUM) { // Check if the result is really an extremum
      bool_t retainSolvingFlag = getSystemFlag(FLAG_SOLVING);
      setSystemFlag(FLAG_SOLVING);
      realCopy(minBracketSpacing, tmp);
      while(true) {
        real34ToReal(resX, resXr);
        real34ToReal(resZ, resZr);
        realAdd(resXr, tmp, aa, &ctxtSolver);
        realSubtract(resXr, tmp, bb, &ctxtSolver);
        _executeSolverReal(variable, aa, faa, NULL);
        _executeSolverReal(variable, bb, fbb, NULL);
        realSubtract(faa, resZr, faa, &ctxtSolver);
        realSubtract(fbb, resZr, fbb, &ctxtSolver);
        if(realIsSpecial(faa) || realIsSpecial(fbb)) {
          result = SOLVER_RESULT_OTHER_FAILURE;
          break;
        }
        else if((currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) && (realIsSpecial(aa) || realIsSpecial(bb))) { // terminate the TVM solver to avoid possible infinite loop
          result = SOLVER_RESULT_CONSTANT;
          break;
        }
        else if(realIsZero(faa) || realIsZero(fbb)) {
          realMultiply(tmp, const_100, tmp, &ctxtSolver);
        }
        else if(realIsNegative(faa) == realIsNegative(fbb)) { // true extremum
          break;
        }
        else { // not an extremum
          result = SOLVER_RESULT_OTHER_FAILURE;
          break;
        }
      }
      if(!retainSolvingFlag) {
        clearSystemFlag(FLAG_SOLVING);
      }
    }
    --engineNestingDepth;                                        // after the extremum check above, which re-runs the user program

    if(result == SOLVER_RESULT_NORMAL && real34IsInfinite(REGISTER_REAL34_DATA(variable)) && extendRange && real34IsZero(resZ)) {
      result = SOLVER_RESULT_CONSTANT;
    }

    real34ToReal(resZ, resZr);
    if(result == SOLVER_RESULT_NORMAL && !(currentSolverStatus & SOLVER_STATUS_TVM_APPLICATION) && !realIsZero(poleLimit) && realCompareAbsLessThan(poleLimit, resZr)) {
      result = SOLVER_RESULT_SIGN_REVERSAL;                      // the sign changes at a pole, tan(x) at 90 degrees
    }

    if(lastErrorCode == ERROR_SOLVER_ABORT) {
      result = SOLVER_RESULT_ABORTED;
    }

freeWork:
    WORK_BLOCK_FREE;
    setRoundingMode(userRoundingMode);
    return result;
}
