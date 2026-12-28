/* Native strips (docs/VU1.md "Native strips"): the batches of a rigid native mesh packet (dc_nnmesh.h, stored as
 * DC_NM1_TA or DC_NM1_LIT records) straight to TA vertex entries, one matrix per packet, without the VU1 kernels' intermediate values.
 * dc_vu1.c dc_nnmesh_run calls it for the programs of the family below; it takes the draw state, list, texture and depth-fit
 * rules from gs_pvr.c (dc_vu1_ta.h) as the kernels do. */
#ifndef DC_STRIP_H
#define DC_STRIP_H
#include "dc_vu1.h"
enum { DC_STRIP_NC = 1,                 /* 6acba9e3: no near-plane clip */
       DC_STRIP_CLIP = 2,               /* c7a466da: clipped at VF16.w */
       DC_STRIP_SKIN2 = 3, DC_STRIP_SKIN1 = 4,     /* 51e3322a / 3c86d23c: skinned, lit (dc_skin_run) */
       DC_STRIP_SKINC2 = 5, DC_STRIP_SKINC1 = 6,   /* 1a472631 / eb12b6d1: skinned, vertex colours, no light */
       DC_STRIP_LIT = 8,                /* + NC: db955cfa fa46111f, + CLIP: 41493c4e 5914e443: lit, DC_NM1_LIT records */
       DC_STRIP_ENV = 16,               /* + LIT, + CLIP: 7b747471 61ab6261, + NC: 3948d9ad 45920168: environment-mapped, uv from the normal */
       DC_STRIP_ITOF = 32,              /* the second program of each pair: for packets with DC_SD_N16 */
       DC_STRIP_SKNC = 32,              /* + SKIN2: 9e9caa29, + SKIN1: a653623f, + SKINC2: 45490dae, + SKINC1: 6d14ad84: no clip library, every triangle drawn, uv as it is */
       DC_STRIP_SKENV = 8,              /* one layer, uv from the normal (environment map): + SKIN1 b434991b, + SKNC aab5a9da; + SKIN2 4aadfb89, + SKNC 7b733ce4 (assets/tools/sno/layers.py makes these) */
       /* + SKIN2: 404d6534, + SKIN1: 4428160b: those packets, then the same vertices as a second layer with the environment map's uv */
       DC_STRIP_LAYER2 = 64,            /* (dc_strip.c only: that layer) */
       DC_STRIP_TWO = 128 };            /* + LIT NC: 95a108bb, + ENV: bca5ca92, each + ITOF: 03863a48, 1ff34e24: db955cfa's (fa46111f's) packets, then the same as a second layer with a uv matrix / an environment map;
                                         * + SKIN2: 82b9cf29, + SKIN1: dc3bcfb6: as with ENV, a uv matrix */
struct dc_nnmesh_pk; struct dc_nm1_sk; struct dc_nm1;
/* up to nt batches of the packet h from entry t, the streams at *pp (advanced).  top: TOP of the first batch and of the second.  Returns the
 * batches done, 0 = none, nothing changed (the caller's old path takes at least the next one).  VU state after it: TPC, TOPS, the
 * registers the program keeps from batch to batch; not the last batch's data in VU memory nor its scratch registers. */
/* the same for a mesh of DC_STRIP_CLIP or _NC, no batch open: from its first batch; what it leaves goes to dc_strip_run */
uint32_t dc_strip_plain(dc_vu1_t *v, uint32_t fam, const struct dc_nm1 *h, const uint32_t **pp, const uint32_t top[2]);
uint32_t dc_strip_lit(dc_vu1_t *v, uint32_t fam, const struct dc_nm1 *h, const uint32_t top[2]);   /* the same for a lit mesh of one layer: kept whole, or 0 */
uint32_t dc_strip_rec(dc_vu1_t *v, uint32_t fam, const struct dc_nm1 *h, const uint32_t **pp, const uint32_t top[2]);
uint32_t dc_strip_recs(dc_vu1_t *v, uint32_t fam, const uint32_t **ep, uint32_t n, const uint32_t top[2], uint32_t *cp, const struct dc_nm1 **hp, const uint32_t **pp);
uint32_t dc_strip_run(dc_vu1_t *v, uint32_t fam, const struct dc_nm1 *h, const struct dc_nnmesh_pk *t, uint32_t nt, const uint32_t **pp, const uint32_t top[2]);
/* the same for a DC_NM1_SKIN packet: nb batches from the word ns on, their records at rec, bones: the set of bones used */
struct dc_nm1_ev; struct dc_nm1_part;
uint32_t dc_skin_run(dc_vu1_t *v, uint32_t fam, const uint32_t *ns, uint32_t nb, uint32_t bones, const struct dc_nm1_ev *rec, const uint32_t top[2], const struct dc_nm1_part *part);
uint32_t dc_strip_rings(dc_vu1_t *v, uint32_t fam, const struct dc_nm1 *h, const float *d, uint32_t n) __attribute__((weak));   /* small rings (dc_quad.h DC_RINGS): 1: drawn, 0: nothing done */
extern float dc_skin_uvmax[2];          /* dc_vu1.c: the mesh's largest |u|, |v| in dc_nm1_ev_t's units (0 0: not known, a packet of an older converter) */
extern uint32_t dc_skin_more;           /* dc_vu1.c: how many parts of the same mesh follow this one; dc_skin_run may take their batches too and counts them in its answer */
extern uint32_t dc_skin_mesh;           /* dc_vu1.c: 0 = the next part is another mesh's or the program ran in between; dc_skin_run's note of what it keeps for the next one */
typedef struct { uint32_t skruns, skbatches, skverts, sksome, sktwo, skbig, skrow, skkept, skflat, skaway, skoff, skoffv; } dc_skin_stats_t;   /* two-layer slices, those over 184 entries a layer; entries in one row; parts with kept light; parts outside the drawn area, their vertices */
extern dc_skin_stats_t dc_skin_stats;
typedef struct { uint32_t runs, batches, verts, entries, out, small, behind, near, r_state, r_rows, r_cull, r_env, r_near, r_far, r_done, room, r_room, half, lruns, lbatches, lverts, lflat, undrawn, away, rowm; }   /* half: first layers without a second; undrawn: batches of a state that can write no pixel; l*: the lit programs' part */ dc_strip_stats_t;
extern dc_strip_stats_t dc_strip_stats;
void dc_strip_report(void) __attribute__((weak));
#endif
