#!/bin/bash
# Host test of the cards' pageable page (src/platform/dc_rpc_mc.c card_new, busy[]): tests/vmu/cardpage.sh [OPS] [SEEDS]
# The paged build against the one that looks at the state every 500 ms (heap): same log. Then planted faults, which must fail.
set -e; ulimit -c 0
cd "$(dirname "$0")/../.."; OPS=${1:-3000}; SEEDS=${2:-"1 2 3 4 5 6"}
O=$(mktemp -d "${TMPDIR:-/dev/shm}/cardpage.XXXX"); trap 'rm -rf $O' EXIT
SRC=src/platform/dc_rpc_mc.c
b() { sed 's|"\.\./vmu/|"vmu/|; s|#include "dc_stackguard.h".*||' "$2" > $O/$1.c
      cc -O1 -g -w -no-pie -fno-strict-aliasing $3 -DMC_SRC="\"$O/$1.c\"" -Itests/vmu/cardpage_stub -Isrc -Isrc/platform tests/vmu/cardpage.c -o $O/$1; }
sed 's/if (busy\[p\] && (busy\[p\] = \(.*mcc_dirty(P\[p\]\.card)\)) && !session/if ((\1) \&\& !session/' $SRC > $O/ref.in
cmp -s $O/ref.in $SRC && { echo "cardpage: reference pattern not found"; exit 1; }
b ref $O/ref.in -DREF; b new $SRC
r=0
for s in $SEEDS; do
  $O/ref $OPS $s > $O/ref.log 2> $O/ref.err; $O/new $OPS $s > $O/new.log 2> $O/new.err || { echo "seed $s: fault"; r=1; }
  # the card's own messages hold no address: whole logs are compared
  if cmp -s $O/ref.log $O/new.log; then echo "seed $s: equal, $(wc -l < $O/new.log) lines, $(cat $O/new.err)"; else echo "seed $s: DIFFERENT"; r=1; fi
done
mut() { sed "$2" $SRC > $O/m.in; cmp -s $O/m.in $SRC && { echo "control $1: pattern not found"; r=1; return; }
  b m $O/m.in
  for s in $SEEDS; do $O/ref $OPS $s > $O/ref.log 2>/dev/null; if ! $O/m $OPS $s > $O/m.log 2>/dev/null || ! cmp -s $O/ref.log $O/m.log; then echo "control $1: caught"; return; fi; done
  echo "control $1: NOT CAUGHT"; r=1; }
mut "calls by path not noted" '/^    busy\[port\] = 1;/d'
mut "looked at every time" 's/if (busy\[p\] && (busy\[p\] = \(.*mcc_dirty(P\[p\]\.card)\)) && !session/if ((\1) \&\& !session/'
mut "noted as done at once" 's/if (busy\[p\] && (busy\[p\] = /if (busy[p] \&\& !(busy[p] = 0) \&\& (/'
mut "both cards in one place" 's/CARD_VA + (uint32_t)p \*/CARD_VA + 0u */'
[ $r = 0 ] && echo "cardpage: PASS" || echo "cardpage: FAIL"; exit $r
