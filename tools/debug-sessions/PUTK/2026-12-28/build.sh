#!/bin/bash
# build.sh <TPUTKpre|TPUTKfix|TPUTKnoguard> <target>... : exports cb6488ddbe to build.sim.debug/<version>, applies the changes of that version and builds
# TPUTKpre: no change. TPUTKfix: putk.diff. TPUTKnoguard: putk.diff and noguard.diff. The targets are in make.sh.
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/PUTK/2026-12-28
V=$1
T=build.sim.debug/$V
shift
case $V in
  TPUTKpre)     C= ;;
  TPUTKfix)     C="putk.diff" ;;
  TPUTKnoguard) C="putk.diff noguard.diff" ;;
  *)            echo "$V: unknown version"; exit 1 ;;
esac
if [ ! -d "$T" ]; then
  bash tools/debug-sessions/tree.sh "$V" cb6488ddbe || exit 1
fi
if [ ! -e "$T/changed" ]; then
  for c in $C; do
    patch -d "$T" -p1 < "$H/$c" || exit 1
  done
  touch "$T/changed"
fi
bash tools/debug-sessions/make.sh "$V" "$V" "$@"
