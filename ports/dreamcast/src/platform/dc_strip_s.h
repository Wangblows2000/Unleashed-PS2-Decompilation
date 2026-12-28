/* dc_strip.c's constants of a run; src/pvr/gs_pvr.c gs_pvr_vu_run_open writes the open batch's straight into them. */
#ifndef DC_STRIP_S_H
#define DC_STRIP_S_H
#include <stddef.h>
#include <stdint.h>
typedef struct {                        /* dc_strip_sh4.c: this order */
    float fa, fb, ua, ub, va, vb;
    uint32_t cm, co, fogmask, x80;
} dc_strip_k_t;
/* what the VU constants give (dc_strip.c rows): five cache lines, written once a matrix and read where they are.  A kept mesh's stay until it is drawn (dc_tp_t K) */
typedef struct {
    float R[4][4];                      /* rows: GS x, y, z numerators, w */
    float uv[4], fb, fa, lo, hi;        /* s = uv[0] raw + uv[1], t; fog = fa, fb / w; batches with lo < w < hi are drawn whole */
    uint32_t gen, fam, gz, gw;          /* made from these constants (dc_vu1_kgen, mem[506]) for this program (with the records' format); fam 0: for none */
    uint8_t cull, orth;                 /* PVR_CULLING_*; w = 1 on every vertex */
    uint16_t lid;                       /* a kept lit mesh's: which lights (dc_strip.c SLn); 0: they are not kept */
    float xu, xv, wa;                   /* a turned second layer (strip_two): s += xu raw t, t += xv raw s; wa: with wok, keep's slack a step of the grid */
    float en[4], wl, P, gb;             /* dc_strip.c lengths, for the drawn area of wok; gb: a sphere nearer than gb r may cross the clipper's window */
    uint32_t wok;                       /* S.wgen they were made at; 0: not made */
} __attribute__((aligned(32))) dc_rows_t;
_Static_assert(sizeof(dc_rows_t) == 160, "five lines");
/* what a run needs, rebuilt when the rows (r), the grid or the open TA batch's state change.  In the order an ordinary mesh reads it: up to fns, six lines */
typedef struct {
    /* the open batch's (consts, gs_pvr_vu_run_open) */
    float M[16] __attribute__((aligned(32)));   /* columns: TA x, TA y, GS z, w of position x y z 1 */
    dc_strip_k_t k;                     /* (x80: never written) */
    void (*fn)(const dc_strip_k_t *, const uint32_t *, uint32_t *, const uint32_t *);
    const uint8_t *at;                  /* the punch-through list's alpha table or NULL */
    uint32_t tgen, od, av;              /* od: the depth is the GS Z, mapped as gs_pvr.c does (zdep); av: the smallest vertex alpha the state takes (gs_pvr_vu_run_open) */
    float ln;                           /* r->lo in M's units */
    dc_rows_t *r;                       /* the rows */
    const float *grid;                  /* the planes' */
    float nw[4], qlo, qhi;              /* gs_pvr_vu_run: the drawn area; the depth range known so far */
    float zi, zf;                       /* 1 / k->zf (depth steps: M is divided by it, so 1 / w is k->zf times that of r->R) */
    float nq;                           /* far_to: more than any depth of the open run's batches that may reach 1, 0: none does */
    int wk;
    void (*fns[2])(const dc_strip_k_t *, const uint32_t *, uint32_t *, const uint32_t *);   /* fn without / with fog */
    const dc_rows_t *mr;                /* M is these rows' with gs_pvr.c's present scale and offset, by zi; NULL: not known */
    uint32_t wgen;                      /* counts the changes of nw, from 1 */
    uint32_t u16;                       /* the open run's header says 16-bit texture coordinates (gs_pvr_vu_run_open); 2: no offset colour, no fog, no alpha table: dc_strip_h may write its entries */
    float um, vm;                       /* the mesh's largest |u|, |v| in its records' units; 3e38: not known, or not from its records */
    /* the rare ones */
    float yu, yv, zs, zm, za; uint32_t oq;      /* yu, yv: r->xu, xv times the texture's size */
    float win[4], ek[19];               /* dc_near_p: G, mg, p in this order.  ek: 65536, 4096, SLACK; of each edge: win, 1e-15, -1.0001, -2.01 / the way on to the clipper's window's edge */
    float G[3][4], mg[4];               /* dc_near_p's: the x, y, w rows' x y z times the grid's step, their values at its origin; [2]: the w row's magnitude over the grid */
    float p[7][5];                      /* sphere tests in grid units, plane . centre and radius > [4]: beyond the edge x0 x1 y0 y1 of the drawn area; its
                                         * nearest / farthest w outside the known depth range; its largest strip over a pixel */
    float n, e;                         /* W = G[2]: w in grid units, its length, the float slack */
    int gnok;                           /* 1: gn made; 2: boxed()'s planes */
    float gk, gn[2];                    /* w0 > gk r: a sphere on the screen is inside the clipper's window; that window's planes' lengths */
    float g[4];                         /* near_batch: the clipper's window in TA pixels x0 x1 y0 y1 */
    float E[2][4];                      /* environment map: s, t of a record's normal */
} dc_strip_s_t;
_Static_assert(offsetof(dc_strip_s_t, mg) == offsetof(dc_strip_s_t, G) + 48 && offsetof(dc_strip_s_t, p) == offsetof(dc_strip_s_t, G) + 64, "dc_near_p");
extern dc_strip_s_t dc_strip_s;
/* Instead of gs_pvr_vu_state, room, window, open and consts (dc_vu1_ta.h), no batch open, for an ordinary run.
 *   gs_pvr_vu_run(prim, s, need)   the state, room for need entries, the drawn area (nw), the depth range (qlo, qhi).  Entries left in unused chunks, at least; 0: the calls it stands for decide
 *   gs_pvr_vu_run_open(k, s)       before the first batch drawn: header, k, s; the batch is open */
/* Meshes kept (docs/PVR.md "Direct mesh draw" "Two passes"): the DMA chain and the GS state of up to DC_TP_MAX meshes first, their strips after, so that the two sets of code do not
 * push each other out of the 8 KB code cache at every mesh.  A record: what the state build left in cur and fk (everything else of them is the same for all records:
 * a change of target, offset or scissor runs the queue first) and the mesh; K: the constants rows() made for it, where it made them, shared by meshes that have the same.
 *   gs_pvr_tp_new(need, a, zl)   behind a gs_pvr_vu_run that gave room: a record for the state as it stands, need entries at most, a: its smallest vertex alpha, zl: gs_pvr.c, for a mesh with depths beyond the range known, else NULL; the caller fills h, K, in and counts it (dc_tp_n).  NULL: not this one;
 *                                DC_TP_FULL: no room behind the ones waiting, but perhaps once they are drawn.  need | DC_TP_CUT: with triangles cut at the near plane or the window
 *   gs_pvr_tp_flush()        the records' strips, in order; before anything that draws, cuts or ends a scene, writes a vertex register, starts a list or runs a VU program (its kernel's
 *                            records and batch constants lie in the same buffers: before it starts, not when it draws) */
#define DC_TP_MAX 16u
typedef struct {
    uint32_t hdr[8];
    float ua, ub, va, vb;
    uint32_t fogmask, rgbor; const uint8_t *alut; uint32_t mode;
    uint32_t list, serial, textured, avmin;
    float rz;                           /* gs_pvr.c rs_z: the depth steps before it */
    const struct dc_nm1 *h; const dc_rows_t *K;
    uint32_t in;                        /* dc_strip.c kin: whole()'s answer for the drawn area it was kept with (K->wok) | DC_TP_MORE: the next record differs in K->R alone, and is drawn with this one */
} __attribute__((aligned(32))) dc_tp_t;
extern uint32_t dc_tp_n;                          /* records waiting */
#define DC_TP_FULL ((dc_tp_t *)(uintptr_t)1)
#define DC_TP_CUT 0x80000000u
#define DC_TP_MORE 0x80000000u
dc_tp_t *gs_pvr_tp_new(uint32_t need, uint32_t a, const float *zl);
void gs_pvr_tp_flush(void);
#ifndef DC_NOSTATS
/* report only (dc_strip_report "two passes"): lengths of the queues run, meshes not kept by reason, who ran the queue (return address: sh-elf-addr2line) */
typedef struct { uint32_t len[DC_TP_MAX + 1], no[10]; struct { uint32_t pc, n, m; } by[16]; } dc_tp_stats_t;
__attribute__((weak)) dc_tp_stats_t dc_tp_stats;
#define TP_NO(i) (dc_tp_stats.no[i]++)
#else
#define TP_NO(i) ((void)0)
#endif
void dc_strip_go(const dc_tp_t *q);               /* dc_strip.c: one record's strips and those of the records that go with it (DC_TP_MORE), its state in cur and fk */
void dc_strip_regs(void);                         /* dc_strip.c: dc_vu1n_fb_last is the last kept mesh's that was drawn */
#define DC_TP_SYNC() do { if (__builtin_expect(dc_tp_n != 0, 0)) gs_pvr_tp_flush(); } while (0)
struct dc_vu1_ta;
int gs_pvr_vu_run(uint32_t prim, dc_strip_s_t *s, int need);
void gs_pvr_vu_shut(void);                        /* a batch is open: ends as dc_vu1_ta_close ends it, without the kernels' part where it is a run's (gs_pvr.c vu_plain) */
void gs_pvr_vu_unseen(uint32_t prim);             /* a mesh of which nothing shows, its state not built: its packets' PRIM ends the strip before it (gs_pvr_vu_run does that for the others) */
int gs_pvr_vu_area(void);                         /* s->nw, that of the last gs_pvr_vu_run, is still the target's: nothing of it was built anew since */
void gs_pvr_vu_cull_end(void);                    /* the run's batch is closed, the culling back to SMALL */
void gs_pvr_vu_run_open(struct dc_vu1_ta *k, dc_strip_s_t *s);
void gs_pvr_vu_run_mat(dc_strip_s_t *s);          /* the open run goes on under the rows s->r, that differ in R alone: M */
#endif
