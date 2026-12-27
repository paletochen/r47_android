#!/bin/bash
# dm42n.sh <version> [port] : waits until the DM42n answers as that version, then fills its memory in each case, over --remote
# It stops at the first case after which the calculator is unusable or does not answer. The client is build.sim.debug/<version>/t47.
cd "$(dirname "$0")/../../../.." || exit 1
T=build.sim.debug/$1/t47
L=build.sim.debug/416/dm42n-$1.log
N='gdk|connection|backup.cfg|RestoreCalc|restoration|Activated|Registered|^- -|^$'
: > "$L"
found=0
for i in $(seq 1 110); do
  D=${2:-$(ls /dev/cu.usbmodem* /dev/ttyACM* 2>&1 | grep '^/dev/' | head -1)}
  if [ -n "$D" ]; then
    A=$(timeout 20 "$T" --remote "$D" -e 'puts "READY"' 2>&1)
    if echo "$A" | grep -q '^READY'; then
      found=1
      break
    fi
    echo "$A" | grep -iE 'answers|another|no answer' >> "$L"
  fi
  sleep 5
done
if [ $found -eq 0 ]; then
  echo "NOT READY: no $1 answer in the waiting time"
  tail -1 "$L"
  exit 2
fi
echo "$A" | grep -i answers
R() { timeout 90 "$T" --remote "$D" -e "$1" 2>&1 | grep -aviE "$N" | tee -a "$L"; }
R "readp build.sim.debug/416/T416.p47; readp res/PROGRAMS/FactRec.p47; mem#; puts \"MEM before=[reg X]\""
for c in PA PB PC PD PE PF PG PH DEEPX; do
  echo "== $c"
  R "clstk; reg 05 0; xeq $c"
  O=$(R "clstk; clstk; nim 41; xeq NOMV; puts \"A=[reg X]\"; mem#; puts \"MEM=[reg X] LEVELS=[reg 05]\"")
  echo "$O"
  if ! echo "$O" | grep -q '^A=42$'; then
    echo "STOPPED after $c: unusable or no answer"
    exit 1
  fi
done
echo "== FactRec 20000."
R "clstk; nim 20000.; xeq FactRec"
R "clstk; clstk; nim 5; xeq FactRec; puts \"F5=[reg X] (120)\""
echo "ALL CASES RUN"
