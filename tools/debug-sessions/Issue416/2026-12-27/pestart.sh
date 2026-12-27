#!/bin/bash
# pestart.sh <version> : PE on the emulated DM42 from five contents of the stack, then 41 ENTER XEQ NOMV
# The picture shows the last screen of each: no entry, 1 ENTER, 1 and 2, 1 to 4, NOMV run before. X = 42 is correct.
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
one() {
  bash tools/debug-sessions/emu.sh "$V" "pe-$V-$1" $D/416/T416.p47 \
    "$2 XEQ; XEQ; P; E; ENTER; wait 4000; EXIT; wait 60; 4; 1; ENTER; wait 60; XEQ; XEQ; N; O; M; V; ENTER; wait 200; snap after" > "$D/emu/pe-$V-$1.out" 2>&1
}
V=$1
A=()
one none "" &
one one "1; ENTER;" &
one two "1; ENTER; 2; ENTER;" &
one four "1; ENTER; 2; ENTER; 3; ENTER; 4; ENTER;" &
one after "4; 1; ENTER; XEQ; XEQ; N; O; M; V; ENTER; wait 100;" &
wait
for c in none one two four after; do A+=("$D/emu/pe-$V-$c/after.bmp"); done
python3 tools/debug-sessions/sheet.py "$D/emu/pe-$V.png" 5 "${A[@]}"
