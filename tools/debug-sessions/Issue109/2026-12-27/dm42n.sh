#!/bin/bash
# dm42n.sh [port] : waits until the DM42n answers as T109a, then runs PRIM.p47 on it. One t47 run per case, the out of memory case last.
cd "$(dirname "$0")/../../../.." || exit 1
T=build.sim.debug/T109a/t47
found=0
for i in $(seq 1 100); do
  D=${1:-$(ls /dev/cu.usbmodem* /dev/ttyACM* 2>&1 | grep '^/dev/' | head -1)}
  if [ -n "$D" ]; then
    A=$("$T" --remote "$D" -e 'puts "READY"' 2>&1)
    if echo "$A" | grep -q '^READY'; then
      found=1
      break
    fi
  fi
  sleep 5
done
if [ $found -eq 0 ]; then
  echo "NOT READY: no T109a answer in the waiting time"
  exit 2
fi
echo "$A" | grep answers
"$T" --remote "$D" -e "readp build.sim.debug/109/PRIM.p47" 2>&1 | grep -iE 'error|not' | grep -viE 'gdk|backup.cfg|connection'
for c in "PEEE 111" "PDDD 222" "PAAA 111" "PBBB 111" "PFFF 273" "PCCC 111-or-out-of-memory"; do
  set -- $c
  t0=$(date +%s)
  R=$("$T" --remote "$D" -e "reg X -1; xeq $1; puts \"$1 X=[reg X] (correct=$2)\"" 2>&1 | grep -E "^$1|rror|no answer|timeout" | grep -viE 'gdk|connection')
  echo "$R  $(( $(date +%s) - t0 )) s"
done
