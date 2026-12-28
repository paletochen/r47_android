#!/bin/bash
# r47.sh <version> [port] : six PUTK cases on the R47 over --remote. exitkey.py has the seventh, EXIT.
# It reads once a second. With requests in quick succession the R47 answers them and does not process the key that PUTK left in the key buffer.
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
T=$D/$1/r47/t47
P=${2:-$(ls /dev/cu.usbmodem* /dev/ttyACM* 2>&1 | grep '^/dev/' | head -1)}
bad=0

run() { timeout 30 "$T" --remote "$P" -e "$1" 2>&1 | grep -aE '^GOT'; }

# check <name> <correct> <start> <line to print> : reads for 90 seconds at most, and stops after three reads without an answer
check() {
  run "clstk; reg 07 -1; $3"
  s=0
  m=0
  while [ $s -lt 90 ] && [ $m -lt 3 ]; do
    sleep 1
    s=$((s + 1))
    R=$(run "$4")
    if [ "$R" = "GOT $2" ]; then
      echo "ok    $1: $2, after $s reads"
      return
    fi
    if [ -z "$R" ]; then
      m=$((m + 1))
    fi
  done
  echo "WRONG $1: correct is $2, ${R:-no answer}"
  bad=1
  if [ $m -eq 3 ]; then
    echo "STOPPED. Note the text on the screen before a key is pressed."
    exit 1
  fi
}

R=$(run 'puts "GOT [flag USER]"')
if [ "$R" != "GOT 0" ]; then
  echo "NOT READY: ${R:-no answer from an R47 with $1, S.CON and T47}. GOT 1 means that USER is set: clear it."
  exit 2
fi
if [ "$(run 'if {[catch {gto PRS}]} {puts "GOT none"} else {puts "GOT there"}')" != "GOT there" ]; then
  run "readp $D/putk/PUTK.p47"
fi
X='puts "GOT [reg X]"'
check "digit 7" 7 "xeq PDG" "press ENTER; $X"
check "softkey F1" 3 "menu STK; xeq PFN" "$X"
check "down arrow" 11 "xeq PDR" "$X"
check "R/S, started by XEQ" 4711 "xeq PRS" "$X"
check "R/S, started by key" 4711 "gto PRS; press R/S" "$X"
check "300 times R/S" "0 4711" "xeq PLP" 'puts "GOT [reg X] [reg Y]"'
if [ $bad -eq 0 ]; then
  echo "ALL OK"
fi
exit $bad
