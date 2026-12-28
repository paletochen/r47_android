#!/bin/bash
# build.sh <TSEREXIT|TSERprobe> <target>... : exports cb6488ddbe to build.sim.debug/<version>, applies the changes of that version and builds
# TSEREXIT: putk.diff and serial-exit.diff. TSERprobe: the same and probe.diff, for the simulator only. The targets are in make.sh.
cd "$(dirname "$0")/../../../.." || exit 1
D=tools/debug-sessions
H=$D/SCON/2026-12-28
V=$1
T=build.sim.debug/$V
shift
case $V in
  TSEREXIT)  C="$D/PUTK/2026-12-28/putk.diff $H/serial-exit.diff" ;;
  TSERprobe) C="$D/PUTK/2026-12-28/putk.diff $H/serial-exit.diff $H/probe.diff" ;;
  *)         echo "$V: unknown version"; exit 1 ;;
esac
if [ ! -d "$T" ]; then
  bash $D/tree.sh "$V" cb6488ddbe || exit 1
fi
if [ ! -e "$T/changed" ]; then
  for c in $C; do
    patch -d "$T" -p1 < "$c" || exit 1
  done
  touch "$T/changed"
fi
bash $D/make.sh "$V" "$V" "$@"
