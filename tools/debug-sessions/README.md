# Debug sessions

This folder contains the test logs of debug sessions on the simulator and on the calculator. [INDEX.md](INDEX.md) lists every session.

## Folders

- One folder per issue and one folder per date in it: `Issue<number>/<yyyy-mm-dd>/testLog.md`.
- Without an issue, the folder has the name of the function or the subject: `PUTK/<yyyy-mm-dd>/testLog.md`. The Issue column of `INDEX.md` is then `none`.
- Every new session gets a line in `INDEX.md`.
- The Status column of `INDEX.md` contains only `closed` or `remains open`, as on GitLab. The Result column gives no opinion on closing.

## Closing message on GitLab

- The last line of every closing message is the path of the log, as a link:
```
Log: [tools/debug-sessions/Issue<number>/<yyyy-mm-dd>/testLog.md](https://gitlab.com/rpncalculators/c43/-/blob/master/tools/debug-sessions/Issue<number>/<yyyy-mm-dd>/testLog.md)
```
- The link opens once the log is in master.
- A log for two issues is in the folder of the first one. Both closing messages link to that log.

## Rules for a log

- The log is terse and has no padding.
- It contains all the data needed to reproduce every test: commands, scripts, test programs, the diff of the debug code, versions and SHA-256 of the images.
- Scripts, program listings and diffs are files beside the log. The log and these files refer to nothing outside the repository. An exception is a file of another supplier, such as a DMCP image. The log names it and its supplier.
- Commands run from the repository root, with relative paths. No user name, home folder or serial port of one computer.
- Build output, encoded programs, captures and run logs go to `build.sim.debug/`, which git ignores.
- Repeat the tests from the files in the folder before the log is finished.
- It starts with the contents: a table with every test and its outcome.
- The first section after the contents is the calculator procedure.
- Every test set starts with these five entries, in this order:
  1. **Expected Outcome:**
  2. **Test Method:**
  3. **Measured Outcome:**
  4. **Test Tool used:**
  5. **Test Hardware, Software, Firmware, Version numbers:**
- The expected outcome is decided before the run.
- A void run stays in the log, with the reason.
- A conclusion that was not measured is marked as such. What was not tested is listed under Open.

## Shared scripts

| Script                                          | Use                                                                                              |
|-------------------------------------------------|--------------------------------------------------------------------------------------------------|
| `tree.sh <name> <commit>`                       | Exports a commit, or with `work` the tracked files of the work tree, to `build.sim.debug/<name>` |
| `make.sh <name> <version> <target>...`          | Builds simulators and calculator images there, prints warnings, sizes and SHA-256                |
| `emu.sh <name> <output> <program.p47> "<keys>"` | Runs the DM42 image on the emulated DM42                                                         |
| `sheet.py <out.png> <columns> <bmp>...`         | Puts screen captures on one picture                                                              |

- `make t47dm42` builds a simulator with the memory of the DM42: 65536 bytes and 50 free regions, the define `SIM_DM42_RAM`. Run it with `--headless`.
- This simulator does not cover the C stack and the GMP heap of the DM42. `emu.sh` measures both.

## Test run on a calculator

This section contains every rule for the run. [Where to find what](#where-to-find-what) lists the other files. Open one only for what it contains.

### The user

The user loads the image with DMCP menu 3, Load Program, sets S.CON and T47 in the USB menu and connects USB. The script does everything else.

- Give the full path of the image and these steps in one message. Start the script in the background in the same turn.
- **Never ask the user to build, to start a script, to report that the calculator is connected, or to send a message.** The script detects the calculator.
- S.CON and T47 cannot be set over the link.
- A test that can restart the calculator needs one more step from the user: run SAVEAUT after S.CON and T47 are set. A restart loads that state, and the link works again.

### The image

- Every build gets a new version name, such as T119. A name is never used twice. `t47` stops when the version name or the item count of the calculator differs from that of `t47`, so an answer proves which image is loaded.
- Build `t47` and the image from the same tree with the same name. `make.sh` builds the C47 targets. For the R47, copy `PolarDigits/2026-12-29/build.sh`.
- Put the version name in the file name of the image: `R47_T119.pg5`.
- The DM42n and the R47 take one `.pg5` file. The DM42 takes `C47.pgm` and `C47_qspi.bin` of the same build, and both are loaded.
- The DM42 is not tested over `--remote`. Run the image with `emu.sh` first, then give the user the keys to press.
- Debug code is only in the export in `build.sim.debug/`, never in a commit. Its diff is a file beside the log.

### The script

- Rehearse it on a simulator that takes the place of the calculator:
```
t47 --headless --reset -e "flag S.CON 1; flag T47 1; serve 1500"
```
- `serve` prints the port for the script. The rehearsal and the USB port do not work inside a sandbox.
- The script tests the USB port every 5 seconds for two hours. `$T` is the path of `t47`:
```
for i in $(seq 1 1400); do
  D=$(ls /dev/cu.usbmodem* /dev/ttyACM* 2>&1 | grep '^/dev/' | head -1)
  if [ -n "$D" ]; then
    if timeout 20 "$T" --headless --remote "$D" -e 'puts "READY"' 2>&1 | grep -q '^READY'; then
      break
    fi
  fi
  sleep 5
done
```
- Every `t47` call has `--headless` and a `timeout`. Programs and scripts are given with their absolute path.
- The port takes one program at a time. Close 47view and every other serial program.
- Save the state with `savest` before the first RESET, because a RESET erases the memory. Stop if it was not saved. Load it with `loadst` at the end.
- **Every measurement starts from the same state: RESET, load the program, run.** `t47 --reset --remote <port>` does the RESET and keeps S.CON and T47. `readp` loads the program.
- Print every result on a line with a marker, such as `VAL`, and check its form. Stop at the first result that is missing.
- Print the name of a case before it runs. After a crash, the last line is the case that caused it.
- After a case that fills the memory, run a short program with a known result. This shows whether the calculator is still usable.
- Write the log beside `testLog.md` during the run, with the date and the SHA-256 of the image, `t47` and the program. The last line is `ALL OK` or `NOT OK` with the reason.

### Commands over the link

- `sf` and `cf` set and clear user flags. `flag` addresses system flags.
- `savest` and `loadst` use the flash disk of the calculator. A file name has at most 48 bytes. `snap` writes its files on the computer.
- `asn`, `tsvfn` and `serve` do not work with `--remote`.
- An error of the calculator is printed as `Remote error <n>: <text>`. The command after an error only clears it, so start a new `t47` call for the next case.

### Timing

- Measure at least 1.2 s per value. The clock has steps of 1 ms.
- Measure in two rounds, the second in reverse order, with a RESET before every value. The rounds then agree to 0.5 ms in 350 ms on the R47. Without the RESET they differed by up to 6 ms.
- A difference between the rounds is a fault of the test until it is explained.
- Include the current code as the control, and check the result of every version as well as its time.
- Give times of the calculator. The ratio between two versions is different on the simulator.

### After a crash

- Note the message or the crash report before a key is pressed. The values of `pc` and `lr` give the function, with the `.elf` file of that build:
```
arm-none-eabi-addr2line -f -i -e <file.elf> <pc> <lr>
```
- A program that was loaded after the last SAVEAUT is gone after a restart. Load it again with `readp`.

### At the end

- Clear the user flags of the debug code and load the saved state.
- Tell the user to load the normal firmware again and to check the programs and the state.

### Where to find what

`AGENTS.md` section 9 requires `res/SCRIPTS/cli_automation_examples.txt` to be read in full before `t47` is used. The other files are for one purpose each.

| File                                         | Contents                                                                                   |
|----------------------------------------------|--------------------------------------------------------------------------------------------|
| `res/SCRIPTS/cli_automation_examples.txt`    | The commands of `t47`, with a section on `--remote` and `serve`                            |
| `tools/47view/SERIAL_CONSOLE_QUICKSTART.md`  | Section 6 key codes, section 7 the keys to the USB menu, section 18 the serial requests    |
| `PolarDigits/2026-12-29/reset.sh`            | **The script to copy**: wait, saved state, RESET before every value, two rounds, rehearsal |
| `PolarDigits/2026-12-29/build.sh`            | Simulator and image for the R47                                                            |
| `PolarDigits/2026-12-29/probe.diff`          | Several versions of the code in one image, and a timing function for a program             |
| `Issue416/2026-12-27/dm42n.sh`               | Cases that can crash the calculator, with a check after each case                          |
| `Issue416/2026-12-27/rehearse.sh`            | The rehearsal of `dm42n.sh`                                                                |
| `Issue477/2026-12-27/testLog.md`, tests 8, 9 | Debug code switched by user flags, and a crash report traced to its function               |
| `Issue109/2026-12-27/emu109.sh`              | One program label on the emulated DM42, with the stack depth in the report                 |
