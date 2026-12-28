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

## Rules for the calculator

- Debug code goes in a custom firmware with a version name of the session, never in a commit.
- Set S.CON and T47 in the USB menu, then run SAVEAUT. A restart loads that state, and the calculator is ready for communication again.
- Note the text of an error message or a crash report before a key is pressed.
- At the end, load the normal firmware again and check the programs and the state.

`res/SCRIPTS/cli_automation_examples.txt` describes `t47` and `--remote`. `tools/47view/SERIAL_CONSOLE_QUICKSTART.md` describes the USB menu.
