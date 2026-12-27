#!/bin/bash
# speed.sh <binary> <binary> : 200000 rounds of 1 2 + STO 01, three times on each simulator of build.sim.debug, alternating
cd "$(dirname "$0")/../../../.." || exit 1
TIMEFORMAT="%U s"
for n in 1 2 3; do
  for b in "$1" "$2"; do
    echo "$b"
    time timeout 30 "build.sim.debug/$b" --reset -e 'readp build.sim.debug/416/spd.p47; xeq SPD; puts "R01=[reg 01]"' > build.sim.debug/416/speed.log 2>&1
    grep -a "^R01=" build.sim.debug/416/speed.log
  done
done
