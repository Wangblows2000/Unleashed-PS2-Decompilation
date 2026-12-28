#!/bin/bash
# tests/vu1/one_parts.sh [dc_strip.c]: two_parts.sh for skin_run (one layer): a mesh's parts in one run against the same parts asked one by one, under nm_skin's own loop (cut out of dc_vu1.c;
# gs_pvr and the vertex loops are stand-ins that log): the entries, the strips' ends, less, the counts, the last vertex's registers and the resume address must be the same; parts beyond the
# edge, colours in the packet, no room in the midst of a part (nm_skin must ask for the rest, no batch may go to the program), a batch refused in the middle.
# Controls (must FAIL): BREAK=uset, BREAK=room, BREAK=rec, BREAK=over, BREAK=ask, BREAK=az.
set -e
cd "$(dirname "$0")/../.."; S=${1:-src/platform/dc_strip.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
#define DC_NM1_VMAX 26u
C
sed -n '/^typedef struct dc_nm1_part /,/^static inline uint32_t dc_nm1_sk_col/p' src/platform/dc_nnmesh.h
cat <<'C'
#define AI static inline
#define NI static __attribute__((noinline))
#define ST(x) ((void)0)
#define DC_STAT(x) ((void)0)
#define EOL 0xF0000000u
#define UW 6u
#define DC_STRIP_ENV 0x10u
#define DC_STRIP_LAYER2 0x40u
#define DC_STRIP_TWO 0x20u
#define DC_STRIP_SKNC 0x100u
#define DC_STRIP_SKENV 0x200u
enum { DC_STRIP_SKIN2 = 1, DC_STRIP_SKIN1, DC_STRIP_SKINC2, DC_STRIP_SKINC1 };
#define PVR_CULLING_SMALL 1u
#define ROOM_CHK(f) ((void)0)
#define STALE(v, f) 0
#define ptab(o, n) ((void)0)
#define TA_CHUNK 128u
#define TA_FAR_Q 0.9985f
#define SKIN_CONT(f) 40u
#define PUT_OVER(d, o, w, m, grow) do { uint32_t w_ = (w) >> 3, m_ = (m); const uint32_t *o_ = (o); while (m_--) { if (!w_) { grow; w_ = 128; } memcpy(d, o_, 32); d += 8; o_ += 8; w_--; } } while (0)
typedef float f32a; typedef uint32_t u32a;
typedef struct { uint32_t tpc; union { float f[4]; uint32_t u[4]; } mem[1024]; } dc_vu1_t;
typedef struct { float qlo, qhi, zlo, zhi, kx, ky, ofx, ofy, zf, ua, ub, va, vb; uint32_t fogmask, mode, rgbor, npos, ndraw, amin, pre, nput, ntri, vs, *d, *dend, *less, *last; uint8_t alut[256]; } dc_vu1_ta_t;
typedef struct { int x; } dc_vu1_mark_t; typedef struct { uint32_t *d, *dend; uint32_t n; } dc_vu1_out_t;
typedef struct { float fa, fb, qm, qc, r2, w1; uint32_t fogmask, x80; } dc_skin_k_t; typedef struct { float ua, ub, va, vb, fa, fb; uint32_t fogmask, x80, cm, co; } dc_strip_k_t;
static struct { float uv[4], xu, xv, lo, hi; uint32_t cull; } RW = { {1,0,1,0}, 0, 0, 1.0f, 1000.0f, 1 };
static struct { __typeof__(RW) *r; float M[16], zs, zf, zi, nq; dc_strip_k_t k; uint32_t tgen; void *at; } S = { .r = &RW, .zf = 1, .zi = 1 };
static struct { float C[16], L[16]; uint32_t a; } SL; static struct { float b[4]; } SE;
static float mb[4], lb[4], nl[4], ur2[2]; static int again; static uint32_t kept, uset, uv_on, gs_pvr_uv_next, dc_vu1n_fb_n, dc_vu1_ta_sopen; uint32_t dc_skin_mesh, dc_skin_more;
static const dc_nm1_part_t *part; static dc_vu1_ta_t dc_vu1n_fb_k; static uint32_t dc_vu1n_fb_last[12], *dc_vu1n_fb_g, aside[8 * 64], U_[8 + 6 * 140], U2[6 * 140];
#define U (U_ + 8)
typedef struct { float M[16]; dc_strip_k_t k; float qm, qc; uint32_t two, co; } ukey_t;
/* the two layers' streams: chunks of 128 out of a pool, copied to L when a run ends */
enum { MAXE = 8192 };
static uint32_t L[2][8 * MAXE], nL[2], buf[2][8 * 128 * 40], cb[2], less_[2], qn, qlog[1 << 14], freec, refuse, qcount, s1v, s2v, opens, off_mask, uof, bad, tight;
static uint32_t *newc(int l) { return buf[l] + 8 * 128 * cb[l]++; }
static uint32_t fu(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static uint32_t zf(float f) { return fu(f); }
static void layer(dc_vu1_t *v, int l) { (void)v; (void)l; }
static int gs_pvr_vu_state(const uint32_t *t) { (void)t; return 1; }
static uint32_t dc_vu1_ta_on = 1, dc_vu1n_fb_gen, lbok, lbf; static float mbM[16];
static uint32_t shorts, pool; static int gs_pvr_vu_room(uint32_t n) { if (n + 16 <= pool * 128) return 0; shorts++; pool = 3 + shorts * 7 % 9 * tight; return 1; }   /* (a list goes: chunks are free again) */
static int gs_pvr_vu_low(uint32_t n) { return n > pool * 128; }
static void gs_pvr_vu_cull(uint32_t c) { (void)c; }
static uint32_t uv_set_own(void) { return 0; } static uint32_t uv_set_two(dc_vu1_t *v, const float *m, uint32_t e) { (void)v; (void)m; (void)e; return 0; }
static uint32_t inrun;
static void flush(void) { const dc_vu1_ta_t *k = &dc_vu1n_fb_k; if (inrun) { for (uint32_t c = 0; c < cb[1]; c++) { uint32_t *b = buf[1] + 8 * 128 * c, w = c ? 128 : 100; const uint32_t *e = c + 1 == cb[1] ? k->d : b + 8 * w; memcpy(L[1] + 8 * nL[1], b, (size_t)(e - b) * 4); nL[1] += (uint32_t)(e - b) / 8; } } inrun = 0; cb[1] = 0; }
static void gs_pvr_vu_shut(void) { flush(); dc_vu1_ta_sopen = 0; }
static int dc_vu1n_run_open(const uint32_t *r, int s) { (void)r; (void)s; dc_vu1_ta_t *k = &dc_vu1n_fb_k; flush(); opens++; inrun = 1; if (pool) pool--; k->d = newc(1); k->dend = k->d + 8 * 100; k->less = &less_[1]; k->vs = 32; k->kx = k->ky = k->ua = k->va = 1; k->pre = 0; return 1; }
static uint32_t dc_vu1n_run_room(const uint32_t *t) { (void)t; const uint32_t f = pool < 5 ? pool : 5; return 128 * f; }
static uint32_t uv_set_env(const void *a, float b) { (void)a; (void)b; return 0; }
static uint32_t kept_light(const float *b, uint32_t c, int u, uint32_t **t) { (void)b; (void)c; (void)u; *t = NULL; return 0; }
static int gs_pvr_vu_mark(dc_vu1_mark_t *m, uint32_t a) { (void)m; (void)a; return 1; } static void gs_pvr_vu_cancel(void) { inrun = 0; cb[1] = 0; }
static int gs_pvr_vu_two(dc_vu1_out_t *o, const dc_vu1_mark_t *m, dc_vu1_ta_t *k, uint32_t a, uint32_t n) { (void)m; (void)a; k->less = &less_[1]; cb[0] = 0; o->n = n; o->d = newc(0); o->dend = o->d + 8 * 77; return 1; }
static uint32_t end0[2], ends_n;
static void out(int l, uint32_t *d, uint32_t first) { for (uint32_t c = 0; c < cb[l]; c++) { uint32_t *b = buf[l] + 8 * 128 * c, w = c ? 128 : first; uint32_t *e = c + 1 == cb[l] ? d : b + 8 * w; memcpy(L[l] + 8 * nL[l], b, (size_t)(e - b) * 4); nL[l] += (uint32_t)(e - b) / 8; } }
static void gs_pvr_vu_two_grow(dc_vu1_out_t *o) { o->d = newc(0); o->dend = o->d + 8 * 128; }
static uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) { if (!pool) bad++; else pool--; k->d = newc(1); k->dend = k->d + 8 * 128; return k->d; }
static void gs_pvr_vu_two_end(dc_vu1_out_t *o, dc_vu1_ta_t *k, int f) { (void)k; (void)f; }
static int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) { (void)n; (void)k; if (++qcount == refuse) return 0; dc_vu1_ta_sopen = 1; return 1; }
static int two_ok(dc_vu1_t *v, uint32_t e) { (void)v; (void)e; return 1; } static int rows(dc_vu1_t *v, uint32_t f) { (void)v; (void)f; return 1; }
static void consts(dc_vu1_ta_t *k) { (void)k; S.zf = S.zi = 1; } static uint32_t bones(const float *m, const float *b, float *o, uint32_t s, uint32_t u) { (void)m; (void)b; (void)o; (void)s; (void)u; return 1; }
static uint32_t env_rows(const void *a, const float *b, uint32_t c, uint32_t d) { (void)a; (void)b; (void)c; (void)d; return 0; }
static int gs_pvr_vu_window(const uint32_t *t, float *w) { (void)t; for (int i = 0; i < 6; i++) w[i] = 0; w[4] = 0.001f; w[5] = 0.9f; return 1; }
static void u_window(dc_skin_k_t *K, float a, float b, uint32_t k, float f) { (void)K; (void)a; (void)b; (void)k; (void)f; }
static uint32_t u_same(const ukey_t *k) { (void)k; const uint32_t r = uset; uset = 1; return r; }
static void u_pos(const dc_skin_k_t *K, const dc_nm1_sk_t *r, uint32_t known) { (void)K; (void)known; uof = (uint32_t)r->n[0]; for (uint32_t i = 0; i < part->nu; i++) { U[6 * i] = 0xE0000000u; for (int j = 1; j < 6; j++) U[6 * i + j] = fu(r[i].p[0]) * 7u + (uint32_t)j; } ur2[0] = ur2[1] = 0.5f; }
static uint32_t u_off(const float *w, const dc_vu1_ta_t *k, float a, float b) { (void)w; (void)k; (void)a; (void)b; return uof & 1; }
static struct { uint32_t k, n; } ln; static void dc_strip_xm(const float *m) { (void)m; }
static void u_env(const dc_nm1_sk_t *r, const float *e, uint32_t m, const float *b, const dc_vu1_ta_t *k) { (void)r; (void)e; (void)m; (void)b; (void)k; }
static void u_nrm(const dc_nm1_sk_t *r, uint32_t m, const float *b) { (void)r; (void)m; (void)b; }
#define dc_skin_lc(C, r, u, q, k, m, o) ((void)(m))
#define dc_skin_lf(C, l, u, n, o) ((void)(l))
static uint32_t u_look(uint32_t k, float a, float b, uint32_t *all) { (void)k; (void)a; (void)b; *all = 1; return uof >> 1 & 1; }
static int gs_range(const uint32_t *o, uint32_t n) { (void)o; (void)n; return 0; } static uint32_t skin_in(dc_vu1_ta_t *k, uint32_t *o, uint32_t n, uint32_t s) { (void)k; (void)o; (void)n; (void)s; return 0; }
static uint32_t skin_keep(uint32_t *o, uint32_t d, uint32_t s, uint32_t *ss) { (void)o; (void)d; (void)s; (void)ss; return 0; }
static void put(const dc_nm1_ev_t *r, const uint32_t *u, uint32_t *d, uint32_t n, uint32_t l) { for (; n--; r++, d += 8) { const uint32_t *w = u + r->o / 4; d[0] = 0xE0000000u; d[1] = w[1]; d[2] = w[2]; d[3] = fu(0.5f); d[4] = (uint32_t)r->uv[0] * 3 + l; d[5] = (uint32_t)r->uv[1] + l; d[6] = w[4]; d[7] = w[5]; } }
#define U_ENV(r, u, d, n) put(r, u, d, n, 9)
#define dc_skin_e(r, u, d, n, uv) put(r, u, d, n, 0)
#define dc_skin_e1(r, u, d, n, uv) put(r, u, d, n, 0)
#define dc_skin_e3(r, u, d, n, m) put(r, u, d, n, 9)
#define U_ENV2(r, u, a, b, n, uv) (put(r, u, a, n, 0), put(r, u, b, n, 9))
#define dc_skin_e13(r, u, a, b, n, uv, m) (put(r, u, a, n, 0), put(r, u, b, n, 9))
#define U_ENV2P(r, u, a, b, n, uv) U_ENV2(r, u, a, b, n, uv)
#define dc_skin_e13p(r, u, a, b, n, uv, m) dc_skin_e13(r, u, a, b, n, uv, m)
static void uv_pack(uint32_t *d, uint32_t n) { (void)d; (void)n; } static void ta_far_z(uint32_t *l, float z) { (void)l; (void)z; }
static void eols(uint32_t *d, uint32_t n, uint32_t s) { for (; s; s &= s - 1) d[8 * (__builtin_ctz(s) - 1)] = EOL; d[8 * (n - 1)] = EOL; }
static void far_to(uint32_t *d, uint32_t n, uint32_t a) { (void)d; (void)n; (void)a; ends_n += n; }
C
grep -m1 '^AI uint32_t top1(' $S
sed -n '/^AI uint32_t flat(/,/^}/p; /^AI uint32_t flat_lane(/p; /^AI uint32_t flat_word(/,/^}/p; /^AI void fill(/p; /^AI uint32_t same_c(/,/^}/p; /^AI void cu(/,/^}/p; /^NI void cu_two(/,/^}/p' $S
sed -n '/^AI uint32_t less(/,/^}/p; /^typedef struct .* ends_t;/p; /^AI uint32_t ends_of(/p; /^AI void ends(/,/^}/p; /^AI uint32_t skin_run(/,/^}/p' $S
cat <<'C'
static uint32_t slow, slow_at[64], most;
static uint32_t dc_skin_run(dc_vu1_t *v, uint32_t fam, const uint32_t *ns, uint32_t nb, const dc_nm1_ev_t *rec, const dc_nm1_part_t *p) {
    uint32_t c = 0; part = p; uset = 0; if (!most) dc_skin_more = 0;
    do { again = 0; const uint32_t n = skin_run(v, fam, ns + c, nb - c, 0, rec); for (uint32_t i = 0; i < n && c + i < nb; i++) rec += ns[c + i] >> 26; c += n; if (!n) break; } while (again && c < nb);
    return c;
}
static uint32_t mesh[1 << 16], fam;
/* nm_skin's loop over the parts, its middle replaced */
static void walk(dc_vu1_t *dc_vu1, uint32_t parts) {
    const uint32_t color = fam >= DC_STRIP_SKINC2; uint32_t ask, over = 0; const dc_nm1_part_t *p = (const dc_nm1_part_t *)mesh; dc_skin_mesh = 0; kept = 0; dc_vu1->tpc = color ? 23 : 33; dc_vu1_ta_sopen = 0; inrun = 0; cb[1] = 0; dc_vu1n_fb_k.nput = dc_vu1n_fb_k.ntri = ends_n = 0; pool = tight ? 4 : 1000;
C
sed -n '/^    for (uint32_t np = w\[5\]; np; np--/,/^    while (i < nb) {/p' src/platform/dc_vu1.c | sed 's/w\[5\]/parts/'
cat <<'C'
        uint32_t c = 0; dc_skin_more = np - 1;
        if (ask && (c = dc_skin_run(dc_vu1, fam, ns + i, nb - i, r, p))) {
C
sed -n '/^                if (c > nb - i) {/,/^                continue;/p' src/platform/dc_vu1.c
cat <<'C'
        }
        flush(); dc_vu1_ta_sopen = 0; ask = 1; dc_skin_mesh = 0; if (slow < 64) slow_at[slow] = (uint32_t)(r - (const dc_nm1_ev_t *)mesh); slow++; r += ns[i++] >> 26;
    }
    }
    flush();
}
int main(void) {
    static dc_vu1_t v; static uint32_t R[2][8 * MAXE], rn[2], rs[64]; uint32_t o1 = 0, o2 = 0, ents = 0; srand(3);
    for (int t = 0; t < 6000; t++) {
        const uint32_t parts = 1 + (uint32_t)rand() % 8; uint32_t *w = mesh; fam = 1 + (uint32_t)rand() % 4; const uint32_t color = fam >= DC_STRIP_SKINC2;
        for (uint32_t q = 0; q < parts; q++) {
            dc_nm1_part_t *p = (dc_nm1_part_t *)w; p->nb = (uint16_t)(1 + rand() % 14); p->nu = (uint16_t)(3 + rand() % 126); p->nr = 1;
            uint32_t *ns = (uint32_t *)(p + 1); uint32_t e = 0;
            for (uint32_t i = 0; i < p->nb; i++) { const uint32_t n = 3 + (uint32_t)rand() % 24; ns[i] = n << 26 | (n > 6 && rand() & 1 ? 8u : 0u); e += n; }
            dc_nm1_sk_t *u = (dc_nm1_sk_t *)dc_nm1_verts(p, color); if (color) for (uint32_t i = 0; i < p->nb; i++) ((uint16_t *)(dc_nm1_runs(p) + p->nr))[i] = (uint16_t)(q + 1); ((dc_nm1_run_t *)dc_nm1_runs(p))->n = p->nu;
            for (uint32_t i = 0; i < p->nu; i++) { u[i].p[0] = (float)rand(); u[i].n[0] = (int16_t)((rand() % 9 == 0) | (rand() % 7 == 0) << 1); }
            dc_nm1_ev_t *r = (dc_nm1_ev_t *)(u + p->nu); for (uint32_t i = 0; i < e; i++) { r[i].o = (uint16_t)(24 * (rand() % p->nu)); r[i].uv[0] = (int16_t)rand(); r[i].uv[1] = (int16_t)rand(); }
            p->words = (uint16_t)((uint32_t *)(r + e) - w); w += p->words; ents += e;
        }
        tight = rand() % 3 == 0; refuse = 0;
        uint32_t ls[2], sl = 0, tpc = 0, reg[12], np[3];
        for (most = 0; most < 2; most++) {
            nL[0] = nL[1] = less_[0] = less_[1] = slow = opens = qcount = 0; memset(dc_vu1n_fb_last, 0, sizeof dc_vu1n_fb_last);
            walk(&v, parts); const uint32_t n3[3] = { dc_vu1n_fb_k.nput, dc_vu1n_fb_k.ntri, ends_n };
            if (!most) { memcpy(R, L, sizeof L); memcpy(rn, nL, 8); memcpy(rs, slow_at, sizeof rs); memcpy(ls, less_, 8); sl = slow; tpc = v.tpc; o1 += opens; memcpy(reg, dc_vu1n_fb_last, sizeof reg); memcpy(np, n3, sizeof np); bad += slow; }
            else { o2 += opens; bad += nL[0] != rn[0] || nL[1] != rn[1] || memcmp(L[0], R[0], 32 * rn[0]) || memcmp(L[1], R[1], 32 * rn[1]) || less_[0] != ls[0] || less_[1] != ls[1] || slow != sl || tpc != v.tpc || memcmp(reg, dc_vu1n_fb_last, sizeof reg) || memcmp(np, n3, sizeof np); }
        }
        /* refused in the middle: what was drawn and what the program draws itself are all batches, each once */
        if (parts > 1) {
            uint32_t all = 0, off = 0; const dc_nm1_part_t *p = (const dc_nm1_part_t *)mesh;
            for (uint32_t q = 0; q < parts; q++) { const uint32_t *ns = (const uint32_t *)(p + 1); if (!(dc_nm1_verts(p, color)->n[0] & 1)) for (uint32_t i = 0; i < p->nb; i++) all += ns[i] >> 26; p = (const dc_nm1_part_t *)((const uint32_t *)p + p->words); }
            refuse = 1 + (uint32_t)rand() % 30; qcount = nL[1] = nL[0] = slow = 0; most = 1; walk(&v, parts); refuse = 0; (void)off;
            bad += nL[1] > all || (!slow && nL[1] != all) || (slow && nL[1] + 26 * slow < all);
        }
    }
    printf("ONE_PARTS: 6000 meshes, %u entries, runs opened %u -> %u, %u differ: %s\n", ents, o1, o2, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
C
} > $T/t.c
case "$BREAK" in uset) sed -i 's/if (!done) {  /if (1) {  /; s/i = 0; uset = 0; /i = 0; /' $T/t.c;; room) sed -i 's/ && ne && fr < ROOM/ \&\& 0/' $T/t.c;; rec) sed -i 's/(dc_nm1_verts(part, col) + part->nu);/(dc_nm1_verts(part, col) + part->nu + 1);/' $T/t.c;; over) sed -i 's/over = c - (nb - i)/over = c - (nb - i) - 1/' $T/t.c;; ask) sed -i 's/ | dc_skin_mesh >> 2;/;/' $T/t.c;; az) sed -i 's/k->amin = z;/k->amin = z; k->nput += z;/' $T/t.c;; esac
gcc -O1 -g -w -fno-strict-aliasing -Isrc/platform -Isrc -DDC_NOSTATS -o $T/t $T/t.c && $T/t
