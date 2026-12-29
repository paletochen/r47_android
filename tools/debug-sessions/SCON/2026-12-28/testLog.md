# Serial EXIT test log, 2026-12-28

`press "@k 32"` over `--remote` sends EXIT as a request over the serial console. It does not always stop a program that repeats PUTK of R/S. A pressed EXIT does (`../../PUTK/2026-12-28/testLog.md`, test 7).

## Contents

- [Calculator procedure](#calculator-procedure)
- [Solution](#solution)
- [Set-up](#set-up)
- Tests, in the table
- [Open](#open)
- [Files](#files)

| Test              | Subject                                   | Run on        | Outcome                                                |
|-------------------|-------------------------------------------|---------------|--------------------------------------------------------|
| [Test 1](#test-1) | Serial EXIT without the fix               | R47           | **FAILED: the program continued after 1 of 3.**        |
| [Test 2](#test-2) | EXIT while an R/S waits in the key buffer | R47 simulator | Stopped with the fix. **Continued without it.**        |
| [Test 3](#test-3) | EXIT at 12 moments, over `--remote`       | R47 simulator | 12 of 12 stopped with the fix. **5 of 12 without it.** |
| [Test 4](#test-4) | Serial EXIT with the fix                  | R47           | Stopped 12 of 12 times.                                |
| [Test 5](#test-5) | Test suite                                | Simulator     | 94,517 passed, 0 failed.                               |
| [Test 6](#test-6) | Serial EXIT with the fix                  | DM42n         | Stopped 12 of 12 times.                                |

## Calculator procedure

1. Build TSEREXIT as in Set-up.
2. Connect the R47 as a USB drive, copy `$D/TSEREXIT/build.dmcp5/src/c47-dmcp5/R47_TSEREXIT.pg5` to it and load it with DMCP menu 3, Load Program. The R47 needs no QSPI file.
3. Press g 0 for the I/O menu, then f F6 for the USB menu. Set S.CON with F1 and T47 with g F2. Clear USER.
4. Run SAVEAUT. A restart loads that state, with S.CON and T47 set.
5. Connect the USB cable and run test 4. The script finds the port, loads the program and needs no key on the calculator.
6. At the end, delete the program with the labels PRS to PEX, load the normal firmware again and check the programs and the state.

The test changes the stack, R05 and R07. The procedure for the DM42n is in `../../PUTK/2026-12-28/testLog.md`.

## Solution

- Cause: PUTK puts R/S in the key buffer. The request EXIT does not go through the key buffer: `t47Press()` runs it at once and the program stops. An R/S that still waits in the buffer is then processed and starts the program again.
- Fix: `serial-exit.diff`. `t47Press()` in `src/c47/c47Extensions/serialConsole.c` clears the key buffer before it runs EXIT. `exitKeyWaiting()` in `src/c47/c47Extensions/addons.c` clears it for a pressed EXIT for the same reason.
- The fault appears with the PUTK fix, `putk.diff`. Before that fix, PUTK of R/S overflows the stack.
- Changed behaviour: a serial EXIT also removes other keys that wait in the key buffer. Other serial keys are not changed.
- Size: 24 bytes more on the R47, no change of `C47.pgm` and `C47_qspi.bin`.

## Set-up

Run every command from the repository root, in bash, after these lines:
```
H=tools/debug-sessions/SCON/2026-12-28
D=build.sim.debug
bash tools/debug-sessions/PUTK/2026-12-28/programs.sh
bash $H/build.sh TSEREXIT t47r47 dmcp5r47 dmcp t47 dmcp5
bash $H/build.sh TSERprobe t47r47
```

| Id  | Target                               | Version   | Source                                        | Size, bytes | SHA-256 (first 16), as tested |
|-----|--------------------------------------|-----------|-----------------------------------------------|------------:|-------------------------------|
| A   | R47 simulator `$D/TSERprobe/r47/t47` | TSERprobe | C + `probe.diff`                              |     3868256 | 90227f54a3632a57              |
| B   | R47 simulator `$D/TSEREXIT/r47/t47`  | TSEREXIT  | as C                                          |     3868016 | bff9a2b9d61e1753              |
| C   | R47 image, `R47_TSEREXIT.pg5`        | TSEREXIT  | cb6488ddbe + `putk.diff` + `serial-exit.diff` |     1187316 | 764c1cc81621659a              |
| D   | DM42 image, `C47.pgm`                | TSEREXIT  | as C                                          |      663796 | 2d079f260abc3395              |
| D   | DM42 image, `C47_qspi.bin`           | TSEREXIT  | as C                                          |     1739204 | 4bb12b95ea1c3952              |
| K   | R47 image on the calculator, test 4  | TSEREXIT  | 8489b1a19f + `putk.diff` + `serial-exit.diff` |     1187244 | 08ad7aec34d83f3f              |
| L   | R47 image on the calculator, test 1  | TPUTKfix  | 8489b1a19f + `putk.diff`                      |     1187188 | 2ace4c14f1f4f79f              |
| M   | DM42n image, `C47_TSEREXIT.pg5`      | TSEREXIT  | as C                                          |     1185972 | a4d21687af7d04cf              |
| N   | C47 simulator `$D/TSEREXIT/t47`      | TSEREXIT  | as C                                          |     3867776 | a21637f2f3160256              |

- K and L were built before 8489b1a19f was merged into master. cb6488ddbe contains that commit, and the three changed files are identical in both. K had another text in the comment of the fix. `build.sh` builds C, which was not loaded on a calculator.
- `putk.diff`, `PUTK.txt` and `programs.sh` are in `../../PUTK/2026-12-28/`. The program is PEX: 5000 times PUTK of R/S, count in R07.
- `probe.diff` is test code for the simulator. `serve` then processes one key event per cycle, as the main cycle of the calculator does. EXIT can be given while the 100th R/S waits, and NOCLEAR gives the behaviour before the fix.
- `programs.sh` needs `./rejig`, built as in `tools/rejig/BUILD.md`.
- `build.sh` exports the commit to `build.sim.debug/<version>`, applies the changes and builds. It prints warnings, sizes and SHA-256. Build this repository once before, for the submodules and the GMP archive.
- Each image gives four linker warnings, two for `_gettimeofday` and two for a segment with RWX permissions. Images without the fix give the same four. The simulators give none.
- Run `serve` and `--remote` outside a sandbox, and one simulator with `serve` at a time.
- A rebuilt image can have another SHA-256. The values identify the images as tested.
- Tests 2, 3 and 5 were repeated from the files in this folder, on cb6488ddbe, with the results below.
- Host: Apple M3, macOS 15.7.3. Compiler of the images: arm-none-eabi-gcc 14.2.1.

In tests 1 to 4, R07 is taken twice after EXIT. Two equal values above 0: the program stopped.

<a id="test-1"></a>

## Test 1: serial EXIT without the fix, on the R47

- **Expected Outcome:** every EXIT stops PEX.
- **Test Method:** `press "@k 32"` over `--remote` during PEX, three rounds. The script of that run is not in this folder. `exitserial.py` runs the same test:
```
python3 $H/exitserial.py TPUTKfix 12
```
- **Measured Outcome:** 2 of 3 stopped. In round 3, R07 was 4953 before EXIT, 4932 after it and 4896 four seconds later.
- **Test Tool used:** t47 DSL over `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** R47 with L, client of the same version.

<a id="test-2"></a>

## Test 2: EXIT while an R/S waits, on the simulator

- **Expected Outcome:** without the fix the program continues, with the fix it stops. Without EXIT, the control, it continues in both.
- **Test Method:** `exitqueued.sh` gives the request EXIT at the moment the 100th R/S waits in the key buffer. R07 is taken after 2 seconds and 1 second later.
```
bash $H/exitqueued.sh
```
- **Measured Outcome:** as expected.

| Version         | EXIT                      |  R07 | R07, 1 s later | Program       |
|-----------------|---------------------------|-----:|---------------:|---------------|
| Without the fix | none                      | 4883 |           4823 | continues     |
| Without the fix | while the 100th R/S waits | 4881 |           4821 | **continues** |
| With the fix    | none                      | 4884 |           4827 | continues     |
| With the fix    | while the 100th R/S waits | 4901 |           4901 | stopped       |

- **Test Tool used:** t47 DSL, `serve`, `probe.diff`.
- **Test Hardware, Software, Firmware, Version numbers:** A.

<a id="test-3"></a>

## Test 3: EXIT at 12 moments, over the full link

- **Expected Outcome:** without the fix some of the 12 continue, with the fix all stop.
- **Test Method:** one simulator with `serve` takes the place of the calculator, a second one sends the requests with `--remote`. Each round sends EXIT at another moment.
```
python3 $H/exitlink.py without 12
python3 $H/exitlink.py with 12
```
- **Measured Outcome:** without the fix 5 of 12 stopped, with the fix 12 of 12. Both controls without EXIT continued: 4975, 4900 and 4972, 4898.
- An earlier run without the fix stopped 4 of 12. The count depends on the moment of each EXIT.
- **Test Tool used:** t47 DSL, `serve` and `--remote`, `probe.diff`.
- **Test Hardware, Software, Firmware, Version numbers:** A, as target and as client.

<a id="test-4"></a>

## Test 4: serial EXIT with the fix, on the R47

- **Expected Outcome:** 12 of 12 stopped. The control without EXIT continues.
- **Test Method:** the calculator procedure. Each round sends EXIT at another moment and takes R07 twice, two seconds apart.
```
python3 $H/exitserial.py TSEREXIT 12
```
- **Measured Outcome:** 12 of 12 stopped. R07 was between 4992 and 4980. The control continued, 4993 and 4971.
- **Test Tool used:** t47 DSL over `--remote`, `exitserial.py`.
- **Test Hardware, Software, Firmware, Version numbers:** R47 with K, client of the same version.

<a id="test-5"></a>

## Test 5: test suite

- **Expected Outcome:** no failed test.
- **Test Method:**
```
GIT_CEILING_DIRECTORIES=$PWD/$D make -C $D/TSEREXIT repeattest
```
- **Measured Outcome:** 94,517 passed, 0 failed.
- The suite has no case for a serial request.
- **Test Tool used:** testSuite.
- **Test Hardware, Software, Firmware, Version numbers:** cb6488ddbe + `putk.diff` + `serial-exit.diff`.

<a id="test-6"></a>

## Test 6: serial EXIT with the fix, on the DM42n

- **Expected Outcome:** 12 of 12 stopped. The control without EXIT continues.
- **Test Method:** as test 4, with `dm42n.py` of the PUTK log. `PARTS=3` runs this test alone.
```
PARTS=3 python3 tools/debug-sessions/PUTK/2026-12-28/dm42n.py
```
- **Measured Outcome:** 12 of 12 stopped. R07 was between 4993 and 4980. The control continued, 4994 and 4975.
- The measured run was the full script, without `PARTS`.
- **Test Tool used:** t47 DSL over `--remote`, `dm42n.py`.
- **Test Hardware, Software, Firmware, Version numbers:** DM42n with M, client N.

## Open

- The version without the fix was not loaded on a DM42n.
- The DM42 has no serial console, so this test does not apply to it.
- The DMCP versions of the R47 and the DM42n were not noted.

## Files

The folder contains no binary files. The scripts build every program, simulator and image.

| File                             | Content                                  |
|----------------------------------|------------------------------------------|
| `serial-exit.diff`               | The fix, for cb6488ddbe with `putk.diff` |
| `probe.diff`                     | Test code for the simulator, TSERprobe   |
| `build.sh`                       | Builds of the versions                   |
| `exitqueued.sh`                  | Test 2                                   |
| `exitlink.py`                    | Test 3                                   |
| `exitserial.py`                  | Tests 1 and 4                            |
| `../../PUTK/2026-12-28/`         | `putk.diff`, `PUTK.txt`, `programs.sh`   |
| `../../PUTK/2026-12-28/dm42n.py` | Test 6                                   |
| `../../tree.sh`, `../../make.sh` | Shared scripts                           |
