# Polar display digits test log, 2026-12-29

Subject: a polar complex number entered as 5.42 at 89 grad is displayed with a wrong last digit or false zeros in ALL with TRL0 set.
Question: which number of computing digits, rounded to which number of digits, is correct and quickest on the calculator.

## Contents

- [Calculator procedure](#calculator-procedure)
- [Findings](#findings)
- [Set-up](#set-up)
- Tests, in the table
- [Open](#open)
- [Files](#files)

| Test              | Subject                                     | Run on                 | Outcome                                                               |
|-------------------|---------------------------------------------|------------------------|-----------------------------------------------------------------------|
| [Test 1](#test-1) | Time and wrong texts, eight ways            | Simulator              | 21 to 19 fixed is quickest. 39 to 32 and 21 to 19 have 0 wrong of 99. |
| [Test 2](#test-2) | Rehearsal of test 3 over --remote           | Simulator to simulator | Same wrong counts, times within 4 % of test 1.                        |
| [Test 3](#test-3) | Time and wrong texts, no RESET between runs | R47                    | The two rounds of one column differ by up to 6 ms. Use test 5.        |
| [Test 4](#test-4) | Rehearsal of test 5                         | Simulator to simulator | Correct.                                                              |
| [Test 5](#test-5) | RESET, load, run for every value            | R47                    | **The final times.** Both rounds agree to 0.5 ms or less.             |

## Calculator procedure

1. Save the state of the calculator.
2. Copy `R47_T118.pg5` to the USB drive of the calculator and load it with the DMCP menu, Load Program.
3. Open the I/O menu, then the USB menu. Set S.CON and T47.
4. Connect USB. `reset.sh` runs on the computer. It waits up to two hours until the calculator answers as T118, saves the state of the calculator as `T118<time>.sav`, runs test 5, loads the state again and ends with `ALL OK`. The run takes 8 minutes.
5. Load the normal firmware again.

## Findings

- 41 to 34 and 42 to 34 display 17 of 99 entered angles wrong. The stored real and imaginary parts have 34 digits, and their rounding error appears in digit 34 of the angle. More computing digits do not remove an error of the input.
- 41 and 42 digits take 5 to 6.5 times as long per number as 39 on the simulator. The arctangent has a table method up to 39 digits. Above 39, `atanEffectiveDigits()` in `src/c47/mathematics/wp34s.c` selects the 75 digit series.
- On the simulator 39 to 32 is quicker than the 21 to 19 with a second computation at 39 digits. It is slower than 21 to 19 fixed, which has no second computation.
- The R47 confirms this order (test 5). A screen with four long numbers takes 2.00 ms longer in 350 ms with 39 to 32 than with 21 to 19 fixed.
- A time is repeatable on the R47 only when every value starts from a RESET (tests 3 and 5).

## Set-up

| Id  | Target                 | Version, as answered | Source                                 | SHA-256 (first 16) |
|-----|------------------------|----------------------|----------------------------------------|--------------------|
| A   | R47 simulator `t47r47` | R47 T118, 3616 items | 36c47ac6a4 + `fix.diff` + `probe.diff` | 7d429c1969432c1c   |
| B   | R47, `R47_T118.pg5`    | R47 T118, 3616 items | 36c47ac6a4 + `fix.diff` + `probe.diff` | 72df4a1568c43d08   |

```
bash tools/debug-sessions/PolarDigits/2026-12-29/build.sh t47r47 dmcp5r47
```

- `fix.diff`: the correction with 39 digits, the second computation near a rounding boundary, and the printer width.
- `probe.diff`: the eight ways, and TICKS# replaced by the timing function. TICKS# takes 10 * test + way from X and returns the result in X.
- Compiler for B: arm-none-eabi-gcc 14.2.1. The build log has the linker warnings `_gettimeofday is not implemented` and `LOAD segment with RWX permissions`, and no compiler warning.
- Host: Apple Silicon Mac, macOS.

| Way | Computed digits                  | Rounded to  | Second computation |
|-----|----------------------------------|-------------|--------------------|
| 0   | up to 19, from the display width | not rounded | no                 |
| 1   | 39                               | not rounded | no                 |
| 2   | 39                               | 32          | no                 |
| 3   | 41                               | 34          | no                 |
| 4   | 42                               | 34          | no                 |
| 5   | two more than the rounded digits | up to 19    | at 39 digits       |
| 6   | two more than the rounded digits | up to 19    | no                 |
| 7   | 21                               | 19          | no                 |

Every value is converted to 34 digits before it is displayed. The rounding is half even.

| Column          | Content                                                            |
|-----------------|--------------------------------------------------------------------|
| long number     | us per text, 20 numbers with 34 digits in both parts               |
| entered number  | us per text, 20 numbers 5.42 at 13, 17 ... 89 grad                 |
| screen, long    | us per full screen refresh with four long numbers in X, Y, Z and T |
| screen, entered | us per full screen refresh with four entered numbers               |
| wrong of 99     | texts of 5.42 at 1 to 99 grad that do not have the entered digits  |

Each time is measured over at least 1.2 s, in ALL 0 with TRL0 set. Both rounds are given.

<a id="test-1"></a>

## Test 1: eight ways, simulator

- **Expected Outcome:** 39 to 32 has 0 wrong and is quicker than 21 to 19. Way 0 has wrong texts, as the control.
- **Test Method:**
```
build.sim.debug/T118/t47r47 --headless --reset --script $PWD/tools/debug-sessions/PolarDigits/2026-12-29/timing.t47
```
- **Measured Outcome:** The expected order is not confirmed: way 7 is quicker than 39 to 32.

| Way                    | long number | entered number | screen, long | screen, entered | wrong of 99 |
|------------------------|-------------|----------------|--------------|-----------------|-------------|
| 7, 21 to 19 fixed      | 30 / 30     | 13 / 13        | 458 / 454    | 337 / 337       | 0           |
| 2, 39 to 32            | 43 / 43     | 24 / 24        | 505 / 504    | 379 / 379       | 0           |
| 6, 21 to 19 by width   | 68 / 68     | 13 / 13        | 606 / 606    | 335 / 336       | 0           |
| 5, 21 to 19, 2nd at 39 | 194 / 194   | 13 / 13        | 1111 / 1111  | 336 / 337       | 0           |
| 1, 39                  | 43 / 43     | 27 / 27        | 506 / 506    | 404 / 403       | 17          |
| 3, 41 to 34            | 210 / 210   | 175 / 174      | 1184 / 1176  | 996 / 995       | 17          |
| 4, 42 to 34            | 209 / 209   | 177 / 176      | 1171 / 1170  | 995 / 999       | 17          |
| 0, up to 19            | 63 / 63     | 27 / 27        | 585 / 585    | 407 / 407       | 26          |

- **Test Tool used:** t47 DSL.
- **Test Hardware, Software, Firmware, Version numbers:** A.

<a id="test-2"></a>

## Test 2: rehearsal over --remote, simulator to simulator

- **Expected Outcome:** as test 1, ending with `ALL OK`.
- **Test Method:** outside a sandbox, because it needs a pseudo-terminal.
```
bash tools/debug-sessions/PolarDigits/2026-12-29/run.sh sim
```
- **Measured Outcome:** `ALL OK`. Same wrong counts as test 1, times within 4 %. Values in `log-sim-010644.txt`.
- **Test Tool used:** t47 DSL, `serve` and `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** A as target and as client.
- Void: `log-sim-010340.txt`, `log-sim-010454.txt`, `log-sim-010521.txt`, `log-sim-010602.txt`. The client was started without `--headless`, then with a relative path to the script. No timing was run.

<a id="test-3"></a>

## Test 3: eight ways, R47

- **Expected Outcome:** the wrong counts of test 1. The order of the times is the question of the test.
- **Test Method:** the calculator procedure, then
```
bash tools/debug-sessions/PolarDigits/2026-12-29/run.sh
```
- **Measured Outcome:** `ALL OK`. The wrong counts are those of test 1. Output in `log-R47-011747.txt`. Times in us:

| Way                    | long number   | entered number | screen, long    | screen, entered | wrong of 99 |
|------------------------|---------------|----------------|-----------------|-----------------|-------------|
| 7, 21 to 19 fixed      | 1750 / 1750   | 766 / 766      | 353250 / 353250 | 342500 / 336500 | 0           |
| 2, 39 to 32            | 2287 / 2287   | 1295 / 1295    | 355500 / 355500 | 344500 / 338500 | 0           |
| 6, 21 to 19 by width   | 3878 / 3878   | 766 / 766      | 361750 / 361750 | 342750 / 336750 | 0           |
| 5, 21 to 19, 2nd at 39 | 10175 / 10175 | 771 / 771      | 386250 / 386250 | 342500 / 336500 | 0           |
| 1, 39                  | 2298 / 2298   | 1498 / 1498    | 355500 / 355500 | 350500 / 346500 | 17          |
| 4, 42 to 34            | 10183 / 10183 | 8721 / 8721    | 387000 / 387000 | 380750 / 377000 | 17          |
| 3, 41 to 34            | 10216 / 10216 | 8692 / 8692    | 387000 / 387000 | 380500 / 376500 | 17          |
| 0, up to 19            | 3629 / 3629   | 1619 / 1621    | 360500 / 360500 | 351500 / 345500 | 26          |

- 41 to 34 takes 5.8 times as long as 21 to 19 fixed for a long number, and 11.3 times for an entered number.
- In the column screen, entered, round 2 is 3.75 to 6 ms shorter than round 1 in every way. Test 5 shows that the time depends on the run before it.
- **Test Tool used:** t47 DSL over `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** B, answers as R47 T118, 3616 items; client A. USB power.

<a id="test-4"></a>

## Test 4: rehearsal of test 5, simulator to simulator

- **Expected Outcome:** the wrong counts of test 1, seven values in the series, and `ALL OK`.
- **Test Method:** outside a sandbox, because it needs a pseudo-terminal.
```
bash tools/debug-sessions/PolarDigits/2026-12-29/reset.sh sim
```
- **Measured Outcome:** `ALL OK`, same wrong counts. Output in `log-reset-sim-013513.txt`. That run has three rounds with the wrong count in each. The script now has two rounds, with the wrong count in round 1.
- SAVEST, RESET and LOADST over the link: register 05 contains 77 before, 0 after the RESET and 77 after LOADST.
- **Test Tool used:** t47 DSL, `serve` and `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** A as target and as client.

<a id="test-5"></a>

## Test 5: RESET, load, run for every value, R47

- **Expected Outcome:** the wrong counts of test 1, and the same times in both rounds.
- **Test Method:** the calculator procedure. Before every value the calculator is RESET and `polt.p47` is loaded. Round 2 has the ways in reverse order.
```
bash tools/debug-sessions/PolarDigits/2026-12-29/reset.sh
```
- **Measured Outcome:** `ALL OK`. Output in `log-reset-R47-013844.txt`. Round 1 / round 2, times in us:

| Way                 | long number   | entered number | screen, long    | screen, entered | wrong of 99 |
|---------------------|---------------|----------------|-----------------|-----------------|-------------|
| 21 to 19, fixed     | 1750 / 1750   | 767 / 767      | 350250 / 350250 | 339750 / 339750 | 0           |
| 39 to 32            | 2287 / 2287   | 1296 / 1296    | 352250 / 352250 | 342000 / 342000 | 0           |
| 21 to 19, by width  | 3878 / 3878   | 767 / 767      | 358750 / 358750 | 339750 / 339750 | 0           |
| 21 to 19, 2nd at 39 | 10175 / 10175 | 771 / 771      | 383250 / 383250 | 339750 / 339750 | 0           |
| 39                  | 2298 / 2298   | 1500 / 1498    | 352500 / 352500 | 348000 / 348000 | 17          |
| 42 to 34            | 10183 / 10183 | 8721 / 8714    | 384000 / 384000 | 377750 / 377750 | 17          |
| 41 to 34            | 10216 / 10216 | 8692 / 8700    | 384250 / 384250 | 377750 / 377250 | 17          |
| up to 19 (master)   | 3629 / 3629   | 1621 / 1621    | 357500 / 357500 | 348500 / 348500 | 26          |

- MEM# is 258524 before every run.
- The clock has steps of 1 ms. One screen value is the mean of four refreshes, so its step is 250 us. The largest difference between the rounds is 500 us for a screen, 8 us for an entered number and 0 for a long number.
- Seven runs of way 39 to 32 after one RESET, with no RESET between them:

| Run | Test            | Time, us | MEM# before |
|-----|-----------------|----------|-------------|
| 1   | screen, entered | 342000   | 258524      |
| 2   | screen, entered | 339750   | 258420      |
| 3   | screen, entered | 340000   | 258340      |
| 4   | screen, entered | 339750   | 258340      |
| 5   | screen, long    | 352250   | 258340      |
| 6   | screen, entered | 341750   | 258340      |
| 7   | screen, entered | 340000   | 258340      |

- The time is about 2 ms longer after a RESET and after a run with long numbers. Runs 6 and 7 have the same free memory and differ by 1.75 ms, so the amount of free memory is not the cause.
- **Test Tool used:** t47 DSL over `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** B, answers as R47 T118, 3616 items; client A. USB power.

## Open

- Which part of the refresh takes the 2 ms in the series of test 5 was not measured. The number of free memory regions was not measured.
- The wrong counts cover 5.42 at whole grad angles. Way 7 was not tested in the firmware on angles near a rounding boundary.
- The runs are on USB power. The speed on battery is not measured.

## Files

| File              | Content                                         |
|-------------------|-------------------------------------------------|
| `build.sh`        | Builds the simulator and the calculator image   |
| `run.sh`          | Test 3, and test 2 with `sim`                   |
| `timing.t47`      | DSL script of tests 1 to 3                      |
| `reset.sh`        | Test 5, and test 4 with `sim`                   |
| `polt.txt`        | Program of tests 4 and 5, encoded by `reset.sh` |
| `fix.diff`        | Correction under test                           |
| `probe.diff`      | Eight ways and the timing function              |
| `log-sim-*.txt`   | Output of test 2 and of the void runs           |
| `log-R47-*.txt`   | Output of test 3, written by `run.sh`           |
| `log-reset-*.txt` | Output of tests 4 and 5, written by `reset.sh`  |
| `../../tree.sh`   | Shared script used by `build.sh`                |
