#!/bin/bash
# emu.sh <name> <output> <program.p47> "<keys>" [pgemu options] : the DM42 image of build.sim.debug/<name> on the emulated DM42
# READP loads the program first, then the keys are pressed. Captures and the report are in build.sim.debug/emu/<output>.
# It needs python3 with unicorn (tools/pgemu/requirements.txt). PYTHON=<path> selects another python3. A sandbox can stop unicorn.
cd "$(dirname "$0")/../.." || exit 1
B=build.sim.debug/$1/build.dmcp.p4/src/c47-dmcp
O=build.sim.debug/emu/$2
P=$(basename "$3")
K=$4
mkdir -p "$O/fs/PROGRAMS"
cp "$3" "$O/fs/PROGRAMS/$P" || exit 1
shift 4
timeout 590 "${PYTHON:-python3}" tools/pgemu/pgemu.py "$B/C47.pgm" --qspi "$B/C47_qspi.bin" --max-instructions 0 --stack-watermark \
  --fs "$O/fs" --read-only --out "$O" --choose "PROGRAMS\\$P" "$@" \
  --press "ENTER; wait 60; XEQ; XEQ; R; E; A; D; P; ENTER; wait 200; mark start; $K" > "$O/report.txt" 2>&1
echo "$O exit $?"
grep -E -A1 "^(prog_info|stopped|stack|overflow|heap|malloc|fault)" "$O/report.txt"
