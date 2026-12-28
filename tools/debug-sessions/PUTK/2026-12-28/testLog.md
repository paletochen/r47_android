# PUTK test log, 2026-12-28

A program with the step PUTK of R/S or of the down arrow crashes the calculator. A search for PUTK in the public issues on GitLab found none, so the folder has the name of the function.

## Contents

- [Calculator procedure](#calculator-procedure)
- [Solution](#solution)
- [Set-up](#set-up)
- Tests, in the table
- [Open](#open)
- [Files](#files)

| Test              | Subject                           | Run on                         | Outcome                                                                         |
|-------------------|-----------------------------------|--------------------------------|---------------------------------------------------------------------------------|
| [Test 1](#test-1) | PUTK without the fix              | R47 and DM42 images, emulated  | **FAILED: stack overflow with R/S and the down arrow.** The digit 7 is correct. |
| [Test 2](#test-2) | PUTK with the fix                 | R47 and DM42 images, emulated  | Correct in every case.                                                          |
| [Test 3](#test-3) | PUTK in a script                  | R47 simulator                  | Correct with the fix. **Segmentation fault without it.**                        |
| [Test 4](#test-4) | Rehearsal of the calculator check | R47 simulator, over `--remote` | Correct with the fix. **Segmentation fault without it.**                        |
| [Test 5](#test-5) | EXIT while PUTK repeats           | R47 image, emulated            | Stopped 25 of 25 times. Without the test for a waiting EXIT: 0 of 5.            |
| [Test 6](#test-6) | Six PUTK cases                    | R47                            | Correct in every case.                                                          |
| [Test 7](#test-7) | EXIT while PUTK repeats           | R47                            | Stopped 12 of 12 times.                                                         |
| [Test 8](#test-8) | Test suite                        | Simulator                      | 94,517 passed, 0 failed.                                                        |

## Calculator procedure

1. Build TPUTKfix as in Set-up.
2. Connect the R47 as a USB drive, copy `$D/TPUTKfix/build.dmcp5/src/c47-dmcp5/R47_TPUTKfix.pg5` to it and load it with DMCP menu 3, Load Program. The R47 needs no QSPI file.
3. Press g 0 for the I/O menu, then f F6 for the USB menu. Set S.CON with F1 and T47 with g F2. Clear USER.
4. Run SAVEAUT. A restart loads that state, with S.CON and T47 set.
5. Connect the USB cable and run tests 6 and 7. The scripts find the port, load the program and need no key on the calculator.
6. At `STOPPED`, note the text on the screen before a key is pressed.
7. At the end, delete the program with the labels PRS to PEX, load the normal firmware again and check the programs and the state.

The tests change the stack, R05 and R07.

## Solution

- Cause: `fnPutKey()` ran the key at once, with `btnClicked()` or `btnFnClicked()`, while the PUTK step was still running. The program pointer goes to the next step only after a step has returned. R/S and the down arrow therefore ran the same PUTK step again, one call deeper each time, until the stack overflowed.
- Fix: `putk.diff`. `fnPutKey()` in `src/c47/programming/input.c` puts the key and its release into the key buffer and stops the program. The calculator processes the key as a pressed key, when the program pointer is at the step after PUTK.
- PUTK adds no key while an EXIT or R/S waits in the buffer. This lets EXIT stop a program that repeats PUTK.
- A script of `t47` does not poll the key buffer. The second part of `putk.diff`, in `src/t47/dsl.c`, processes the key buffer after each command and during `serve`. This part is not in the calculator images.
- Changed behaviour: a program continues after PUTK of R/S.
- Size: the R47 image and `C47.pgm` are 16 bytes smaller. `C47_qspi.bin` has the same size.

## Set-up

Run every command from the repository root, in bash, after these lines:
```
H=tools/debug-sessions/PUTK/2026-12-28
D=build.sim.debug
bash $H/programs.sh
bash $H/build.sh TPUTKfix t47r47 dmcp5r47 dmcp
bash $H/build.sh TPUTKpre t47r47 dmcp5r47 dmcp
bash $H/build.sh TPUTKnoguard dmcp5r47
```

| Id  | Target                              | Version      | Source                                    | Size, bytes | SHA-256 (first 16), as tested |
|-----|-------------------------------------|--------------|-------------------------------------------|------------:|-------------------------------|
| A   | R47 simulator `$D/TPUTKfix/r47/t47` | TPUTKfix     | cb6488ddbe + `putk.diff`                  |     3868016 | 3490a650bea0c43d              |
| B   | R47 simulator `$D/TPUTKpre/r47/t47` | TPUTKpre     | cb6488ddbe                                |     3867920 | d03bab4b91f0c82d              |
| C   | R47 image, `R47_TPUTKfix.pg5`       | TPUTKfix     | cb6488ddbe + `putk.diff`                  |     1187292 | 4aa75138a68570d7              |
| D   | R47 image, `R47_TPUTKpre.pg5`       | TPUTKpre     | cb6488ddbe                                |     1187308 | 760f82d6165c5804              |
| E   | DM42 image, `C47.pgm`               | TPUTKfix     | cb6488ddbe + `putk.diff`                  |      663796 | 3eec1bf488277c9a              |
| E   | DM42 image, `C47_qspi.bin`          | TPUTKfix     | cb6488ddbe + `putk.diff`                  |     1739204 | 898ef2c80652dc03              |
| F   | DM42 image, `C47.pgm`               | TPUTKpre     | cb6488ddbe                                |      663812 | 9bfe2143fe821fe8              |
| F   | DM42 image, `C47_qspi.bin`          | TPUTKpre     | cb6488ddbe                                |     1739204 | 7ec1ec952c43cb26              |
| G   | R47 image, `R47_TPUTKnoguard.pg5`   | TPUTKnoguard | cb6488ddbe + `putk.diff` + `noguard.diff` |     1187300 | 534409dbfe69fb81              |
| K   | R47 image on the calculator         | TPUTKfix     | 8489b1a19f + `putk.diff`                  |     1187188 | 2ace4c14f1f4f79f              |

- K was built before 8489b1a19f was merged into master. cb6488ddbe contains that commit. The two files of `putk.diff` and `src/c47/c47Extensions/serialConsole.c` are identical in both. `build.sh` builds C, which was not loaded on a calculator.
- `programs.sh` needs `./rejig`, built as in `tools/rejig/BUILD.md`.
- `build.sh` exports the commit to `build.sim.debug/<version>`, applies the changes and builds. It prints warnings, sizes and SHA-256. Build this repository once before, for the submodules and the GMP archive.
- Each image gives four linker warnings, two for `_gettimeofday` and two for a segment with RWX permissions, with and without the fix. The simulators give none.
- The emulator is `tools/pgemu/pgemu.py`. It needs python3 with `unicorn` (`tools/pgemu/requirements.txt`). `PYTHON=<path>` selects another python3.
- Run the emulator, `serve` and `--remote` outside a sandbox.
- A rebuilt image can have another SHA-256. The values identify the images as tested.
- Tests 1 to 5 and 8 were repeated from the files in this folder, on cb6488ddbe, with the results below.
- Host: Apple M3, macOS 15.7.3. Compiler of the images: arm-none-eabi-gcc 14.2.1.

`PUTK.txt` has one label for each case:

| Label | Case                                                    | Correct result                                     |
|-------|---------------------------------------------------------|----------------------------------------------------|
| PRS   | PUTK of R/S, code 84                                    | The program continues: X = 4711                    |
| PLP   | 300 times PUTK of R/S                                   | X = 0, Y = 4711                                    |
| PDR   | PUTK of the down arrow of the R47, code 71              | One step: X = 11, not 22                           |
| PDC   | PUTK of the down arrow of the C47, code 61              | One step: X = 11, not 22                           |
| PDG   | PUTK of the digit 7, code 52                            | 7 in number entry                                  |
| PFN   | PUTK of the softkey F1, code 11, with 8 in X and 3 in Y | The function of F1. With the STK menu: DROP, X = 3 |
| PEX   | 5000 times PUTK of R/S, count in R07                    | EXIT stops the program before R07 is 0             |

<a id="test-1"></a>

## Test 1: PUTK without the fix, emulated

- **Expected Outcome:** a stack overflow in PRS, PEX and the down arrow case. PDG gives 7.
- **Test Method:** the program is loaded with READP and started with XEQ, by keys. The emulator counts the calls of `fnPutKey` and measures the stack.
```
bash $H/emu.sh TPUTKpre r47 PRS PDR PDG PEX
bash $H/emu.sh TPUTKpre dm42 PRS PDC PDG
```
- **Measured Outcome:** as expected. PDG, PRS, PDR and PDC each have one PUTK step to run.

| Label    | R47, calls | R47, stack bytes | DM42, calls |       DM42, stack bytes |
|----------|-----------:|-----------------:|------------:|------------------------:|
| PDG      |          1 |             3240 |           1 |                    3136 |
| PRS      |         68 |  39000, overflow |          57 | 32488 or more, overflow |
| PDR, PDC |        106 |  38744, overflow |          88 | 32488 or more, overflow |
| PEX      |         68 |  39000, overflow |     not run |                 not run |

- The DM42 has 8084 bytes of stack (`tools/pgemu/MEASUREMENTS.md`). The emulated DM42 does not stop at an overflow, so its count of calls is higher than on a calculator.
- On the R47 the stack went below the limit that the calculator sets in PSPLIM.
- **Test Tool used:** pgemu, `--stack-watermark`, `--calls fnPutKey`.
- **Test Hardware, Software, Firmware, Version numbers:** D and F, emulated.

<a id="test-2"></a>

## Test 2: PUTK with the fix, emulated

- **Expected Outcome:** the results of the table in Set-up, one call of `fnPutKey` for each PUTK step, and the same stack depth in every case. PFN runs F1 of the menu that is open after the start.
- **Test Method:** as test 1. The results are taken from the last screen of each run, `$D/emu/putk-<version>-<model>-<label>/result.bmp`.
```
bash $H/emu.sh TPUTKfix r47 PRS PLP PDR PDG PFN
bash $H/emu.sh TPUTKfix dm42 PRS PLP PDC PDG PFN
```
- **Measured Outcome:** as expected.

| Label    | Screen, R47     | Screen, DM42    | Calls of `fnPutKey` |
|----------|-----------------|-----------------|--------------------:|
| PRS      | 4711            | 4711            |                   1 |
| PLP      | X = 0, Y = 4711 | X = 0, Y = 4711 |                 300 |
| PDR, PDC | 11              | 11              |                   1 |
| PDG      | 7 in entry      | 7 in entry      |                   1 |
| PFN      | F1 is `i`: 1.i  | F1 is DRG: 8.°  |                   1 |

- Stack: 2880 bytes on the R47 and 2776 on the DM42, equal in all five cases.
- **Test Tool used:** pgemu, `--stack-watermark`, `--calls fnPutKey`.
- **Test Hardware, Software, Firmware, Version numbers:** C and E, emulated.

<a id="test-3"></a>

## Test 3: PUTK in a script

- **Expected Outcome:** 4711 with the fix, a crash without it.
- **Test Method:**
```
for v in TPUTKfix TPUTKpre; do $D/$v/r47/t47 --reset -e "readp $D/putk/PUTK.p47; xeq PRS; puts \"X=[reg X]\""; echo "$v exit $?"; done
```
- **Measured Outcome:** A: 4711, exit code 0. B: exit code 139, segmentation fault.
- **Test Tool used:** t47 DSL.
- **Test Hardware, Software, Firmware, Version numbers:** A and B.

<a id="test-4"></a>

## Test 4: rehearsal of the calculator check

- **Expected Outcome:** TPUTKfix: six correct cases. TPUTKpre: the simulator crashes at the down arrow.
- **Test Method:** `rehearse.sh` runs `r47.sh` against a simulator with `serve`.
```
bash $H/rehearse.sh TPUTKfix
bash $H/rehearse.sh TPUTKpre
```
- **Measured Outcome:** as expected.

| Case          | Start             | TPUTKfix | TPUTKpre                              |
|---------------|-------------------|----------|---------------------------------------|
| Digit 7       | XEQ PDG           | 7        | 7                                     |
| Softkey F1    | menu STK, XEQ PFN | 3        | 3                                     |
| Down arrow    | XEQ PDR           | 11       | **Segmentation fault, exit code 139** |
| R/S           | XEQ PRS           | 4711     | not run after the crash               |
| R/S           | GTO PRS, key R/S  | 4711     | not run after the crash               |
| 300 times R/S | XEQ PLP           | 0 4711   | not run after the crash               |

- Void: a first run, "'PDG' not found". The file of the simulator was named `t47r47`. A simulator with another file name than `t47` changes to the folder of that file and did not find the program. `make.sh` now writes `r47/t47`.
- **Test Tool used:** t47 DSL, `serve` and `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** A and B, each as target and as client.

<a id="test-5"></a>

## Test 5: EXIT while PUTK repeats, emulated

- **Expected Outcome:** TPUTKfix stops at every moment of EXIT, with 21 calls of `fnPutKey`. TPUTKnoguard, the control, continues to the limit of 60 calls.
- **Test Method:** PEX. `exitphase.py` puts EXIT into the key buffer of DMCP, a number of code blocks (the phase) after the 20th PUTK, and releases it 340000 or 60000 blocks later.
```
bash $H/exitphase.sh TPUTKfix 340000 -1
bash $H/exitphase.sh TPUTKfix 340000 100 $(seq 19000 19000 361000)
bash $H/exitphase.sh TPUTKfix 60000 9500 85500 161500 237500 313500
bash $H/exitphase.sh TPUTKnoguard 340000 100 76000 152000 228000 304000
```
- **Measured Outcome:** as expected. One repeat of PUTK is 379,715 blocks, so the 20 phases of the second command cover one repeat.

| Version      | EXIT down, blocks | Phases | Stopped at 21 calls |
|--------------|------------------:|-------:|--------------------:|
| TPUTKfix     |            340000 |     20 |                  20 |
| TPUTKfix     |             60000 |      5 |                   5 |
| TPUTKnoguard |            340000 |      5 |                   0 |

- **Test Tool used:** pgemu with `exitphase.py`.
- **Test Hardware, Software, Firmware, Version numbers:** C and G, emulated.

<a id="test-6"></a>

## Test 6: six PUTK cases on the R47

- **Expected Outcome:** digit 7: 7. Softkey F1: 3. Down arrow: 11. R/S: 4711, from both starts. 300 times R/S: 0 4711. 300 is more than the 68 calls that overflow the emulated R47 without the fix.
- **Test Method:** the calculator procedure.
```
bash $H/r47.sh TPUTKfix
```
- **Measured Outcome:** all six correct. The 300 repeats took 37 seconds.
- Void: a first run, in which only the digit 7 was correct. The script sent its requests without a pause. The R47 answered them and did not process the key in the key buffer. A simulator slowed down to one main cycle in 20 ms gave the same wrong values, and correct values with one reading a second. That test change is not in this folder. `r47.sh` now reads once a second.
- In the run with one reading a second, the script read for 20 seconds and reported "300 times R/S" as wrong. The program was still running, and a later reading gave 0 4711. `r47.sh` now reads for up to 90 seconds. With that limit it ran against the simulator only (test 4).
- **Test Tool used:** t47 DSL over `--remote`, `r47.sh`.
- **Test Hardware, Software, Firmware, Version numbers:** R47 with K, client of the same version.

<a id="test-7"></a>

## Test 7: EXIT while PUTK repeats, on the R47

- **Expected Outcome:** every EXIT stops PEX: two readings of R07, two seconds apart, are equal and above 0. Without EXIT the count continues.
- **Test Method:** `exitkey.py` sends EXIT to channel 0 of the serial console, which puts it in the key buffer of DMCP as a pressed key. Each round uses another moment.
```
python3 $H/exitkey.py TPUTKfix 12
```
- **Measured Outcome:** 12 of 12 stopped. R07 was between 4989 and 4976. The control continued, 4990 and 4972.
- A press of EXIT on the keyboard during PEX, at a moment that was not recorded, stopped the program with R07 at 4661.
- Void: an earlier run reported "stopped at 4403". A later reading gave 4321, so the program was still running.
- **Test Tool used:** t47 DSL over `--remote`, `exitkey.py`.
- **Test Hardware, Software, Firmware, Version numbers:** R47 with K, client of the same version.

<a id="test-8"></a>

## Test 8: test suite

- **Expected Outcome:** no failed test.
- **Test Method:**
```
GIT_CEILING_DIRECTORIES=$PWD/$D make -C $D/TPUTKfix repeattest
```
- **Measured Outcome:** 94,517 passed, 0 failed.
- The suite has no case for PUTK.
- **Test Tool used:** testSuite.
- **Test Hardware, Software, Firmware, Version numbers:** cb6488ddbe + `putk.diff`.

## Open

- No DM42 or DM42n calculator was tested.
- The version without the fix was not loaded on a calculator. The overflow is measured on the emulated R47 and DM42.
- The DMCP version of the R47 was not noted.
- An EXIT sent as a request over the serial console takes another route and is not part of this log.

## Files

The folder contains no binary files. The scripts build every program, simulator and image.

| File                             | Content                                                 |
|----------------------------------|---------------------------------------------------------|
| `putk.diff`                      | The fix, for cb6488ddbe                                 |
| `noguard.diff`                   | Test only: PUTK adds its key while an EXIT or R/S waits |
| `build.sh`, `programs.sh`        | Builds of the versions, encoding of the program         |
| `PUTK.txt`                       | Program listing                                         |
| `emu.sh`                         | Tests 1 and 2                                           |
| `exitphase.sh`, `exitphase.py`   | Test 5                                                  |
| `r47.sh`, `rehearse.sh`          | Tests 6 and 4                                           |
| `exitkey.py`                     | Test 7                                                  |
| `../../tree.sh`, `../../make.sh` | Shared scripts                                          |
