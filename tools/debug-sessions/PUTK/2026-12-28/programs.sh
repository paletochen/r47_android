#!/bin/bash
# programs.sh : encodes PUTK.txt and PUTK2.txt to build.sim.debug/putk/ with ./rejig (tools/rejig/BUILD.md)
cd "$(dirname "$0")/../../../.." || exit 1
mkdir -p build.sim.debug/putk
for p in PUTK PUTK2; do
  ./rejig tools/debug-sessions/PUTK/2026-12-28/$p.txt -o build.sim.debug/putk/$p.p47 || exit 1
  shasum -a 256 build.sim.debug/putk/$p.p47
done
