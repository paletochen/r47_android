#!/bin/bash
# emu416.sh <version> <program> "<label>|<label>..." : the labels without a reset between them on the emulated DM42, 41 ENTER XEQ NOMV after each
# Captures: s<n>full at the end of label n, s<n>entered after 41 ENTER, s<n>after with the result, 42 is correct. All on one picture.
cd "$(dirname "$0")/../../../.." || exit 1
K=""
C=()
IFS='|' read -ra A <<< "$3"
N=$1-$2-${3//|/-}
O=build.sim.debug/emu/$N
i=0
for c in "${A[@]}"; do
  i=$((i + 1))
  K="$K XEQ; XEQ; $(echo "$c" | sed 's/./&; /g')ENTER; wait 4000; snap s${i}full; EXIT; wait 60; 4; 1; ENTER; wait 60; snap s${i}entered; XEQ; XEQ; N; O; M; V; ENTER; wait 200; snap s${i}after;"
  C+=("$O/s${i}full.bmp" "$O/s${i}entered.bmp" "$O/s${i}after.bmp")
done
bash tools/debug-sessions/emu.sh "$1" "$N" "build.sim.debug/416/$2.p47" "$K"
python3 tools/debug-sessions/sheet.py "$O.png" 3 "${C[@]}"
