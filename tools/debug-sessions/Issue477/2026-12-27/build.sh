#!/bin/bash
# build.sh <T477b|T477c> <target>... : makes the tree of that version from f08f45fccd, then builds the targets of make.sh
# T477b: probe.diff. T477c: probe.diff and probe-c.diff.
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/Issue477/2026-12-27
T=build.sim.debug/$1
if [ ! -d "$T" ]; then
  bash tools/debug-sessions/tree.sh "$1" f08f45fccd || exit 1
  patch -d "$T" -p0 < "$H/probe.diff" || exit 1
  if [ "$1" = T477c ]; then
    patch -d "$T" -p0 < "$H/probe-c.diff" || exit 1
  fi
fi
bash tools/debug-sessions/make.sh "$1" "$@"
