# Issue 477 test log, 2026-12-27

Issue: `LBL EEE x²`, `0 ENTER 10000 ENTER 1 iΣₙ EEE` crashed a DM42n in `__gmpz_mul` (2024-11-24).
Suspect: iΣₙ did not free the term of each iteration. 39b0665597 (2025-05-09) added the free.
!1718 (2026-10-09) added the out-of-memory stop in `src/c47/memory.c`.

## Contents

- [Calculator procedure](#calculator-procedure)
- [Solution](#solution)
- [Set-up](#set-up)
- Tests, in the table
- [Open](#open)
- [Files](#files)

| Test                | Subject                                                 | Run on           | Outcome                                                          |
|---------------------|---------------------------------------------------------|------------------|------------------------------------------------------------------|
| [Test 1](#test-1)   | Sum of the issue, current code                          | Simulator, DM42n | Correct, no crash.                                               |
| [Test 2](#test-2)   | More iterations and larger integers, current code       | Simulator, DM42n | Correct, no crash.                                               |
| [Test 3](#test-3)   | Key route of the issue, current code                    | DM42n            | Correct, no crash.                                               |
| [Test 4](#test-4)   | PRIME? on large integers (issue 109)                    | Simulator, DM42n | No crash. Above 10^308: domain error, simulator only.            |
| [Test 5](#test-5)   | Leak on, 40000 byte GMP limit                           | Simulator        | Out-of-memory message; with the stop off, crash in `__gmpz_mul`. |
| [Test 6](#test-6)   | Rehearsal of the DM42n scripts                          | Simulator        | As test 5, after 12 blocks of 1000 terms.                        |
| [Test 7](#test-7)   | Rehearsal over --remote                                 | Simulator        | As test 6, each block printed before the stop.                   |
| [Test 8](#test-8)   | Leak on, out-of-memory stop on                          | DM42n            | Out of memory at 40000 bytes, between 9000 and 10000 terms.      |
| [Test 9](#test-9)   | Leak on, out-of-memory stop off                         | DM42n            | Crash in `__gmpz_mul`, as in 2024.                               |
| [Test 10](#test-10) | Every exit of iΣₙ and iΠₙ                               | Simulator        | No memory left allocated in 12 cases.                            |
| [Test 11](#test-11) | Repeated addition of 2024 against the multiply, leak on | Simulator        | Both run out of memory after 12401 terms.                        |
| [Test 12](#test-12) | Additions only, leak on                                 | DM42n            | Out of memory at 39992 bytes, between 9900 and 10000 terms.      |

## Calculator procedure

1. Build the custom firmware with the debug code: `probe.diff`, version name T477b. The build commands are in Set-up.
2. Copy `$D/T477b/build.dmcp5/src/c47-dmcp5/C47.pg5` to the calculator's USB drive and load it with DMCP menu 3, Load Program.
3. Open the I/O menu, then the USB menu. Set S.CON and T47.
4. Run SAVEAUT, with S.CON and T47 set. A restart loads the state of the last SAVEAUT, so the calculator is ready for communication again without a key press in the menus.
5. Connect the USB cable. Check the link; the answer shows the version name:
```
$D/T477b/t47 --remote $P -e 'puts "X=[reg X]"'
```
6. Load the test program with `readp` at the start of each test. A restart removes a program that was loaded after the last SAVEAUT.
7. After an out-of-memory message, note the text on the screen and press a key to restart. After a crash, note the crash report first.
8. At the end, clear flags 98 and 99, load the normal firmware and check the programs and the state.

Debug code in T477b, for this session only:

- User flag 99 set: the term of each iteration is not freed, as before 39b0665597.
- User flag 98 set: a failed allocation returns NULL to GMP, as before !1718.
- The out-of-memory message shows the GMP total in bytes.
- Set and clear the flags with `sf` and `cf`. The DSL command `flag` addresses the system flags.

## Solution

- Cause: iΣₙ and iΠₙ allocated a long integer for the term of each iteration and did not free it. The GMP memory ran out, GMP received a NULL pointer and crashed in `__gmpz_mul`.
- Fix: `longIntegerFree(xLi);` after the add or multiply, `src/c47/solver/isumprod.c:118`. Commit 39b0665597, in master. No further code change is needed for this issue.
- Proof: with the fix the sum of the issue is correct on the DM42n (tests 1 and 3). With that line disabled the DM42n runs out of GMP memory: it displays the !1718 message (test 8), or crashes in `__gmpz_mul` as in 2024 when that stop is off too (test 9).
- The 12 cases of test 10 leave no GMP memory allocated (simulator). An EXIT or R/S key press during the sum was not run.
- The 2024 conclusion that `__gmpz_mul` was at fault and iΣₙ was not is wrong. With the leak on, a sum with additions only runs out of memory too (tests 11 and 12).

## Set-up

Run every command from the repository root, in bash, after these lines:
```
H=tools/debug-sessions/Issue477/2026-12-27
D=build.sim.debug
bash $H/programs.sh
P=<port of the calculator>
bash $H/build.sh T477b t47 dmcp5
bash $H/build.sh T477c t47
```

| Id  | Target                               | Version, as answered     | Source                    | SHA-256 (first 16), as tested |
|-----|--------------------------------------|--------------------------|---------------------------|-------------------------------|
| A   | Simulator `./t47`, `make simc47 t47` | C47 f08f45fc, 3616 items | f08f45fccd                | c5105f00ae270f03              |
| B   | DM42n, as found                      | C47 f08f45fc, 3616 items | not built here            | not known                     |
| C   | Simulator `$D/T477b/t47`             | C47 T477b, 3616 items    | f08f45fccd + `probe.diff` | 0738549aa8d02a42              |
| D   | DM42n, `C47.pg5` of T477b            | C47 T477b, 3616 items    | f08f45fccd + `probe.diff` | a92cd5873344dd0c              |

- DM42n: USB connected, flags S.CON and T47 set.
- Host: Apple M3, macOS 15.7.3 (24G419). GMP: simulator 6.3.0, calculator 6.2.1. Compiler for D: arm-none-eabi-gcc 14.2.1.
- DM42n operating system: DMCP5 3.58, from the crash report of test 9.
- C in tests 5 and 6 had the same code, but its version was "undefined". The tag was added before test 7.
- User flags in C and D: 99 set = leak on (term not freed). 98 set = out-of-memory stop off (NULL returned to GMP, as in 2024).
- C only: `C47_GMP_CAP=<bytes>` limits the GMP total. A fault prints its call stack and exits with 99.
- Loading D removed EEE from the calculator. Load `$D/477/eee.p47` again after D is installed.
- `programs.sh` needs `./rejig`, built as in `tools/rejig/BUILD.md`.
- `build.sh` exports the commit to `build.sim.debug/<version>`, adds the changes and builds. It prints warnings, sizes and SHA-256. Build this repository once before, for the submodules and the GMP archive.
- A rebuilt calculator image has another SHA-256. The GMP library stores the path of its build folder in the image, which can also change the size by a few bytes. In a DM42 image, constants are at other addresses after a rebuild. The SHA-256 values identify the images as tested, not a rebuild.
- Run `serve` and `--remote` outside a sandbox.
- The simulator tests were repeated from the files in this folder, with the results below.

<a id="test-1"></a>

## Test 1: sum of the issue, current code

- **Expected Outcome:** Σn 0..100 = 5050. Σn² 0..100 = 338350. Σn² 0..10000 = 333383335000. R01 = 1. No crash. Values from n(n+1)/2 and n(n+1)(2n+1)/6.
- **Test Method:** `sum.t47`.
```
./t47 --reset --script $H/sum.t47
./t47 --remote $P --script $H/sum.t47
```
- **Measured Outcome:** A and B: 5050, 338350, 333383335000, R01 = 1. No crash.
- **Test Tool used:** t47 DSL; over `--remote` for B.
- **Test Hardware, Software, Firmware, Version numbers:** A; B (DM42n, f08f45fc).

<a id="test-2"></a>

## Test 2: more iterations and larger integers, current code

- **Expected Outcome:** Σn² 0..30000 = 9000450005000. Π1..400 − 400! = 0. m²/m − m = 0 for m = 2^1600−1. R01 = 3.
- **Test Method:** `stress.t47`.
```
./t47 --reset --script $H/stress.t47
./t47 --remote $P --script $H/stress.t47
```
- **Measured Outcome:** A and B: 9000450005000, 0, 0, R01 = 3. No crash.
- **Test Tool used:** t47 DSL; over `--remote` for B.
- **Test Hardware, Software, Firmware, Version numbers:** A; B (DM42n, f08f45fc).

<a id="test-3"></a>

## Test 3: key route of the issue, current code

- **Expected Outcome:** 333383335000. No crash.
- **Test Method:** ADV, f F1 (iΣₙ), F2 (PROG), then the softkey of EEE. It was F5 with 16 labels in memory; check the capture first.
```
./t47 --remote $P -e "nim 0; nim 10000; nim 1; menu ADV; press @f; press F1; press F2; snap $D/477/hwprog"
./t47 --remote $P -e 'press F5; puts "KEYROUTE X=[reg X] expect 333383335000"'
```
- **Measured Outcome:** 333383335000. No crash.
- **Test Tool used:** t47 DSL key presses over `--remote`; screen capture `hwprog`.
- **Test Hardware, Software, Firmware, Version numbers:** B (DM42n, f08f45fc). EEE loaded by test 1.

<a id="test-4"></a>

## Test 4: PRIME? on large integers (issue 109)

- **Expected Outcome:** 2^2203−1, 2^2281−1, 2^3217−1: no crash; all three are above the 10^308 limit in `prime.c:21`, so a domain error. 2^607−1: true. 2^1021−1: false.
- **Test Method:** 2203: first case of `prime.t47`. The others:
```
./t47 --reset -e "set tag sim; source $H/prime.t47"
./t47 --reset -e 'nim 2; nim 2281; yˣ; nim 1; xeq -; prime?; puts "RETURNED 2281"'
./t47 --reset -e 'nim 2; nim 3217; yˣ; nim 1; xeq -; prime?; puts "RETURNED 3217"'
./t47 --remote $P -e "set d $D/477; nim 2; nim 607; yˣ; nim 1; xeq -; prime?; snap \$d/hw607; nim 2; nim 1021; yˣ; nim 1; xeq -; prime?; snap \$d/hw1021; puts RETURNED"
```
- **Measured Outcome:** A: 2203, 2281, 3217 each "An argument exceeds the function domain". B: 607 true, 1021 false. No crash. 2203, 2281 and 3217 were not run on the DM42n.
- **Test Tool used:** t47 DSL; screen captures `sim2203`, `hw607`, `hw1021`; console text for 2281 and 3217.
- **Test Hardware, Software, Firmware, Version numbers:** A; B (DM42n, f08f45fc).
- Void: cases 2 and 3 of `prime.t47` (2209, 2281). After the error of case 1 they tested the number 1.

<a id="test-5"></a>

## Test 5: leak with a 40000 byte GMP limit, simulator

- **Expected Outcome:** leak off: 333383335000. Leak on, stop on: out-of-memory message. Leak on, stop off: crash in `__gmpz_mul`.
- **Test Method:** Σ0..10000 with `leak.sh <flag 99> <flag 98> <label>`.
```
bash $H/leak.sh cf cf EEE
bash $H/leak.sh sf cf EEE
bash $H/leak.sh sf sf EEE
bash $H/leak.sh sf sf CTL
```
- **Measured Outcome:**

| Leak | Stop | Label    | Result                                                                                       | Exit |
|------|------|----------|----------------------------------------------------------------------------------------------|------|
| off  | on   | EEE (x²) | 333383335000                                                                                 | 0    |
| on   | on   | EEE (x²) | "T477b: GMP is out of memory, GMP total 40008 bytes"                                         | 255  |
| on   | off  | EEE (x²) | signal 11, `__gmpz_mul` < `longIntegerMultiply` < `squareLonI` < `fnSquare`, GMP total 40008 | 99   |
| on   | off  | CTL      | signal 11, `convertLongIntegerRegisterToLongInteger` < `_programmableiSumProd`, total 40008  | 99   |

- **Test Tool used:** t47 DSL; `C47_GMP_CAP=40000`; call stack from the probe.
- **Test Hardware, Software, Firmware, Version numbers:** C.

<a id="test-6"></a>

## Test 6: rehearsal of the DM42n scripts, simulator

- **Expected Outcome:** `leak-hw1.t47`: control 333383335000, then blocks of 333833500 until the out-of-memory message. `leak-hw2.t47`: blocks until a crash in `__gmpz_mul`.
- **Test Method:** GMP limit 100000 bytes.
```
C47_GMP_CAP=100000 $D/T477b/t47 --reset -e "readp $D/477/eee.p47; source $H/leak-hw1.t47"
C47_GMP_CAP=100000 $D/T477b/t47 --reset -e "readp $D/477/eee.p47; source $H/leak-hw2.t47"
```
- **Measured Outcome:** hw1: control correct, 12 blocks correct, then "GMP total 100008 bytes", exit 255. hw2: 12 blocks correct, then signal 11 in `__gmpz_mul` from `squareLonI`, exit 99. The GMP total increased by 8000 bytes per block, 8 bytes per iteration.
- **Test Tool used:** t47 DSL; `C47_GMP_CAP=100000`; call stack from the probe.
- **Test Hardware, Software, Firmware, Version numbers:** C.

<a id="test-7"></a>

## Test 7: rehearsal over --remote, simulator to simulator

- **Expected Outcome:** as `leak-hw1.t47` in test 6, with each block printed before the stop.
- **Test Method:** `dryremote.sh`. The client waits after the target stops. The script ends it after 50 s, exit code 124.
```
bash $H/dryremote.sh
```
- **Measured Outcome:** control correct, 12 blocks printed, target stopped with "GMP total 100008 bytes".
- **Test Tool used:** t47 DSL, `serve` and `--remote`; `C47_GMP_CAP=100000` on the target.
- **Test Hardware, Software, Firmware, Version numbers:** C as target and as client.

<a id="test-8"></a>

## Test 8: leak on, out-of-memory stop on, DM42n

- **Expected Outcome:** control 333383335000 with the leak off. Leak on: blocks of 1000 iterations give 333833500 until the message "T477b: GMP is out of memory, GMP total N bytes".
- **Test Method:** `leak-hw1.t47`. Read N off the screen. A key press restarts the calculator.
```
$D/T477b/t47 --remote $P -e "readp $D/477/eee.p47; source $H/leak-hw1.t47" > $D/477/hw1.log 2>&1
```
- **Measured Outcome:** control 333383335000. Blocks 1 to 9 correct. No answer to block 10: stop between 9000 and 10000 iterations. Screen, read by the user: "GMP is out of memory, GMP total 40000 bytes". Start 12:38:19, last answer 12:38:40.
- **Test Tool used:** t47 DSL over `--remote`; the calculator screen.
- **Test Hardware, Software, Firmware, Version numbers:** D (DM42n, T477b); client C.
- Void: first run at 12:36:57, "label not found: 'EEE'".

<a id="test-9"></a>

## Test 9: leak on, out-of-memory stop off, DM42n

- **Expected Outcome:** crash in `__gmpz_mul`, as in the issue, at the iteration count of test 8.
- **Test Method:** `leak-hw2.t47`, after the restart of test 8.
```
$D/T477b/t47 --remote $P -e "puts \"R01=[reg 01]\"; readp $D/477/eee.p47; source $H/leak-hw2.t47" > $D/477/hw2.log 2>&1
```
- **Measured Outcome:** blocks 1 to 9 correct. No answer to block 10, and the port of the calculator disappeared from the Mac. Start 12:41:18, last answer 12:41:36. Crash in `__gmpz_mul`, as expected. Crash report, read by the user:
```
OS 3.58   PGM C47-T477b   T 2026122712401306   F H
r0 00000000  r1 00000006  r2 00000001  r3 00000000  r12 00000014
lr 081027c5  pc 081c5936  psr 81000000
```
  - pc = `__gmpz_mul`+0x62, `ldr r3, [r3, #0]` with r3 = 0: the data pointer of an operand is NULL.
  - r0 = 0: the result pointer returned by `__gmpz_realloc` is NULL too.
  - lr = return from `getFlag(98)` in `gmpAllocFailed`: the allocation failed and flag 98 was set. Only test 9 had flag 98 set on the DM42n.
  - T is the calculator clock, 12:40:13. It was not compared with the Mac clock of the other times.
- **Test Tool used:** t47 DSL over `--remote`; DMCP5 crash report; the image, with the Arm toolchain 14.2.rel1:
```
E=$D/T477b/build.dmcp5/src/c47-dmcp5/C47.elf
arm-none-eabi-nm -n -S $E
arm-none-eabi-addr2line -f -i -e $E 0x081c5936 0x081027c4
arm-none-eabi-objdump -d --start-address=0x081c58d4 --stop-address=0x081c5abc $E
arm-none-eabi-objdump -d --start-address=0x081027bc --stop-address=0x081027e0 $E
```
- **Test Hardware, Software, Firmware, Version numbers:** D (DM42n, T477b); client C.

<a id="test-10"></a>

## Test 10: every exit of iΣₙ and iΠₙ, simulator

- **Expected Outcome:** A: no GMP memory left allocated at any exit. C with flag 99 set: 8 bytes left per term added.
- **Test Method:** `exits.sh`, one `--reset` run per case. The simulator prints "gmpMemInBytes should be 0" when GMP memory is left allocated (`src/c47/items.c:640`).
```
bash $H/exits.sh ./t47 "" now
bash $H/exits.sh $D/T477b/t47 "sf 99;" leakon
```
- **Measured Outcome:** all 24 runs ended with exit code 0. X was the same in A and C.

| Case    | Exit                        | X              | Terms added | A, bytes left | C, bytes left |
|---------|-----------------------------|----------------|-------------|---------------|---------------|
| sum     | normal, iΣₙ                 | 385            | 10          | 0             | 80            |
| prod    | normal, iΠₙ                 | 13168189440000 | 10          | 0             | 80            |
| down    | normal, step −1             | 385            | 10          | 0             | 80            |
| step0   | step of zero                | 0              | 0           | 0             | 0             |
| badway  | step in the wrong direction | 1              | 0           | 0             | 0             |
| error   | error in the program, iΣₙ   | -1             | 5           | 0             | 40            |
| errprod | error in the program, iΠₙ   | -1             | 5           | 0             | 40            |
| real    | term not an integer, iΣₙ    | 1              | 1           | 0             | 8             |
| realprd | term not an integer, iΠₙ    | 1              | 1           | 0             | 8             |
| nested  | iΣₙ inside iΣₙ              | 220            | 65          | 0             | 520           |
| nesterr | error in the inner iΣₙ      | -1             | 25          | 0             | 200           |
| stop    | STOP step in the program    | 55             | 10          | 0             | 80            |

- An EXIT or R/S key press during the sum was not run. `lblGtoXeq.c:1093` gives it an error code, so by the code it leaves as case `error`.
- **Test Tool used:** t47 DSL; the simulator's GMP memory check.
- **Test Hardware, Software, Firmware, Version numbers:** A; C.

<a id="test-11"></a>

## Test 11: the repeated addition of 2024 against the multiply, leak on, simulator

- **Expected Outcome:** both run out of GMP memory at the same number of terms if the leak is the cause. Only the multiply does if `__gmpz_mul` is the cause.
- **Test Method:** T477c has the `squareLonI()` of the issue text (`probe-c.diff`), selected with flag 97. GMP limit 100000 bytes.
```
C47_GMP_CAP=100000 $D/T477c/t47 --reset -e "readp $D/477/eee.p47; set add 1; source $H/leak-c.t47"
C47_GMP_CAP=100000 $D/T477c/t47 --reset -e "readp $D/477/eee.p47; set add 0; source $H/leak-c.t47"
```
- **Measured Outcome:** both: Σ0..10000 = 333383335000, 12401 terms correct, then "GMP is out of memory, GMP total 100008 bytes". 8 bytes left per term in both.
- **Test Tool used:** t47 DSL.
- **Test Hardware, Software, Firmware, Version numbers:** simulator `$D/T477c/t47`, C47 T477c, f08f45fccd + `probe.diff` + `probe-c.diff`, SHA-256 a888258ba7b1d9fa, as tested.

<a id="test-12"></a>

## Test 12: additions only, leak on, out-of-memory stop on, DM42n

- **Expected Outcome:** control 100010000 with the leak off. Leak on: correct blocks, then a stop near the 9000 to 10000 terms of test 8.
- **Test Method:** the program DBL is `ENTER +`, with no multiply.
```
C47_GMP_CAP=78000 $D/T477b/t47 --reset -e "readp $D/477/dbl.p47; source $H/leak-dbl.t47"
$D/T477b/t47 --remote $P -e "readp $D/477/dbl.p47; source $H/leak-dbl.t47"
```
- **Measured Outcome:** simulator: control correct, 9700 terms, then "GMP total 78008 bytes". DM42n: control correct, correct up to 9900 terms, no answer after that. It stopped between 9900 and 10000 terms. Screen, read by the user: "GMP out of memory 39992". That is 4 bytes per term.
- The sum of the issue has 10001 terms, about 1 % from this limit. A small difference in memory use decides whether it runs through.
- **Test Tool used:** t47 DSL over `--remote`.
- **Test Hardware, Software, Firmware, Version numbers:** D (DM42n, T477b); client C.

## Open

- The 2024 firmware was not rebuilt. That its addition version ran through because it was near the limit is a conclusion from tests 8, 11 and 12, not a measurement.

## Files

| File                                                                    | Content                                                         |
|-------------------------------------------------------------------------|-----------------------------------------------------------------|
| `build.sh`, `programs.sh`                                               | Builds of the versions, encoding of the programs                |
| `probe.diff`                                                            | Debug code of T477b                                             |
| `probe-c.diff`                                                          | T477c: the repeated addition of 2024, the message shown for 5 s |
| `eee.txt`, `exits.txt`, `dbl.txt`                                       | Program listings                                                |
| `sum.t47`, `stress.t47`, `prime.t47`                                    | DSL scripts of tests 1, 2 and 4                                 |
| `leak.sh`, `leak-hw1.t47`, `leak-hw2.t47`, `leak-c.t47`, `leak-dbl.t47` | Tests with the leak on                                          |
| `dryremote.sh`, `exits.sh`                                              | Tests 7 and 10                                                  |
| `../../tree.sh`, `../../make.sh`                                        | Shared scripts                                                  |
