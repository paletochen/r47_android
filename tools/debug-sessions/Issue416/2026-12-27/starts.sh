#!/bin/bash
# starts.sh : DSTR on T416trace from six contents of the stack and registers, the highest number of free regions of each, then the replay
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/Issue416/2026-12-27
O=build.sim.debug/416
one() {
  MEMTRACE=$O/trace-$1.txt timeout 100 build.sim.debug/T416trace/t47 --headless --reset \
    -e "readp $PWD/$O/stress416.p47; $2; clstk; clstk; nim 41; xeq NOMV; puts \"A=[reg X]\"" > "$O/start-$1.log" 2>&1
  e=$?
  echo "$1: exit $e, most free regions $(awk '{if($5 > m) m = $5} END {print m}' "$O/trace-$1.txt"), $(grep -a '^A=' "$O/start-$1.log") | $2"
}
one plain "xeq DSTR" &
one reg0 "reg 05 0; xeq DSTR" &
one clstk "clstk; xeq DSTR" &
one regs "nim 1; sto 05; nim 7; sto 06; clstk; xeq DSTR" &
one ints "nim 1; nim 2; nim 3; nim 4; xeq DSTR" &
one reals "nim 1.5; nim 2.5; nim 3.5; nim 4.5; xeq DSTR" &
wait
python3 $H/replay.py $O/trace-plain.txt
