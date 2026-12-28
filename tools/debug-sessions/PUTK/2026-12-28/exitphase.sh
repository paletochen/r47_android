#!/bin/bash
# exitphase.sh <version> <hold> <phase>... : PEX on the emulated R47, with EXIT pressed <phase> code blocks after the 20th PUTK and released <hold> blocks later
# Five runs at a time. "stopped at 21 calls" is correct. "60 calls" is the limit of the run: EXIT did not stop the program. Phase -1 prints the block counts.
# It needs python3 with unicorn (tools/pgemu/requirements.txt). PYTHON=<path> selects another python3. Run it outside a sandbox.
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
V=$1
export HOLD=$2
shift 2
one() {
  O=$D/emu/exit-$V-$HOLD-$1
  mkdir -p "$O/fs/PROGRAMS"
  cp $D/putk/PUTK.p47 "$O/fs/PROGRAMS/PUTK.p47"
  PHASE=$1 timeout 300 "${PYTHON:-python3}" tools/debug-sessions/PUTK/2026-12-28/exitphase.py "$D/$V/build.dmcp5/src/c47-dmcp5/R47_$V.pg5" \
    --max-instructions 3000000000 --ms-per-tick 1 --calls fnPutKey --no-capture --fs "$O/fs" --read-only --out "$O" --choose 'PROGRAMS\PUTK.p47' \
    --press "ENTER; wait 60; XEQ; XEQ; R; E; A; D; P; ENTER; wait 200; XEQ; XEQ; P; E; X; ENTER; wait 300; snap result" > "$O/report.txt" 2>&1
  echo "$V phase $1 exit $?: $(grep -E '^(PRESS|RELEASE|BLOCKS|calls|Trace|.*Error)' "$O/report.txt" | tr '\n' ' ')"
}
n=0
for p in "$@"; do
  one "$p" &
  n=$((n + 1))
  if [ $((n % 5)) -eq 0 ]; then
    wait
  fi
done
wait
