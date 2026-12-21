/* NN mesh packet registry and runner (docs/VU1.md "Native NN mesh path"; src/platform/dc_nnmesh.c).
 *
 * A prelit Ninja mesh is a prebuilt, immutable VIF1 packet of stream-direct batches (dc_sd.h shape P / L):
 * NOP*, STCYCL 4/4, V4-32 2 -> TOP, STCYCL 3/1, V3-32 n -> TOP+2, colour / normal -> TOP+3, uv -> TOP+4, NOP*, MSCNT.
 * dc_vu1_vif1_run finds each batch again on every draw (code walk + dc_sd_match_p). The registry keeps, per packet,
 * the static part of that match and a bounding sphere per batch (dc_nnmesh_pk_t), so a registered packet runs
 * batch by batch through dc_sd_table without the walk and the match.
 *
 * Interfaces across workstreams:
 *   walker (dc_ps2hw.c vif1_packet), hook A:
 *       const dc_nnmesh_t *m = dc_nnmesh_lookup ? dc_nnmesh_lookup(w, nwords) : 0;
 *       k = m ? dc_nnmesh_run(m, w, nwords, ...) : dc_vu1_vif1_run(w, nwords, ...);       same arguments and result
 *   dc_vu1.c, hook B: dc_sd_table (below).   dc_sd.c, hook C: sd_prelit reads dc_sd_bound (below).
 *   game: --wrap of the draw leaves func_00523060 / func_0052CF60 registers the packet they REF. */
#ifndef DC_NNMESH_H
#define DC_NNMESH_H
#include <stdint.h>

enum { DC_NNMESH_MASKED = 0x80, DC_NNMESH_REL = 0xFFFF };
/* one batch of a registered packet, 16 bytes. p = packet + off is its STCYCL 4/4 (lead NOPs before it): hdr p + 2,
 * tag p + 6, pos p + 12, colour / normal code at p + 12 + 3n, then the uv code, nz NOPs, MSCNT (the stream lengths
 * follow from n and fmt as in sd_match_c). fmt = DC_SD_* bits | DC_NNMESH_MASKED (an UNPACK has the mask bit: not
 * taken under a write mask). top = the TOP the UNPACKs address absolutely (the game's packets: 0x200 / 0x000
 * alternately), DC_NNMESH_REL = the relative forms. Sphere holding the n positions: centre = grid[0..2] + q * grid[3],
 * radius = r * grid[3] (r 65535: unknown -> Inf), grid = the packet's {origin xyz, step}. */
typedef struct { uint16_t off; uint8_t n, fmt, nz, lead; uint16_t top, q[3], r; } dc_nnmesh_pk_t;
typedef struct dc_nnmesh dc_nnmesh_t;    /* a registered packet (dc_nnmesh.c) */

/* dc_nnmesh.c */
int dc_nnmesh_register(const uint32_t *w, uint32_t nwords);          /* 1: in the registry (parsed now or before) */
const dc_nnmesh_t *dc_nnmesh_lookup(const uint32_t *w, uint32_t nwords) __attribute__((weak));
uint32_t dc_nnmesh_run(const dc_nnmesh_t *m, const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes,
                       unsigned *mbytes, uint32_t *cl, uint32_t *wl);
/* hook D (src/mem/dc_heaprel.c free_block / pool free, src/platform/dc_heapcfg.c layout switch; beside
 * dc_csdmemo_freed): game heap memory [lo, hi) is freed -> every packet touching it leaves the registry.
 * (0, 0xFFFFFFFF) = everything. */
void dc_nnmesh_freed(uint32_t lo, uint32_t hi) __attribute__((weak));
void dc_nnmesh_drop(const void *lo, const void *hi);                 /* the same on host pointers (tests) */
void dc_nnmesh_report(void) __attribute__((weak));
typedef struct {
    uint32_t reg, parsed, hit, miss, stale, batches;
    uint32_t evict, compact, full, freed;            /* LRU evictions, pool compactions, registrations refused (every
                                                      * candidate recently used), packets dropped by a free */
    uint32_t defer;                                   /* registrations of a refused packet turned away without a parse */
} dc_nnmesh_stats_t;
extern dc_nnmesh_stats_t dc_nnmesh_stats;

/* hook B (dc_vu1.c): the packet [w, w + nwords) run from its batch table t[nb] with dc_vu1_vif1_run's contract and
 * result: per batch the loop's stream-direct attempt with the match taken from the table (taken / not attempted ->
 * the batch's codes through the loop / declined by the handler -> STCYCL consumed, the rest of its codes through the
 * loop), then the rest of the packet through the loop. */
uint32_t dc_sd_table(const uint32_t *w, uint32_t nwords, const dc_nnmesh_pk_t *t, uint32_t nb, const float *grid,
                     unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) __attribute__((weak));
/* hook C (dc_sd.c): the batch dc_sd_table runs (t: its table entry while its handler runs, else 0; grid: the packet's);
 * the prelit handlers (sd_prelit, sd_fast) decode its sphere {centre xyz, radius} with dc_nnmesh_sphere (only they
 * read it: no per-batch decode for the others) and take sd_behind without the w pass when the sphere proves every
 * vertex behind with lib_behind's margin (same exit, same state) */
typedef struct { const dc_nnmesh_pk_t *t; const float *grid; } dc_sd_bound_t;
extern dc_sd_bound_t dc_sd_bound __attribute__((weak));
static inline void dc_nnmesh_sphere(float S[4], const dc_nnmesh_pk_t *const t, const float *const grid) {
    const float rs[2] = { grid[3], __builtin_inff() };                                  /* r 65535: Inf */
    S[0] = grid[0] + (float)t->q[0] * rs[0]; S[1] = grid[1] + (float)t->q[1] * rs[0]; S[2] = grid[2] + (float)t->q[2] * rs[0];
    S[3] = (float)t->r * rs[t->r == 65535];
}
#endif
