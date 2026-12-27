#!/bin/bash
# build.sh <T109a|T109old|T109b> <target>... : makes the tree of that version from f08f45fccd, then builds the targets of make.sh
# T109a: the diffs of issue 477 and limit.diff. T109old: also gmp-32512.diff. T109b: T109a and message.diff.
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/Issue109/2026-12-27
H4=tools/debug-sessions/Issue477/2026-12-27
T=build.sim.debug/$1
if [ ! -d "$T" ]; then
  bash tools/debug-sessions/tree.sh "$1" f08f45fccd || exit 1
  for d in "$H4/probe.diff" "$H4/probe-c.diff" "$H/limit.diff"; do
    patch -d "$T" -p0 < "$d" || exit 1
  done
  case $1 in
    T109old) patch -d "$T" -p0 < "$H/gmp-32512.diff" || exit 1 ;;
    T109b) patch -d "$T" -p0 < "$H/message.diff" || exit 1 ;;
  esac
fi
bash tools/debug-sessions/make.sh "$1" "$@"
