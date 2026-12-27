#!/bin/bash
# pairs.sh <binary> <program> "<label> <label>..." [VAR=1]... : each label, 41 XEQ NOMV, then PA, 41 XEQ NOMV, in one session on a simulator
# R1 and R2 are the two results, 42 is correct. The counts are the reports of the probes and of the memory check in the log of the run.
cd "$(dirname "$0")/../../../.." || exit 1
B=$1
P=$2
C=$3
shift 3
one() {
  c=$1
  shift
  L=build.sim.debug/416/$(echo "pair $B $P $c $*" | tr -c "A-Za-z0-9\n" "_").log
  env "$@" timeout 200 "build.sim.debug/$B" --headless --reset \
    -e "readp build.sim.debug/416/$P.p47; xeq $c; clstk; nim 41; xeq NOMV; puts \"R1=[reg X]\"; xeq PA; clstk; nim 41; xeq NOMV; puts \"R2=[reg X]\"" > "$L" 2>&1
  e=$?
  echo "$c exit $e $(grep -aoE '^R[12]=.*' "$L" | tr '\n' ' ') failed reallocation $(grep -ac 'PROBE realloc' "$L") bad free $(grep -acE 'Memory (freeing|reducing)' "$L") overlap $(grep -ac 'overlap discovered' "$L") regions $(grep -ac 'maximum number of free' "$L") crash in $(grep -aoE '#[0-9]+ .* in [A-Za-z]+[A-Za-z0-9_]*' "$L" | grep -oE '[A-Za-z0-9_]+$' | grep -vE '^(xcopy|_*asan|memcpy|memmove|wrap)' | head -1)"
}
for c in $C; do
  one "$c" "$@" &
done
wait
