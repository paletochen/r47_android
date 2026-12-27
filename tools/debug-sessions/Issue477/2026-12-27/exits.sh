#!/bin/bash
# exits.sh <t47> "<DSL commands before each case>" <tag> : every exit of iΣₙ and iΠₙ, one simulator run per case
# Any GMP memory not freed prints "gmpMemInBytes should be 0".
cd "$(dirname "$0")/../../../.." || exit 1
t47=$1
pre=$2
tag=$3
run() {
  out=build.sim.debug/477/exit-$tag-$1.log
  "$t47" --reset -e "readp build.sim.debug/477/exits.p47; $pre reg 01 -1; $2; puts \"X=[reg X]\"; puts \"X2=[reg X]\"" > "$out" 2>&1
  code=$?
  leak=$(grep -aoE "gmpMemInBytes = [0-9]+" "$out" | head -1)
  value=$(grep -aoE "^X=.*" "$out" | head -1)
  error=$(grep -aiE "^ *(error|an argument|invalid|step|bad|cannot|domain)|data type|Counter will" "$out" | grep -av gmpMem | head -1)
  printf "%-10s exit %-3s %-34s leak: %-26s %s\n" "$1" "$code" "$value" "${leak:-none}" "$error"
}
run sum     "nim 1; nim 10; nim 1; xeq i∑⒩ SQR" &
run prod    "nim 1; nim 10; nim 1; xeq i∏⒩ SQR" &
run down    "nim 10; nim 1; nim 1; chs; xeq i∑⒩ SQR" &
run step0   "nim 1; nim 10; nim 0; xeq i∑⒩ SQR" &
run badway  "nim 10; nim 1; nim 1; xeq i∑⒩ SQR" &
run error   "nim 1; nim 10; nim 1; xeq i∑⒩ EFAC" &
run errprod "nim 1; nim 10; nim 1; xeq i∏⒩ EFAC" &
run real    "nim 3; nim 10; nim 1; xeq i∑⒩ THIRD" &
run realprd "nim 3; nim 10; nim 1; xeq i∏⒩ THIRD" &
run nested  "nim 1; nim 10; nim 1; xeq i∑⒩ NEST" &
run nesterr "nim 1; nim 10; nim 1; xeq i∑⒩ NERR" &
run stop    "nim 1; nim 10; nim 1; xeq i∑⒩ HALT" &
wait
