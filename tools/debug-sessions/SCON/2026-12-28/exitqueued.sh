#!/bin/bash
# exitqueued.sh : PEX on the simulator TSERprobe, with the request K 32 at the moment the 100th R/S is in the key buffer. never is the control, without EXIT.
# without: NOCLEAR gives the behaviour before the fix. Two equal numbers above 0: stopped.
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
one() {
  env $2 EXITAT=$3 timeout 60 $D/TSERprobe/r47/t47 --reset \
    -e "flag S.CON 1; flag T47 1; readp $D/putk/PUTK.p47; clstk; reg 07 -1; xeq PEX; serve 2; set a [reg 07]; serve 1; puts \"GOT \$a then [reg 07]\"" 2>&1 \
    | grep -aE '^GOT|not found|rror' | sed "s/^/$1 $3: /"
}
one without NOCLEAR=1 never
one without NOCLEAR=1 queued
one with CLEAR=1 never
one with CLEAR=1 queued
