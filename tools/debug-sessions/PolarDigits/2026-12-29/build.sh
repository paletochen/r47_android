#!/bin/bash
# build.sh <t47r47|dmcp5r47>... : makes the tree T118 from 36c47ac6a4 with fix.diff and probe.diff, then builds R47 targets
cd "$(dirname "$0")/../../../.." || exit 1
H=$PWD/tools/debug-sessions/PolarDigits/2026-12-29
export GIT_CEILING_DIRECTORIES=$PWD/build.sim.debug
T=build.sim.debug/T118
if [ ! -d "$T" ]; then
  bash tools/debug-sessions/tree.sh T118 36c47ac6a4 || exit 1
  patch -d "$T" -p1 < "$H/fix.diff" || exit 1
  patch -d "$T" -p1 < "$H/probe.diff" || exit 1
fi
cd "$T" || exit 1
for t in "$@"; do
  L=make-$t.log
  case $t in
    t47r47)
      if [ ! -d build.t47r47 ]; then
        meson setup build.t47r47 --buildtype=custom -DDECNUMBER_FASTMUL=true -DCI_COMMIT_TAG=T118 "-Dc_args=-DT47 -Wno-deprecated-declarations" > "$L" 2>&1
      fi
      ninja -C build.t47r47 simr47 >> "$L" 2>&1
      echo "$t exit $?"
      cp build.t47r47/src/c47-gtk/r47 t47r47
      F=t47r47
      ;;
    dmcp5r47)
      make CI_COMMIT_TAG=T118 dmcp5r47 > "$L" 2>&1
      echo "$t exit $?"
      cp build.dmcp5/src/c47-dmcp5/R47.pg5 R47_T118.pg5
      F=R47_T118.pg5
      ;;
    *)
      echo "$t: unknown target"
      exit 1
      ;;
  esac
  grep -nE "warning:|error:|ERROR|FAILED" "$L"
  ls -l "$F"
  shasum -a 256 "$F"
done
