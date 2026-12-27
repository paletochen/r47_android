#!/bin/bash
# repack.sh <binary> "<label> <label>..." : fills the table of free regions on a simulator, then SAVEST, RESET, LOADST in the same session
# keys: 41 XEQ NOMV directly after the message. A and B: 41 XEQ NOMV after RESET and after LOADST, 42 is correct. R00, R01 and R98 before and after must agree.
cd "$(dirname "$0")/../../../.." || exit 1
B=$1
one() {
  N=$(echo "$B-$1" | tr -c "A-Za-z0-9\n" "_")
  O=$PWD/build.sim.debug/416
  rm -f "$O/$N.sav"
  timeout 200 "build.sim.debug/$B" --headless --reset -e "readp $O/holes.p47; xeq $1; puts \"X=[reg X]\"; snap $O/$N; puts \"END\"
    clstk; clstk; puts \"before=[reg 00] [reg 01] [reg 98]\"; nim 1.5; nim 41; xeq NOMV; puts \"keys=[reg X]\"; clstk; clstk
    savest $O/$N.sav; puts \"SAVED\"; xeq RESET; press F2; puts \"reset=[reg 00]\"
    readp $O/holes.p47; nim 41; xeq NOMV; puts \"A=[reg X]\"
    loadst $O/$N.sav; puts \"after=[reg 00] [reg 01] [reg 98]\"; clstk; nim 41; xeq NOMV; puts \"B=[reg X]\"" > "$O/$N.log" 2>&1
  echo "== $B $1 exit $?, state file $(wc -l < "$O/$N.sav" 2>&1) lines, AddressSanitizer $(grep -ac 'ERROR: AddressSanitizer' "$O/$N.log"), bad release $(grep -acE 'Memory (freeing|reducing)' "$O/$N.log"), table full $(grep -ac 'maximum number of free' "$O/$N.log")"
  grep -aE "^(END|SAVED|(X|before|keys|reset|A|B|after)=)" "$O/$N.log" | cut -c1-110
  echo "most free regions $(grep -aoE 'PROBE regions [0-9]+' "$O/$N.log" | grep -oE '[0-9]+$' | sort -n | tail -1)"
}
for c in $2; do
  one "$c" > "build.sim.debug/416/repack-$c.out" &
done
wait
for c in $2; do
  cat "build.sim.debug/416/repack-$c.out"
done
