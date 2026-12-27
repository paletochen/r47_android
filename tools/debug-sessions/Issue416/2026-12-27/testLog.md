# Issue 416 test log, 2026-12-27

Issue 416, opened 2024-02-17: `1200. XEQ Fact`, a recursive program, fills the memory and ends in a segmentation fault. https://gitlab.com/rpncalculators/c43/-/issues/416

## Contents

- [Calculator procedure](#calculator-procedure)
- [Set-up](#set-up)
- Tests, in the table
- [Open](#open)
- [Files](#files)

| Test                | Subject                                   | Run on              | Outcome                                                                                                               |
|---------------------|-------------------------------------------|---------------------|-----------------------------------------------------------------------------------------------------------------------|
| [Test 1](#test-1)   | Recursion until the memory is full        | Simulator           | **DEEPL FAILED: segmentation fault.** 1200 levels are correct.                                                        |
| [Test 2](#test-2)   | The other open crash issues, first look   | Simulator           | 327, 399, 408 and 516 did not crash in the one case run for each.                                                     |
| [Test 3](#test-3)   | The crashing line in DEEPL                | Simulator           | Screen refresh reads a stack register with a null data pointer.                                                       |
| [Test 4](#test-4)   | The function that leaves the null pointer | Simulator           | `liftStack`. With a check there, the run stops with an error.                                                         |
| [Test 5](#test-5)   | The calculator after that error           | Simulator           | **FAILED.** The memory stays full and the calculator is unusable.                                                     |
| [Test 6](#test-6)   | The return levels released at the stop    | Simulator           | The calculator is usable and the memory is free again.                                                                |
| [Test 7](#test-7)   | Full memory at XEQ, and FactRec           | Simulator           | Correct with all three changes. Each of the three is needed.                                                          |
| [Test 8](#test-8)   | The DM42 image                            | Emulator            | DEEPL and DEEP: "RAM is full", no crash, usable, with and without the changes.                                        |
| [Test 9](#test-9)   | Eight leftovers on the DM42 image         | Emulator            | **Unusable in 2 of 8 without the changes.** 8 of 8 correct with them.                                                 |
| [Test 10](#test-10) | The three changes without probes          | Simulator           | Correct. Test suite: 126819 passed, 0 failed.                                                                         |
| [Test 11](#test-11) | Rehearsal of the calculator tests         | Simulator, emulator | **Unusable without the changes: PA simulator, PG DM42 image.** Correct with them.                                     |
| [Test 12](#test-12) | The calculator                            | DM42n               | **T416pre FAILED: unusable after PA.** T416post: all ten cases correct.                                               |
| [Test 13](#test-13) | The calculator, by keys                   | DM42                | **T416pre FAILED: PE and PG unusable, GMP out of memory at PA after PD. T416post FAILED: Hard Fault at PA after PD.** |
| [Test 14](#test-14) | The cause of the Hard Fault               | Simulator, 64 kB    | **Crash in PE and PG, in the function of the Hard Fault.** A 4-block result is written into 3 blocks.                 |
| [Test 15](#test-15) | A memory reserve at XEQ and LocR          | Simulator, 64 kB    | Correct in 18 of 19 programs. **DSTR ends the simulator, with and without the changes.**                              |
| [Test 16](#test-16) | T416b: suite and DM42 image               | Simulator, emulator | Correct: 42 after every case, DSTR included. Test suite: 126819 passed, 0 failed.                                     |
| [Test 17](#test-17) | T416b on the calculator, by keys          | DM42                | Correct: 42 after every case, PA after PD included.                                                                   |
| [Test 18](#test-18) | T416b on the calculator, by USB           | DM42n               | Correct in all ten cases.                                                                                             |
| [Test 19](#test-19) | Why DSTR ends the simulator               | Simulator           | Long integers are larger on the PC. 201 free regions, 7 with the size on the DM42.                                    |
| [Test 20](#test-20) | More than 50 free regions, HOLE           | Simulator, emulator | **The emulated DM42 restarts, with and without the changes.**                                                         |
| [Test 21](#test-21) | PE from other contents of the stack       | Emulator            | **T416pre: unusable after `1 ENTER`.** T416b: 42 from all five.                                                       |
| [Test 22](#test-22) | Both fixes in the work tree               | Simulator, emulator | Correct: 42 after every case. Test suite: 126819 passed, 0 failed.                                                    |
| [Test 23](#test-23) | Message before the table is full          | Simulator, 64 kB    | Correct: "Repack RAM", then SAVEST, RESET and LOADST give 42. **Two other forms of the fix FAILED.**                  |
| [Test 24](#test-24) | The number of spare entries               | Simulator           | 10 is sufficient. The recursion programs have at most 21 free regions on 64 kB, DSTR 44.                              |
| [Test 25](#test-25) | The message on the DM42 image             | Emulator            | Correct: no restart, 42 after LOADST. **The control restarts.**                                                       |
| [Test 26](#test-26) | All three fixes in the work tree          | Simulator, emulator | Correct. Test suite: 126819 passed, 0 failed.                                                                         |
| [Test 27](#test-27) | The message on the calculator, by keys    | DM42                | Correct: 42 after HOLE and after HOLR.                                                                                |

## Calculator procedure

T416pre is without the changes, T416post has the first fix, T416b has the first and the second fix. Build them as in Set-up.

DM42n, by USB:

1. Load `$D/T416pre/build.dmcp5/src/c47-dmcp5/C47.pg5`, set S.CON and T47 in the USB menu, run SAVEAUT. `bash $H/dm42n.sh T416pre` runs every case until one fails.
2. Restart the calculator, load the image of T416post or T416b in the same way and check S.CON and T47. `bash $H/dm42n.sh T416post` runs every case.

DM42, by keys:

1. Copy `C47.pgm` and `C47_qspi.bin` from `$D/T416pre/build.dmcp.p4/src/c47-dmcp/` and `$D/416/T416.p47` to the calculator. Load both images, then READP `T416.p47`.
2. XEQ PD, EXIT, then `41 ENTER`, then XEQ NOMV. X = 42 is correct. "RAM is full" at `41 ENTER` or at NOMV is the fault.
3. Where PD gives 42, repeat with PA, PB, PC, PE, PF, PG and PH until one fails.
4. Load both images of T416post, READP `T416.p47`, and run PA to PH in the same way. Each gives 42.
5. For T416b, run PD, PA, PE, PA, PG and PA without a reset, with step 2 after each.

## Set-up

Run every command from the repository root, in bash, after these lines:
```
H=tools/debug-sessions/Issue416/2026-12-27
D=build.sim.debug
bash $H/programs.sh
bash $H/build.sh T416probe t47asan t47dm42asan
bash $H/build.sh T416pre t47 dmcp dmcp5
bash $H/build.sh T416post t47 dmcp dmcp5
bash $H/build.sh T416b t47 dmcp dmcp5
bash $H/build.sh T416trace t47
```

| Id  | Target                                                        | Version   | Source                    |
|-----|---------------------------------------------------------------|-----------|---------------------------|
| A   | Simulator `./t47`, `make simc47 t47`                          | f08f45fc  | f08f45fccd                |
| B   | Simulator `$D/T416probe/t47asan`, AddressSanitizer            | T416probe | fcac5b0fff + `probe.diff` |
| C   | As B, with the memory of the DM42, `$D/T416probe/t47dm42asan` | T416probe | fcac5b0fff + `probe.diff` |
| E   | DM42 package 4 image                                          | T416pre   | fcac5b0fff                |
| F   | DM42 package 4 image                                          | T416post  | fcac5b0fff + `fix416.py`  |
| G   | Simulator `$D/T416post/t47`                                   | T416post  | as F                      |
| H   | DM42 package 4 image                                          | T416b     | F + `fix416b.py`          |
| I   | DM42n image                                                   | T416b     | as H                      |
| J   | Simulator `$D/T416trace/t47`, 200 free regions                | T416trace | H + `trace416.py`         |

- `probe.diff` contains the probes and all the changes. Each change is active only with its environment variable: `FIX416` the check in `liftStack`, `FIX416U` the release of the return levels, `FIX416C` the level count, `FIX416V` the reserve. `NONE=1` activates none.
- Run the suite with `make repeattest`. `make test` starts with `make clean`, which deletes the images and `t47` of that version.
- C has 16384 blocks and 50 free regions, the define `SIM_DM42_RAM`. In the current source `make t47dm42` builds this simulator without probes.
- `programs.sh` needs `./rejig`, built as in `tools/rejig/BUILD.md`.
- `build.sh` exports the commit to `build.sim.debug/<version>`, adds the changes and builds. It prints warnings, sizes and SHA-256. Build this repository once before, for the submodules and the GMP archive.
- The emulator is `tools/pgemu/pgemu.py`. It needs python3 with `unicorn` (`tools/pgemu/requirements.txt`). `PYTHON=<path>` selects another python3.
- Run the emulator, `serve` and `--remote` outside a sandbox.
- A rebuilt calculator image has another SHA-256. The GMP library stores the path of its build folder in the image, which can also change the size by a few bytes. In a DM42 image, constants are at other addresses after a rebuild. The SHA-256 values identify the images as tested, not a rebuild.
- The simulator and emulator tests were repeated from the files in this folder, with the results below.

<a id="test-1"></a>

## Test 1: recursion until the memory is full

- **Expected Outcome:** FactRec of 5 gives 120. A program that fills the memory stops with an error message, and the calculator remains usable.
- **Test Method:**
```
./t47 --reset -e 'readp res/PROGRAMS/FactRec.p47; nim 5; xeq FactRec; puts "F5=[reg X]"; nim 1200.; xeq FactRec; puts "F1200=[reg X]"'
./t47 --reset -e 'readp res/PROGRAMS/FactRec.p47; nim 20000.; xeq FactRec; puts "F=[reg X]"; mem#; mem#; puts "MEM1=[reg X]"'
./t47 --reset -e "readp $D/416/progs.p47; reg 05 0; xeq DEEP; puts \"R05=[reg 05]\"; mem#; mem#; puts \"MEM=[reg X]\""
./t47 --reset -e "readp $D/416/progs.p47; reg 05 0; xeq DEEPL; puts \"R05=[reg 05]\"; mem#; mem#; puts \"MEM=[reg X]\""
```
- **Measured Outcome:**

| Program         | Result                                                                                                   |
|-----------------|----------------------------------------------------------------------------------------------------------|
| FactRec, 5      | 120                                                                                                      |
| FactRec, 1200.  | 6.350789086345676712402622313586548E+3175, no crash                                                      |
| FactRec, 20000. | Out of memory: 20 bytes requested, 8 free. X = 12821. MEM# afterwards gives no value: no memory for undo |
| DEEP            | Out of memory at R05 = 21534. MEM# afterwards gives no value: no memory for undo                         |
| DEEPL           | **Segmentation fault, exit code 139**                                                                    |

- The simulator also reports "numberOfAllocatedMemoryRegions is >= MAX_ALLOCATED_REGIONS" in the last three. That table of 5000 entries exists in the simulator only.
- **Test Tool used:** t47 DSL.
- **Test Hardware, Software, Firmware, Version numbers:** A. Apple M3, macOS 15.7.3.

<a id="test-2"></a>

## Test 2: the other open crash issues, first look

- **Expected Outcome:** no crash. 408: AGM with a zero gives 0.
- **Test Method:**
```
./t47 --reset -e 'exitall; exitall; nim 7; puts "R=[reg X]"'
./t47 --reset -e 'readp build.sim.debug/416/progs.p47; pgmint NOMV; nim 1e-4; sto "ACC"; nim 2; sto "↑Lim"; nim 0; sto "↓Lim"; xeq "∫f d" "xx"; puts "I=[reg X]"'
./t47 --reset -e 'nim 0; nim 1; agm; puts "R=[reg X]"; nim 1; nim 0; agm; puts "R2=[reg X]"'
./t47 --reset -e 'reg X "sin(2+3"; eq.new; x.swap; enter; xeq {Calc f}'
./t47 --reset -e 'reg X "2+3)*4"; eq.new; x.swap; enter; xeq {Calc f}'
```
- **Measured Outcome:** 327: X = 7. 399: X = 3.99999998. 408: 0 and 0. 516: "parentheses mismatch!" for both formulas. No crash.
- 399 was reported from the PROG menu on the keyboard. That route was not run.
- **Test Tool used:** t47 DSL.
- **Test Hardware, Software, Firmware, Version numbers:** A.

<a id="test-3"></a>

## Test 3: the crashing line in DEEPL

- **Expected Outcome:** the call stack at the segmentation fault.
- **Test Method:** lldb could not attach to the process. The AddressSanitizer build gives the call stack:
```
bash $H/run.sh T416probe/t47asan deepl.t47 NONE=1
```
- **Measured Outcome:** exit code 134, read from address 0. Call stack: `decimal128ToNumber`, `real34ToDisplayString2`, `real34ToDisplayString`, `unitRealToDisplayString`, `_refreshRegisterLine`, `refreshRegisterLine`, `_refreshNormalScreen`, `refreshScreen`, `runProgram`, `fnExecute`.
- Messages before the crash: "OUT OF MEMORY, Memory claimed: 16 bytes, Fragmented free memory: 36 bytes", then "In function reallocateRegister: required 2 blocks for register #100".
- The crash occurs at the screen refresh after the program has stopped. A stack register has a null data pointer.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** B. Apple M3, macOS 15.7.3.

<a id="test-4"></a>

## Test 4: the function that leaves the null data pointer

- **Expected Outcome:** with the check off, `liftStack` leaves X with a null pointer and the run crashes. With the check on, the run stops with an error.
- **Test Method:** a probe and a check in `liftStack`, the check active only with `FIX416`:
```
bash $H/run.sh T416probe/t47asan deepl.t47 NONE=1
bash $H/run.sh T416probe/t47asan deepl.t47 FIX416=1
```
- **Measured Outcome:**

| Check | Result                                                                                                        |
|-------|---------------------------------------------------------------------------------------------------------------|
| Off   | 16 bytes requested, none available in one block. "liftStack left X with a null pointer". Crash, exit code 134 |
| On    | "liftStack refused". The run ends normally, X = 1, R05 = 7179                                                 |

- Cause: `liftStack` (`src/c47/stack.c:35`) stores the result of `allocC47Blocks` as the data pointer of X without a test for NULL.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** B. Apple M3, macOS 15.7.3.

<a id="test-5"></a>

## Test 5: the calculator after the error, with the check of Test 4

- **Expected Outcome:** after the error, CLSTK, 41, XEQ NOMV gives 42, and MEM# gives the free memory.
- **Test Method:**
```
bash $H/run.sh T416probe/t47asan after.t47 FIX416=1
```
- **Measured Outcome:** **FAILED.** X = 0 after XEQ NOMV, MEM# gives 0. CLSTK, the number entry and XEQ each report that there is no memory. The return levels of the stopped program still take the memory.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** B, `FIX416=1`.

<a id="test-6"></a>

## Test 6: the return levels released when a program stops on full memory

- **Expected Outcome:** after the error, XEQ NOMV on 41 gives 42, and MEM# gives about the free memory from before the run.
- **Test Method:** in `runProgram`, after `stopProgram:`, a program stopped by ERROR_RAM_FULL releases every return level with `fnReturn(0)` and keeps the step where it stopped. `FIX416` is the check of Test 4, `FIX416U` the release, `FIX416C` a decrease of the level count in `fnExecute` where XEQ gets no memory.
```
bash $H/run.sh T416probe/t47asan after.t47 FIX416=1 FIX416U=1 FIX416C=1
bash $H/run.sh T416probe/t47asan after2.t47 NONE=1
bash $H/run.sh T416probe/t47asan after2.t47 FIX416=1 FIX416U=1 FIX416C=1
bash $H/run.sh T416probe/t47asan after2.t47 FIX416=1 FIX416U=1
```
- **Measured Outcome:**

| Program | Changes active    | R05   | XEQ NOMV on 41 | MEM# after | Levels before and after |
|---------|-------------------|-------|----------------|------------|-------------------------|
| DEEPL   | all three         | 7179  | 42             | 258444     | 7179, 0                 |
| DEEP    | none              | 21534 | **1, FAILED**  | 1          | not measured            |
| DEEP    | all three         | 21534 | 42             | 258444     | 21534, 0                |
| DEEP    | without `FIX416C` | 21534 | 42             | 258444     | 21534, 0                |

- MEM# before DEEP is 258412.
- `FIX416C` was not exercised: DEEP stops at the number 1, not at XEQ.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** B. Apple M3, macOS 15.7.3.

<a id="test-7"></a>

## Test 7: full memory at XEQ, and the reported factorial

- **Expected Outcome:** DEEPX, a program that only calls itself, stops at XEQ, and the level count is 1 after the release. FactRec of 5 gives 120 after FactRec of 20000. has filled the memory.
- **Test Method:**
```
bash $H/run.sh T416probe/t47asan deepx.t47 NONE=1
bash $H/run.sh T416probe/t47asan deepx.t47 FIX416=1 FIX416U=1
bash $H/run.sh T416probe/t47asan deepx.t47 FIX416=1 FIX416U=1 FIX416C=1
bash $H/run.sh T416probe/t47asan fact.t47 NONE=1
bash $H/run.sh T416probe/t47asan fact.t47 FIX416=1 FIX416U=1 FIX416C=1
```
- **Measured Outcome:**

| Program         | Changes active    | Result afterwards | MEM#   | Level count after |
|-----------------|-------------------|-------------------|--------|-------------------|
| DEEPX           | none              | **0, not 42**     | 0      | not measured      |
| DEEPX           | without `FIX416C` | 42                | 258480 | **2, wrong**      |
| DEEPX           | all three         | 42                | 258480 | 1                 |
| FactRec, 20000. | none              | **0, not 120**    | 0      | not measured      |
| FactRec, 20000. | all three         | 120               | 258460 | 1                 |

- All three changes are needed.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** B. Apple M3, macOS 15.7.3.

<a id="test-8"></a>

## Test 8: the DM42 image without and with the changes

| Image  | C47.pgm      | sha256 of C47.pgm, as tested | sha256 of C47_qspi.bin, as tested |
|--------|--------------|------------------------------|-----------------------------------|
| E pre  | 667820 bytes | 1f0b4af00b1d                 | bc82f49dac67                      |
| F post | 667932 bytes | 04f5f4b505c8                 | de9786db099b                      |

- The changes add 112 bytes to C47.pgm.
- **Expected Outcome:** the image without the changes crashes or is unusable after DEEPL and DEEP. With the changes, XEQ NOMV on 41 gives 42.
- **Test Method:** pgemu, screens captured after the program, after 41 ENTER and after XEQ NOMV:
```
bash $H/emu416.sh T416pre progs DEEPL
bash $H/emu416.sh T416post progs DEEPL
bash $H/emu416.sh T416pre progs DEEP
bash $H/emu416.sh T416post progs DEEP
```
- **Measured Outcome:** **the fault does not occur on E in these two cases.** All four runs display "RAM is full", then 41, then 42. No restart.
- **Test Tool used:** pgemu, DMCP calls answered by its stubs.
- **Test Hardware, Software, Firmware, Version numbers:** E and F, interface 3.16.

<a id="test-9"></a>

## Test 9: eight different leftovers on the DM42 image

- **Expected Outcome:** the number of blocks left over decides whether E is usable after the error. F is usable in every case.
- **Test Method:** PA to PH allocate 1 to 8 local registers and call DEEPL. Keys and screens as in Test 8:
```
for c in PA PB PC PD PE PF PG PH; do bash $H/emu416.sh T416pre left $c; done
for c in PA PB PC PD PE PF PG PH; do bash $H/emu416.sh T416post left $c; done
```
- **Measured Outcome:**

| Image  | PA  | PB  | PC                 | PD  | PE                 | PF  | PG  | PH  |
|--------|-----|-----|--------------------|-----|--------------------|-----|-----|-----|
| E pre  | 42  | 42  | **RAM is full, 1** | 42  | **RAM is full, 0** | 42  | 42  | 42  |
| F post | 42  | 42  | 42                 | 42  | 42                 | 42  | 42  | 42  |

- On E, PC and PE: 41 ENTER and XEQ NOMV are both refused with "RAM is full".
- No restart in any of the 16 runs.
- **Test Tool used:** pgemu, DMCP calls answered by its stubs.
- **Test Hardware, Software, Firmware, Version numbers:** E and F, interface 3.16.

<a id="test-10"></a>

## Test 10: the three changes without probes

- **Expected Outcome:** the results of Tests 6 and 7, no failed test in the suite, equal speed.
- **Test Method:** [fix416.py](fix416.py) applies the three changes to a tree.
```
make -C $D/T416post repeattest
bash $H/run.sh T416post/t47 after.t47
bash $H/run.sh T416post/t47 deepx.t47
bash $H/run.sh T416post/t47 fact.t47
bash $H/speed.sh T416pre/t47 T416post/t47
```
- **Measured Outcome:** test suite 126819 passed, 0 failed. DEEPL 42 with 258444 bytes free, DEEPX 42 with 258480, FactRec 120 with 258460.
- Speed, 200000 rounds of `1 2 + STO 01`, three runs: A 0.755, 0.759, 0.751 s. G 0.760, 0.757, 0.797 s. Repeated with other programs running: T416pre 1.082, 0.881, 0.869 s. T416post 0.990, 0.860, 0.963 s.
- **Test Tool used:** testSuite, t47 DSL.
- **Test Hardware, Software, Firmware, Version numbers:** G for the DSL runs, A for the comparison. Apple M3, macOS 15.7.3.

<a id="test-11"></a>

## Test 11: rehearsal of the calculator tests

- **Expected Outcome:** without the changes at least one case is unusable. With them every case gives 42 and FactRec of 5 gives 120.
- **Test Method:** `T416.p47` contains NOMV, DEEPL, DEEPX and PA to PH. The DM42n script runs against a simulator with `serve`. The DM42 cases run in the emulator:
```
bash $H/rehearse.sh T416pre
bash $H/rehearse.sh T416post
for c in PA PB PC PD PE PF PG PH; do bash $H/emu416.sh T416pre T416 $c; done
for c in PA PB PC PD PE PF PG PH; do bash $H/emu416.sh T416post T416 $c; done
```
- **Measured Outcome, simulator over the link:** pre: **PA leaves the calculator unusable**, "RAM is full" at every command. Post: PA to PH and DEEPX give 42, then FactRec of 5 = 120. MEM# 257976 before, 257996 after PA to PH and 258004 after DEEPX.
- **Measured Outcome, DM42 emulated:** pre: **PG is unusable**, the other seven give 42. Post: all eight give 42.
- Correction: this log first named PD here. The captures of the first run and of the repeat both show PG.
- In PC, stack register Z contains 0 where 1 is expected, without and with the changes. **Unexplained.**
- **Test Tool used:** t47 DSL over `--remote`, pgemu.
- **Test Hardware, Software, Firmware, Version numbers:** E, F, and the simulators `$D/T416pre/t47` and `$D/T416post/t47`.
- Images loaded on the DM42n: T416pre 1234d6b44191, 1261124 bytes; T416post 774adf8472aa, 1261244 bytes. The changes add 120 bytes on the DM42n.

<a id="test-12"></a>

## Test 12: the DM42n calculator

- **Expected Outcome:** T416pre is unusable, stops answering or restarts after at least one case. T416post gives 42 in every case and FactRec of 5 = 120.
- **Test Method:** the DM42n procedure above:
```
bash $H/dm42n.sh T416pre
bash $H/dm42n.sh T416post
```
- **Measured Outcome, T416pre:** MEM# 248192 before. PA: "RAM is full". **Unusable afterwards:** CLSTK, twice, gives "RAM is full". Then no result of `41 XEQ NOMV` came before the 90 s limit of the script. The screen displays "RAM is full" (reported by the user), with no restart reported.
- **Measured Outcome, T416post:** correct in every case. Each program stops with "RAM is full", then CLSTK works and `41 XEQ NOMV` gives 42.

| Case            | Result afterwards  | MEM#         | R05          |
|-----------------|--------------------|--------------|--------------|
| PA              | 42                 | 248424       | 6898         |
| PB              | 42                 | 248424       | 6900         |
| PC              | 42                 | 248424       | 6899         |
| PD              | 42                 | 248424       | 6899         |
| PE              | 42                 | 248424       | 6898         |
| PF              | 42                 | 248424       | 6898         |
| PG              | 42                 | 248424       | 6897         |
| PH              | 42                 | 248424       | 6897         |
| DEEPX           | 42                 | 248428       | 0            |
| FactRec, 20000. | FactRec of 5 = 120 | not measured | not measured |

- MEM# is 248192 before the first case, 232 bytes less than after PA. The cause was not measured. It is constant from PA to PH.
- **Test Tool used:** t47 DSL over `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** DM42n, T416pre and T416post, 3616 items.

<a id="test-13"></a>

## Test 13: the DM42 calculator, by keys

- **Expected Outcome:** T416pre is unusable after at least one of PA to PH. Test 11 gives the case in the emulator. T416post gives 42 in every case.
- **Test Method:** the DM42 procedure above: XEQ the case, 41 ENTER, XEQ NOMV.
- **Measured Outcome, T416pre:**

| Case                  | At the end of the case | Afterwards                                                                   |
|-----------------------|------------------------|------------------------------------------------------------------------------|
| PD                    | RAM is full            | 42                                                                           |
| PA after PD, no reset | **GMP out of memory**  | **Reset needed**                                                             |
| PA                    | RAM is full            | 42                                                                           |
| PB                    | RAM is full            | 42                                                                           |
| PC                    | RAM is full            | 42                                                                           |
| PE                    | RAM is full            | **Unusable:** EXIT works, the keys 4 and 1 give "RAM is full". Manual reset. |
| PF                    | RAM is full            | 42                                                                           |
| PG                    | RAM is full            | **Unusable:** as PE. Manual reset.                                           |
| PH                    | RAM is full            | 42                                                                           |

- **Measured Outcome, T416post: FAILED.** PD: "RAM is full". PA after PD: **Hard Fault**, the DMCP exception screen:
```
r0=10005a34  r1=00000000
r2=00090001  r3=2000390c
r12=00000000 lr=08099d1f
pc=0809c44a  psr=21000000
```
- The result of 41 ENTER, XEQ NOMV after PD on T416post was not reported. PB, PC and PE to PH were not run on T416post.
- On T416pre, from the second PA on, a manual reset and READP of `T416.p47` precede every case. No restart without a reset by the user.
- PG is unusable in the emulator too (Test 11). PE differs: the emulator gives 42 in Test 11. Test 21 gives the reason.
- **Test Tool used:** keys, screen read by the user.
- **Test Hardware, Software, Firmware, Version numbers:** DM42, T416pre and T416post.

<a id="test-14"></a>

## Test 14: the cause of the Hard Fault

- **Expected Outcome:** with the memory size of the DM42, one case followed by PA damages the memory with the three changes active.
- pc of the Hard Fault, looked up in `C47.elf` beside the image of T416post: `findNamedLabelWithDuplicate`, at the read of a label pointer in `labelList`. r2 = 00090001 is program 1, step 9: a return level is written over the label table.
- **Test Method:** the AddressSanitizer build with the memory of the DM42. Each case, 41, XEQ NOMV, PA, 41, XEQ NOMV in one session:
```
bash $H/pairs.sh T416probe/t47dm42asan T416 "PA PB PC PD PE PF PG PH" FIX416=1 FIX416U=1 FIX416C=1
bash $H/emu416.sh T416post T416 "PD|PA"
```
- **Measured Outcome:** PA, PB, PC, PD, PF and PH: 42 and 42, no memory fault. **PE and PG: crash, exit code 134, in `findNamedLabelWithDuplicate`.** Emulated DM42, PD then PA: no crash, 42.
- The sequence in PG:
  1. `1 STO+ 05` adds a long integer to a real. `convertReal34ToReal34Register` calls `reallocateRegister` for X, 4 blocks. No memory: X remains a long integer of 3 blocks at address 499.
  2. The result of the call is not tested. The 4 blocks of the real are written at 499, over the size field of the long integer.
  3. The next release of X frees 1729 blocks at 499, where 3 were allocated. Memory in use is then allocated a second time.
- PD then PA crashes on the real DM42 and not in the emulator or the simulator. The reason for this difference is not measured. That the DM42 crashed by the sequence above is concluded from the function, not measured.
- **Test Tool used:** t47 DSL, AddressSanitizer, pgemu.
- **Test Hardware, Software, Firmware, Version numbers:** C with the three changes. F for the emulator. Apple M3, macOS 15.7.3.

<a id="test-15"></a>

## Test 15: a memory reserve at XEQ and LocR

- [fix416b.py](fix416b.py) adds to the three changes: XEQ in a program and LocR stop with "RAM is full" unless one free region of 128 blocks (512 bytes) remains. The registers that the next steps change then always get memory.
- **Expected Outcome:** 42 after every case and after PA, no failed allocation of a register, no memory fault.
- **Test Method:** as Test 14, with `FIX416V` for the reserve. `stress416.txt` contains recursion with real, complex and string values and with 40 local registers. S1 to S6 start it with 1 to 6 more local registers:
```
P="PA PB PC PD PE PF PG PH"
S="DREAL DCPX DSTR DLOC DFILL S1 S2 S3 S4 S5 S6"
B=T416probe/t47dm42asan
bash $H/pairs.sh $B T416 "$P" NONE=1
bash $H/pairs.sh $B stress416 "$S" NONE=1
bash $H/pairs.sh $B stress416 "$S" FIX416=1 FIX416U=1 FIX416C=1
bash $H/pairs.sh $B T416 "$P" FIX416=1 FIX416U=1 FIX416C=1 FIX416V=1
bash $H/pairs.sh $B stress416 "$S" FIX416=1 FIX416U=1 FIX416C=1 FIX416V=1
```
- **Measured Outcome:**

| Changes           | PA to PH                    | Other programs                                                       |
|-------------------|-----------------------------|----------------------------------------------------------------------|
| none              | PE and PG crash, 6 unusable | 9 unusable, DFILL has no result, DSTR ends the simulator             |
| three             | PE and PG crash (Test 14)   | 9 correct, DFILL: NOMV not found afterwards, DSTR ends the simulator |
| three and reserve | 42 and 42 in all eight      | 42 and 42 in 10, no failed allocation. DSTR ends the simulator       |

- **DSTR is a second fault.** It stores a string and then a number in register 06 at every level: "The maximum number of free memory blocks has been exceeded!", exit code 254. The table of free regions has 200 entries in the default simulator, and 50 on the DM42 and in C (`MAX_FREE_REGIONS`). The result is the same with 200 and with 50 entries. The changes have no effect on it. Test 19 gives the cause.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** C. Apple M3, macOS 15.7.3.

<a id="test-16"></a>

## Test 16: T416b, the test suite and the DM42 image

- **Expected Outcome:** 126819 tests passed. "RAM is full" at the end of each case and 42 afterwards, two cases in one session.
- **Test Method:**
```
make -C $D/T416b repeattest
bash $H/emu416.sh T416pre stress416 DSTR
for c in "PD|PA" "PE|PA" "PG|PA" "PB|PC" "PF|PH"; do bash $H/emu416.sh T416b T416 "$c"; done
for c in "DREAL|PA" "DCPX|PA" DSTR; do bash $H/emu416.sh T416b stress416 "$c"; done
bash $H/rehearse.sh T416b
```
- **Measured Outcome:** test suite 126819 passed, 0 failed. No compiler warnings, the linker warnings only.

| Image   | File size     | sha256 of the program, as tested | sha256 of C47_qspi.bin, as tested | Difference from T416pre |
|---------|---------------|----------------------------------|-----------------------------------|-------------------------|
| H DM42  | 667980 bytes  | a266be20f6ff                     | c64259aac658                      | +160 bytes              |
| I DM42n | 1261292 bytes | d13bcb50e60d                     | e898525871bc                      | +168 bytes              |

- Emulated DM42, T416b, each pair without a reset: PD and PA, PE and PA, PG and PA, PB and PC, PF and PH, DREAL and PA, DCPX and PA, DSTR. "RAM is full" at the end of each case, 42 after each case.
- Emulated DM42, T416pre, DSTR: "RAM is full", then unusable, no 42.
- Rehearsal of the DM42n script: PA to PH and DEEPX give 42, FactRec of 5 = 120.
- **Test Tool used:** testSuite, pgemu.
- **Test Hardware, Software, Firmware, Version numbers:** H, I. Apple M3, macOS 15.7.3.

<a id="test-17"></a>

## Test 17: T416b on the DM42 calculator

- **Expected Outcome:** "RAM is full" at the end of each case, then 42. No Hard Fault at PA after PD.
- **Test Method:** step 5 of the DM42 procedure: PD, PA, PE, PA, PG, PA without a reset, each followed by EXIT, 41 ENTER, XEQ NOMV.
- **Measured Outcome:** 42 after every case. No Hard Fault.
- **Test Tool used:** keys, screen read by the user.
- **Test Hardware, Software, Firmware, Version numbers:** DM42, T416b: the image of H in Test 16.

<a id="test-18"></a>

## Test 18: T416b on the DM42n calculator

- **Expected Outcome:** 42 after each of the nine cases, 120 for FactRec of 5 after the memory was full.
- **Test Method:** step 2 of the DM42n procedure, `bash $H/dm42n.sh T416b`.
- **Measured Outcome:** all correct. Every case ends with "RAM is full". MEM# before the first case is 248192.

| Case            | A = 41 XEQ NOMV    | MEM# after   | Levels in R05 |
|-----------------|--------------------|--------------|---------------|
| PA              | 42                 | 248424       | 6884          |
| PB              | 42                 | 248424       | 6886          |
| PC              | 42                 | 248424       | 6886          |
| PD              | 42                 | 248424       | 6885          |
| PE              | 42                 | 248424       | 6885          |
| PF              | 42                 | 248424       | 6884          |
| PG              | 42                 | 248424       | 6883          |
| PH              | 42                 | 248424       | 6883          |
| DEEPX           | 42                 | 248428       | 0             |
| FactRec, 20000. | FactRec of 5 = 120 | not measured | not measured  |

- **Test Tool used:** t47 DSL over `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** DM42n, T416b, 3616 items: the image of I in Test 16.

<a id="test-19"></a>

## Test 19: why DSTR ends the simulator

- **Expected Outcome:** the record of the allocations shows which block sizes leave unused free regions. A replay with the block sizes of the DM42 stays below 50 free regions.
- **Test Method:** `bash $H/starts.sh`. J records every change of the block pool. `replay.py` repeats the record of DSTR on a copy of the free list, first as recorded (control), then with long integers of 2 blocks.
- **Measured Outcome:** with the stack as it is after a reset, DSTR ends the simulator after 394 levels, exit code 254. From four other starting contents DSTR gives 42.

| Before DSTR                     | Most free regions | Result        |
|---------------------------------|-------------------|---------------|
| nothing                         | 200               | exit code 254 |
| 0 in R05                        | 200               | exit code 254 |
| CLSTK                           | 11                | 42            |
| 1 in R05, 7 in R06, CLSTK       | 13                | 42            |
| 1, 2, 3, 4 on the stack         | 15                | 42            |
| 1.5, 2.5, 3.5, 4.5 on the stack | 13                | 42            |

| Replay of the first row                     | Most free regions | Differences from the record |
|---------------------------------------------|-------------------|-----------------------------|
| As recorded, long integers of 3 blocks      | 201               | 0 in 11207 events           |
| Long integers of 2 blocks, all others equal | 7                 | not applicable              |

- Cause: GMP limbs are 8 bytes on the PC and 4 bytes on the DM42. The long integers in DSTR take 3 blocks on the PC and 2 on the DM42. From this starting stack, the releases leave about one new free region in every two levels: 50 at level 100, 101 at level 200, 200 at level 394.
- The emulated DM42 confirms the 2 blocks: 8456 allocations of 2 blocks in DSTR, `backToSystem` called 0 times (`bash $H/counts.sh`).
- DSTR is not a fault of the DM42. The limit itself is: Test 20.
- **Test Tool used:** t47 DSL, record of the allocations, replay in python.
- **Test Hardware, Software, Firmware, Version numbers:** J, H for the emulator. Apple M3, macOS 15.7.3.

<a id="test-20"></a>

## Test 20: more than 50 free regions

- `holes.py` writes the program HOLE. It stores a string of 60 characters in R00 to R98 and .00 to .98, then 7 in every second one. HOLC is the control: 7 in every one of R00 to R98.
- **Expected Outcome:** HOLE needs more than 50 free regions. The DM42 has a table of 50. HOLC stays below 50 and gives 42.
- **Test Method:** `bash $H/holes.sh`.
- **Measured Outcome:**

| Program | Simulator, 200 regions | Simulator, 50 regions (C) | Emulated DM42, T416pre | Emulated DM42, T416b |
|---------|------------------------|---------------------------|------------------------|----------------------|
| HOLE    | 42                     | exit code 254             | **restart**            | **restart**          |
| HOLC    | 42                     | 42                        | 42                     | 42                   |

- HOLE has 66 free regions at most, measured with J (`bash $H/counts.sh`).
- **A fault of the DM42, separate from 416.** At region 51 `freeListFree` calls `backToSystem`, then the calculator calls `sys_reset`. There is no message. The two fixes have no effect on it.
- Test 23 has the fix for it.
- `backToSystem` only sets two flags and returns. `freeListFree` then writes entry 51 of a table of 50. This is concluded from the source, not measured.
- **Test Tool used:** t47 DSL, pgemu with `--calls backToSystem`.
- **Test Hardware, Software, Firmware, Version numbers:** C, E, H, T416b/t47. Apple M3, macOS 15.7.3. Not run on a calculator.

<a id="test-21"></a>

## Test 21: PE from other contents of the stack

- **Expected Outcome:** T416pre is unusable after PE from at least one of the five starting contents, as on the DM42 in Test 13. T416b gives 42 from all five.
- **Test Method:** `bash $H/pestart.sh T416pre`, `bash $H/pestart.sh T416b`.
- **Measured Outcome:**

| Entered before PE       | T416pre                                      | T416b |
|-------------------------|----------------------------------------------|-------|
| nothing                 | 42                                           | 42    |
| 1 ENTER                 | **Unusable:** "RAM is full" at 41 ENTER, X=0 | 42    |
| 1 ENTER 2 ENTER         | 42                                           | 42    |
| 1 to 4, each with ENTER | 42                                           | 42    |
| 41 ENTER XEQ NOMV       | 42                                           | 42    |

- PE on T416pre depends on the contents of the stack at the start. The emulator then gives the failure of Test 13. The contents of the stack on the DM42 before PE in Test 13 were not noted.
- **Test Tool used:** pgemu.
- **Test Hardware, Software, Firmware, Version numbers:** E, H. Apple M3, macOS 15.7.3.

<a id="test-22"></a>

## Test 22: both fixes in the work tree

- `python3 $H/fix416b.py .` applied the second fix to the work tree, which had the first. The commit below the changes is 2f1f31562c.
- **Expected Outcome:** 42 in every case and after PA, no memory fault. 126819 tests passed.
- **Test Method:**
```
bash tools/debug-sessions/tree.sh W416 work
bash tools/debug-sessions/tree.sh W416s work
bash tools/debug-sessions/make.sh W416 W416 t47 t47dm42asan dmcp
make -C $D/W416s repeattest
bash $H/pairs.sh W416/t47dm42asan T416 "PA PB PC PD PE PF PG PH"
bash $H/pairs.sh W416/t47dm42asan stress416 "DREAL DCPX DLOC DFILL S1 S2 S3 S4 S5 S6"
bash $H/emu416.sh W416 T416 "PD|PA"
bash $H/pestart.sh W416
```
- **Measured Outcome:** 42 and 42 in all 18 programs, no failed reallocation, no bad release, no AddressSanitizer report. Emulated DM42: 42 after PD and after PA, and 42 for PE from all five starting contents. Test suite: 126819 passed, 0 failed. No compiler warnings, the linker warnings only.
- C47.pgm: 667980 bytes, as T416b.
- **Test Tool used:** t47 DSL, AddressSanitizer, testSuite, pgemu.
- **Test Hardware, Software, Firmware, Version numbers:** W416, the work tree on 2f1f31562c. Apple M3, macOS 15.7.3. This build was not run on a calculator, T416b was (Tests 17 and 18).

<a id="test-23"></a>

## Test 23: a message before the table of free regions is full

- [fix416c.py](fix416c.py) is the third fix, for the restart of Test 20. `reallocateRegister` sets error 78, "Repack RAM: SAVEST RESET LOADST", when 10 or fewer entries are left in the table. The register is still changed, and the program stops at that step. `freeListFree` and `freeListReduce` set the same error when the table is full, and return. The released blocks then stay unused until a RESET.
- Two other forms were tested. `refuse`: the register is not changed and `reallocateRegister` returns false. `text`: the error is set with `displayCalcErrorMessage`.
- Two programs are new in `holes.py`. HOLR: a RTN releases 99 local registers between registers that stay. HOLA: αLEFT takes 3 characters of R00 at the limit, X = ABC is correct.
- **Expected Outcome:** HOLE and HOLR stop with the message. SAVEST works after it. After RESET and LOADST, 41 XEQ NOMV gives 42 and the registers are as before. HOLC gives 42 without a message. Without the fix, HOLE and HOLR end the simulator.
- **Test Method:** `build78.sh` exports the work tree and builds all versions, `build78.sh control` builds the control.
```
bash $H/programs.sh
bash $H/build78.sh
bash $H/build78.sh control
for v in W78 W78p W78r W78t W78c; do bash $H/repack.sh $v/t47dm42asan "HOLC HOLE HOLR HOLA"; done
```
- **Measured Outcome:** "directly" is 41 XEQ NOMV after the message, before SAVEST. 41 there is the message again: NOMV is stopped at its first change of a register.

| Version            | Program | Bad release | Directly | After LOADST   | X at the end         |
|--------------------|---------|-------------|----------|----------------|----------------------|
| W78c, control      | HOLC    | 0           | 42       | 42             | 7                    |
| W78c, control      | HOLE    | -           | -        | -              | **exit code 254**    |
| W78c, control      | HOLR    | -           | -        | -              | **exit code 254**    |
| W78c, control      | HOLA    | 0           | 42       | 42             | ABC                  |
| W78, the third fix | HOLC    | 0           | 42       | 42             | 7                    |
| W78, the third fix | HOLE    | 0           | 41       | 42             | 7                    |
| W78, the third fix | HOLR    | 0           | 41       | 42             | the string           |
| W78, the third fix | HOLA    | 0           | 41       | 42             | ABC                  |
| W78r, refuse       | HOLE    | **1**       | 0        | **41, FAILED** | 7                    |
| W78r, refuse       | HOLA    | 0           | 0        | 42             | **4407873, FAILED**  |
| W78t, text         | HOLE    | 0           | 41       | 42             | 7                    |
| W78t, text         | HOLA    | 0           | 41       | 42             | **the message text** |

- W78p gives the results of W78. No AddressSanitizer report in any run. R00, R01 and R98 are equal before SAVEST and after LOADST in all runs of W78.
- Cause of the failure of `refuse`: most callers write the new value without a test of the result. A long value is then written over a shorter one.
- Cause of the failure of `text`: `displayCalcErrorMessage` writes the message in `tmpString`. αLEFT copies its result from `tmpString` after the change of the register.
- HOLA with 42 and with 54 local registers has at most 33 and 39 free regions and gives no message. With 3 instead of `1 2 +`, the step stops at the change of L. These runs do not test the string.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** W78, W78p, W78r, W78t: the work tree on 2f1f31562c with the variants of `build78.sh`. W78c: the same without `fix416c.diff`. 16384 blocks, 50 free regions. Apple M3, macOS 15.7.3.

<a id="test-24"></a>

## Test 24: the number of spare entries

- **Expected Outcome:** SAVEST and the keys after the message use fewer than 10 entries. No recursion program that is correct in Test 22 gives the message.
- **Test Method:** W78p prints every new maximum of the number of free regions.
```
bash $H/repack.sh W78p/t47dm42asan "HOLC HOLE HOLR HOLA"
bash $H/repack.sh W78p/t47 "HOLC HOLE HOLR HOLA"
bash $H/pairs.sh W78p/t47dm42asan T416 "PA PB PC PD PE PF PG PH"
bash $H/pairs.sh W78p/t47dm42asan stress416 "DREAL DCPX DSTR DLOC DFILL S1 S2 S3 S4 S5 S6"
bash $H/pairs.sh W78p/t47 stress416 DSTR
grep -a "PROBE regions" $D/416/pair_W78p_*.log
```
- **Measured Outcome:** the message comes at 40 of 50 regions, and at 190 of 200.

| Program                        | Most free regions, table of 50 | Table of 200 | Message                |
|--------------------------------|--------------------------------|--------------|------------------------|
| HOLC                           | 10                             | 10           | no                     |
| HOLE                           | 42                             | 63           | with 50 only           |
| HOLA                           | 41                             | 43           | with 50 only           |
| HOLR                           | **50, table full 14 times**    | 63           | with 50 only           |
| PA to PH                       | 16 or fewer                    | not run      | no, 42 and 42          |
| DREAL, DCPX, DLOC, DFILL, S1-6 | 21 or fewer                    | not run      | no, 42 and 42          |
| DSTR                           | 44                             | 194          | yes, 41 directly after |

- HOLE and HOLA use 1 or 2 of the 10 spare entries, DSTR 4. HOLR uses all of them, because a RTN releases its local registers without a change of a register. The return at the full table is needed for that case.
- DSTR ended the simulator before (Test 19). It now stops with the message, with 50 and with 200 entries.
- **Test Tool used:** t47 DSL, AddressSanitizer.
- **Test Hardware, Software, Firmware, Version numbers:** W78p. Apple M3, macOS 15.7.3.

<a id="test-25"></a>

## Test 25: the message on the DM42 image

- **Expected Outcome:** W78c restarts in HOLE and HOLR. W78 displays the message, does not restart, and gives 42 after SAVEST, RESET, YES and LOADST by keys.
- **Test Method:**
```
bash $H/emu78.sh W78c "HOLE HOLR HOLC"
bash $H/emu78.sh W78 "HOLE HOLC HOLR HOLA"
bash $H/emu416.sh W78 T416 "PD|PA"
bash $H/emu416.sh W78 stress416 DSTR
bash $H/pestart.sh W78
```
- **Measured Outcome:**

| Program | W78c, control | W78 at the end                  | `backToSystem` in W78 | W78 after LOADST |
|---------|---------------|---------------------------------|-----------------------|------------------|
| HOLE    | **restart**   | Repack RAM: SAVEST RESET LOADST | 0 calls               | 42               |
| HOLR    | **restart**   | Repack RAM: SAVEST RESET LOADST | 0 calls               | 42               |
| HOLC    | 42            | no message                      | 0 calls               | 42               |
| HOLA    | not run       | the message, X = ABC            | 0 calls               | 42               |

- R00 and R01 contain the values from before SAVEST in all four.
- W78: 42 after PD and after PA, 42 after DSTR, 42 for PE from all five starting contents. These end with "RAM is full", not with the new message.
- Void run: the first run of `emu78.sh` pressed EXIT after LOADST. LOADST displays a warning and waits for ENTER, and EXIT leaves without loading. The script now presses ENTER.
- **Test Tool used:** pgemu with `--calls backToSystem`.
- **Test Hardware, Software, Firmware, Version numbers:** W78, W78c, DM42 package 4 images. Apple M3, macOS 15.7.3. Not run on a calculator.

<a id="test-26"></a>

## Test 26: all three fixes in the work tree

- **Expected Outcome:** 126819 tests passed, no compiler warnings.
- **Test Method:** `build78.sh` runs `make repeattest` in W78s, a separate export of the work tree. The DM42n image: `bash tools/debug-sessions/make.sh W78 W78 dmcp5`.
- **Measured Outcome:** test suite 126819 passed, 0 failed. No compiler warnings, the linker warnings only.

| Image              | File size     | sha256 of the program, as tested | Difference from the control |
|--------------------|---------------|----------------------------------|-----------------------------|
| W78c DM42, control | 667980 bytes  | a19ed8f584e6                     |                             |
| W78 DM42           | 668036 bytes  | 550e3f544788                     | +56 bytes                   |
| W78 DM42n          | 1261300 bytes | 613d0d1e1772                     | control not built           |

- **Test Tool used:** testSuite.
- **Test Hardware, Software, Firmware, Version numbers:** W78, W78s, the work tree on 2f1f31562c. Apple M3, macOS 15.7.3. The DM42n image was built, not run.

<a id="test-27"></a>

## Test 27: the message on the DM42 calculator, by keys

- **Expected Outcome:** HOLE and HOLR display "Repack RAM: SAVEST RESET LOADST" and do not restart the calculator. After SAVEST, RESET and LOADST, `41 ENTER`, XEQ NOMV gives 42.
- **Test Method:** copy `C47.pgm` and `C47_qspi.bin` from `$D/W78/build.dmcp.p4/src/c47-dmcp/` and `$D/416/holes.p47` to the calculator. Load both images, then:
  1. READP `holes.p47`, XEQ HOLE.
  2. SAVEST.
  3. RESET, F2 for YES.
  4. LOADST, ENTER at the warning.
  5. `41 ENTER`, XEQ NOMV.
  6. Repeat with HOLR in place of HOLE.
- **Measured Outcome:** HOLE: 42. HOLR, after a RESET and a new READP: 42. Both reported by the user, who was asked to answer 42 for HOLR only if the message appeared as well. No restart was reported.
- **Test Tool used:** keys, screen read by the user.
- **Test Hardware, Software, Firmware, Version numbers:** DM42, W78: the DM42 image of Test 26.

## Open

- All three fixes are in the work tree: `defines.h`, `stack.c`, `lblGtoXeq.c`, `registers.c` and `freeList.c` (Tests 22 and 26). Not committed at the time of the test.
- The third fix is correct on the DM42 with HOLE and HOLR (Test 27). It was not run on a DM42n.
- `addons.c:485`, `addons.c:661`, `registers.c:1033` and `registers.c:2361` also store the result of an allocation in a register. Not tested.
- T416post gives a Hard Fault on the DM42, PA after PD (Test 13). The three changes are not sufficient. T416b is correct on the DM42 in the same sequence (Test 17) and on the DM42n (Test 18).
- Most callers of `reallocateRegister` do not test its result. The reserve protects a recursion. Memory that is filled in another way, with matrices or strings, was not tested.
- Open crash issues 92, 96, 200, 250, 324, 405 and 450 were not tested.

## Files

| File                                                                         | Content                                                               |
|------------------------------------------------------------------------------|-----------------------------------------------------------------------|
| `build.sh`, `programs.sh`                                                    | Builds of the versions, encoding of the programs                      |
| `probe.diff`                                                                 | Probes and changes for T416probe                                      |
| `fix416.py`, `fix416b.py`                                                    | First fix, second fix                                                 |
| `run.sh`, `pairs.sh`, `speed.sh`                                             | Simulator tests                                                       |
| `trace416.py`, `starts.sh`, `replay.py`                                      | Record of the allocations, DSTR and its replay                        |
| `emu416.sh`                                                                  | Emulator tests                                                        |
| `pestart.sh`                                                                 | PE from five contents of the stack                                    |
| `dm42n.sh`, `rehearse.sh`                                                    | DM42n test and its rehearsal                                          |
| `holes.py`, `holes.sh`, `counts.sh`                                          | HOLE and HOLC, counts for Tests 19 and 20                             |
| `fix416c.py`, `fix416c.diff`, `build78.sh`                                   | Third fix and its variants, its difference, builds for Tests 23 to 26 |
| `repack.sh`, `emu78.sh`                                                      | SAVEST, RESET and LOADST after the message, simulator and emulator    |
| `deepl.t47`, `after.t47`, `after2.t47`, `deepx.t47`, `fact.t47`              | DSL scripts of Tests 3 to 7 and 10                                    |
| `progs.txt`, `left.txt`, `deepx.txt`, `T416.txt`, `stress416.txt`, `spd.txt` | Program listings                                                      |
| `../../tree.sh`, `../../make.sh`, `../../emu.sh`, `../../sheet.py`           | Shared scripts                                                        |
