/* Native strips (docs/VU1.md "Native strips"): the batches of a rigid native mesh packet (dc_nnmesh.h, stored as
 * DC_NM1_TA records) straight to TA vertex entries, one matrix per packet, without the VU1 kernels' intermediate values.
 * dc_vu1.c dc_nnmesh_run calls it for the programs of the family below; it takes the draw state, list, texture and depth-fit
 * rules from gs_pvr.c (dc_vu1_ta.h) as the kernels do. */
#ifndef DC_STRIP_H
#define DC_STRIP_H
#include "dc_vu1.h"
enum { DC_STRIP_NC = 1,                 /* 6acba9e3: no near-plane clip */
       DC_STRIP_CLIP = 2,               /* c7a466da: clipped at VF16.w */
       DC_STRIP_SKIN2 = 3, DC_STRIP_SKIN1 = 4 };   /* 51e3322a / 3c86d23c: skinned, lit (dc_skin_run) */
struct dc_nnmesh_pk; struct dc_nm1_sk;
#define DC_STRIP_TMP 976                /* words */
extern uint32_t dc_strip_tmp[DC_STRIP_TMP];   /* dc_vu1.c: a batch put together aside: entries here, streams or codes of the old path there */
/* up to nt batches from entry t, the streams at *pp (advanced).  top: TOP of the first batch and of the second.  Returns the
 * batches done, 0 = none, nothing changed (the caller's old path takes at least the next one).  VU state after it: TPC, TOPS, the
 * registers the program keeps from batch to batch; not the last batch's data in VU memory nor its scratch registers. */
uint32_t dc_strip_run(dc_vu1_t *v, uint32_t fam, const struct dc_nnmesh_pk *t, uint32_t nt, const float *grid, const uint32_t **pp, const uint32_t top[2]);
/* the same for a DC_NM1_SKIN packet: nb batches from the word ns on, their records at rec, bones: the set of bones used */
uint32_t dc_skin_run(dc_vu1_t *v, uint32_t fam, const uint32_t *ns, uint32_t nb, uint32_t bones, const struct dc_nm1_sk *rec, const uint32_t top[2]);
typedef struct { uint32_t skruns, skbatches, skverts; } dc_skin_stats_t;
extern dc_skin_stats_t dc_skin_stats;
typedef struct { uint32_t runs, batches, verts, entries, out, small, behind, near, r_state, r_rows, r_cull, r_near, r_far, r_done; } dc_strip_stats_t;
extern dc_strip_stats_t dc_strip_stats;
void dc_strip_report(void) __attribute__((weak));
#endif
