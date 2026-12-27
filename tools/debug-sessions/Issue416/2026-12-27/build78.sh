#!/bin/bash
# build78.sh : exports the work tree and builds the versions of Tests 23 to 26, all at the same time
# W78: the work tree. W78p: with the probe. W78r: with the refusal and the probe. W78t: with the message text and the probe. W78s: the test suite.
# build78.sh control : builds only W78c, the work tree without the third fix. fix416c.diff is taken out of it.
cd "$(dirname "$0")/../../../.." || exit 1
H=tools/debug-sessions/Issue416/2026-12-27
D=build.sim.debug
export GIT_CEILING_DIRECTORIES=$PWD/$D
if [ "$1" = control ]; then
  bash tools/debug-sessions/tree.sh W78c work || exit 1
  patch -R -p2 -d "$D/W78c" < "$H/fix416c.diff" || exit 1
  bash tools/debug-sessions/make.sh W78c W78c t47dm42asan dmcp
  exit
fi
one() {
  N=$1
  O=$2
  shift 2
  bash tools/debug-sessions/tree.sh "$N" work || exit 1
  python3 "$H/fix416c.py" "$D/$N" $O || exit 1
  bash tools/debug-sessions/make.sh "$N" "$N" "$@"
}
suite() {
  bash tools/debug-sessions/tree.sh W78s work || exit 1
  make -C "$D/W78s" repeattest
  echo "suite exit $?"
}
one W78 "" t47 t47dm42asan dmcp > "$D/W78.txt" 2>&1 &
one W78p "probe" t47dm42asan t47 > "$D/W78p.txt" 2>&1 &
one W78r "refuse probe" t47dm42asan > "$D/W78r.txt" 2>&1 &
one W78t "text probe" t47dm42asan > "$D/W78t.txt" 2>&1 &
suite > "$D/W78s.txt" 2>&1 &
wait
for n in W78 W78p W78r W78t; do
  echo "== $n"
  grep -v "skipping excluded" "$D/$n.txt"
done
echo "== suite"
grep -nE "warning:|error:" "$D/W78s.txt" | grep -v "skipping excluded" | head -20
tail -6 "$D/W78s.txt"
