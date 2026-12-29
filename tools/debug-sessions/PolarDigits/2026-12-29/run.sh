#!/bin/bash
# run.sh [sim] : waits until the R47 answers as T118, then runs timing.t47 on it over USB; with sim, on a second simulator over a pseudo-terminal. Every run writes a new log beside this file.
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/PolarDigits/2026-12-29
T=build.sim.debug/T118/t47r47
now=$(date +%H%M%S)
if [ "$1" = sim ]; then
  L=$H/log-sim-$now.txt
  S=build.sim.debug/T118-serve.log
  $T --headless --reset -e "flag S.CON 1; flag T47 1; serve 200" > $S 2>&1 &
  target=$!
  for n in $(seq 1 40); do
    port=$(grep -aoE "/dev/tty[a-z0-9]+|/dev/pts/[0-9]+" $S | head -1)
    if [ -n "$port" ]; then
      break
    fi
    sleep 0.5
  done
else
  for i in $(seq 1 1400); do
    D=$(ls /dev/cu.usbmodem* 2>&1 | grep '^/dev/' | head -1)
    if [ -n "$D" ]; then
      if timeout 20 $T --headless --remote "$D" -e 'puts "READY"' 2>&1 | tee build.sim.debug/T118-wait.log | grep -q '^READY'; then
        port=$D
        break
      fi
    fi
    sleep 5
  done
  now=$(date +%H%M%S)
  L=$H/log-R47-$now.txt
fi
if [ -z "$port" ]; then
  echo "NOT OK: no T118 answer in the waiting time."
  exit 1
fi
{
  date "+%Y-%m-%d %H:%M:%S"
  shasum -a 256 $T build.sim.debug/T118/R47_T118.pg5
} > $L
$T --headless --remote "$port" --script "$PWD"/$H/timing.t47 2>&1 | tee build.sim.debug/T118-raw.log | grep --line-buffered -aE "answers|remote|round 1|RESULT|ALL OK|rror|not found|couldn|no answer" | grep --line-buffered -avE "Connection|CVDisplayLink" | tee -a $L
if [ -n "$target" ]; then
  kill $target
fi
echo "log: $L"
if ! grep -q "ALL OK" $L; then
  echo "NOT OK"
  exit 1
fi
