"""fix416b.py <tree> [env] : adds the memory reserve to a tree that has the changes of fix416.py. With env, the reserve is active only with FIX416V set."""
import sys

tree = sys.argv[1]
env = 'getenv("FIX416V") != NULL && ' if len(sys.argv) > 2 else ""


def change(name, old, new):
    path = tree + "/" + name
    text = open(path, encoding="utf-8").read()
    if text.count(old) != 1:
        sys.exit(name + ": the text to replace occurs " + str(text.count(old)) + " times")
    open(path, "w", encoding="utf-8").write(text.replace(old, new))


change("src/c47/defines.h", "#define CONFIG_SIZE_IN_BLOCKS                  TO_BLOCKS(sizeof(dtConfigDescriptor_t))",
       """#define RAM_RESERVE_IN_BLOCKS                    128 // XEQ and LocR in a program leave one free region of this size, for the registers that the next steps change
#define CONFIG_SIZE_IN_BLOCKS                  TO_BLOCKS(sizeof(dtConfigDescriptor_t))""")
if env:
    change("src/c47/programming/lblGtoXeq.c", "    currentSubroutineLevelData = allocC47Blocks(3);\n    if(currentSubroutineLevelData) {\n      oldCurrent",
           "    currentSubroutineLevelData = (getenv(\"FIX416V\") == NULL || isMemoryBlockAvailable(RAM_RESERVE_IN_BLOCKS, 1, 0.0f)) ? allocC47Blocks(3) : NULL;\n    if(currentSubroutineLevelData) {\n      oldCurrent")
else:
    change("src/c47/programming/lblGtoXeq.c", "    currentSubroutineLevelData = allocC47Blocks(3);\n    if(currentSubroutineLevelData) {\n      oldCurrent",
           "    currentSubroutineLevelData = isMemoryBlockAvailable(RAM_RESERVE_IN_BLOCKS, 1, 0.0f) ? allocC47Blocks(3) : NULL;\n    if(currentSubroutineLevelData) {\n      oldCurrent")
change("src/c47/registers.c", """static bool_t initLocalRegisters(calcRegister_t r) {
  bool_t isMemIssue = false;

""", """static bool_t initLocalRegisters(calcRegister_t r) {
  bool_t isMemIssue = false;

  if(""" + env + """!isMemoryBlockAvailable(RAM_RESERVE_IN_BLOCKS, 1, 0.0f)) {
    return true;
  }

""")
print("changed")
