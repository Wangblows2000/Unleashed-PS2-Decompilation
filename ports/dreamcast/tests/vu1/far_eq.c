/* dc_strip.c strip_run: the far entries it records (pvr_ta.h ta_far) against the entries it wrote.  TEST ONLY; tests/vu1/far_eq.sh
 * Random cameras and runs of 1-40 batches before, across and behind depth 1 (and the near plane), chunk ends anywhere, the room asked for
 * again in the middle of a run.  Every range: only depths below TA_FAR_Q or up to the bound (ta_farz), begins behind a strip's end, ends with one.  The real strip_run and plain_go (DC_NM1's whole-mesh entry too) in turn,
 * near_batch and vertex loops; the pool is a stub. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#ifndef CASES
#define CASES 10000
#endif
#ifndef STRIP_C
#define STRIP_C "../../src/platform/dc_strip.c"
#endif
#include STRIP_C
dc_sqs_t dc_sqs;                                        /* every other run through the store queues' loops, sh4run's queues without its cache (tests/sh4/sq_strip.sh has both) */
static uint32_t sqk;
kthread_t *thd_current;
#define CH 128
#define NC 64
static uint32_t pool[NC * CH * 8] __attribute__((aligned(32))), pool2[NC * CH * 8], pool3[NC * CH * 8];
uint32_t dc_vu1n_ivb[8 * DC_VU1N_IVMAX] __attribute__((aligned(32)));
ta_hot_t ta_hot; uint32_t ta_farn[3]; int32_t ta_farz[3]; uint16_t ta_farr[3][TA_FAR_MAX][2];
uint8_t ta_whole[TA_NCHUNKS];                    /* pvr_ta.c: chunks ta_opb_est reads whole (ta_look) */
uint8_t ta_pool[32] __attribute__((aligned(32)));                              /* its address only: ta_look */
uint32_t dc_vu1_kgen; volatile uint32_t dc_vu1_ta_sopen; int dc_vu1_ta_on; uint32_t dc_vu1n_fb_gen, dc_vu1n_fb_last[12]; const uint32_t *dc_vu1n_fb_g; uint32_t dc_vu1n_fb_n; dc_vu1_ta_t dc_vu1n_fb_k;
int dc_vu1n_run_open(const uint32_t *t, int s) { (void)t; (void)s; return 0; } 
void dc_vu1n_xgkick(dc_vu1_t *v, uint32_t a) { (void)v; (void)a; } void dc_vu1_ta_close(void) {} void gs_pvr_vu_shut(void) {} void gs_pvr_vu_cancel(void) {} void gs_pvr_vu_cull(uint32_t c) { (void)c; } uint32_t gs_pvr_uv_next; uint32_t gs_pvr_vu_uv16(float s, float t) { (void)s; (void)t; return 0; } float dc_skin_uvmax[2];
int gs_pvr_vu_depth(void) { return 0; }  int gs_pvr_vu_low(uint32_t n) { (void)n; return 0; }
int gs_pvr_vu_mark(dc_vu1_mark_t *m, uint32_t a) { (void)m; (void)a; return 0; } int gs_pvr_vu_two(dc_vu1_out_t *o, const dc_vu1_mark_t *m, dc_vu1_ta_t *k, uint32_t a, uint32_t n) { (void)o; (void)m; (void)k; (void)a; (void)n; return 0; }
void gs_pvr_vu_two_grow(dc_vu1_out_t *o) { (void)o; } void gs_pvr_vu_two_end(dc_vu1_out_t *o, dc_vu1_ta_t *k, int f) { (void)o; (void)k; (void)f; }
void gs_pvr_vu_steps(const dc_vu1_ta_t *k) { (void)k; } int gs_pvr_vu_room(uint32_t n) { (void)n; return 0; } int gs_pvr_vu_state(const uint32_t *t) { (void)t; return 0; } 
uint32_t dc_vu1_noted, dc_vu1_cnew;
static uint32_t sd = 0x1234567, fault;
static uint32_t rnd(void) { sd ^= sd << 13; sd ^= sd >> 17; sd ^= sd << 5; return sd; }
static float rf(float a, float b) { return a + (b - a) * (float)(int32_t)(rnd() & 0xFFFFF) * 0x1p-20f; }
static float win[6];
/* entry i of the list is pool entry i: chunks in a row */
static void commit(const uint32_t *const d) { ta_cnt[0] += (uint32_t)(d - ta_wp[0]) >> 3; ta_wp[0] = pool + 8 * ta_cnt[0]; if (ta_wp[0] != d) fault++; }
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) {
    if (k->d != k->dend) fault++;
    commit(k->d); k->dend = k->d + 8 * CH; if (ta_cnt[0] > (NC - 2) * CH) { printf("FAR_EQ pool full\n"); fault++; } return k->d;
}
uint32_t gs_pvr_vu_more(dc_vu1_ta_t *k) { if (rnd() & 1) return 0; k->dend += 8 * CH; return 1; }     /* (every other time the chunk behind is not free) */
uint32_t dc_vu1n_run_room(const uint32_t *t) { (void)t; dc_vu1_ta_t *const k = &dc_vu1n_fb_k; if (k->d == k->dend) gs_pvr_vu_grow(k); else commit(k->d); return 420 + rnd() % 600; }
static float kl, kh, step;                                        /* the depth range known, the batch's depth step */
int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) { (void)n; if (k->npos) { if (k->qlo < kl) kl = k->qlo; if (k->qhi > kh) kh = k->qhi; k->qlo = kl; k->qhi = kh; } return 1; }
dc_tp_t *gs_pvr_tp_new(uint32_t n, uint32_t a, const float *z) { (void)n; (void)a; (void)z; return NULL; } void gs_pvr_tp_flush(void) {} void gs_pvr_vu_unseen(uint32_t p) { (void)p; } int gs_pvr_vu_area(void) { return 1; } uint32_t dc_tp_n; void gs_pvr_vu_cull_end(void) {}
int gs_pvr_vu_window(const uint32_t *t, float *r) { (void)t; memcpy(r, win, sizeof win); return 1; }
int gs_pvr_vu_run(uint32_t p, dc_strip_s_t *s, int need) { (void)p; (void)need; memcpy(s->nw, win, 16); s->qlo = kl; s->qhi = kh; return 420 + rnd() % 600; }
static uint8_t al[256], c8[256];
static void anew(const uint32_t at0) {                           /* the list with at0 entries, no batch open */
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k; memset(k, 0, sizeof *k);
    ta_farn[0] = 0; ta_farz[0] = 0; ta_cnt[0] = at0; ta_wp[0] = pool + 8 * at0; ta_less[0] = 0;
    k->d = ta_wp[0]; k->dend = pool + 8 * CH; k->less = &ta_less[0]; k->zf = 1; k->kx = k->ky = 1.0f / 16; k->ofx = k->ofy = 0; k->ua = k->va = 1; k->alut = al; k->c8 = c8; k->fogmask = 0xFF000000u; k->vs = 24;
    dc_vu1_ta_sopen = 0; S.nq = 0; S.grid = NULL; S.tgen = ~0u; S.at = NULL; dc_sqs.k ^= sqk;
}
static uint32_t t16;                                              /* the header says 16-bit u v */
void gs_pvr_vu_run_open(dc_vu1_ta_t *k, dc_strip_s_t *s) { dc_vu1_ta_sopen = 1; dc_vu1n_fb_gen++; k->zf = step; s->av = 1; consts(k); s->u16 = t16; if (t16 == 2) s->at = NULL; }
/* o has the words of p (float u v), n entries from at, u v as 16-bit floats.  t16 2 (dc_strip_h): words 5 and 7 are not written, and the run has no alpha table, which p had */
static uint32_t eq16(const uint32_t *o, const uint32_t *p, uint32_t at, uint32_t n) {
    static const uint32_t m2[8] = { ~0u, ~0u, ~0u, ~0u, ~0u, 0, 0xFFFFFF, 0 };
    for (uint32_t i = 8 * at; i < 8 * (at + n); i++) if ((o[i] ^ ((i & 7) == 4 ? ((p[i] + 0x8000u) & 0xFFFF0000u) | (p[i + 1] + 0x8000u) >> 16 : p[i])) & (t16 == 2 ? m2[i & 7] : ~0u)) return 0;
    return 1;
}
/* the triangles of the entries [at, e) of p that are not wholly 2 pixels or more beyond one edge of the drawn area (win), whatever strips they are in: their number, and in h a sum of
 * their vertices' words.  A batch with a vertex beyond the clipper's window that does not fit its chunk goes triangle by triangle, and only that way leaves out those beyond an edge */
static uint32_t seen(const uint32_t *const p, uint32_t at, const uint32_t e, uint32_t *const h) {
    uint32_t n = 0, s = at; *h = 0;
    for (; at < e; at++) {
        if (at - s >= 2) {
            uint32_t o = 15, x = 0;
            for (uint32_t i = at - 2; i <= at; i++) { const f32a *const v = (const f32a *)p + 8 * i; uint32_t y = 0;
                o &= (uint32_t)(v[1] < win[0] - 2) | (uint32_t)(v[1] > win[1] + 2) << 1 | (uint32_t)(v[2] < win[2] - 2) << 2 | (uint32_t)(v[2] > win[3] + 2) << 3;
                for (int j = 1; j < 7; j++) y = (y ^ p[8 * i + j]) * 0x9E3779B1u, y ^= y >> 15;
                x += y; }
            for (int j = 0; j < 3; j++) { const uint32_t *const a = p + 8 * (at - (uint32_t)j), *const b = p + 8 * (at - (uint32_t)((j + 1) % 3)); if (a[1] == b[1] && a[2] == b[2] && a[3] == b[3]) o = 1; }   /* (no area: near_batch's, to keep the winding) */
            if (!o) { n++; x ^= x >> 13; *h += x * 0x85EBCA6Bu; }
        }
        if (p[8 * at] >> 28 & 1) s = at + 1;
    }
    return n;
}
static struct { dc_nm1_t h; dc_nm1_all_t all; dc_nnmesh_pk_t pk[40]; int8_t dir[204]; uint8_t bx[4]; } H; static dc_nnmesh_pk_t *const pk = H.pk; static uint32_t rec[40 * 5 * DC_NM1_VMAX + 32] __attribute__((aligned(32)));
/* a culled mesh with random directions (dc_face.h), by strip_run and by plain_go: the triangles of the mesh without the batches faces() names, all records passed over */
static uint32_t dmesh, daway, dboth, dbad;
static void dirs(dc_vu1_t *const v, const int c, const uint32_t nt, const uint32_t at0, const float l0, const float h0, const uint32_t *const end) {
    static uint32_t rk[40 * 5 * DC_NM1_VMAX + 32]; static dc_nnmesh_pk_t all[40]; const dc_nm1_t h = H.h; const uint32_t sg = sd, top[2] = { 0, 0 }, off = (uint32_t)(H.dir - (int8_t *)&H), e4 = (off + 5 * nt + 3) & ~3u; uint8_t m[40]; uint32_t na = 0, nn = 0;
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k; dc_rows_t *const r = S.r;
    for (uint32_t i = 0; i < 5 * nt; i++) ((int8_t *)&H)[e4 - 5 * nt + i] = i % 5 < 3 ? (int8_t)(rnd() % 255 - 127) : (int8_t)(rnd() % (i % 5 == 3 ? 90 : 20));
    memcpy(all, pk, sizeof all); r->cull = PVR_CULLING_CW; H.h.fmt |= DC_NM1_DIR; H.h.nwords = e4 / 4; FB.cull = ~0u;
    const uint8_t *const f = faces(&H.h, pk, nt);
    if (f) {
        memcpy(m, f, nt); dmesh++;
        for (uint32_t i = 0; i < nt; i++) { na += m[i]; const float *const W = r->R[3], *const g = h.grid; float w = W[3]; for (int j = 0; j < 3; j++) w += W[j] * (g[j] + (float)pk[i].q[j] * g[3]); nn += !m[i] && w - (float)pk[i].r * g[3] < r->lo && w > 0; }
        daway += na; dboth += na && nn;
        for (int j = 0; j < 2; j++) {
            const uint32_t *pp = rec; uint32_t w1, w2;
            kl = l0; kh = h0; anew(at0); v->tpc = 24; r->wok = 0; FB.cull = ~0u;
            const uint32_t c1 = j ? plain_go(&H.h, gs_pvr_vu_run(0x1C, &S, 0), &pp, 0) : strip_run(v, DC_STRIP_CLIP, &H.h, pk, nt, &pp, top, 0, NULL), e1 = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3), n1 = seen(pool, at0, e1, &w1);
            memset(pool + 8 * at0, 0xA5, 32 * (e1 - at0));
            const uint32_t *q = rec, *pr = rk; uint32_t *o = rk, nk = 0;
            for (uint32_t i = 0; i < c1; i++) { const uint32_t w = 5 * (all[i].ns >> 26); if (!m[i]) { pk[nk++] = all[i]; memcpy(o, q, 4 * w); o += w; } q += w; }
            H.h.fmt = h.fmt; H.h.nb = (__typeof__(h.nb))nk; kl = l0; kh = h0; anew(at0); v->tpc = 24; r->wok = 0;
            const uint32_t c2 = nk ? strip_run(v, DC_STRIP_CLIP, &H.h, pk, nk, &pr, top, 0, NULL) : 0, e2 = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3), n2 = seen(pool, at0, e2, &w2);
            memset(pool + 8 * at0, 0xA5, 32 * (e2 - at0));
            if ((!j && c1 != nt) || c2 != nk || pp != q || (c1 == nt && q != end) || n1 != n2 || w1 != w2) if (dbad++ < 6) printf("FAR_EQ case %d: %s with directions: %lu of %lu batches, %lu away, %lu triangles, without them %lu\n", c, j ? "plain_go" : "strip_run",
                (unsigned long)c1, (unsigned long)nt, (unsigned long)na, (unsigned long)n1, (unsigned long)n2);
            memcpy(pk, all, sizeof all); H.h = h; H.h.fmt |= DC_NM1_DIR; H.h.nwords = e4 / 4;
        }
    }
    H.h = h; r->cull = PVR_CULLING_SMALL; r->wok = 0; sd = sg;
}
/* the batches' boxes (dc_nm1_boxes): a plain mesh by plain_go, a lit one and a second layer by strip_run, with them and without: the same triangles seen.  Each batch made flat along one axis first, as most of the game's are */
static uint32_t bany, bwrong, bshort, bnear, bout, bin, bbad, btri;
static void boxes(dc_vu1_t *const v, const int c, const uint32_t nt, const uint32_t at0, const float l0, const float h0, const uint32_t *const lit, const uint32_t FL) {
    const dc_nm1_t h = H.h; const uint32_t sg = sd, top[2] = { 0, 0 }, off = (uint32_t)(H.dir - (int8_t *)&H), e4 = (off + 3 * nt + 3) & ~3u; uint8_t *const b = (uint8_t *)&H + e4 - 3 * nt;
    static uint32_t fp[40 * 5 * DC_NM1_VMAX + 32], fl[40 * 6 * DC_NM1_VMAX + 32]; uint32_t o = 0;
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    for (uint32_t i = 0; i < nt; i++) {                           /* fp, fl: rec, lit */
        const uint32_t n = pk[i].ns >> 26, a = rnd() % 4;
        for (uint32_t q = o; q < o + n; q++) { memcpy(fp + 5 * q, rec + 5 * q, 20); memcpy(fl + 6 * q, lit + 6 * q, 24);
            if (a < 3) { const float c = h.grid[a] + (float)pk[i].q[a] * h.grid[3]; f32a *const x = (f32a *)fp + 5 * q + 1 + a; *x = c + (*x - c) * 0.05f; ((f32a *)fl)[6 * q + 1 + a] = *x; } }
        o += n;
    }
    const uint32_t *r = fp;
    for (uint32_t i = 0; i < nt; i++) for (uint32_t j = 0; j < 3; j++) {
        const uint32_t n = pk[i].ns >> 26; float m = 0;
        for (uint32_t q = 0; q < n; q++) { const float x = __builtin_fabsf((((const f32a *)r)[5 * q + 1 + j] - h.grid[j]) / h.grid[3] - (float)pk[i].q[j]); if (x > m) m = x; }
        const float e = (m + 2) * 255 / (float)pk[i].r + 1; b[3 * i + j] = e > 255 ? 255 : (uint8_t)(int32_t)e;
        if (j == 2) r += 5 * n;
    }
    H.h.nwords = e4 / 4;
    for (int f = 0; f < 3; f++) {
        const uint32_t F = f == 0 ? DC_STRIP_CLIP : f == 1 ? FL : DC_STRIP_CLIP | DC_STRIP_TWO | DC_STRIP_LAYER2; uint32_t cc[2], n[2], w[2];
        for (int j = 0; j < 2; j++) {
            const uint32_t *pp = f == 1 ? fl : fp; sd = sg;
            H.h.fmt = j ? h.fmt | DC_NM1_BOX : h.fmt; kl = l0; kh = h0; anew(at0); v->tpc = f == 0 ? 24 : f == 1 ? 34 : 36; S.r->fam = F; S.r->wok = 0; LK.base = NULL;
            cc[j] = f ? strip_run(v, F, &H.h, pk, nt, &pp, top, 0, NULL) : plain_go(&H.h, gs_pvr_vu_run(0x1C, &S, 0), &pp, 0);
            for (uint32_t m = 1; m && cc[j] < nt; cc[j] += m) m = strip_run(v, F, &H.h, pk + cc[j], nt - cc[j], &pp, top, 0, NULL);     /* (a batch taken whole has more entries than a trimmed one: the run's room ends earlier, the next run has the rest) */
            const uint32_t e = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3); n[j] = seen(pool, at0, e, &w[j]);
            memset(pool + 8 * at0, 0xA5, 32 * (e - at0));
        }
        btri += n[0]; bshort += cc[0] < nt;
        if (cc[0] != cc[1] || n[0] != n[1] || w[0] != w[1]) if (bbad++ < 6) printf("FAR_EQ case %d: boxes, %d: %lu of %lu batches, %lu triangles, without %lu, %lu\n", c, f, (unsigned long)cc[1], (unsigned long)nt, (unsigned long)n[1], (unsigned long)cc[0], (unsigned long)n[0]);
        if (!f && S.wk == 1) for (uint32_t i = 0, q = 0; i < nt; q += pk[i++].ns >> 26) { const uint32_t o = tests(pk + i); if ((o & 4) && !(o >> 3)) { const uint32_t l = boxed(pk + i, H.h.grid, 1); bnear++; bout += l == 1; bin += l == 2; } }
        if (!f && S.wk == 1) {                                    /* 2: each corner of the box in front, inside the clipper's window and the depth range; on boxes of any size, most batches are too small to reach that window */
            const dc_nnmesh_pk_t t0 = pk[0]; const uint8_t b0[3] = { b[0], b[1], b[2] };
            for (int i = 0; i < 16; i++) {
                for (int j = 0; j < 3; j++) { pk[0].q[j] = (uint16_t)(32768 + (int)rf(-20000, 20000)); b[j] = (uint8_t)(1 + rnd() % 255); }
                pk[0].r = (uint16_t)(int)rf(1000, 60000); b[rnd() % 3] = (uint8_t)(1 + rnd() % 12); b[rnd() % 3] = (uint8_t)(1 + rnd() % 60);
                if (boxed(pk, H.h.grid, 1) != 2) continue;
                uint32_t x = 0; bany++;
                for (int m = 0; m < 8; m++) { float g[4]; for (int j = 0; j < 4; j++) { const float *const R = S.r->R[j]; g[j] = R[3]; for (int l = 0; l < 3; l++) g[j] += R[l] * (h.grid[l] + ((float)pk[0].q[l] + (m >> l & 1 ? 1.0f : -1.0f) * (float)pk[0].r * (float)b[l] / 255.0f) * h.grid[3]); }
                    x |= !(g[3] > S.r->lo) | !(__builtin_fabsf(g[0] - GSC * g[3]) < GSW * g[3]) | !(__builtin_fabsf(g[1] - GSC * g[3]) < GSW * g[3]) | !(g[3] * S.qlo < 1) | !(g[3] * S.qhi > 1); }
                if (x) bwrong++;
            }
            pk[0] = t0; b[0] = b0[0]; b[1] = b0[1]; b[2] = b0[2];
        }
    }
    H.h = h; S.r->fam = DC_STRIP_CLIP; S.r->wok = 0; sd = sg;
}
static void window(uint32_t a, uint32_t b) { register uint32_t r4 __asm__("r4") = a, r5 __asm__("r5") = b; __asm__ volatile("trapa #4" : : "r"(r4), "r"(r5)); }
int main(int argc, char **argv) {
    { const uint32_t mb = (uint32_t)(uintptr_t)pool & ~0xFFFFFu; sqk = 0xE0200000u - mb; window(0xE0200000u, mb & 0x1FFFFFFFu); window(0xE0300000u, (mb & 0x1FFFFFFFu) + 0x100000u); }
    (void)argc; (void)argv;
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~3u) | 1u | 1u << 18);
    uint32_t bad = 0, ents = 0, marked = 0, far = 0, runs_ = 0, taken = 0, most = 0, mixed = 0, near_ = 0, plain = 0, inside = 0, other = 0, in_ = 0, deep = 0, out_ = 0, outd = 0, two = 0, teye = 0, tdeep = 0, tgrew = 0, tbad = 0, lits = 0, lbad = 0, lout = 0, gdif = 0, gtri = 0, gbad = 0;
    for (int i = 0; i < 256; i++) al[i] = c8[i] = (uint8_t)i;
    /* put_strips alone: runs of 8 to 400 entries, a rest of any length behind the pieces */
    for (uint32_t n = 8; n <= 400; n++) {
        static uint32_t rec[5 * 402]; uint32_t ends[140], *e = ends, i = 0;
        for (uint32_t j = 0; j < 5 * 402; j++) { union { float f; uint32_t u; } v = { rf(1, 50) }; rec[j] = j % 5 == 0 || j % 5 == 4 ? rnd() : v.u; }
        while (i < n) { uint32_t b = n % 5 ? 3 + rnd() % 24 : i ? 1 + rnd() % 8 : 26; if (n > 128 && n < 136) b = i == 78 ? 24 : 26;      /* the first piece 128, the rest 1 to 7 */
            if (b > n - i) b = n - i; *e++ = ((rnd() & ((1u << b) - 1)) | 1u << b) >> 1; i += b; }
        *e = 0; dc_vu1_ta_sopen = 0; S.k = (dc_strip_k_t){ 100, -9, 1, 0, 1, 0, ~0u, 0, n & 1 ? 0xFF000000u : 0, 0x80000000u }; S.at = NULL; S.u16 = 0; S.fn = n & 1 ? dc_strip_f : dc_strip_n;
        static const float m[16] __attribute__((aligned(8))) = { 1, 0, 0, 0.01f, 0, 1, 0, 0.01f, 0, 0, 1, 0.01f, 0, 0, 0, 3 };
        dc_strip_xm(m); dc_sqs.k = 0; memset(pool2, 0, 32 * 402); put_strips(rec, pool2, ends, n);
        dc_sqs.k = sqk; memset(pool, 0, 32 * 402); put_strips(rec, pool, ends, n); dc_sqs.k = 0;
        if (memcmp(pool, pool2, 32 * 402)) { printf("FAR_EQ put_strips: %lu entries: other ones\n", (unsigned long)n); fault++; }
    }
    for (int c = 0; c < CASES; c++) {
        static dc_vu1_t v; dc_nm1_t h; memset(&h, 0, sizeof h);
        v.tpc = 24; dc_vu1_ta_on = 1; dc_vu1_ta_sopen = 0; S.nq = 0; step = rnd() & 1 ? 1.0f : 1.0f + (float)(rnd() % 9) / 32768;
        S.r->gen = dc_vu1_kgen; S.r->fam = DC_STRIP_CLIP; S.r->gz = S.r->gw = 0; S.r->cull = PVR_CULLING_SMALL; S.r->orth = 0; S.grid = NULL; S.tgen = ~0u; S.at = NULL;
        S.r->lo = rf(0.3f, 0.9f); S.r->hi = 1e5f; S.r->fa = 100; S.r->fb = 10; S.r->uv[0] = S.r->uv[2] = 1.0f / 4096; S.r->uv[1] = S.r->uv[3] = S.r->xu = S.r->xv = 0;
        float R[3][3]; for (int i = 0; i < 3; i++) { float l = 0; for (int j = 0; j < 3; j++) { R[i][j] = rf(-1, 1); l += R[i][j] * R[i][j]; } l = 1 / __builtin_sqrtf(l + 1e-6f); for (int j = 0; j < 3; j++) R[i][j] *= l; }
        const uint32_t eye = c % 4 == 1, tiny = !eye && (rnd() & 3) == 0;   /* eye: the eye in a mesh of small batches, every depth from the near plane on known */
                            /* a small mesh close in front, in the depth range known: whole, or across an edge */
        const float fx = rf(200, 700), fy = rf(200, 700), T[3] = { rf(-2, 2), rf(-2, 2), tiny ? rf(0.8f, 2) : eye ? rf(-1, 2) : rf(0.5f, 6) };
        for (int j = 0; j < 4; j++) { const float a = j < 3 ? R[0][j] : T[0], b = j < 3 ? R[1][j] : T[1], w = j < 3 ? R[2][j] : T[2];
            S.r->R[0][j] = a * fx + 2048 * w; S.r->R[1][j] = b * fy + 2048 * w; S.r->R[2][j] = w * 1000.0f; S.r->R[3][j] = w; }
        win[0] = 1728; win[1] = 2368; win[2] = 1824; win[3] = 2272; win[4] = rf(0.01f, 0.5f); win[5] = tiny ? 1.5f : rf(0.3f, 1.5f); if (eye) { win[4] = 0.01f; win[5] = 1.01f / S.r->lo; } kl = win[4]; kh = win[5];
        dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
        const uint32_t at0 = rnd() % CH;
        anew(at0);
        h.grid[0] = h.grid[1] = h.grid[2] = -8; h.grid[3] = 16.0f / 65535;
        const float sp = tiny ? 400 : eye ? 12000 : rnd() & 1 ? 16000 : 1500;                    /* a compact mesh: often whole (kin) */
        const uint32_t nt = 1 + rnd() % 40; uint32_t *p = rec;
        for (uint32_t i = 0; i < nt; i++) {
            const uint32_t n = 3 + rnd() % (DC_NM1_VMAX - 2), r = (uint32_t)(int32_t)rf(200, tiny ? 500 : eye ? 2500 : 6000); uint32_t s = rnd() & rnd() & rnd() & ((1u << n) - 1) & ~7u;
            for (uint32_t b = 3; b < n; b++) if (s >> b & 1) s &= ~(6u << b);
            s &= (1u << (n - 2)) - 1;
            h.nv += n; pk[i].ns = n << 26 | s; pk[i].r = pk[i].rs = (uint16_t)r; pk[i].z = 255; for (int j = 0; j < 3; j++) pk[i].q[j] = (uint16_t)(32768 + (int)rf(-sp, sp));
            for (uint32_t m = 0; m < n; m++, p += 5) { p[0] = rnd(); p[4] = rnd() | 0xFF000000u; float a[3], l = 0; for (int j = 0; j < 3; j++) { a[j] = rf(-1, 1); l += a[j] * a[j]; } l = l > 1 ? 1 / __builtin_sqrtf(l) : 1;
                for (int j = 0; j < 3; j++) ((f32a *)p)[1 + j] = h.grid[j] + ((float)pk[i].q[j] + a[j] * l * (float)(int32_t)r * 0.999f) * h.grid[3]; }
        }
        const uint32_t *pp = rec; const uint32_t top[2] = { 0, 0 };
        uint32_t got;
        h.nb = nt; H.h = h; H.all.am = 255; H.all.q[0] = H.all.q[1] = H.all.q[2] = 32768; H.all.r2 = H.all.rmax = 65535; H.all.rsmin = 0;      /* a sphere of which nothing is known: batch by batch */
        if (c & 1) {
            float m = 0; uint32_t rm = 0, sg = 0;
            for (uint32_t i = 0; i < nt; i++) { float l = 0; for (int j = 0; j < 3; j++) { const float x = (float)(int32_t)pk[i].q[j] - 32768; l += x * x; } l = __builtin_sqrtf(l) + (float)(int32_t)pk[i].r; if (l > m) m = l; if (pk[i].r > rm) rm = pk[i].r; }
            const float l0 = kl, h0 = kh; uint32_t c2 = strip_run(&v, DC_STRIP_CLIP, &H.h, pk, nt, &pp, top, 0, NULL);      /* the same mesh by strip_run first: the same entries, as far as plain_go goes */
            uint32_t e2 = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3); const uint32_t *const p2 = pp, l2 = ta_less[0];
            memcpy(pool2, pool, 32 * e2); memset(pool + 8 * at0, 0xA5, 32 * (e2 - at0)); kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec;
            H.all.r2 = (uint16_t)(int32_t)(m * 0.501f + 2); H.all.rsmin = 200; H.all.rmax = (uint16_t)rm;
            {   /* again with the whole mesh's sphere: the same entries, records read, bytes.  Wholly outside: none (batch by batch the rounding may draw one just beyond an edge) */
                S.r->wok = 0; const uint32_t o = (gs_pvr_vu_run(0x1C, &S, 0), whole(&H.h, 0)); S.r->wok = 0;
                const uint32_t c4 = strip_run(&v, DC_STRIP_CLIP, &H.h, pk, nt, &pp, top, 0, NULL), e4 = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3); uint32_t w = 8 * at0; while (w < 8 * e4 && pool[w] == pool2[w]) w++;
                in_ += (o & W_IN) != 0; out_ += o & W_OUT; outd += (o & W_OUT) && e2 != at0;
                if (o & W_OUT ? c4 != nt || e4 != at0 : c4 != c2 || e4 != e2 || w < 8 * e4 || pp != p2 || ta_less[0] != l2) { if (other++ < 6) printf("FAR_EQ case %d: whole %lu, %lu batches, %lu entries, else %lu, %lu; first other word %lu\n", c, (unsigned long)o, (unsigned long)c4, (unsigned long)(e4 - at0), (unsigned long)c2, (unsigned long)(e2 - at0), (unsigned long)w); }
                memset(pool + 8 * at0, 0xA5, 32 * (e4 - at0)); kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec;
            }
            {   /* a second layer behind the first, in half of the cases in another scene, whose depth range is narrower: entries and range as without the sphere */
                const uint32_t F2 = DC_STRIP_CLIP | DC_STRIP_TWO | DC_STRIP_LAYER2; const dc_nm1_all_t A = H.all; float l1 = l0, h1 = h0, lr = 0, hr = 0; uint32_t cr = 0, er = 0, o = 0;
                if (rnd() & 1) { l1 *= rf(1, 3); h1 *= rf(0.4f, 1); if (l1 > h1) l1 = h1; }
                for (int i = 0; i < 2; i++) {
                    if (i) H.all = A; else { H.all.r2 = H.all.rmax = 65535; H.all.rsmin = 0; }
                    kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec; S.r->fam = DC_STRIP_CLIP; S.r->wok = 0; strip_run(&v, DC_STRIP_CLIP, &H.h, pk, nt, &pp, top, 0, NULL);
                    if (i) { S.nw[0] = win[0]; const float a = S.qlo, b = S.qhi; S.qlo = l0; S.qhi = h0; o = whole(&H.h, 0); S.qlo = a; S.qhi = b; }
                    kl = l1; kh = h1; anew(at0); v.tpc = 36; pp = rec; S.r->fam = F2;
                    const uint32_t cc = strip_run(&v, F2, &H.h, pk, nt, &pp, top, 0, NULL), ee = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3);
                    if (!i) { cr = cc; er = ee; lr = kl; hr = kh; memcpy(pool3, pool, 32 * ee); }
                    else { uint32_t w = 8 * at0; while (w < 8 * ee && pool[w] == pool3[w]) w++; two++; tdeep += (o & W_DEEP) != 0; tgrew += (o & W_DEEP) && (lr < l1 || hr > h1);
                        if (o & W_OUT ? cc != nt || ee != at0 : cc != cr || ee != er || w < 8 * ee || kl != lr || kh != hr) if (tbad++ < 6) printf("FAR_EQ case %d: second layer, whole %lu: %lu batches, %lu entries, else %lu, %lu\n", c, (unsigned long)o, (unsigned long)cc, (unsigned long)(ee - at0), (unsigned long)cr, (unsigned long)(er - at0)); }
                    memset(pool + 8 * at0, 0xA5, 32 * (ee - at0));
                }
                {   /* batch by batch, a call each: none is looked at (near_look asks for an open run), so near_batch has all those near the eye: the same triangles, word for word */
                    H.all.r2 = H.all.rmax = 65535; H.all.rsmin = 0; kl = l1; kh = h1; anew(at0); v.tpc = 36; pp = rec; S.r->fam = F2; S.r->wok = 0;
                    uint32_t cc = 0, w1, w2; while (cc < nt && strip_run(&v, F2, &H.h, pk + cc, 1, &pp, top, cc, NULL)) cc++;
                    const uint32_t ee = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3), n1 = seen(pool, at0, ee, &w1), n2 = seen(pool3, at0, er, &w2);
                    if (eye && cc == cr) teye += n1;
                    if (cc == cr && (n1 != n2 || w1 != w2)) if (tbad++ < 6) printf("FAR_EQ case %d: second layer batch by batch: %lu triangles, in one call %lu\n", c, (unsigned long)n1, (unsigned long)n2);
                    memset(pool + 8 * at0, 0xA5, 32 * (ee - at0)); H.all = A;
                }
                S.r->fam = DC_STRIP_CLIP; kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec;
            }
            {   /* a lit mesh, half of them with an environment map: batch by batch, a call each, then in one call (batches that need no look go together): the same entries */
                static uint32_t rl[40 * 6 * DC_NM1_VMAX + 32]; const uint32_t FL = DC_STRIP_CLIP | DC_STRIP_LIT | (rnd() & 1 ? DC_STRIP_ENV : 0), nv6 = (uint32_t)(p - rec) / 5; uint32_t e5 = 0, l5 = 0, c5 = 0, c6 = 0, e6 = 0;
                for (uint32_t i = 0; i < nv6; i++) { memcpy(rl + 6 * i, rec + 5 * i, 16); rl[6 * i + 4] = rnd(); rl[6 * i + 5] = rnd(); }
                for (int i = 0; i < 16; i++) { SL.N[i] = i % 4 < 3 && i < 12 ? rf(-1, 1) / 32768 : 0; SL.C[i] = rf(0, 60) * 0x1p23f; } for (int i = 0; i < 4; i++) { SL.V[i] = rf(-1, 1) / 32768; S.E[0][i] = SL.N[4 * i]; S.E[1][i] = SL.V[i]; }
                SL.a = 255; SLr = S.r; const dc_nm1_all_t A = H.all;
                for (int i = 0; i < 3; i++) {
                    t16 = i == 2; kl = l0; kh = h0; anew(at0); v.tpc = 34; pp = rl; S.r->fam = FL; S.r->wok = 0; LK.base = NULL; if (!i) { H.all.r2 = H.all.rmax = 65535; H.all.rsmin = 0; } else H.all = A;
                    uint32_t cc = 0;
                    if (i) cc = strip_run(&v, FL, &H.h, pk, nt, &pp, top, 0, NULL); else while (cc < nt && strip_run(&v, FL, &H.h, pk + cc, 1, &pp, top, cc, NULL)) cc++;
                    const uint32_t ee = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3);
                    if (i == 2) { if (cc != c6 || ee != e6 || !eq16(pool, pool3, at0, ee - at0)) if (lbad++ < 6) printf("FAR_EQ case %d: lit %lu, 16-bit u v: %lu entries, else %lu\n", c, (unsigned long)FL, (unsigned long)(ee - at0), (unsigned long)(e6 - at0)); }
                    else if (!i) { c5 = cc; e5 = ee; l5 = ta_less[0]; memcpy(pool3, pool, 32 * ee); lits += ee - at0; }
                    else { uint32_t w = 8 * at0, w1, w2; while (w < 8 * ee && pool[w] == pool3[w]) w++; if (ee != at0 || e5 == at0 || cc != nt) if (cc != c5 || ta_less[0] != l5 || ((ee != e5 || w < 8 * ee) && (lout++, seen(pool, at0, ee, &w1) != seen(pool3, at0, e5, &w2) || w1 != w2))) if (lbad++ < 6)
                        printf("FAR_EQ case %d: lit %lu, %lu batches, %lu entries, else %lu, %lu; first other word %lu, less %lu %lu\n", c, (unsigned long)FL, (unsigned long)cc, (unsigned long)(ee - at0), (unsigned long)c5, (unsigned long)(e5 - at0), (unsigned long)(w - 8 * at0), (unsigned long)ta_less[0], (unsigned long)l5);
                        c6 = cc; e6 = ee; memcpy(pool3, pool, 32 * ee); }
                    memset(pool + 8 * at0, 0xA5, 32 * (ee - at0));
                }
                t16 = 0; H.all = A; boxes(&v, c, nt, at0, l0, h0, rl, FL);
                S.r->fam = DC_STRIP_CLIP;
                for (int j = 0; j < 4; j++) { const int i = j >> 1;                                            /* a plain mesh with them, by strip_run and by plain_go: pool2's words */
                    if (j == 2) {   /* plain_go against strip_run of as many batches: the same triangles but for those beyond an edge (scan leaves out batches near the eye that show nothing, and draws whole ones that near_batch trims).  pool2 from here on: plain_go's */
                        t16 = 0; kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec; S.r->wok = 0; H.all = A; sg = sd;
                        const uint32_t cg = plain_go(&H.h, gs_pvr_vu_run(0x1C, &S, 0), &pp, 0), eg = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3), *const pg = pp; uint32_t w = 8 * at0, w1, w2, n1, n2;
                        while (w < 8 * eg && pool[w] == pool2[w]) w++;
                        if (cg > c2 || w < 8 * eg || (cg == c2 && eg != e2)) {
                            memcpy(pool3, pool, 32 * eg); memset(pool + 8 * at0, 0xA5, 32 * (eg - at0)); kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec; S.r->wok = 0;
                            const uint32_t cs = cg ? strip_run(&v, DC_STRIP_CLIP, &H.h, pk, cg, &pp, top, 0, NULL) : 0, es = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3);
                            n1 = seen(pool3, at0, eg, &w1); n2 = seen(pool, at0, es, &w2); gdif++; gtri += n1;
                            if (cs != cg || pp != pg || n1 != n2 || w1 != w2) if (gbad++ < 6) printf("FAR_EQ case %d: plain_go %lu batches, %lu entries, %lu triangles seen, strip_run %lu, %lu, %lu\n", c, (unsigned long)cg, (unsigned long)(eg - at0), (unsigned long)n1, (unsigned long)cs, (unsigned long)(es - at0), (unsigned long)n2);
                            memset(pool + 8 * at0, 0xA5, 32 * (es - at0)); memcpy(pool2, pool3, 32 * eg);
                        } else memset(pool + 8 * at0, 0xA5, 32 * (eg - at0));
                        c2 = cg; e2 = eg;
                    }
                    t16 = 1 + (j & 1); if (i) sd = sg;                         /* (plain_go again: the same rooms, so the same entries) */
                    kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec; S.r->wok = 0;
                    if (!i) { H.all.r2 = H.all.rmax = 65535; H.all.rsmin = 0; } else H.all = A;
                    const uint32_t cc = i ? plain_go(&H.h, gs_pvr_vu_run(0x1C, &S, 0), &pp, 0) : strip_run(&v, DC_STRIP_CLIP, &H.h, pk, nt, &pp, top, 0, NULL), ee = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3);
                    if (cc > c2 || (cc == c2 && ee != e2) || !eq16(pool, pool2, at0, ee - at0)) if (lbad++ < 6) printf("FAR_EQ case %d: %s, 16-bit u v (%lu): %lu batches, %lu entries, else %lu, %lu\n", c, i ? "plain_go" : "strip_run", (unsigned long)t16, (unsigned long)cc, (unsigned long)(ee - at0), (unsigned long)c2, (unsigned long)(e2 - at0));
                    memset(pool + 8 * at0, 0xA5, 32 * (ee - at0));
                }
                t16 = 0; kl = l0; kh = h0; dirs(&v, c, nt, at0, l0, h0, p); kl = l0; kh = h0; anew(at0); v.tpc = 24; pp = rec;
            }
            S.r->wok = 0; sd = sg; const int fr = gs_pvr_vu_run(0x1C, &S, 0); keep(&H.h, 0, whole(&H.h, 0)); inside += (kin & W_IN) != 0; deep += (kin & (W_DEEP | W_IN)) == W_DEEP; got = plain_go(&H.h, fr, &pp, kin); plain += got;
            const uint32_t e3 = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3); uint32_t w = 8 * at0; while (w < 8 * e3 && pool[w] == pool2[w]) w++;
            if (w < 8 * e3 || got > c2 || (got == c2 && e3 != e2)) { if (other++ < 6) printf("FAR_EQ case %d: plain_go %lu batches, %lu entries, strip_run %lu, %lu; first other word %lu\n", c, (unsigned long)got, (unsigned long)(e3 - at0), (unsigned long)c2, (unsigned long)(e2 - at0), (unsigned long)w); } } else got = strip_run(&v, DC_STRIP_CLIP, &H.h, pk, nt, &pp, top, 0, NULL);
        taken += got; runs_++;
        const uint32_t e1 = ta_cnt[0] + ((uint32_t)(k->d - ta_wp[0]) >> 3); uint32_t f0 = 0, m0 = 0, st0 = at0; float lim = TA_FAR_Q; { const int32_t z = ta_farz[0] + 4; float f; memcpy(&f, &z, 4); if (ta_farz[0] && f > lim) lim = f; } near_ += ta_farz[0] != 0; if (lim > 1.0005f / S.r->lo) bad++;
        for (uint32_t i = at0; i < e1; i++) if (pool[8 * i] >> 28 & 1) { uint32_t f = 1; for (uint32_t j = st0; j <= i; j++) f &= ((f32a *)pool)[8 * j + 3] < TA_FAR_Q; if (f) f0 += i + 1 - st0; st0 = i + 1; }
        for (uint32_t r = 0; r < ta_farn[0]; r++) {
            const uint32_t s = ta_farr[0][r][0], e = ta_farr[0][r][1]; uint32_t x = 0;
            if (s < at0 || e > e1 || s >= e || (r && s < ta_farr[0][r - 1][1])) x = 1;
            else { if (s > at0 && !(pool[8 * (s - 1)] >> 28 & 1)) x = 2; if (!(pool[8 * (e - 1)] >> 28 & 1)) x = 3; for (uint32_t i = s; i < e; i++) if (!(((f32a *)pool)[8 * i + 3] <= lim)) x = 4; }
            if (x && bad++ < 6) printf("FAR_EQ case %d range %lu [%lu, %lu) of [%lu, %lu): fault %lu\n", c, (unsigned long)r, (unsigned long)s, (unsigned long)e, (unsigned long)at0, (unsigned long)e1, (unsigned long)x);
            m0 += e - s;
        }
        if (ta_farn[0] > most) most = ta_farn[0];
        ents += e1 - at0; far += f0; marked += m0; mixed += f0 && f0 < e1 - at0;
    }
    printf("FAR_EQ %lu runs (%lu mixed), %lu batches taken, %lu entries, %lu in strips below %d/10000, %lu marked; most ranges a run %lu; pool faults %lu; bad %lu\n", (unsigned long)runs_, (unsigned long)mixed, (unsigned long)taken,
           (unsigned long)ents, (unsigned long)far, (int)(TA_FAR_Q * 10000), (unsigned long)marked, (unsigned long)most, (unsigned long)fault, (unsigned long)bad);
    printf("FAR_EQ %lu runs with a bound, %lu batches by plain_go, %lu meshes whole; other entries than strip_run %lu\n", (unsigned long)near_, (unsigned long)plain, (unsigned long)inside, (unsigned long)other);
    printf("FAR_EQ strip_run: %lu meshes whole, %lu only across an edge, %lu wholly outside (%lu of them drew something batch by batch)\n", (unsigned long)in_, (unsigned long)deep, (unsigned long)out_, (unsigned long)outd);
    printf("FAR_EQ second layer: %lu meshes, %lu whole or only across an edge, %lu of them with a depth beyond the range of its scene; %lu triangles with the eye inside, batch by batch; other entries, triangles or range than else %lu\n", (unsigned long)two, (unsigned long)tdeep, (unsigned long)tgrew, (unsigned long)teye, (unsigned long)tbad);
    printf("FAR_EQ lit: %lu entries batch by batch; %lu meshes without some triangles beyond an edge; meshes with other ones in one call %lu\n", (unsigned long)lits, (unsigned long)lout, (unsigned long)lbad);
    printf("FAR_EQ plain_go: %lu meshes with other entries than strip_run, %lu triangles seen in them; meshes with other triangles %lu\n", (unsigned long)gdif, (unsigned long)gtri, (unsigned long)gbad);
    printf("FAR_EQ directions: %lu meshes, %lu batches turned away, %lu meshes with some and with batches at the near plane; runs with other triangles %lu\n", (unsigned long)dmesh, (unsigned long)daway, (unsigned long)dboth, (unsigned long)dbad);
    printf("FAR_EQ boxes: %lu of %lu batches at the near plane left out, %lu taken unseen, %lu triangles, %lu meshes not to their end; %lu any boxes taken, wrongly %lu; meshes with other ones %lu\n", (unsigned long)bout, (unsigned long)bnear, (unsigned long)bin, (unsigned long)btri, (unsigned long)bshort, (unsigned long)bany, (unsigned long)bwrong, (unsigned long)bbad);
    printf("FAR_EQ DONE\n");
    for (;;) thd_sleep(100);
}
