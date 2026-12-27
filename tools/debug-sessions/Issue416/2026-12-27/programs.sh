#!/bin/bash
# programs.sh : encodes the program listings of this folder to build.sim.debug/416/*.p47 with ./rejig (tools/rejig/BUILD.md)
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/Issue416/2026-12-27
mkdir -p build.sim.debug/416
for p in progs left deepx T416 stress416 spd; do
  ./rejig "$H/$p.txt" -o "build.sim.debug/416/$p.p47" || exit 1
done
python3 "$H/holes.py" || exit 1
./rejig build.sim.debug/416/holes.txt -o build.sim.debug/416/holes.p47 || exit 1
shasum -a 256 build.sim.debug/416/*.p47
