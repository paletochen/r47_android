"""fix416c.py <tree> [refuse] [text] [probe] : error 78, Repack RAM, before the table of free regions is full, and no restart when it is full.
A tree that has the change already only gets the variants. They exist for the tests:
refuse: reallocateRegister returns false and the register is unchanged. Without it the register is changed, then the program stops.
text: the error is set with displayCalcErrorMessage, which writes the message in tmpString.
probe: prints every new maximum of the number of free regions, simulator only."""
import sys

tree = sys.argv[1]
options = sys.argv[2:]

ERROR = """      lastErrorCode = ERROR_REPACK_RAM;  // displayCalcErrorMessage writes tmpString, which can contain the new value of a register
      errorMessageRegisterLine = ERR_REGISTER_LINE;
"""
TEXT = "      displayCalcErrorMessage(ERROR_REPACK_RAM, ERR_REGISTER_LINE);\n"


def change(name, old, new, count=1):
    path = tree + "/" + name
    text = open(path, encoding="utf-8").read()
    if text.count(old) != count:
        sys.exit(name + ": the text to replace occurs " + str(text.count(old)) + " times")
    open(path, "w", encoding="utf-8").write(text.replace(old, new))


if "FREE_REGIONS_RESERVE" not in open(tree + "/src/c47/defines.h", encoding="utf-8").read():
    change("src/c47/defines.h", "#endif // (DMCP_BUILD && OLD_HW) || SIM_DM42_RAM\n",
           """#endif // (DMCP_BUILD && OLD_HW) || SIM_DM42_RAM
#define FREE_REGIONS_RESERVE                      10 // A register change that leaves no more free entries than this displays ERROR_REPACK_RAM
""")
    change("src/c47/registers.c", """      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      return false;
    }
    freeRegisterData(regist);
""", """      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      return false;
    }
    if(numberOfFreeMemoryRegions >= MAX_FREE_REGIONS - FREE_REGIONS_RESERVE) {  // The register is changed all the same: most callers write the new value without a test of the result
""" + ERROR + """    }
    freeRegisterData(regist);
""")
    change("src/c47/core/freeList.c", """      #if defined(DMCP_BUILD)
        backToSystem(NOPARAM);
      #else // !DMCP_BUILD
        printf("\\n****""", """      #if !defined(DMCP_BUILD)
        printf("\\n****""", 2)
    change("src/c47/core/freeList.c", """        exit(-2);
      #endif // DMCP_BUILD
    }
""", """      #endif // !DMCP_BUILD
""" + ERROR + """      return;  // The released blocks stay unused until a RESET
    }
""", 2)

if "refuse" in options:
    change("src/c47/registers.c", ERROR, ERROR + "      return false;\n")
if "text" in options:
    change("src/c47/registers.c", ERROR, TEXT)
    change("src/c47/core/freeList.c", ERROR, TEXT, 2)
if "probe" in options:
    change("src/c47/core/freeList.c", "    numberOfFreeMemoryRegions++;\n", """    numberOfFreeMemoryRegions++;
    {
      extern int32_t mostFreeRegions;
      if(numberOfFreeMemoryRegions > mostFreeRegions) {
        mostFreeRegions = numberOfFreeMemoryRegions;
        printf("PROBE regions %d\\n", (int)mostFreeRegions);
      }
    }
""", 2)
    change("src/c47/core/freeList.c", '#include "c47.h"\n', '#include "c47.h"\n\nint32_t mostFreeRegions = 1;\n')
print("changed")
