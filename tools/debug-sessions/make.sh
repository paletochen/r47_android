#!/bin/bash
# make.sh <name> <version> <target>... : builds in the tree build.sim.debug/<name> and prints warnings, sizes and SHA-256
# Targets: t47, t47dm42 (memory of the DM42), t47asan and t47dm42asan (with AddressSanitizer), dmcp (DM42), dmcp5 (DM42n)
# The version is the name that the calculator and the simulator answer over --remote.
cd "$(dirname "$0")/../.." || exit 1
export GIT_CEILING_DIRECTORIES=$PWD/build.sim.debug
cd "build.sim.debug/$1" || exit 1
V=$2
shift 2
for t in "$@"; do
  L=make-$t.log
  case $t in
    t47*)
      A="-DT47 -Wno-deprecated-declarations"
      B=none
      case $t in
        *dm42*) A="$A -DSIM_DM42_RAM" ;;
      esac
      case $t in
        *asan) B=address ;;
      esac
      F=$t
      if [ -d "build.$t" ]; then
        meson configure "build.$t" "-DCI_COMMIT_TAG=$V" > "$L" 2>&1
      else
        meson setup "build.$t" --buildtype=custom -DDECNUMBER_FASTMUL=true "-DCI_COMMIT_TAG=$V" "-Dc_args=$A" "-Db_sanitize=$B" > "$L" 2>&1
      fi
      ninja -C "build.$t" sim >> "$L" 2>&1
      echo "$t exit $?"
      cp "build.$t/src/c47-gtk/c47" "$t"
      ;;
    dmcp)
      F="build.dmcp.p4/src/c47-dmcp/C47.pgm build.dmcp.p4/src/c47-dmcp/C47_qspi.bin"
      make "CI_COMMIT_TAG=$V" dmcp > "$L" 2>&1
      echo "$t exit $?"
      ;;
    dmcp5)
      F=build.dmcp5/src/c47-dmcp5/C47.pg5
      make "CI_COMMIT_TAG=$V" dmcp5 > "$L" 2>&1
      echo "$t exit $?"
      ;;
    *)
      echo "$t: unknown target"
      exit 1
      ;;
  esac
  grep -nE "warning:|error:|ERROR|FAILED" "$L"
  ls -l $F
  shasum -a 256 $F
done
