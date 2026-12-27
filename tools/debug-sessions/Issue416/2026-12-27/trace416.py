"""trace416.py <tree> : records every change of the block pool in a simulator, to the file of the variable MEMTRACE.
Line: operation, block address, blocks, number of free regions, program step, function, its caller.
Operation: A allocated, F released, M and O the new and the old block of a reallocation, R reduced."""
import sys

p = sys.argv[1] + "/src/c47/memory.c"
t = open(p, encoding="utf-8").read()


def change(old, new):
    global t
    assert t.count(old) == 1, (t.count(old), old)
    t = t.replace(old, new)


def record(operation, pointer, size):
    return "tr('%s', %s, %s, __builtin_return_address(0), __builtin_return_address(1));\n" % (operation, pointer, size)


change('#include "c47.h"\n', '''#include "c47.h"

#include <dlfcn.h>
static void tr(char k, void *p, size_t n, void *r, void *r2) {
  static FILE *f = NULL;
  Dl_info i = {0}, j = {0};
  if(getenv("MEMTRACE") == NULL) {
    return;
  }
  if(f == NULL) {
    f = fopen(getenv("MEMTRACE"), "w");
    setvbuf(f, NULL, _IOLBF, 0);
  }
  dladdr(r, &i);
  dladdr(r2, &j);
  fprintf(f, "%c %u %zu regions %d step %u %s < %s\\n", k, p == NULL ? 65535u : (unsigned)TO_C47MEMPTR(p), n, numberOfFreeMemoryRegions, currentLocalStepNumber, i.dli_sname ? i.dli_sname : "?", j.dli_sname ? j.dli_sname : "?");
}
''')
s = "  void *allocated = freeListAlloc(sizeInBlocks);\n"
change(s, s + "  " + record("A", "allocated", "sizeInBlocks"))
s = "  c47MemInBlocks -= sizeInBlocks;\n\n"
change(s, "  c47MemInBlocks -= sizeInBlocks;\n  " + record("F", "pcMemPtr", "sizeInBlocks") + "\n")
s = "  if(allocated) {\n    c47MemInBlocks += newSizeInBlocks - oldSizeInBlocks;\n"
change(s, "  if(allocated) {\n    " + record("M", "allocated", "newSizeInBlocks") + "    " + record("O", "pcMemPtr", "oldSizeInBlocks")
       + "    c47MemInBlocks += newSizeInBlocks - oldSizeInBlocks;\n")
s = "  freeListReduce(pcMemPtr, oldSizeInBlocks, newSizeInBlocks);\n"
change(s, s + "  " + record("R", "pcMemPtr", "newSizeInBlocks"))
open(p, "w", encoding="utf-8").write(t)
print("changed")
