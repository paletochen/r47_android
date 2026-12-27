#!/bin/bash
# counts.sh : the highest number of free regions in HOLE on T416trace, and the allocator calls of DSTR on the emulated DM42 with T416b
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
MEMTRACE=$D/416/trace-HOLE.txt timeout 100 $D/T416trace/t47 --headless --reset -e "readp $PWD/$D/416/holes.p47; clstk; xeq HOLE" > $D/416/count-HOLE.log 2>&1 &
bash tools/debug-sessions/emu.sh T416b counts-DSTR $D/416/stress416.p47 "XEQ; XEQ; D; S; T; R; ENTER; wait 4000; snap full" \
  --calls backToSystem --calls freeListAlloc > $D/emu/counts-DSTR.out 2>&1 &
wait
echo "HOLE: most free regions $(awk '{if($5 > m) m = $5} END {print m}' $D/416/trace-HOLE.txt)"
grep '^calls' $D/emu/counts-DSTR/report.txt
