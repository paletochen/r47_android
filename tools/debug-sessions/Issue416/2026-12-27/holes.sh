#!/bin/bash
# holes.sh : HOLE and its control HOLC on two simulators, 200 and 50 free regions, and on the emulated DM42
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
sim() {
  L=$D/416/$2-${1//\//_}.log
  timeout 100 "$D/$1" --headless --reset -e "readp $PWD/$D/416/holes.p47; clstk; xeq $2; clstk; clstk; nim 41; xeq NOMV; puts \"A=[reg X]\"" > "$L" 2>&1
  echo "simulator $1 $2: exit $? $(grep -aE '^A=|exceeded' "$L")"
}
emu() {
  N=holes-$1-$2
  bash tools/debug-sessions/emu.sh "$1" "$N" $D/416/holes.p47 \
    "XEQ; XEQ; $(echo "$2" | sed 's/./&; /g')ENTER; wait 1000; EXIT; wait 60; 4; 1; ENTER; wait 60; XEQ; XEQ; N; O; M; V; ENTER; wait 200; snap after" \
    --calls backToSystem > "$D/emu/$N.out" 2>&1
  echo "emulated DM42 $1 $2: $(grep -E '^(stopped|calls)' "$D/emu/$N/report.txt" | tr '\n' ' ')"
}
for c in HOLE HOLC; do
  sim T416b/t47 $c &
  sim T416probe/t47dm42asan $c &
  emu T416pre $c &
  emu T416b $c &
done
wait
