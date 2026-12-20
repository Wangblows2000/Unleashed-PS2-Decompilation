/* NN mesh packet registry and runner (docs/VU1.md "Native NN mesh path"; src/platform/dc_nnmesh.c).
 *
 * A prelit Ninja mesh is a prebuilt, immutable VIF1 packet of stream-direct batches (dc_sd.h shape P / L):
 * NOP*, STCYCL 4/4, V4-32 2 -> TOP, STCYCL 3/1, V3-32 n -> TOP+2, colour / normal -> TOP+3, uv -> TOP+4, NOP*, MSCNT.
 * dc_vu1_vif1_run finds each batch again on every draw (code walk + dc_sd_match_p). The registry keeps, per packet,
<<<<<<< HEAD
 * the static part of that match (dc_nnmesh_batch_t) and a bounding sphere per batch, so a registered packet runs
 * batch by batch through dc_sd_batch without the walk and the match.
=======
 * the static part of that match and a bounding sphere per batch (dc_nnmesh_pk_t), so a registered packet runs
 * batch by batch through dc_sd_table without the walk and the match.
>>>>>>> ws-render
 *
 * Interfaces across workstreams:
 *   walker (dc_ps2hw.c vif1_packet), hook A:
 *       const dc_nnmesh_t *m = dc_nnmesh_lookup ? dc_nnmesh_lookup(w, nwords) : 0;
 *       k = m ? dc_nnmesh_run(m, w, nwords, ...) : dc_vu1_vif1_run(w, nwords, ...);       same arguments and result
<<<<<<< HEAD
 *   dc_vu1.c, hook B: dc_sd_batch (below).   dc_sd.c, hook C: sd_prelit reads dc_sd_bound (below).
=======
 *   dc_vu1.c, hook B: dc_sd_table (below).   dc_sd.c, hook C: sd_prelit reads dc_sd_bound (below).
>>>>>>> ws-render
 *   game: --wrap of the draw leaves func_00523060 / func_0052CF60 registers the packet they REF. */
#ifndef DC_NNMESH_H
#define DC_NNMESH_H
#include <stdint.h>

<<<<<<< HEAD
enum { DC_NNMESH_MASKED = 0x80, DC_NNMESH_REL = 0xFFFF };   /* masked: an UNPACK has the mask bit (not under a write mask) */
/* one matched batch as dc_sd_batch gets it (the registry keeps 16 packed bytes per batch); offsets in words. p = packet + off is its STCYCL 4/4:
 * hdr p + 2, tag p + 6, pos p + 12, col p + col, uv p + uv; k words through the MSCNT */
typedef struct {
    uint16_t off, k, pw, col, uv;
    uint8_t n, fmt, nz, lead;            /* vertices, DC_SD_* bits (| DC_NNMESH_MASKED), NOPs before the MSCNT, NOPs
                                          * before the STCYCL */
    uint16_t top;                        /* the UNPACKs address TOP + k absolutely with this TOP (the game's packets:
                                          * 0x200 / 0x000 alternately); DC_NNMESH_REL: the relative forms */
    float bound[4];                      /* a sphere holding the n positions: centre xyz, radius (Inf: unknown) */
} dc_nnmesh_batch_t;
=======
enum { DC_NNMESH_MASKED = 0x80, DC_NNMESH_REL = 0xFFFF };
/* one batch of a registered packet, 16 bytes. p = packet + off is its STCYCL 4/4 (lead NOPs before it): hdr p + 2,
 * tag p + 6, pos p + 12, colour / normal code at p + 12 + 3n, then the uv code, nz NOPs, MSCNT (the stream lengths
 * follow from n and fmt as in sd_match_c). fmt = DC_SD_* bits | DC_NNMESH_MASKED (an UNPACK has the mask bit: not
 * taken under a write mask). top = the TOP the UNPACKs address absolutely (the game's packets: 0x200 / 0x000
 * alternately), DC_NNMESH_REL = the relative forms. Sphere holding the n positions: centre = grid[0..2] + q * grid[3],
 * radius = r * grid[3] (r 65535: unknown -> Inf), grid = the packet's {origin xyz, step}. */
typedef struct { uint16_t off; uint8_t n, fmt, nz, lead; uint16_t top, q[3], r; } dc_nnmesh_pk_t;
>>>>>>> ws-render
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
<<<<<<< HEAD
    uint32_t reg, parsed, hit, miss, stale, batches, taken, declined, pre, tail_words;
=======
    uint32_t reg, parsed, hit, miss, stale, batches;
>>>>>>> ws-render
    uint32_t evict, compact, full, freed;            /* LRU evictions, pool compactions, registrations refused (every
                                                      * candidate recently used), packets dropped by a free */
} dc_nnmesh_stats_t;
extern dc_nnmesh_stats_t dc_nnmesh_stats;

<<<<<<< HEAD
/* hook B (dc_vu1.c): the stream-direct attempt of dc_vu1_vif1_run at p (a STCYCL 4/4 inside [p, e)) with the match
 * taken from b instead of dc_sd_match_p. Returns
 *   k > 0   taken: everything the taken branch of dc_vu1_vif1_run does (VIF / VU1 state, TOPS / ITOP / DBF, *cl / *wl,
 *           vifcnt STCYCL 2 / UNPACK 4 / NOP nz / MSCNT, *ubytes, the tail peek at p + k); k = b->k
 *   0       not attempted (natives off, no handler for TPC's program, MODE, the program's first run, TOP not the
 *           batch's, TOP range / cached constants, write mask): nothing changed; the caller runs the batch's codes with dc_vu1_vif1_run
 *   ~0      the handler declined: the pending tail is synced and the STCYCL 4/4 at p consumed as the per-code path
 *           does (CL / WL, *cl / *wl, vifcnt); the caller runs [p + 1, p + b->k) with dc_vu1_vif1_run */
uint32_t dc_sd_batch(const uint32_t *p, const uint32_t *e, const dc_nnmesh_batch_t *b, unsigned *vifcnt, unsigned *ubytes,
                     uint32_t *cl, uint32_t *wl) __attribute__((weak));
/* hook C (dc_sd.c): set by dc_sd_batch around the handler call; sd_prelit takes sd_behind without the w pass when the
=======
/* hook B (dc_vu1.c): the packet [w, w + nwords) run from its batch table t[nb] with dc_vu1_vif1_run's contract and
 * result: per batch the loop's stream-direct attempt with the match taken from the table (taken / not attempted ->
 * the batch's codes through the loop / declined by the handler -> STCYCL consumed, the rest of its codes through the
 * loop), then the rest of the packet through the loop. */
uint32_t dc_sd_table(const uint32_t *w, uint32_t nwords, const dc_nnmesh_pk_t *t, uint32_t nb, const float *grid,
                     unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) __attribute__((weak));
/* hook C (dc_sd.c): the batch's sphere {centre xyz, radius}, set by dc_sd_table around the handler call; sd_prelit takes sd_behind without the w pass when the
>>>>>>> ws-render
 * sphere proves every vertex behind with lib_behind's margin (same exit, same state) */
extern const float *dc_sd_bound __attribute__((weak));
#endif
