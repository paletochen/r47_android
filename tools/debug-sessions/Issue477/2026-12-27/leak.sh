#!/bin/bash
# leak.sh <sf|cf for 99> <sf|cf for 98> <label> : one sum 0..10000 on the T477b simulator with a 40000 byte GMP limit
cd "$(dirname "$0")/../../../.." || exit 1
L=build.sim.debug/477/leak-$1$2$3.log
C47_GMP_CAP=40000 build.sim.debug/T477b/t47 --reset -e "readp build.sim.debug/477/eee.p47; $1 99; $2 98; fs? 99; puts \"FLAG99=[reg T]/[reg X]\"; nim 0; nim 10000; nim 1; xeq i∑⒩ $3; puts \"RESULT=[reg X]\"" > "$L" 2>&1
echo "leak(99)=$1 null(98)=$2 label=$3 exit=$?"
grep -aE "FLAG99|RESULT=|T477b:|PROBE|^[0-9]+ +t47|not found|invalid|wrong" "$L"
