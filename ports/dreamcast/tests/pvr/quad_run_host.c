/* see quad_run.sh */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PVR_CMD_VERTEX 0xE0000000u
#define PVR_CMD_VERTEX_EOL 0xF0000000u
#define TA_CHUNK 128u
#define ZMIN 1e-8f
enum { TA_OP, TA_PT, TA_TR };
typedef struct { float x, y, z, u, v; uint32_t argb, oargb; } pv_t;
static struct { uint32_t prim, u, v, r, g, b, a, fog; float s, t, q; } gs;
static struct { uint8_t nreg, rid[16]; uint32_t key; } gif = { 3, { 2, 1, 4 }, 0x12u | 3u << 12 | 1u << 16 };
static struct { float zscale; int list, avmin, pt_need, use_fix, fixalpha, force_a, textured, decal, tgt, ztest; } cur;
static struct { uint32_t verts, fastv, prims, zfit; } S;
static struct { int n, ok; float qlo, zlo, qhi, zhi, a, b, inv_b; } zc;
static struct { int open; } tg[1]; static struct { int cov_bad; } scn[1];
typedef struct {
    float kx, ky, ofx, ofy, ua, ub, va, vb, uf, vf, zsub, zmul, zadd, zscale;
    uint32_t fogmask, rgbor; const uint8_t *alut; int mode, zok; uint32_t zmax;
} fk_t;
static fk_t fk;
#define TA_GAME_PASSES 1u
#define DC_TP_SYNC() ((void)0)
static uint32_t strm_done, ta_pass; static int strm = -1;
static uint32_t frame_prims, vq_end; static int vn, vq_list, strip_open; static uint32_t *strip_last;
static uint32_t pool[64 * TA_CHUNK * 8], *ta_wp[3], *ta_we[3], ta_cnt[3], used, lim;
static uint32_t ta_room(int l) { return (uint32_t)(ta_we[l] - ta_wp[l]) >> 3; }
static uint32_t ta_free_chunks(void) { return lim - used; }
static int ta_avail(int l, uint32_t n) { return ta_room(l) + ta_free_chunks() * TA_CHUNK >= n; }
static uint32_t *ta_grow(int l) { if (used == lim) return NULL; ta_wp[l] = pool + 8 * TA_CHUNK * used++; ta_we[l] = ta_wp[l] + 8 * TA_CHUNK; return ta_wp[l]; }
static void ta_commit(int l, uint32_t n) { ta_wp[l] += 8 * n; ta_cnt[l] += n; }
static void ta_movca(uint32_t *d, uint32_t w0) { d[0] = w0; }
static void fk_z(void); static float u2f(uint32_t);
static float rs_z = 1.0f;   /* gs_pvr.c: the depth step of the list (strm_order) */
#include "cut.h"
static uint32_t rnd(void) { static uint64_t x = 88172645463325252ull; x ^= x << 13; x ^= x >> 7; x ^= x << 17; return (uint32_t)(x >> 16); }
static void strip_end(void) { if (strip_open && strip_last) strip_last[0] = PVR_CMD_VERTEX_EOL; strip_last = NULL; strip_open = 0; }
static void tag(void) { strip_end(); vn = 0; vq_end = 0; }     /* gs_prim, same PRIM */
#define ST(X) X(gs) X(S) X(zc) X(fk) X(frame_prims) X(vq_end) X(vn) X(vq_list) X(strip_open) X(strip_last) X(pool) X(ta_wp) X(ta_we) X(ta_cnt) X(used)
typedef struct {
#define D(v) uint8_t v##_[sizeof v];
    ST(D)
} st_t;
static st_t a, b, c;
#define SAVE(v) memcpy(p->v##_, &v, sizeof v);
#define LOAD(v) memcpy(&v, p->v##_, sizeof v);
static void save(st_t *p) { ST(SAVE) }
static void load(const st_t *p) { ST(LOAD) }
static uint32_t pk[13 * 40 * 4];
int main(void) {
    long near = 0, quads = 0, runs = 0, bad = 0, full = 0;
    static uint8_t lut[256];
    for (int i = 0; i < 256; i++) { c8lut[i] = i > 127 ? 255 : 2 * i; lut[i] = (uint8_t)rnd(); }
    for (int seed = 0; seed < 60000; seed++) {
        memset(pool, 0xA5, sizeof pool); used = 1; lim = 1 + rnd() % 3;
        ta_wp[2] = pool; ta_we[2] = pool + 8 * TA_CHUNK; ta_cnt[2] = 0;
        ta_commit(2, rnd() % (TA_CHUNK + 1));
        fk.zscale = 1e-7f; cur.list = 2; cur.avmin = 0; fk.mode = 1 + rnd() % 2; cur.ztest = fk.mode == 2;
        zc.n = 1; zc.ok = rnd() % 16 != 0; zc.qlo = 0.001f; zc.qhi = 0.5f + (rnd() % 3) * 0.4f; zc.b = 1.0e6f + rnd() % 15000000; zc.a = -(float)(rnd() % 5000);
        if (rnd() % 16 == 0) zc.n = 0;
        zc.inv_b = 1.0f / zc.b; zc.zlo = zc.a + zc.b * zc.qlo; zc.zhi = zc.a + zc.b * zc.qhi;
        fk.kx = 1.0f / 16; fk.ky = 0.9f / 16; fk.ofx = 1728 * 16; fk.ofy = 1824 * 16; fk.ua = (rnd() % 1000) / 500.0f; fk.ub = (rnd() % 100) / 700.0f; fk.va = 0.7f; fk.vb = 0.01f;
        fk.fogmask = rnd() & 1 ? 0xFF000000u : 0; fk.rgbor = rnd() & 7 ? 0 : 0xFFFFFF; fk.alut = rnd() & 1 ? lut : c8lut; fk.zmax = rnd() & 1 ? 0xFFFFFF : 0xFFFF; cur.textured = 1;
        rs_z = seed & 1 ? 1.0f : 0.99f;
        fk_z();
        gs.prim = 4 | 0x18; tag();
        const uint32_t n = 1 + rnd() % 40; uint32_t z = rnd() & 0xFFFFFF0;
        for (uint32_t i = 0; i < n; i++) {
            uint32_t *q = pk + 52 * i, col[4] = { rnd() & 255, rnd() & 255, rnd() & 255, rnd() & 255 };
            q[0] = rnd() % 4 ? 4 : 0x8004; q[1] = 0x302E4000u; q[2] = 0x412; q[3] = 0;
            if (rnd() % 60 == 0) q[1] ^= 1u << 18;                        /* another PRIM */
            if (rnd() % 6 == 0) z = rnd() % 4 ? rnd() & 0xFFFFFF0 : ((uint32_t)(zc.a + zc.b) & 0xFFFFFF) << 4;   /* a depth that is a sample */
            for (int k = 0; k < 4; k++) {
                uint32_t *v = q + 4 + 12 * k; float s = (rnd() % 4096) / 4096.0f, t = (rnd() % 4096) / 4096.0f, one = 1.0f;
                memcpy(v, &s, 4); memcpy(v + 1, &t, 4); memcpy(v + 2, &one, 4); v[3] = rnd();
                if (rnd() % 40 == 0) col[rnd() & 3] = rnd() & 255;
                memcpy(v + 4, col, 16);
                v[8] = 1728 * 16 + rnd() % 10240; v[9] = 1824 * 16 + rnd() % 7168; v[10] = z; v[11] = rnd() & 0xFF0;
                if (rnd() % 400 == 0) v[11] |= 0x8000;
                if (rnd() % 400 == 0) { one = 0.5f; memcpy(v + 2, &one, 4); }
                if (rnd() % 400 == 0) v[10] ^= 0x100;
            }
        }
        save(&a);
        strip_open = 1; strip_last = NULL;                                 /* fast_ready said 1 */
        const uint32_t m = ta_avail(2, 8) ? quad_run(pk + 4, 13 * n - 1) : 0;
        save(&b);
        load(&a);
        for (uint32_t i = 0; i < m; i++) {
            if (i) { tag(); if (((pk[52 * i] ^ pk[0]) & ~0x8000u) || memcmp(pk + 52 * i + 1, pk + 1, 12)) { bad++; break; } }
            if (ta_room(2) < 8 && !ta_avail(2, 8)) { bad++; break; }
            strip_open = 1; strip_last = NULL;
            if (packed_fast((const uint64_t *)(pk + 52 * i + 4), 4) != 4) { bad++; break; }
        }
        if (!m) { strip_open = 1; strip_last = NULL; }
        save(&c);
        for (uint32_t i = 0; i < m; i++) for (int k = 0; k < 4; k++) if (pk[52 * i + 4 + 12 * k + 11] & 0x8000 || pk[52 * i + 4 + 12 * k + 2] != 0x3F800000u) { bad++; k = 4; i = m; }
        if (memcmp(&b, &c, sizeof b)) { if (bad++ < 5) printf("quad_run: MISMATCH seed %d (%u of %u quads)\n", seed, m, n); }
        runs++; quads += m; full += m == n;
        for (uint32_t i = 0; i < m; i++) { const float zq = ((float)(int32_t)(((pk[52 * i + 14] >> 4 & 0xFFFFFF) > fk.zmax ? fk.zmax : pk[52 * i + 14] >> 4 & 0xFFFFFF) >> 1) * 2.0f - fk.zsub) * fk.zmul; near += zq > 0.99f && zq < 1.01f; }
    }
    printf("quad_run: %ld runs, %ld quads (%ld of depth 1), %ld runs whole, %ld mismatches\n", runs, quads, near, full, bad);
    return bad || quads < 100000 || full < 1000 || near < 5000;
}
