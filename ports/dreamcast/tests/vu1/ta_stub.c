/* Host TA stub for the direct TA path (src/platform/dc_vu1_ta.h): strong gs_pvr_vu_begin / next / grow / end / off /
 * window over a RAM pool, so the native kernels' and the SD path's TA code runs on the host (TEST ONLY; dc_vu1_native.c
 * references these weakly, gs_pvr.c is not linked).  Fixed conversion state: GS 640 x 448 at 2048 -> PVR 640 x 480
 * (kx 1/16, ky 480/448/16, ofx / ofy the GS offsets), mode 1 (STQ: z = Q, u v = S T / Q), gs_pvr.c's c8 table as c8 and alut, fog on.
 * The pool is one list of 8-entry chunks (gs_pvr_vu_grow every 8 entries); strip batches as gs_pvr.c: next joins a
 * packet with the open batch's tag words (EOL on the open strip), end closes.  ta_stub_hash() = FNV of every committed
 * entry word and the begin / next / end / grow call sequence (end: nput, ntri, pre, the prefix entries when pre == 2,
 * the last vertex's words); ta_stub_win sets the window gs_pvr_vu_window answers. */
#include <stdint.h>
#include <string.h>
#include "dc_vu1_ta.h"
#if defined(__sh__) && __has_include("dc_sqrun.h")
#include "dc_sqrun.h"
dc_sqs_t dc_sqs;                                        /* no store-queue window: the cached loops */
#endif

#ifndef TA_STUB_CH
#define TA_STUB_CH 8
#endif
struct { uint32_t *wp[3], cnt[3], free, used, *we[3], less[3], lim, pass; } ta_hot;   /* pvr_ta.h ta_hot_t */
#define ta_less ta_hot.less
uint32_t ta_farn[3]; int32_t ta_farz[3]; uint16_t ta_farr[3][128][2];   /* dc_strip.c ta_far (pvr_ta.h) */
uint8_t ta_whole[1024];                    /* pvr_ta.c: chunks ta_opb_est reads whole (ta_look) */
#define CH TA_STUB_CH                    /* entries per pool chunk (gs_pvr.c: 128) */
#ifndef TA_STUB_POOL
#define TA_STUB_POOL (1u << 20)
#endif
#define POOL TA_STUB_POOL                 /* entries (SH-4 sdview: smaller, reset per run) */
static uint32_t pool[POOL * 8] __attribute__((aligned(32)));
uint8_t ta_pool[32];                       /* (pvr_ta.h ta_look asks for a chunk's number: none of ours) */
static uint32_t used, committed;          /* entries: chunk starts at multiples of CH */
static uint8_t c8[256], alut[256];
static int open_, inited;
static uint32_t *open_last;               /* the last entry of a strip a batch end left open (gs_pvr.c strip_last) */
/* the next tag (a packet's PRIM write: prim_reset -> strip_end) closes the open strip: EOL on its last entry */
void ta_stub_eol(void) { if (open_last) { open_last[0] = 0xF0000000u; open_last = NULL; } }
static uint32_t bt[4];
uint32_t ta_stub_calls[8];                /* begin, begin refused, next, next refused, grow, end, window, off */
float ta_stub_win[6] = { 2048.0f - 320.0f - 2.0f, 2048.0f + 320.0f + 2.0f, 2048.0f - 224.0f - 2.0f, 2048.0f + 224.0f + 2.0f, 3.0e38f, -3.0e38f };
int ta_stub_win_on = 1;
int ta_stub_off;                          /* the draw state off-target (sdcmp -o: per mesh): begin 2, off 1, window /
                                           * next refused */
int ta_stub_refuse;                       /* sdcmp -r: begin refuses packets with ndraw % 3 == 1 (as gs_pvr's refusals:
                                           * a function of the packet and state, so a retry gets the same answer) */
static uint32_t seqh = 2166136261u;
static void seq(uint32_t x) { seqh = (seqh ^ x) * 16777619u; }

/* what gs_pvr.c takes from a packet's last vertex (vu_last_regs): ST / Q words, the RGBA bytes, FOG */
static void seq_last(const uint32_t *w) {
    seq(w[0]); seq(w[1]); seq(w[2]); seq(w[4] & 255); seq(w[5] & 255); seq(w[6] & 255); seq(w[7] & 255); seq((w[11] >> 4) & 255);
}
static void init(void) {
    for (int i = 0; i < 256; i++) { c8[i] = (uint8_t)(i >= 128 ? 255 : 2 * i); 
#ifdef STUB_PT   /* the punch-through list's table for that alpha reference (gs_pvr.c alut_p) */
        alut[i] = (uint8_t)(i + 128 - STUB_PT < 0 ? 0 : i + 128 - STUB_PT > 255 ? 255 : i + 128 - STUB_PT);
#else
        alut[i] = c8[i];
#endif
    }   /* gs_pvr.c c8lut */
    inited = 1;
}
float ta_stub_zf = 1.0f;                  /* the depth steps' factor of the batches opened from now on (gs_pvr.c rs_z) */
uint32_t ta_stub_states, ta_stub_cut, ta_stub_cutat;   /* gs_pvr_vu_state calls; at call number `cut` the scene is cut: factor 1, from entry `cutat` */
/* the batch's entries so far are the pool's (gs_pvr.c vu_commit) */
static void take(const dc_vu1_ta_t *k) {
    const uint32_t e = (uint32_t)(k->d - pool) / 8;
    if (k->zf != 1.0f && !k->own) for (uint32_t i = used; i < e; i++) ((float *)(void *)pool)[8 * i + 3] *= k->zf;
    used = e;
}
void gs_pvr_vu_steps(const dc_vu1_ta_t *k) { take(k); }
static uint32_t *chunk_end(uint32_t *d) { const uint32_t e = (uint32_t)(d - pool) / 8; return pool + 8 * ((e / CH + 1) * CH); }
static void fill(dc_vu1_ta_t *k) {
    k->less = ta_less; k->vs = 28; k->zf = ta_stub_zf;
    k->kx = 1.0f / 16.0f; k->ky = (480.0f / 448.0f) / 16.0f; k->ofx = 16.0f * (2048.0f - 320.0f); k->ofy = 16.0f * (2048.0f - 224.0f);
    k->ua = 1.0f; k->ub = 0.0f; k->va = 1.0f; k->vb = 0.0f; k->fu0 = 0.0f; k->fv0 = 0.0f;
    k->zsub = 0.0f; k->zmul = 1.0f; k->zadd = 0.0f; k->fogmask = 0xFF000000u; k->rgbor = 0;
#ifdef TA_STUB_ORTH                       /* a depth fit: packets with every 1 / w = 1 take their depth from Z (gs_pvr.c VU_ORTHO: refused here) */
    k->zsub = 1000.0f; k->zmul = 0x1p-23f;
#endif
    k->flat = 0;
    k->less = ta_less; k->vs = 28;
#ifdef STUB_PT
    k->alut = alut;
#else
    k->alut = c8;
#endif
    k->c8 = c8;   /* alut == c8: the assembly converters run (dc_vu1_native.c ta_iv_fn) */ k->mode = 1;
}
static int tag_ok(const uint32_t *tag) {
    const uint32_t n = tag[0] & 0x7FFF, w1 = tag[1], ty = (w1 >> 15) & 7;
    return n >= 3 && ((tag[0] >> 15) & 1) && !((w1 >> 26) & 3) && (w1 >> 28) == 3 && (tag[2] & 0xFFF) == 0x412 && ((w1 >> 14) & 1)
           && (ty == 4 || ty == 5);
}
#ifdef TA_STUB_ORTH
#define ORTH(k) ((k)->npos && (k)->qlo == 1.0f && (k)->qhi == 1.0f)
#else
#define ORTH(k) 0
#endif
uint32_t gs_pvr_vu_fgen;                  /* dc_vu1_ta.h: moved by everything here but fuse / fuse2 / fuse_done */
uint32_t gs_pvr_vu_froom;                 /* dc_vu1_ta.h */
int gs_pvr_vu_begin(const uint32_t *tag, dc_vu1_ta_t *k) {
    gs_pvr_vu_fgen++;
    if (!inited) init();
    if (!tag_ok(tag) || ORTH(k) || used + 3 * (tag[0] & 0x7FFF) + 16 > POOL || (ta_stub_refuse && k->ndraw % 3 == 1)) {
        ta_stub_calls[1]++; seq(0xB0); return 0;
    }
    ta_stub_eol();
    if (ta_stub_off) {                    /* gs_pvr's off-target answer takes the GS registers from the packet's last
                                           * vertex after the tag (vu_last_regs(tag + 4, n)) */
        seq(0xB2); seq(tag[0]); seq(tag[1]);
        seq_last(tag + 4 + 12 * ((tag[0] & 0x7FFF) - 1));
        return 2;
    }
    ta_stub_calls[0]++; seq(0xB1); seq(tag[0]); seq(tag[1]); seq(k->npos); seq(k->ndraw); seq(k->amin);
    if (k->npos) { uint32_t u; memcpy(&u, &k->qlo, 4); seq(u); memcpy(&u, &k->qhi, 4); seq(u); memcpy(&u, &k->zlo, 4); seq(u); memcpy(&u, &k->zhi, 4); seq(u); }
    fill(k); k->own = 0;
    k->d = pool + 8 * used; k->dend = chunk_end(k->d);
    k->nput = 0; k->fan = ((tag[1] >> 15) & 7) == 5;
    open_ = 1; memcpy(bt, tag, 16);
    return 1;
}
int gs_pvr_vu_next(const uint32_t *tag, dc_vu1_ta_t *k) {
    gs_pvr_vu_fgen++;
    const uint32_t n = tag[0] & 0x7FFF;
    if (!n && open_) { seq(0xA0); return 1; }
    if (!open_ || ta_stub_off || n < 3 || ORTH(k) || (tag[0] & ~0x7FFFu) != (bt[0] & ~0x7FFFu) || tag[1] != bt[1] || tag[2] != bt[2] || tag[3] != bt[3]
        || used + 3 * n + 16 > POOL) { ta_stub_calls[3]++; seq(0xA1); return 0; }
    ta_stub_calls[2]++; seq(0xA2); seq(tag[0]); seq(k->npos); seq(k->ndraw); seq(k->amin);
    if (k->npos) { uint32_t u; memcpy(&u, &k->qlo, 4); seq(u); memcpy(&u, &k->qhi, 4); seq(u); memcpy(&u, &k->zlo, 4); seq(u); memcpy(&u, &k->zhi, 4); seq(u); }
    take(k);
    if (!k->fan && k->pre == 3 && k->last) k->last[0] = 0xF0000000u;
    k->d = pool + 8 * used; if (k->d == chunk_end(k->d) - 8 * CH && 0) {}
    k->dend = chunk_end(k->d);
    return 1;
}
#ifndef TA_STUB_NOFUSE                    /* -DTA_STUB_NOFUSE: a gs_pvr.c without the fused join */
/* fused strip packets (dc_vu1_ta.h): the join next makes, when the packet fits the current chunk; the same call
 * sequence hash as next (ta_stub_nofuse: never, the reference) */
int ta_stub_nofuse;
uint32_t ta_stub_fused;                  /* packets joined by gs_pvr_vu_fuse_done */
static const uint32_t *ftag;
uint32_t *gs_pvr_vu_fuse2(const uint32_t *tag, dc_vu1_ta_t *k, uint32_t need);
uint32_t *gs_pvr_vu_fuse(const uint32_t *tag, dc_vu1_ta_t *k) { return gs_pvr_vu_fuse2(tag, k, tag[0] & 0x7FFF); }
uint32_t *gs_pvr_vu_fuse2(const uint32_t *tag, dc_vu1_ta_t *k, uint32_t need) {
    const uint32_t n = tag[0] & 0x7FFF;
    if (ta_stub_nofuse || !open_ || k->fan || ta_stub_off || n < 3 || (tag[0] & ~0x7FFFu) != (bt[0] & ~0x7FFFu) || tag[1] != bt[1]
        || tag[2] != bt[2] || tag[3] != bt[3] || used + 3 * n + 16 > POOL) return NULL;
    take(k);
    k->d = pool + 8 * used;
    if ((uint32_t)(chunk_end(k->d) - k->d) / 8 < need || k->d == k->dend) return NULL;
    ftag = tag;
    gs_pvr_vu_froom = used + 512 < POOL ? POOL - 256 - used : 0;   /* below the POOL rule above */
    return k->d;
}
int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) {
    if (ORTH(k)) return 0;
    (void)n; ta_stub_fused++;
    ta_stub_calls[2]++; seq(0xA2); seq(ftag[0]); seq(k->npos); seq(k->ndraw); seq(k->amin);
    if (k->npos) { uint32_t u; memcpy(&u, &k->qlo, 4); seq(u); memcpy(&u, &k->qhi, 4); seq(u); memcpy(&u, &k->zlo, 4); seq(u); memcpy(&u, &k->zhi, 4); seq(u); }
    if (k->pre == 3 && k->last) k->last[0] = 0xF0000000u;
    return 1;
}
#endif
/* a batch opened before its first packet's scan (dc_strip.c) */
int gs_pvr_vu_state(const uint32_t *tag) {
    if (!inited) init();
    if (!tag_ok(tag)) return 0;
    ta_stub_eol();
    if (++ta_stub_states == ta_stub_cut) { ta_stub_zf = 1.0f; ta_stub_cutat = used; }
    return ta_stub_off ? -1 : 1;
}
int gs_pvr_vu_open(const uint32_t *tag, dc_vu1_ta_t *k, int st) {
    (void)st;
    gs_pvr_vu_fgen++;
    if (used + 3 * (tag[0] & 0x7FFF) + 16 > POOL) return 0;
    fill(k);
    k->d = pool + 8 * used; k->dend = chunk_end(k->d);
    k->nput = 0; k->fan = 0;
    open_ = 1; memcpy(bt, tag, 16);
    ftag = tag;
    return 1;
}
uint32_t ta_stub_cull;                                         /* the last culling asked for but SMALL */
uint32_t gs_pvr_uv_next;            /* 0: u v as floats */
uint32_t gs_pvr_vu_uv16(float s, float t) { (void)s; (void)t; return 0; }
void gs_pvr_vu_cull(uint32_t mode) { gs_pvr_vu_fgen++; if (mode != 1) ta_stub_cull = mode; }
void gs_pvr_vu_cancel(void) { gs_pvr_vu_fgen++; open_ = 0; }
/* dc_strip_s.h: every run by the calls above and below (gs_pvr_vu_run's own: tests/pvr/run_eq.sh, with the real backend) */
int gs_pvr_vu_run(uint32_t prim, void *s, int need) { (void)prim; (void)s; (void)need; return 0; }
void gs_pvr_vu_run_open(dc_vu1_ta_t *k, void *s) { (void)k; (void)s; }
uint32_t dc_tp_n; void *gs_pvr_tp_new(uint32_t n, uint32_t a, const float *z) { (void)n; (void)a; (void)z; return 0; } void gs_pvr_tp_flush(void) { } void gs_pvr_vu_unseen(uint32_t p) { (void)p; } int gs_pvr_vu_area(void) { return 1; }
void gs_pvr_vu_shut(void) { extern volatile uint32_t dc_vu1_ta_sopen; extern void dc_vu1_ta_close(void); if (dc_vu1_ta_sopen) dc_vu1_ta_close(); }
void gs_pvr_vu_cull_end(void) { extern volatile uint32_t dc_vu1_ta_sopen; extern void dc_vu1_ta_close(void); if (dc_vu1_ta_sopen) dc_vu1_ta_close(); gs_pvr_vu_cull(1); }
int gs_pvr_vu_low(uint32_t n) { return used + n + 16 > POOL; }
uint64_t ta_stub_test[2] = { 0x5000D, 0x5000D }, ta_stub_zbuf[2];   /* the GS registers, a test with a corpus that has them writes them (stripbench.c dc_gif_stream) */
int gs_pvr_vu_depth(void) { return dc_vu1_ta_depth2(ta_stub_test, ta_stub_zbuf); }
int gs_pvr_vu_room(uint32_t n) { (void)n; return 0; }        /* (no spill here: open refuses) */
uint32_t gs_pvr_vu_more(dc_vu1_ta_t *k) { (void)k; return 0; }
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) {
    gs_pvr_vu_fgen++;
    ta_stub_calls[4]++;
    take(k);
    k->d = pool + 8 * used; k->dend = k->d + 8 * CH;
    return k->d;
}
/* two states at once: the first one's entries before the second one's, without a header; TA_STUB_TWO: in a pool of their own until the end (another list) */
#ifdef TA_STUB_TWO
static uint32_t pool2[POOL / 4 * 8] __attribute__((aligned(32)));
#endif
int gs_pvr_vu_mark(dc_vu1_mark_t *m, uint32_t a) { (void)a; m->cnt = used; return 1; }
int gs_pvr_vu_two(dc_vu1_out_t *o, const dc_vu1_mark_t *m, dc_vu1_ta_t *k, uint32_t a, uint32_t n) {
    (void)a;
    if (used != m->cnt || used + 2 * n + 2 * CH > POOL) return 0;
    o->l = 0; o->s = used; o->n = n;
#ifdef TA_STUB_TWO
    o->d = pool2 + 8 * (used % CH); o->i = CH; o->dend = pool2 + 8 * CH;
#else
    o->d = k->d; o->dend = chunk_end(k->d); o->i = (uint32_t)(o->dend - pool) / 8;
    used += n; k->d = pool + 8 * used; k->dend = chunk_end(k->d);
#endif
    return 1;
}
void gs_pvr_vu_two_grow(dc_vu1_out_t *o) { ta_stub_calls[4]++; o->d = o->dend; o->dend += 8 * CH; o->i += CH; }
void gs_pvr_vu_two_end(dc_vu1_out_t *o, dc_vu1_ta_t *k, int far) {
    (void)far;
    uint32_t t = (uint32_t)(k->d - pool) / 8;
#ifdef TA_STUB_TWO
    const uint32_t c = (uint32_t)(o->d - pool2) / 8 - o->s % CH;
    memmove(pool + 8 * (o->s + c), pool + 8 * o->s, 32 * (t - o->s)); memcpy(pool + 8 * o->s, pool2 + 8 * (o->s % CH), 32 * c); t += c;
#else
    const uint32_t c = (uint32_t)(o->d - pool) / 8 - o->s;
    memmove(pool + 8 * (o->s + c), pool + 8 * (o->s + o->n), 32 * (t - o->s - o->n)); t -= o->n - c;
#endif
    used = t; k->d = pool + 8 * t; k->dend = chunk_end(k->d);
}
/* a record (T Q S Z X Y C F) as the GIF words seq_last reads */
static void rec_gif(const uint32_t *r, uint32_t *w) {
    w[0] = r[2]; w[1] = r[0]; w[2] = r[1]; w[3] = 0; w[4] = r[6] & 255; w[5] = (r[6] >> 8) & 255; w[6] = (r[6] >> 16) & 255; w[7] = r[6] >> 24;
    w[8] = r[4]; w[9] = r[5]; w[10] = r[3]; w[11] = r[7];
}
void gs_pvr_vu_end_iv(dc_vu1_ta_t *k, const uint32_t *rec) { uint32_t w[12]; rec_gif(rec, w); gs_pvr_vu_end(k, w, 1); }
void dc_vu1_ta_close(void);
extern volatile uint32_t dc_vu1_ta_sopen;
/* a dropped strip packet: the open batch ended, the tag's PRIM write (EOL on the open strip), the last vertex's registers */
void gs_pvr_vu_skip(const uint32_t *tag, const uint32_t *rec, const uint32_t (*pfx)[8]) {
    (void)pfx;
    if (dc_vu1_ta_sopen) dc_vu1_ta_close();
    gs_pvr_vu_fgen++;
    if (!tag_ok(tag) || ((tag[1] >> 15) & 7) != 4) return;
    ta_stub_eol();
    uint32_t w[12]; rec_gif(rec, w);
    seq(0x5C); seq(tag[0]); seq_last(w);
}
void gs_pvr_vu_end(dc_vu1_ta_t *k, const uint32_t *gif, uint32_t n) {
    gs_pvr_vu_fgen++;
    ta_stub_calls[5]++;
    take(k); committed = used;
    seq(0xE0); seq(k->nput); seq(k->ntri); seq(k->pre);
    if (!k->fan && k->pre == 2)                  /* the unsent prefix gs_pvr.c takes its strip history from (words 1-7) */
        for (int j = 0; j < 2; j++) for (int i = 1; i < 8; i++) seq(k->pfx[j][i]);
    open_last = !k->fan && k->pre == 3 ? k->last : NULL;
    seq_last(gif + 12 * (n - 1));               /* the GS registers from the last vertex */
    open_ = 0;
}
int gs_pvr_vu_off(const uint32_t *tag) {
    gs_pvr_vu_fgen++;
    ta_stub_calls[7]++;
    if (!tag_ok(tag)) { seq(0xF0); return 0; }
    ta_stub_eol();                        /* the tag's PRIM write */
    seq(ta_stub_off ? 0xF1 : 0xF2); seq(tag[0]);
    return ta_stub_off;
}
int gs_pvr_vu_window(const uint32_t *tag, float *r) {
    (void)tag; ta_stub_calls[6]++;
    if (!ta_stub_win_on || ta_stub_off) return 0;
    memcpy(r, ta_stub_win, sizeof ta_stub_win);
    return 1;
}
const uint32_t *ta_stub_pool(uint32_t *nent) { *nent = committed; return pool; }   /* sdview diagnostics */
/* sdview: an empty pool and call sequence (per run) */
void ta_stub_reset(void) { used = committed = 0; open_ = 0; open_last = NULL; seqh = 2166136261u; }
/* FNV of every committed entry word and the call sequence */
uint32_t ta_stub_hash(uint32_t *nent) {
    ta_stub_eol();
    uint32_t h = seqh;
    for (uint32_t i = 0; i < 8 * committed; i++) h = (h ^ pool[i]) * 16777619u;
    if (nent) *nent = committed;
    return h;
}
uint32_t ta_stub_pool_hash(void) {
    uint32_t h = 2166136261u;
    for (uint32_t i = 0; i < 8 * committed; i++) h = (h ^ pool[i]) * 16777619u;
    return h;
}
