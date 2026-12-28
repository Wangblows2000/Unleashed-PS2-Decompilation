/* VU1 direct TA path: interface between the native VU1 kernels (src/platform/dc_vu1_native.c) and the GS -> PVR
 * backend (src/pvr/gs_pvr.c).  docs/VU1.md "Direct TA path".
 *
 * A native kernel writes the program's GIF packet (PACKED, PRE, triangle strip, NREG 3 = ST RGBAQ XYZF2) into VU
 * memory and XGKICKs it: dc_gs_gif_stream parses it and converts each vertex into a TA vertex entry.  The direct path
 * skips the parse: the kernel converts its own packet into the TA pool, with the parser's words and strip rules.
 *   gs_pvr_vu_begin(tag, ...)  does what the parser does at the tag (PRIM write, draw state, list header) and fills
 *                              the conversion constants; 0 = not taken (the kernel XGKICKs as before, nothing changed
 *                              that the parser would not redo the same way); 2 = taken, nothing to draw (the draw state
 *                              is off-target: the parser would convert no vertex; its counters, GS vertex registers and
 *                              history are left as the parser leaves them, no gs_pvr_vu_end);
 *   gs_pvr_vu_off(tag)         before the kernel computes the packet (no strip batch open): 1 = the tag's draw state is
 *                              off-target, the packet is consumed as by begin's 2 (the GS vertex registers keep their
 *                              values: the kernel did not compute the vertices); 0 = draw it (PRIM written, state built:
 *                              begin repeats both as no-ops);
 *   gs_pvr_vu_window(tag, r)   the area the PVR draws for the tag in the current state, in the kernel's screen units
 *                              (XYZF2 X / 16, Y / 16), when known without changing any state (clean, the tag's PRIM,
 *                              on-target, the target's scene open), and the depth-fit Q extremes: a kernel drops a
 *                              batch that draws nothing (every vertex behind, or beyond one edge, or every triangle
 *                              ADC) and whose every Q > 0 lies strictly inside them (the fit unchanged);
 *   the kernel                 writes the TA vertex entries (below), calling gs_pvr_vu_grow() at a pool chunk end;
 *   gs_pvr_vu_end(...)         leaves the parser state the packet leaves (GS vertex registers, strip history, depth
 *                              fit, counters).
 * Exactness: the TA pool words, the GS state and the depth fit after the packet equal the parser's (fast path, or
 * generic path for the vertices it takes): tests/vu1/meshview.c (MV_TA) compares the pool words of both paths.
 * Both run in the caller's FPSCR (dc_vu1_caller_fp).
 *
 * Vertex entry (8 words) of GS vertex i (packet words w = ST S T Q -, RGBAQ R G B A, XYZF2 X Y Z F):
 *   0 PVR_CMD_VERTEX (EOL patched on a strip's last entry), 1 x = ((float)(int32_t)X - ofx) * kx, 2 y (same): the
 *     whole X / Y word (the GS takes bits 0-15; a packet inside the guard band has nothing above them, a kernel's
 *     packet with x / y beyond it goes only to the TA, which clips on the PVR),
 *   3 z: mode 1/2 Q (ZMIN if !(Q > ZMIN); a packet whose every Q is 1 has its depth in Z: with a depth fit begin / next /
 *     fuse_done refuse it, the parser converts it), mode 0 fmac(zf - zsub, zmul, zadd) (ZMIN if !(z > ZMIN)) with
 *     zf = (float)(int32_t)((((F word 2) >> 4) & 0xFFFFFF) >> 1) * 2,
 *   4 u: mode 1/2 fmac(ua, S * rq, ub), rq = recip_q(Q) (FSRRA(Q * Q), sign of Q, 0 if !(Q * Q > 0)); mode 0 fu0,
 *   5 v (same with T, va, vb, fv0),
 *   6 alut[A & 255] << 24 | rgbor | c8[R & 255] << 16 | c8[G & 255] << 8 | c8[B & 255],
 *   7 ((255 - ((F word 3 >> 4) & 255)) << 24) & fogmask.
 * Strip rules (vertex_kick type 4 from an empty history): pre = vertices of the open strip, capped at 3.  pre < 2:
 * the vertex joins the strip prefix (ADC ignored).  ADC (F word 3 bit 15) with pre == 3: the previous entry gets EOL,
 * the prefix becomes (copy of the previous vertex, this one), pre = 2.  ADC with pre == 2: prefix (a, b) -> (b, this).
 * Drawn vertex with pre == 2: the two prefix vertices and this one go to the pool (a new strip), pre = 3; with
 * pre == 3: this one goes to the pool.  Each drawn vertex is one triangle (ntri).  A prefix not followed by a drawn
 * vertex is never written. */
#ifndef DC_VU1_TA_H
#define DC_VU1_TA_H
#include <stdint.h>
#define DC_VU1_TA_AMIN 1             /* dc_vu1_ta_t has amin */
#define DC_VU1_TA_FAN 1              /* dc_vu1_ta_t has fan: gs_pvr_vu_begin takes triangle fans (the clipper's polygons) */
#define DC_VU1_TA_BATCH 1            /* dc_vu1_ta_t has nvtx, gs_pvr_vu_next: one begin / end for a run of fan packets */
#ifndef DC_VU1_TA_SBATCH
#define DC_VU1_TA_SBATCH 1           /* gs_pvr_vu_next also joins strip packets (same tag words); tests: -DDC_VU1_TA_SBATCH=0 */
#endif

typedef struct dc_vu1_ta {
    /* gs_pvr_vu_begin -> kernel */
    uint32_t *d, *dend;              /* next TA entry / end of the list's current pool chunk */
    float kx, ky, ofx, ofy;
    float ua, ub, va, vb;            /* modes 1/2 */
    float fu0, fv0;                  /* mode 0: u, v (packet without UV) */
    float zsub, zmul, zadd;          /* mode 0 depth */
    uint32_t fogmask, rgbor;
    const uint8_t *alut, *c8;
    uint32_t mode;                   /* 0 UV, 1 STQ or untextured (flat), 2 STQ with depth-fit samples */
    /* kernel -> gs_pvr_vu_begin: Q extremes of the packet (first vertex with the smallest / largest Q > 0, its
     * zf), npos = vertices with Q > 0; ndraw = drawn vertices (index >= 2, ADC clear) */
    float qlo, zlo, qhi, zhi;
    uint32_t npos, ndraw;
    /* kernel -> gs_pvr_vu_end */
    uint32_t *last;                  /* pre == 3: the strip's last entry */
    uint32_t pre, ntri, nput;        /* nput: entries written */
    /* kernel -> gs_pvr_vu_begin (here, not after ndraw: pass 4 assembly uses the offsets up to `last`) */
    uint32_t amin;                   /* smallest A byte (RGBAQ word 3 & 255, before alut) over ALL the packet's vertices,
                                      * ADC ones included (the parser checks every vertex); 0 when not known exactly */
    uint32_t fan;                    /* gs_pvr_vu_begin -> kernel: 1 the tag's PRIM is a triangle fan, 0 a strip
                                      * (offset 124).  Fan: per drawn vertex i >= 2 the triangle (v0, v[i-1], v[i]) as
                                      * one 3-entry strip with EOL (the parser's vertex_kick case 5 / emit_tri);
                                      * ntri = ndraw, pre = 0, last = NULL */
    uint32_t pfx[2][8] __attribute__((aligned(32)));   /* pre == 2: the unsent prefix (entry words) */
    uint32_t nvtx;                   /* kernel: GS vertices of a fan batch's packets (offset 192; gs_pvr.c keeps its own sum) */
    uint32_t *less, vs;              /* gs_pvr_vu_begin / open -> kernel: the list's ta_less (pvr_ta.h), parameter bytes the TA stores per vertex */
    uint32_t flat;                   /* gs_pvr_vu_begin / open -> kernel: untextured (u v unused; mode 1: depth Q as STQ, 0 before the first depth fit: from Z) */
    float zf;                        /* gs_pvr_vu_begin / open / next -> dc_strip.c: factor on every depth word (gs_pvr.c rs_z; 1 mostly) */
    uint32_t own;                    /* dc_strip.c: 1 = it is in the entries it writes; else gs_pvr.c puts it in when it takes them */
} dc_vu1_ta_t;

/* gs_pvr.c */
int gs_pvr_vu_begin(const uint32_t *tag, dc_vu1_ta_t *k);
int gs_pvr_vu_off(const uint32_t *tag);
int gs_pvr_vu_window(const uint32_t *tag, float *r);   /* r[6] = x0 x1 y0 y1 (screen units, 2 px margin), Q lo hi */
uint32_t gs_pvr_vu_more(dc_vu1_ta_t *k);            /* the pool chunk behind the batch's in memory is its next: k->dend a chunk further, k->d stays, entries go on across the old end; 0: not free */
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k);           /* k->d == k->dend: entries so far committed, next chunk */
void gs_pvr_vu_end(dc_vu1_ta_t *k, const uint32_t *gif, uint32_t n);   /* gif: first vertex qword of the packet */
/* Batch (DC_VU1_TA_BATCH): a run of fan packets with identical tag words and nothing for the GS between them (the
 * clipper's polygons of one lib_emit).  begin for the first packet; for each further packet the kernel puts that
 * packet's scan (npos, qlo, zlo, qhi, zhi, ndraw, amin) into k and calls gs_pvr_vu_next(tag, k) before writing its
 * entries: 1 = go on (room made, d / dend current), 0 = not this packet (the kernel ends the batch, then tries begin).
 * The kernel sums nput, ntri and nvtx over the batch and calls gs_pvr_vu_end once with the last packet (gif, n).
 * Strip batches (DC_VU1_TA_SBATCH): the same for triangle-strip packets with identical tag words (k->fan 0).  When
 * next is called, k->pre / k->last must still be the previous packet's (next closes its open strip: EOL); the
 * kernel then converts the packet as for begin (k->last, pre, pfx: this packet's) and keeps summing nput / ntri.
 * end once, with the last joined packet's gif / n and its pre / last / pfx.  For a strip batch end reads only the
 * last vertex's 12 words (gif + 12 (n - 1)): when the packet may be gone from VU memory at the close, pass a copy of
 * those words with n = 1. */
int gs_pvr_vu_next(const uint32_t *tag, dc_vu1_ta_t *k);
/* Fused strip packets (DC_VU1_TA_FUSE; dc_vu1_native2.c nc_fuse): a kernel that writes a joined strip packet's TA
 * entries in its own vertex loop, before the packet's scan (npos .. amin) exists.  Only the common join: the open
 * strip batch (begin / next returned 1 for k), the same tag words, a clean on-target state, STQ (mode 1 / 2) or untextured, whose list
 * header is in the segment, and the packet's n entries fitting the list's current pool chunk.
 *   gs_pvr_vu_fuse(tag, k)      NULL = not this way (nothing changed but the batch's entries so far being committed,
 *                               as next does first: the kernel takes the usual path, whose next / begin decide);
 *                               else the entry pointer d (= k->d): the kernel writes n entries there (dc_vu1_ta.h
 *                               words, one per vertex: no ADC in the packet) and sets k's scan fields;
 *   gs_pvr_vu_fuse_done(k, n)   the checks next makes on the scan (alpha minimum, depth-fit hazard): 0 = refused,
 *                               nothing changed (the n entries are not committed; k's scan fields are scratch): the
 *                               usual path redoes the packet; 1 = joined as by next (the previous packet's open strip
 *                               closed, the fit extremes merged): the kernel then sets k->d += 8 n, last, pre = 3 and
 *                               adds nput / ntri as dc_vu1n_ta_conv does.
 * The result equals next + dc_vu1n_ta_conv for that packet (tests/vu1 sdtest_ta, sdviewta). */
#define DC_VU1_TA_FUSE 1
uint32_t *gs_pvr_vu_fuse(const uint32_t *tag, dc_vu1_ta_t *k);
int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n);
/* gs_pvr_vu_fuse2: fuse for a packet that needs `need` entries in the list's current pool chunk instead of one per
 * vertex (fuse = fuse2 with need = NLOOP); the room over all lists is checked for max(need, 2 NLOOP) + 16 entries. */
#define DC_VU1_TA_FUSE2 1
uint32_t *gs_pvr_vu_fuse2(const uint32_t *tag, dc_vu1_ta_t *k, uint32_t need);
/* fuse / fuse2's room rule, one form for gs_pvr.c (vu_fuse_n, vu_fuse_full) and the kernels' cache of the answer
 * (dc_vu1.h dc_vu1n_fzc_miss): a packet of n vertices needing `need` entries asks dc_vu1_ta_fuse_room(n, need) entries
 * of room over the lists.  When the unused pool chunks alone give that many (gs_pvr.c: ta_free_chunks() * TA_CHUNK),
 * the answer -- the gate and the tag words as at an answer that was an entry pointer -- is the list's write pointer if
 * its current chunk has `need` entries left, else NULL.  gs_pvr_vu_froom: the unused chunks' entries as fuse / fuse2
 * saw them, read by the kernel right after an answer that was an entry pointer; it holds while gs_pvr_vu_fgen stands
 * (the pool's chunks change only where gs_pvr_vu_fgen moves). */
static inline uint32_t dc_vu1_ta_fuse_room_n(const uint32_t n) { return 2 * n + 16; }   /* need <= 2 n (no select) */
static inline uint32_t dc_vu1_ta_fuse_room(const uint32_t n, const uint32_t need) {
    return need > 2 * n ? need + 16 : dc_vu1_ta_fuse_room_n(n);
}
#define DC_VU1_TA_FROOM 1
extern uint32_t gs_pvr_vu_froom;
/* gs_pvr_vu_fgen: a value that changes whenever gs_pvr_vu_fuse's answer can change other than through the kernel's
 * own gs_pvr_vu_next (its fast join) / fuse / fuse2 / fuse_done calls and the entries it writes: every external entry
 * of the backend (any register write, draw, upload, flip, flush: dirty, gif.left, cur.*, fk.mode, list headers and
 * segments change only inside one), gs_pvr_vu_off, begin, next when it takes its full path (list header, segment or
 * pool chunk may change there), grow (pool chunk), end, end_iv, skip.  Equal value = none of those happened.  Not a
 * counter: compare for equality only, and take the value after a fuse / fuse2 that returned an entry pointer (it is
 * never 0 then and no such value comes twice; 0 is what an external entry leaves). */
#define DC_VU1_TA_FGEN 1
extern uint32_t gs_pvr_vu_fgen;
/* gs_pvr_vu_end_iv: gs_pvr_vu_end for a STRIP batch whose last vertex is a compact record (below: T Q S Z X Y C F):
 * the GS vertex registers S / T / Q = rec[2] / rec[0] / rec[1], R G B A = the bytes of rec[6] (low first),
 * FOG = (rec[7] >> 4) & 255; everything else as gs_pvr_vu_end (k: nput, ntri, pre, last, pfx).  Not for fans. */
#define DC_VU1_TA_END_IV 1
void gs_pvr_vu_end_iv(dc_vu1_ta_t *k, const uint32_t *rec);
/* gs_pvr_vu_skip: a triangle-strip packet (tag: PACKED, PRE, NLOOP >= 3) the kernel drops without converting it,
 * because it draws nothing and leaves the depth fit alone (gs_pvr_vu_window's rule: every triangle ADC or outside the
 * drawn area, every Q > 0 strictly inside the fit extremes).  Does what the parser does with such a packet: the tag's
 * PRIM write (an open strip batch is ended first through dc_vu1_ta_close; the open strip gets its EOL), the state
 * build when dirty, with a clean state the list header if it is not in the segment and a new pool chunk when the
 * current one is full (as begin), the GS vertex registers from the packet's LAST vertex (rec: its record), every
 * vertex counted; off-target: the registers and the off-target history, as begin's 2.  pfx: the entries of the last
 * two vertices (dc_vu1_ta_t.pfx layout) for the strip history the parser keeps (its unsent prefix), or NULL: the
 * history then stays empty as the PRIM write left it, which differs from the parser only for a following vertex that
 * continues the strip without a tag PRIM write (every kernel packet has PRE).  The depth fit is not touched: the
 * caller guarantees the window rule.  Other packets (fan, NLOOP < 3, mid-tag): nothing but the open batch's end. */
/* A run of strip packets (dc_strip.c) whose batch is opened before its first packet is converted:
 *   gs_pvr_vu_state(tag)       no batch open: the tag's PRIM write and the state build, as begin: 0 = not for this path (mid-tag:
 *                              begin decides, both steps are no-ops for it), -1 = nothing of this state is drawn (cur.ok 0: off-target, no
 *                              pixel can be written; the packets are done, as after gs_pvr_vu_off), 1 = the state was clean, 2 = built;
 *   gs_pvr_vu_open(tag, k, st) then: begin for a packet of the tag's NLOOP vertices or fewer without its scan (at least one
 *                              vertex drawn): list header, room, k's conversion constants, no vertex counted.  0 = no room;
 *   gs_pvr_vu_fuse_done        makes begin's tests on the scan (alpha minimum, depth-fit hazard) when that packet's entries
 *                              are written, as for every packet after it; refused:
 *   gs_pvr_vu_cancel()         the batch without a packet is dropped (the list keeps its header, as after an empty strip);
 *   gs_pvr_vu_low(n)           1 = the unused chunks hold fewer than n entries (why a join was refused);
 *   gs_pvr_vu_room(n)          between state and open, no batch open: makes room for a packet of n / 2 vertices as list_ready does
 *                              (a list goes to the TA, or the scenes so far); 1 = it had to;
 *   gs_pvr_vu_cull(mode)       between state and open, no batch open: the header's triangle culling (PVR_CULLING_SMALL, as every
 *                              state is built; _CCW / _CW: small ones and those of that winding).  Back to SMALL, the batch ended,
 *                              before anything else draws;
 *   gs_pvr_vu_uv16(s, t)       there too, after cull: 1 = the header now says 16-bit texture coordinates (d[4] = u's upper half | v's >> 16), 0 = it says floats.  1 if
 *                              gs_pvr_uv_next, the texture's texels are not by rows and |u| x width, |v| x height are 64 at most with |S / Q| <= s, |T / Q| <= t.  Back to floats,
 *                              the batch ended (s = 3e38), before anything else draws */
extern uint32_t gs_pvr_uv_next;      /* 1: the streamed scenes come near the vertex buffer's end, so the writers that can make 16-bit texture coordinates do */
uint32_t gs_pvr_vu_uv16(float s, float t);
int gs_pvr_vu_state(const uint32_t *tag);
/* gs_pvr_vu_depth's rule, on TEST_1/2 and ZBUF_1/2 (a layer each); tests/vu1/ta_stub.c asks it of the corpus' materials.  ZTE, ZTST GEQUAL or GREATER in both; ZMSK 0 in the
 * first.  The second layer may have ZMSK 1 (Dark Gaia's: it only tests): its z are the first one's words, so it passes GEQUAL just where the first layer's pixel is still the nearest,
 * and a nearer batch's first layer covers what it blended before: all first layers and then all second ones give the same picture.  Only where the first layer's own texel fails its
 * alpha test may the order show, as it may with ZMSK 0 */
static inline int dc_vu1_ta_depth2(const uint64_t *test, const uint64_t *zbuf) {
    const uint32_t te = (uint32_t)test[0] & (uint32_t)test[1];
    return (te >> 16 & 1) & (te >> 18 & 1) & ~(uint32_t)(zbuf[0] >> 32) & 1;
}
int gs_pvr_vu_depth(void);           /* 1 = both layers are depth-tested and the first writes the depth: the batches' order does not show (but behind translucent texels) */
int gs_pvr_vu_open(const uint32_t *tag, dc_vu1_ta_t *k, int st);
void gs_pvr_vu_cancel(void);
int gs_pvr_vu_low(uint32_t n);
int gs_pvr_vu_room(uint32_t n);
void gs_pvr_vu_cull(uint32_t mode);
void gs_pvr_vu_steps(const dc_vu1_ta_t *k);         /* a batch is open: its entries up to k->d are taken, by k->own as it stands */
/* Two states written at once (dc_strip.c skin_two): state, open, vu_mark and cancel for the first one, then state and open for the second one, whose batch stays open.
 *   gs_pvr_vu_mark(m, a)       1: m = where the entries of the state just opened would go; 0: the vertex alpha a is under its minimum
 *   gs_pvr_vu_two(o, m, k, a, n)  a place for n entries of the first state in o, k->d the second one's: in one list behind them and a header of its own.
 *                              0: something came between the two (a cut, a list ended or raised, a clip entry), or no room for 2 n + 2 chunks, or a: nothing done
 *   gs_pvr_vu_two_grow(o)      o->d = o->dend: the next chunk
 *   gs_pvr_vu_two_end(o, k, far)  the first state's entries end at o->d, the second one's at k->d (moved up if fewer than n came); far: bit 0 as ta_far, bit 1 its a */
typedef struct { uint32_t serial, cnt, clip; int l, draw; } dc_vu1_mark_t;
typedef struct { uint32_t *d, *dend, i, s, n; int l; } dc_vu1_out_t;   /* i: the list index of dend; s: of the first entry; n: places kept (0: a list of its own) */
int gs_pvr_vu_mark(dc_vu1_mark_t *m, uint32_t a);
int gs_pvr_vu_two(dc_vu1_out_t *o, const dc_vu1_mark_t *m, dc_vu1_ta_t *k, uint32_t a, uint32_t n);
void gs_pvr_vu_two_grow(dc_vu1_out_t *o);
void gs_pvr_vu_two_end(dc_vu1_out_t *o, dc_vu1_ta_t *k, int far);
int gs_pvr_prmode(uint32_t v) __attribute__((weak));
#define DC_VU1_TA_SKIP 1
void gs_pvr_vu_skip(const uint32_t *tag, const uint32_t *rec, const uint32_t (*pfx)[8]);
#ifdef DC_VU1_TA_SBATCH
/* dc_vu1_native.c: a strip batch is open (entries behind k->d uncommitted); dc_vu1_ta_close ends it (gs_pvr_vu_end).
 * gs_pvr.c calls it at every external entry except gs_pvr_vu_* (weak no-op fallbacks there for builds without it). */
extern volatile uint32_t dc_vu1_ta_sopen;
void dc_vu1_ta_close(void);
#endif
/* Compact vertex records (the strip convert's input): 8 words per GS vertex, record i at iv + 8 i, 8-byte aligned
 * (32 preferred): T Q S (the ST words), Z (XYZF2 word 2), X Y (XYZF2 words 0 1, raw), C = R | G << 8 | B << 16 | A << 24
 * (the RGBAQ words' low bytes), F (XYZF2 word 3, raw: fog bits 4-11, ADC bit 15).  The order puts Q in the odd lane of
 * a 64-bit FMOV (= TA z) and T / S where FMAC wants them.  dc_vu1n_ta_conv (dc_vu1_native.c) converts a strip packet of
 * n records into the pool with the strip rules above: k from gs_pvr_vu_begin / next, its scan fields (npos ... ndraw,
 * amin) already set (ndraw == n - 2 selects the no-ADC path); sum = 1 for a joined strip packet (nput / ntri keep
 * summing); sets last / pre / pfx, adds nput / ntri.  Producers: ta_run's scan, dc_sd.c's pass 2. */
enum { DC_IV_T, DC_IV_Q, DC_IV_S, DC_IV_Z, DC_IV_X, DC_IV_Y, DC_IV_C, DC_IV_F };
void dc_vu1n_ta_conv(dc_vu1_ta_t *k, const uint32_t *iv, uint32_t n, int sum);
#define DC_VU1N_IVMAX 341         /* a packet in VU1 memory: tag + 3 n <= 1024 qwords */
extern uint32_t dc_vu1n_ivb[8 * DC_VU1N_IVMAX];   /* dc_vu1_native.c: one packet's compact records; dc_strip.c: a cut batch's entries */
#endif
