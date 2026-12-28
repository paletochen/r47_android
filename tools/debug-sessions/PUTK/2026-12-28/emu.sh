#!/bin/bash
# emu.sh <version> <r47|dm42> <label>... : each label of PUTK.p47 on the emulated R47 or DM42, four at a time
# It prints the calls of fnPutKey, the stack depth and how the run ended. The last screen is build.sim.debug/emu/putk-<version>-<model>-<label>/result.bmp.
# It needs python3 with unicorn (tools/pgemu/requirements.txt). PYTHON=<path> selects another python3. Run it outside a sandbox.
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
V=$1
M=$2
shift 2
one() {
  O=$D/emu/putk-$V-$M-$1
  if [ "$M" = r47 ]; then
    I=("$D/$V/build.dmcp5/src/c47-dmcp5/R47_$V.pg5")
  else
    I=("$D/$V/build.dmcp.p4/src/c47-dmcp/C47.pgm" --qspi "$D/$V/build.dmcp.p4/src/c47-dmcp/C47_qspi.bin")
  fi
  W=300
  if [ "$1" = PLP ]; then
    W=3000
  fi
  mkdir -p "$O/fs/PROGRAMS"
  cp $D/putk/PUTK.p47 "$O/fs/PROGRAMS/PUTK.p47"
  timeout 300 "${PYTHON:-python3}" tools/pgemu/pgemu.py "${I[@]}" --max-instructions 3000000000 --ms-per-tick 1 --stack-watermark --calls fnPutKey --no-capture \
    --fs "$O/fs" --read-only --out "$O" --choose 'PROGRAMS\PUTK.p47' \
    --press "ENTER; wait 60; XEQ; XEQ; R; E; A; D; P; ENTER; wait 200; XEQ; XEQ; $(echo "$1" | sed 's/./&; /g')ENTER; wait $W; snap result" > "$O/report.txt" 2>&1
  echo "$V $M $1 exit $?: $(grep -E '^ *(stopped|calls|stack|overflow|fault)' "$O/report.txt" | tr '\n' ' ')"
}
n=0
for c in "$@"; do
  one "$c" &
  n=$((n + 1))
  if [ $((n % 4)) -eq 0 ]; then
    wait
  fi
done
wait
