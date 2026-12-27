#!/bin/bash
# run.sh <binary> <script.t47> [VAR=1]... : one script of this folder on a simulator of build.sim.debug, the figures of interest printed
# Variables of T416probe: FIX416 the check in liftStack, FIX416U the release of the return levels, FIX416C the level count, FIX416V the reserve.
cd "$(dirname "$0")/../../../.." || exit 1
B=$1
R=$2
shift 2
N=$(echo "$R $*" | tr -c "A-Za-z0-9\n" "_")
L=build.sim.debug/416/$N.log
env "$@" timeout 200 "build.sim.debug/$B" --headless --reset --script "tools/debug-sessions/Issue416/2026-12-27/$R" > "$L" 2>&1
echo "== $R $* exit $?"
grep -aE "PROBE416|SUMMARY|^ +#[0-9]+ .* in |^(R05|A|A5|MEM|MEM0)=" "$L" | head -24
