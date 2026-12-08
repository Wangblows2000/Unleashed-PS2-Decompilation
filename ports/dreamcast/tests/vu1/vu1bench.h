/* VU1 SH-4 benchmark / on-target check: record format shared by tests/vu1/vu1diff.c (-D, host writer) and
 * tests/vu1/vu1bench.c (KOS reader).  Little-endian, 32-bit words.
 *   header  vub_hdr_t
 *   units   nunits x { u32 idx, u32 nch, nch x { u32 addr, u32 num, 2*num u32 words } }
 *   records nrec x { vub_rec_t, prefix bytes of dc_vu1_t (registers, offsetof(dc_vu1_t, mem)),
 *                    nmem x { u32 qaddr<<2|lane, u32 value } (non-zero data-memory words before the run) }
 * Expected values (h_*, kqwc, nkick, tpc) are the host translation's results (same chunks, host FPU in RZ/FTZ/DAZ). */
#ifndef VU1BENCH_H
#define VU1BENCH_H
#include <stdint.h>
#include "dc_vu1.h"

#define VUB_MAGIC 0x31425556u   /* "VUB1" */
typedef struct { uint32_t magic, nunits, nrec, prefix; } vub_hdr_t;
typedef struct {
    uint32_t unit, entry, nmem, flags;          /* flags bit0: host compare vs reference failed */
    uint32_t h_regs, h_mem, h_kick, kqwc, nkick, nvert, tpc, npairs;   /* npairs: VU pairs the reference executed */
} vub_rec_t;

static inline uint32_t vub_h(uint32_t h, uint32_t w) { return (h ^ w) * 16777619u; }
static inline uint32_t vub_hash_regs(const dc_vu1_t *v) {
    uint32_t h = 2166136261u;
    const uint32_t *f = (const uint32_t *)v->vf;
    for (int k = 4; k < 128; k++) h = vub_h(h, f[k]);
    for (int r = 1; r < 16; r++) h = vub_h(h, v->vi[r] & 0xFFFF);
    return h;
}
static inline uint32_t vub_hash_mem(const dc_vu1_t *v) {
    uint32_t h = 2166136261u;
    for (int a = 0; a < 1024; a++) for (int c = 0; c < 4; c++) h = vub_h(h, v->mem[a].u[c]);
    return h;
}
#endif
