#!/bin/bash
# reset.sh [sim] : waits until the R47 answers as T118, then measures every time after a RESET and a load of polt.p47; with sim, on a second simulator.
# Two rounds, round 2 with the ways in reverse order and without the count of wrong texts. The last part repeats one test without a RESET.
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/PolarDigits/2026-12-29
B=build.sim.debug
T=$B/T118/t47r47
P=$PWD/$B/polt.p47
./rejig $H/polt.txt -o $P || exit 1
WAYS=("up to 19 (master)" "39" "39 to 32" "41 to 34" "42 to 34" "21 to 19, 2nd at 39" "21 to 19, by width" "21 to 19, fixed")
port=
target=

if [ "$1" = sim ]; then
  S=$B/T118-serve.log
  $T --headless --reset -e "flag S.CON 1; flag T47 1; serve 1500" > $S 2>&1 &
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
    D=$(ls /dev/cu.usbmodem* /dev/ttyACM* 2>&1 | grep '^/dev/' | head -1)
    if [ -n "$D" ]; then
      if timeout 20 $T --headless --remote "$D" -e 'puts "READY"' 2>&1 | grep -q '^READY'; then
        port=$D
        break
      fi
    fi
    sleep 5
  done
fi
if [ -z "$port" ]; then
  echo "NOT OK: no T118 answer in the waiting time."
  exit 1
fi

now=$(date +%H%M%S)
L=$H/log-reset-${1:-R47}-$now.txt
R=$B/T118-reset-raw.log
: > $R
say() {
  echo "$1" | tee -a $L
}
finish() {
  if [ -n "$target" ]; then
    kill $target
  fi
  say "$1"
  echo "log: $L"
  exit $2
}
# client <options and script> : one run of the client, its lines that start with VAL
client() {
  timeout 60 $T --headless --remote "$port" "$@" 2>&1 | tee -a $R | grep -a '^VAL' | sed 's/^VAL //'
}

say "$(date '+%Y-%m-%d %H:%M:%S')"
say "$(shasum -a 256 $T $B/T118/R47_T118.pg5 $B/polt.p47)"
if [ "$1" != sim ]; then
  if [ "$(client -e "savest T118$now.sav; puts \"VAL saved\"")" != saved ]; then
    finish "NOT OK: the state of the calculator was not saved. No RESET was done." 1
  fi
  say "State of the calculator saved on its disk as T118$now.sav"
fi

say "PART 1: RESET, load, run for every value. us: long number | entered number | screen, long | screen, entered | wrong of 99 in round 1 | MEM# before the run"
for r in 1 2; do
  for k in 0 1 2 3 4 5 6 7; do
    w=$k
    tests="0 1 2 3 4"
    if [ $r -eq 2 ]; then
      tests="0 1 2 3"
      w=$((7 - k))
    fi
    line="RESULT round $r | ${WAYS[$w]}"
    for t in $tests; do
      v=$(client --reset -e "readp $P; mem#; set m [reg X]; reg 00 -1; nim $((10 * t + w)); xeq POLT; puts \"VAL [reg 00] \$m\"")
      if ! echo "$v" | grep -qE '^[0-9]+ [0-9]+$'; then
        finish "NOT OK: no value for test $t, way $w, round $r: $v" 1
      fi
      line="$line | ${v% *}"
    done
    say "$line | ${v#* }"
  done
done

say "PART 2: way 39 to 32, no RESET between the runs. Test 3 four times, test 2, test 3 twice. Value and MEM# before each run"
set2="readp $P"
for t in 3 3 3 3 2 3 3; do
  set2="$set2; mem#; set m [reg X]; nim $((10 * t + 2)); xeq POLT; puts \"VAL test $t: [reg 00] MEM# \$m\""
done
timeout 120 $T --headless --remote "$port" --reset -e "$set2" 2>&1 | tee -a $R | grep -a '^VAL' | sed 's/^VAL /SERIES /' | tee -a $L
if [ "$(grep -c '^SERIES' $L)" -ne 7 ]; then
  finish "NOT OK: the series is not complete" 1
fi

if [ "$1" != sim ]; then
  if [ "$(client -e "loadst T118$now.sav; puts \"VAL loaded\"")" = loaded ]; then
    say "State of the calculator loaded again from T118$now.sav"
  else
    say "The state was not loaded again. Load T118$now.sav with LOADST."
  fi
fi
finish "ALL OK" 0
