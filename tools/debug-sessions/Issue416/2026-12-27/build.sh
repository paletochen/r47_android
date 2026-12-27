#!/bin/bash
# build.sh <T416probe|T416pre|T416post|T416b|T416trace> <target>... : makes the tree of that version from fcac5b0fff, then builds the targets of make.sh
# T416probe: probe.diff. T416pre: no change. T416post: fix416.py. T416b: fix416.py and fix416b.py. T416trace: T416b with trace416.py.
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/Issue416/2026-12-27
T=build.sim.debug/$1
if [ ! -d "$T" ]; then
  bash tools/debug-sessions/tree.sh "$1" fcac5b0fff || exit 1
  case $1 in
    T416probe) patch -d "$T" -p0 < "$H/probe.diff" || exit 1 ;;
    T416post) python3 "$H/fix416.py" "$T" || exit 1 ;;
    T416b)
      python3 "$H/fix416.py" "$T" || exit 1
      python3 "$H/fix416b.py" "$T" || exit 1
      ;;
    T416trace)
      python3 "$H/fix416.py" "$T" || exit 1
      python3 "$H/fix416b.py" "$T" || exit 1
      python3 "$H/trace416.py" "$T" || exit 1
      ;;
  esac
fi
bash tools/debug-sessions/make.sh "$1" "$@"
