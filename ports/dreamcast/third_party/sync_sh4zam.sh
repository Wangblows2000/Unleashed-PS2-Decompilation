#!/bin/sh
# Synchronise the vendored SH4ZAM (MIT, https://github.com/gyrovorbis/sh4zam) with an upstream checkout.
# SH4ZAM's AGENTS.md option 3: whole library (headers, inline back-ends, sources, LICENSE, tests, docs), no local edits,
# upstream commit recorded in sh4zam.UPSTREAM. KOS-ports is the preferred route; this KOS install has no kos-ports tree.
#   third_party/sync_sh4zam.sh [UPSTREAM_CHECKOUT]   (default ~/src/sh4zam; update it with `git pull` there first)
# Fixes and improvements go upstream as pull requests, never into third_party/sh4zam/.
set -e
cd "$(dirname "$0")"
SRC=${1:-$HOME/src/sh4zam}
[ -f "$SRC/include/sh4zam/shz_sh4zam.h" ] || { echo "sync_sh4zam: $SRC is not a SH4ZAM checkout" >&2; exit 1; }
if [ -n "$(git -C "$SRC" status --porcelain 2>/dev/null)" ]; then echo "sync_sh4zam: $SRC has local changes" >&2; exit 1; fi
rsync -a --delete --exclude=.git --exclude=/build --exclude=/build-sw "$SRC"/ sh4zam/
{ echo "url    $(git -C "$SRC" remote get-url origin)"
  echo "commit $(git -C "$SRC" rev-parse HEAD)"
  echo "date   $(git -C "$SRC" log -1 --format=%cI)"; } > sh4zam.UPSTREAM
cat sh4zam.UPSTREAM
