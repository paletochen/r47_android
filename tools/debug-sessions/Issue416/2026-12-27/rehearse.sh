#!/bin/bash
# rehearse.sh <version> : dm42n.sh with a simulator of that version in the place of the DM42n. It needs a pseudo-terminal: run it outside a sandbox.
cd "$(dirname "$0")/../../../.." || exit 1
L=build.sim.debug/416/serve-$1.log
timeout 160 "build.sim.debug/$1/t47" --reset -e 'flag S.CON 1; flag T47 1; serve 150' > "$L" 2>&1 &
V=$!
for i in $(seq 1 20); do
  P=$(grep -aoE '/dev/[a-z0-9/]+' "$L" | head -1)
  if [ -n "$P" ]; then
    break
  fi
  sleep 0.5
done
echo "port $P"
timeout 145 bash tools/debug-sessions/Issue416/2026-12-27/dm42n.sh "$1" "$P"
echo "exit $?"
kill $V
wait $V
echo "target exit $?"
