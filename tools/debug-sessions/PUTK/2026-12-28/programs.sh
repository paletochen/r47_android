#!/bin/bash
# programs.sh : encodes PUTK.txt to build.sim.debug/putk/PUTK.p47 with ./rejig (tools/rejig/BUILD.md)
cd "$(dirname "$0")/../../../.." || exit 1
mkdir -p build.sim.debug/putk
./rejig tools/debug-sessions/PUTK/2026-12-28/PUTK.txt -o build.sim.debug/putk/PUTK.p47 || exit 1
shasum -a 256 build.sim.debug/putk/PUTK.p47
