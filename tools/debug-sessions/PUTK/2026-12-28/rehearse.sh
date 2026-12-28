#!/bin/bash
# rehearse.sh <version> : r47.sh with an R47 simulator of that version in the place of the R47. It needs a pseudo-terminal: run it outside a sandbox.
cd "$(dirname "$0")/../../../.." || exit 1
D=build.sim.debug
L=$D/putk/serve-$1.log
"$D/$1/r47/t47" --reset -e 'flag S.CON 1; flag T47 1; serve 100' > "$L" 2>&1 &
V=$!
for i in $(seq 1 40); do
  P=$(grep -aoE 'pseudo-terminal /dev/[a-z0-9/]+' "$L" | head -1 | cut -d ' ' -f 2)
  if [ -n "$P" ]; then
    break
  fi
  sleep 0.5
done
bash tools/debug-sessions/PUTK/2026-12-28/r47.sh "$1" "$P"
echo "r47.sh exit $?"
kill $V 2>&1
wait $V
echo "simulator exit $?: 143 is the stop by this script, 139 is a segmentation fault"
