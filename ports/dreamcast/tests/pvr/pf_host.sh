#!/bin/sh
# gs_pvr.c's packet loops: every layout / type / mode once as a copy with constants (as the specialised ones are made) and once through pf_generic:
# same words out, same state, on random packets.  sh tests/pvr/pf_host.sh   (host cc)
cd "$(dirname "$0")/../.." || exit 1; T=$(mktemp -d); trap 'rm -r "$T"' EXIT
{ sed -n '/^#define PF_REG(R, W)/,/^static inline __attribute__((always_inline)) float u2f/p' src/pvr/gs_pvr.c
  sed -n '/^typedef struct { uint32_t col, u, v, fog; float s, t, q/,/pf_io_t;$/p' src/pvr/gs_pvr.c
  sed -n '/^#define PFU __attribute__/,/^#define PF_FN/p' src/pvr/gs_pvr.c | sed '$d'
  sed -n '/^#define PF_FN(/,/^    }$/p' src/pvr/gs_pvr.c
  sed -n '/^static uint32_t pf_generic(/,/^}$/p' src/pvr/gs_pvr.c; } > "$T/pf.inc"
cp tests/pvr/pf_host.c "$T/" && cc -O2 -ffp-contract=off -fno-strict-aliasing -w -I"$T" -o "$T/pf" "$T/pf_host.c" -lm && "$T/pf"
