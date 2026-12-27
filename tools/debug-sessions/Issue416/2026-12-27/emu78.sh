#!/bin/bash
# emu78.sh <version> "<label> <label>..." : fills the table of free regions on the emulated DM42, then SAVEST, RESET, YES, LOADST by keys
# Pictures, one row for each label: full the end of the program, saved, reset, loaded, after 41 ENTER XEQ NOMV (42 is correct), r00 RCL 00, r01 RCL 01.
# LOADST displays a warning and waits for ENTER, EXIT there leaves without loading.
# SAVEST writes over the copy of holes.p47 in the output folder, the one file that --choose gives, and LOADST loads it.
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
V=$1
B=$D/$V/build.dmcp.p4/src/c47-dmcp
xeq() { echo "XEQ; XEQ; $(echo "$1" | sed 's/./&; /g')ENTER;"; }
one() {
  O=$D/emu/repack-$V-$1
  mkdir -p "$O/fs/PROGRAMS"
  cp $D/416/holes.p47 "$O/fs/PROGRAMS/holes.p47"
  timeout 590 "${PYTHON:-python3}" tools/pgemu/pgemu.py "$B/C47.pgm" --qspi "$B/C47_qspi.bin" --max-instructions 0 --fs "$O/fs" --out "$O" \
    --choose 'PROGRAMS\holes.p47' --calls backToSystem --calls freeListFree \
    --press "ENTER; wait 60; $(xeq READP) wait 200; $(xeq "$1") wait 1500; snap full; EXIT; wait 60; $(xeq SAVEST) wait 1000; snap saved; EXIT; wait 60;
      $(xeq RESET) wait 60; F2; wait 300; snap reset; EXIT; wait 60; $(xeq LOADST) wait 100; ENTER; wait 1000; snap loaded; EXIT; wait 60;
      4; 1; ENTER; wait 60; $(xeq NOMV) wait 200; snap after; @k 07; 0; 0; wait 60; snap r00; @k 07; 0; 1; wait 60; snap r01" > "$O/report.txt" 2>&1
  echo "$V $1 exit $?: $(grep -E '^(stopped|calls|fault)' "$O/report.txt" | tr '\n' ' ')"
}
A=()
for c in $2; do
  one "$c" &
done
wait
for c in $2; do
  for s in full saved reset loaded after r00 r01; do
    if [ -f "$D/emu/repack-$V-$c/$s.bmp" ]; then  # a run that restarts has no captures
      A+=("$D/emu/repack-$V-$c/$s.bmp")
    fi
  done
done
if [ ${#A[@]} -gt 0 ]; then
  python3 tools/debug-sessions/sheet.py "$D/emu/repack-$V.png" 7 "${A[@]}"
fi
