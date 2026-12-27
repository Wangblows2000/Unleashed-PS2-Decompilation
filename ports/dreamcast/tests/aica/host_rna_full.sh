#!/bin/sh
# Host check: no chunk of a CRI ring is lost when its queue is full (src/platform/dc_rna.c rmt_push). Controls must FAIL.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/host_rna_full.XXXXXX); trap 'rm -rf $T' EXIT
bld() {   # movca.l line store -> plain store (as host_eq.sh)
  sed 's/register uint32_t z __asm__("r0") = 0;/uint32_t z = 0;/; s/__asm__ __volatile__("movca.l r0,@%1" : : "z"(z), "r"(d) : "memory");/d[0] = z;/' $1 > $2.c
  if grep -q __asm__ $2.c; then echo "host_rna_full: movca.l line not replaced"; exit 1; fi
  cc -O1 -w -Itests/aica/hoststub -Isrc -Isrc/platform -DRNA_SRC="\"$(pwd)/$2.c\"" tests/aica/host_rna_full.c -o $2
}
bld src/platform/dc_rna.c $T/t; $T/t | grep '^host_rna_full'
neg() {
  sed "$2" src/platform/dc_rna.c > $T/m.src
  if cmp -s src/platform/dc_rna.c $T/m.src; then echo "host_rna_full: control ($1) did not apply"; exit 1; fi
  bld $T/m.src $T/m
  if $T/m > $T/out; then echo "host_rna_full: control ($1) passed: the test is blind"; exit 1; fi
  grep -q '^host_rna_full: FAIL' $T/out || { echo "host_rna_full: control ($1) crashed"; exit 1; }
  echo "host_rna_full: control ($1) FAILs as required"
}
neg "chunk dropped when full" 's/if (R->qn == MAXCK) return 0;/if (R->qn == MAXCK) return 1;/'
neg "tail not extended" 's/if ((uint32_t)t->off + t->len == off)/if (0)/'
neg "no entry kept for the wrap" 's/if (R->qn >= MAXCK - 1) {/if (R->qn >= MAXCK) {/'
neg "not sent back" 's/reply_chunk(R, 1, off, len); }/}/'
