#!/bin/bash
# programs.sh : encodes the program listings of this folder to build.sim.debug/109/*.p47 with ./rejig (tools/rejig/BUILD.md)
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/Issue109/2026-12-27
mkdir -p build.sim.debug/109
for p in PRIM T109 T109B; do
  ./rejig "$H/$p.txt" -o "build.sim.debug/109/$p.p47" || exit 1
done
shasum -a 256 build.sim.debug/109/*.p47
