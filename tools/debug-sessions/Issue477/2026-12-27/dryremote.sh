#!/bin/bash
# dryremote.sh : leak-hw1.t47 over --remote, with a T477b simulator in the place of the calculator. It needs a pseudo-terminal: run it outside a sandbox.
cd "$(dirname "$0")/../../../.." || exit 1
T=build.sim.debug/T477b/t47
O=build.sim.debug/477
C47_GMP_CAP=100000 $T --reset -e "readp $O/eee.p47; flag S.CON 1; flag T47 1; serve 40" > $O/serve.log 2>&1 &
target=$!
for n in $(seq 1 20); do
  port=$(grep -aoE "/dev/tty[a-z0-9]+|/dev/pts/[0-9]+" $O/serve.log | head -1)
  if [ -n "$port" ]; then
    break
  fi
  sleep 0.5
done
echo "port=$port"
timeout 50 $T --remote "$port" --script tools/debug-sessions/Issue477/2026-12-27/leak-hw1.t47 > $O/remote.log 2>&1
echo "client exit=$?"
kill $target
grep -aE "answers|control|leak on|END|rror" $O/remote.log
echo "--- target"
grep -aE "T477b:|PROBE|pseudo" $O/serve.log
