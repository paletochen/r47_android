"""fix416.py <tree> : applies the three changes of issue 416 to a tree, without probes."""
import sys

tree = sys.argv[1]


def change(name, old, new):
    path = tree + "/" + name
    text = open(path, encoding="utf-8").read()
    if text.count(old) != 1:
        sys.exit(name + ": the text to replace occurs " + str(text.count(old)) + " times")
    open(path, "w", encoding="utf-8").write(text.replace(old, new))


change("src/c47/stack.c", "void liftStack(void) {\n", """void liftStack(void) {
  if(!isMemoryBlockAvailable(REAL34_SIZE_IN_BLOCKS, 1, 0.0f)) {
    displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
    return;
  }
""")
change("src/c47/programming/lblGtoXeq.c", """      currentSubroutineLevelData = oldCurrentSubroutineLevelData;
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
""", """      currentSubroutineLevelData = oldCurrentSubroutineLevelData;
      allSubroutineLevels.numberOfSubroutineLevels -= 1;
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
""")
change("src/c47/programming/lblGtoXeq.c", """  if(programRunStop != PGM_RUNNING) {
    entryStatus &= 0xfe;
  }
  if(!nestedEngine) {
""", """  if(lastErrorCode == ERROR_RAM_FULL && !nestedEngine && engineNestingDepth == 0) {
    // The return levels are released, so that memory is available again. The program stays at the step of the error.
    uint16_t origLocalStepNumber = currentLocalStepNumber;
    uint16_t origProgramNumber = currentProgramNumber;
    uint8_t *origStep = currentStep;
    while(currentSubroutineLevel > 0) {
      fnReturn(0);
    }
    cleanLocalFlagsAndRegisters();
    currentLocalStepNumber = origLocalStepNumber;
    currentProgramNumber = origProgramNumber;
    currentStep = origStep;
  }
  if(programRunStop != PGM_RUNNING) {
    entryStatus &= 0xfe;
  }
  if(!nestedEngine) {
""")
print("changed")
