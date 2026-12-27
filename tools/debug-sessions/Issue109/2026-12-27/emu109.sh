#!/bin/bash
# emu109.sh <version> <program> <label> [pgemu options] : one label on the emulated DM42, the screen at the end in result.bmp
cd "$(dirname "$0")/../../../.." || exit 1
V=$1
P=$2
L=$3
shift 3
bash tools/debug-sessions/emu.sh "$V" "$V-$L${1:+-$(echo "$*" | tr -c "A-Za-z0-9\n" "_")}" "build.sim.debug/109/$P.p47" \
  "XEQ; XEQ; $(echo "$L" | sed 's/./&; /g')ENTER; wait 8000; snap result" "$@"
