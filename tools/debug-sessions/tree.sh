#!/bin/bash
# tree.sh <name> <commit|work> : exports a commit, or the tracked files of the work tree, to build.sim.debug/<name>
# The submodules and the GMP archive come from this repository: build it once before the first export.
cd "$(dirname "$0")/../.." || exit 1
T=build.sim.debug/$1
mkdir -p build.sim.debug
mkdir "$T" || exit 1
if [ "$2" = work ]; then
  git ls-files -z | rsync -a -0 --files-from=- "--exclude=.git*" ./ "$T/" || exit 1
else
  git archive -o "$T.tar" "$2" || exit 1
  tar -x -f "$T.tar" -C "$T" || exit 1
  rm "$T.tar"
fi
rsync -a "--exclude=.git" dep/ "$T/dep/" || exit 1
rsync -a subprojects/packagecache "$T/subprojects/" || exit 1
echo "$T: $2"
