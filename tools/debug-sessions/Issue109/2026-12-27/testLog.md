# Issues 109 and 634 test log, 2026-12-27

Issue 109: `2 ENTER 2203 yˣ 1 - PRIME?` crashed the DM42, and NEXTP crashed above about 10^318. https://gitlab.com/rpncalculators/c43/-/issues/109
Issue 634: `10 ENTER 299 yˣ NEXTP` in a program crashed the DM42; 10^275 was correct. https://gitlab.com/rpncalculators/c43/-/issues/634
Suspect: GMP work memory on the C stack. !1718 changed the GMP limit for stack blocks from 32512 to 1024 bytes.

## Contents

- [Calculator procedure](#calculator-procedure)
- [Solution](#solution)
- [Set-up](#set-up)
- Tests, in the table
- [Open](#open)
- [Files](#files)

| Test                | Subject                                             | Run on               | Outcome                                                              |
|---------------------|-----------------------------------------------------|----------------------|----------------------------------------------------------------------|
| [Test 1](#test-1)   | 109: PRIME? and NEXTP above 10^308                  | Simulator, DM42n     | Correct, no crash.                                                   |
| [Test 2](#test-2)   | 109: the same, stack depth, GMP limit 1024          | DM42 image, emulated | Correct and within the stack. 2^3217-1 runs out of memory.           |
| [Test 3](#test-3)   | 109: the same, stack depth, GMP limit 32512         | DM42 image, emulated | Stack overflow at 10^318 and 2^2203-1.                               |
| [Test 4](#test-4)   | 634: NEXTP at 10^275, 10^299 and 10^308, in program | Simulator, DM42n     | Correct, no crash.                                                   |
| [Test 5](#test-5)   | 634: the same, stack depth, both GMP limits         | DM42 image, emulated | Limit 1024 fits. Limit 32512 fits at 10^275 and overflows at 10^299. |
| [Test 6](#test-6)   | 109 and 634 on the calculator                       | DM42, DMCP 3.25      | **PRM FAILED: restart without details.** NXT completed.              |
| [Test 7](#test-7)   | PRM with less heap                                  | DM42 image, emulated | A refused block of 17928 bytes gives a restart. NXT is not affected. |
| [Test 8](#test-8)   | Heap left in each case                              | DM42 image, emulated | 2^2203-1 leaves 3523 bytes, NXT 17103.                               |
| [Test 9](#test-9)   | T109b on the calculator                             | DM42, DMCP 3.25      | **PRB: out of memory. Asked 17928, free 11904, largest 11904.**      |
| [Test 10](#test-10) | The same numbers on the normal firmware             | Simulator            | Refused above 10^308. No crash.                                      |

## Calculator procedure

1. DM42n: copy `$D/T109a/build.dmcp5/src/c47-dmcp5/C47.pg5` to the calculator's USB drive and load it with DMCP menu 3, Load Program.
2. Set S.CON and T47 in the USB menu and connect the USB cable.
3. Run test 1, then test 4. The commands are in the tests.
4. DM42: load `C47.pgm` and `C47_qspi.bin` from `$D/T109b/build.dmcp.p4/src/c47-dmcp/`, READP `$D/109/T109B.p47`, then XEQ NXT, PRA, PRB and PRC (test 9).
5. At the end, load the normal firmware and check the programs and the state.

## Solution

- The restart of PRM in test 6 was on a test build without the 10^308 limit. PRB on the DM42 stops because the work table of 17928 bytes does not fit in the 11904 bytes of free heap (test 9). The normal firmware refuses these numbers (test 10).
- Cause, both issues: GMP took the work table of the primality test from the C stack. The DM42 has 8084 bytes of stack. With the old limit the test needs 8232 bytes at 10^299, 8560 at 10^318 and 23244 at 2^2203-1.
- Fix: `TMP_ALLOC` limit 0x400 in `subprojects/packagefiles/gmp-6.2.1/gmp-impl.h:383`. Larger blocks go to the heap. Commits 758f609d79 and 22125fea25, !1718, in the RC1 branch.
- The limit of 10^308 in `src/c47/mathematics/prime.c:21` remains necessary on the DM42. Without it, 2^2209-1 runs out of memory on the calculator (test 9).
- The DM42n is correct in every case, but it has a much larger stack than the DM42. Its result does not prove the stack fix. Tests 2, 3 and 5 do.

## Set-up

Run every command from the repository root, in bash, after these lines:
```
H=tools/debug-sessions/Issue109/2026-12-27
D=build.sim.debug
bash $H/programs.sh
bash $H/build.sh T109a t47 dmcp dmcp5
bash $H/build.sh T109old dmcp
bash $H/build.sh T109b dmcp
```

| Id  | Target                               | Version  | Source                  | SHA-256 (first 16), as tested |
|-----|--------------------------------------|----------|-------------------------|-------------------------------|
| A   | Simulator `./t47`, `make simc47 t47` | f08f45fc | f08f45fccd              | c5105f00ae270f03              |
| B   | Simulator `$D/T109a/t47`             | T109a    | f08f45fccd + debug code | c04cfaddf81baa20              |
| C   | DM42n, `C47.pg5` of T109a            | T109a    | f08f45fccd + debug code | bd096c3f7f054436              |
| D   | DM42, `C47.pgm` of T109a, emulated   | T109a    | f08f45fccd + debug code | fe0ea5e0bda135b8              |
| E   | DM42, `C47.pgm` of T109old, emulated | T109old  | as D, GMP limit 0x7f00  | ab067a96f5861ef3              |
| F   | DM42, DMCP 3.25, `C47.pgm` of T109a  | T109a    | as D                    | fe0ea5e0bda135b8              |

- Debug code of T109a: `limit.diff`, the limit in `prime.c:21` set to 1000, and `probe.diff` and `probe-c.diff` of `../../Issue477/2026-12-27/`. The debug code of issue 477 is inactive while user flags 97, 98 and 99 are clear. An out of memory message restarts the calculator after 5 seconds.
- T109old adds `gmp-32512.diff`. T109b adds `message.diff` to T109a.
- `programs.sh` needs `./rejig`, built as in `tools/rejig/BUILD.md`.
- `build.sh` exports the commit to `build.sim.debug/<version>`, adds the changes and builds. It prints warnings, sizes and SHA-256. Build this repository once before, for the submodules and the GMP archive.
- The emulator is `tools/pgemu/pgemu.py`. It needs python3 with `unicorn` (`tools/pgemu/requirements.txt`). `PYTHON=<path>` selects another python3.
- Run the emulator, `serve` and `--remote` outside a sandbox.
- A rebuilt calculator image has another SHA-256. The GMP library stores the path of its build folder in the image, which can also change the size by a few bytes. In a DM42 image, constants are at other addresses after a rebuild. The SHA-256 values identify the images as tested, not a rebuild.
- The simulator and emulator tests were repeated from the files in this folder, with the results below.
- Host: Apple M3, macOS 15.7.3. GMP: simulator 6.3.0, calculator 6.2.1.
- Stack of the DM42: 8084 bytes, `tools/pgemu/MEASUREMENTS.md`. The emulator does not stop at an overflow, so the overflow is read from the depth. It shows up to about 340 bytes less than a calculator.

<a id="test-1"></a>

## Test 1: 109, PRIME? and NEXTP above 10^308

- **Expected Outcome:** 111 is prime, 222 is not prime. 2^607-1, 2^2203-1, 2^2281-1 and 2^3217-1 are Mersenne primes: 111. 2^2209-1: 222, Python Fermat test. NEXTP(10^318+270) - 10^318 = 273, `nextp-ref.py`.
- **Test Method:** one label per case, `dm42n.sh` for C.
```
for l in PAAA PBBB PCCC PDDD PEEE PFFF; do $D/T109a/t47 --reset -e "readp $D/109/PRIM.p47; xeq $l; puts {$l}; puts [reg X]"; done
bash $H/dm42n.sh
```
- **Measured Outcome:** B and C are correct in every case. Times on C include the link.

| Label | Case             | B   | C   | Time on C |
|-------|------------------|----:|----:|----------:|
| PEEE  | 2^607-1 PRIME?   | 111 | 111 | 3 s       |
| PDDD  | 2^2209-1 PRIME?  | 222 | 222 | 4 s       |
| PAAA  | 2^2203-1 PRIME?  | 111 | 111 | 11 s      |
| PBBB  | 2^2281-1 PRIME?  | 111 | 111 | 16 s      |
| PFFF  | 10^318+270 NEXTP | 273 | 273 | 3 s       |
| PCCC  | 2^3217-1 PRIME?  | 111 | 111 | 39 s      |

- **Test Tool used:** t47 DSL; over `--remote` for C.
- **Test Hardware, Software, Firmware, Version numbers:** B; C (DM42n, T109a, 3616 items).

<a id="test-2"></a>

## Test 2: 109, stack depth, GMP limit 1024

- **Expected Outcome:** Results as test 1. Depth below 8084 bytes.
- **Test Method:** `emu109.sh`, one label per run.
```
for l in PAAA PBBB PCCC PDDD PEEE PFFF; do bash $H/emu109.sh T109a PRIM $l; done
```
- **Measured Outcome:** every depth is below 8084. 2^3217-1 stopped with "GMP is out of memory" and a restart: 25864 bytes requested, 22088 free.

| Label | Stack depth, bytes | Result        |
|-------|-------------------:|---------------|
| PEEE  | 3600               | 111           |
| PDDD  | 5392               | 222           |
| PAAA  | 5580               | 111           |
| PBBB  | 5724               | 111           |
| PFFF  | 4592               | 273           |
| PCCC  | 3824, at stop      | out of memory |

- A first run of PFFF is void: the program on the emulated disk did not contain the label yet ("No such function").
- **Test Tool used:** pgemu, `--stack-watermark`.
- **Test Hardware, Software, Firmware, Version numbers:** D.

<a id="test-3"></a>

## Test 3: 109, stack depth, GMP limit 32512

- **Expected Outcome:** Depth above 8084 bytes where issue 109 reports the crash.
- **Test Method:** as test 2.
```
for l in PEEE PFFF PAAA; do bash $H/emu109.sh T109old PRIM $l; done
```
- **Measured Outcome:** PEEE 4816, fits. PFFF 8560, overflow. PAAA 23244, overflow. PCCC was stopped after 110 s, no reading. PBBB and PDDD were not run.
- **Test Tool used:** pgemu, `--stack-watermark`.
- **Test Hardware, Software, Firmware, Version numbers:** E.

<a id="test-4"></a>

## Test 4: 634, NEXTP in a program

- **Expected Outcome:** Distance to the next prime: 693 at 10^275, 669 at 10^299, 799 at 10^308. `nextp-ref.py`, Miller-Rabin with 40 rounds.
- **Test Method:** labels PHHH, PGGG and PIII. Each runs the steps of the issue, then subtracts the power of ten.
```
./t47 --reset -e "readp $D/109/PRIM.p47; xeq PHHH; puts \"H275=[reg X]\"; xeq PGGG; puts \"G299=[reg X]\"; xeq PIII; puts \"I308=[reg X]\""
$D/T109a/t47 --remote <port of the calculator> -e "readp $D/109/PRIM.p47; xeq PHHH; puts \"H275=[reg X]\"; xeq PGGG; puts \"G299=[reg X]\"; xeq PIII; puts \"I308=[reg X]\""
```
- **Measured Outcome:** A and C: 693, 669, 799. No crash.
- **Test Tool used:** t47 DSL; over `--remote` for C.
- **Test Hardware, Software, Firmware, Version numbers:** A; C (DM42n, T109a).

<a id="test-5"></a>

## Test 5: 634, stack depth, both GMP limits

- **Expected Outcome:** Limit 32512: below 8084 bytes at 10^275, above at 10^299, as the issue reports. Limit 1024: below 8084 in every case.
- **Test Method:** as test 2, both versions.
```
for l in PHHH PGGG PIII; do bash $H/emu109.sh T109a PRIM $l; bash $H/emu109.sh T109old PRIM $l; done
```
- **Measured Outcome:** as expected. The results of D are 693, 669 and 799, read from the captures.

| Label | Case         | D, limit 1024 | E, limit 32512 |
|-------|--------------|--------------:|---------------:|
| PHHH  | 10^275 NEXTP | 4368          | 7752           |
| PGGG  | 10^299 NEXTP | 4224          | 8232, overflow |
| PIII  | 10^308 NEXTP | 4136          | 8232, overflow |

- **Test Tool used:** pgemu, `--stack-watermark`.
- **Test Hardware, Software, Firmware, Version numbers:** D and E.

<a id="test-6"></a>

## Test 6: 109 and 634 on a DM42 calculator

- **Expected Outcome:** NXT: Z 693, Y 669, X 799. PRM: Z 273, Y 222, X 111. BIG: out of memory message, then a restart.
- **Test Method:** load `C47.pgm` and `C47_qspi.bin` from `$D/T109a/build.dmcp.p4/src/c47-dmcp/` and `$D/109/T109.p47`, then READP, `XEQ NXT`, `XEQ PRM`, `XEQ BIG`. The same files were first run on the emulated DM42:
```
for l in NXT PRM BIG; do bash $H/emu109.sh T109a T109 $l; done
```
- **Measured Outcome, calculator:** **PRM FAILED. The DM42 restarted** and showed the DMCP reset screen without details. The case inside PRM at which it restarted is not known. NXT completed without a crash; its three values were not reported. No result was reported for BIG.
- **Measured Outcome, emulated:** NXT and PRM as expected, stack 4368 and 5580 bytes. BIG called `sys_reset`.
- **Test Tool used:** keys, pgemu.
- **Test Hardware, Software, Firmware, Version numbers:** F (DM42, DMCP 3.25, IFC 03.16, T109a); the same files emulated.

<a id="test-7"></a>

## Test 7: PRM with less heap

- **Expected Outcome:** if the restart comes from a refused memory block, PRM restarts and NXT is correct.
- **Test Method:** pgemu refuses each allocation above 17000 bytes.
```
bash $H/emu109.sh T109a T109 PRM --malloc-fail-above 17000
bash $H/emu109.sh T109a T109 NXT --malloc-fail-above 17000
```
- **Measured Outcome:** PRM: the block of 17928 bytes was refused and the firmware called `sys_reset`. NXT, the control: finished, 344 allocations, the largest 4104 bytes, none refused.
- In T109a the debug code shows "T477c: GMP is out of memory" for 5 seconds and restarts without a key. In the normal firmware the message waits for a key.
- **Test Tool used:** pgemu, `--malloc-fail-above`.
- **Test Hardware, Software, Firmware, Version numbers:** the files of F, emulated.

<a id="test-8"></a>

## Test 8: heap left on the DM42

- **Expected Outcome:** little heap is left in the cases of PRM and much more in NXT.
- **Test Method:** one label per case in `T109B.p47`, on T109b, with the allocator of `DMCP_flash_3.31.bin`, the DMCP 3.31 image of SwissMicros, at the repository root. This image is not in the repository. The heap is 90112 bytes. PRA is 10^318+270 NEXTP, PRB is 2^2209-1 PRIME?, PRC is 2^2203-1 PRIME?.
```
for l in NXT PRA PRB PRC; do bash $H/emu109.sh T109b T109B $l --platform DMCP_flash_3.31.bin; done
bash $H/emu109.sh T109b T109B PRC --malloc-fail-above 17000
```
- **Measured Outcome:** all four finished. Heap left at the peak, in bytes:

| Label | Largest block | Taken at peak | Left at peak |
|-------|--------------:|--------------:|-------------:|
| NXT   | 4104          | 73009         | 17103        |
| PRA   | 4360          | 73281         | 16831        |
| PRB   | 17928         | 84349         | 5763         |
| PRC   | 17672         | 86589         | 3523         |

- The emulator leaves out the memory that DMCP takes for itself, so a DM42 has less than this.
- With the block refused, T109b shows "T109b: GMP is out of memory. Asked 17672 free 23688 largest 23664" and calls `sys_reset`. On T109b the message waits for a key.
- **Test Tool used:** pgemu, `--platform`, `--malloc-fail-above`.
- **Test Hardware, Software, Firmware, Version numbers:** T109b: `C47.pgm` f4604dd4965b3308, `C47_qspi.bin` 45fa52881b057d56, as tested. DMCP 3.31 image, allocator only.

<a id="test-9"></a>

## Test 9: T109b on the DM42 calculator

- **Expected Outcome:** the correct value, or the out of memory message with its three numbers.
- **Test Method:** step 4 of the calculator procedure.
- **Measured Outcome, calculator:** **PRB: "GMP is out of memory", asked 17928, free 11904, largest 11904.** PRA and PRC not reported.
- **Test Tool used:** none, run on the calculator.
- **Test Hardware, Software, Firmware, Version numbers:** DM42, DMCP 3.25, T109b as in test 8.

- At the same request the emulated DM42 has 23688 bytes free (`bash $H/emu109.sh T109b T109B PRB --malloc-fail-above 17800`), the calculator 11784 less.
- Taken from the last column of test 8, that leaves about 5300 bytes for NXT on the calculator. This is an estimate.

<a id="test-10"></a>

## Test 10: the same numbers on the normal firmware

- **Expected Outcome:** the numbers above 10^308 are refused, 10^308 NEXTP gives a distance of 799.
- **Test Method:**
```
./t47 --reset -e 'nim 2; nim 2209; yˣ; nim 1; xeq -; prime?'
./t47 --reset -e 'nim 10; nim 318; yˣ; nextp'
./t47 --reset -e 'nim 10; nim 308; yˣ; nextp; nim 10; nim 308; yˣ; xeq -; puts "X=[reg X]"'
```
- **Measured Outcome:** the first two stop with "The input value is outside of the domain" and X is unchanged. The third gives 799.
- **Test Tool used:** t47 DSL.
- **Test Hardware, Software, Firmware, Version numbers:** A.

## Open

- The case at which PRM restarted in test 6 was not seen. PRB is the first case of PRM that needs more heap than the DM42 has free. PRA and PRC were not reported in test 9.
- Before test 6, no test on a DM42 calculator was run in this session. !1718 reports a DM42 run of the 634 program without a crash for its first commit, 22125fea25, which sends every block to the heap. It reports none for the merged setting, 758f609d79.
- !1718 is marked "Closes #634" and was merged on 2026-10-09. Issues 109 and 634 were closed on 2026-12-27.
- The crash screen was not reproduced. The overflow is measured, the crash that follows from it is concluded.

## Files

| File                                             | Content                                                                       |
|--------------------------------------------------|-------------------------------------------------------------------------------|
| `build.sh`, `programs.sh`                        | Builds of the versions, encoding of the programs                              |
| `limit.diff`                                     | The limit of 10^308 in `prime.c` set to 1000                                  |
| `gmp-32512.diff`                                 | The GMP limit before !1718                                                    |
| `message.diff`                                   | The out of memory message with the three numbers, T109b                       |
| `PRIM.txt`, `T109.txt`, `T109B.txt`              | Program listings                                                              |
| `emu109.sh`                                      | Emulator tests                                                                |
| `dm42n.sh`                                       | DM42n test, test 1                                                            |
| `nextp-ref.py`                                   | Distance from 10^e to the next prime, 40 Miller-Rabin rounds, Python integers |
| `../../tree.sh`, `../../make.sh`, `../../emu.sh` | Shared scripts                                                                |
