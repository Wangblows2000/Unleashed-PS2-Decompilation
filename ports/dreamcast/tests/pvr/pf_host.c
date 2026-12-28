/* pf_host.sh: the packet loops of gs_pvr.c, copies with constants against pf_generic */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PVR_CMD_VERTEX 0xE0000000u
#define PVR_CMD_VERTEX_EOL 0xF0000000u
#define ZMIN 1.0e-8f
static struct { unsigned nreg, key; uint8_t rid[16]; } gif;
static struct { uint32_t prim; } gs;
static struct { float kx, ky, ofx, ofy, ua, ub, va, vb, uf, vf, zsub, zmul, zadd; int zok, mode; uint32_t zmax, fogmask, rgbor; const uint8_t *alut; } fk;
static uint8_t c8lut[256]; static float rs_z = 1.0f;
static inline float recip_q(float q) { return q != 0.0f ? 1.0f / q : 0.0f; }
static inline void ta_movca(uint32_t *o, uint32_t c) { o[0] = c; }
#include "pf.inc"
#define T1(X, T, M) X(2, 1, 0, 0, 0, T, M) X(2, 1, 0, 0, 1, T, M) X(3, 1, 2, 0, 0, T, M) X(3, 2, 1, 0, 0, T, M) X(3, 1, 2, 0, 1, T, M) X(3, 2, 1, 0, 1, T, M) \
    X(3, 1, 3, 0, 0, T, M) X(3, 3, 1, 0, 0, T, M) X(4, 2, 1, 0xA, 0, T, M) X(4, 1, 2, 0xA, 0, T, M)
#define ALL(X) T1(X, 3, 0) T1(X, 3, 1) T1(X, 3, 2) T1(X, 4, 0) T1(X, 4, 1) T1(X, 4, 2) T1(X, 6, 0) T1(X, 6, 1) T1(X, 6, 2)
ALL(PF_FN)
static const struct { uint32_t (*f)(const uint32_t *, uint32_t, pf_io_t *); int n, r[3], x, t, m; } L[] = {
#define ROW(N, A, B, C, X, T, M) { PF_NAME(N, A, B, C, X, T, M), N, { A, B, C }, X, T, M },
    ALL(ROW)
};
static uint32_t rs = 1;
static uint32_t r32(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float a, float b) { return a + (b - a) * (float)(r32() >> 8) / 16777216.0f; }
static uint32_t fb(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
int main(void) {
    static uint32_t w[64 * 16], o1[80 * 32], o2[80 * 32]; uint64_t verts = 0; unsigned long tris = 0;
    for (int i = 0; i < 256; i++) c8lut[i] = i >= 128 ? 255 : i * 2;
    for (unsigned k = 0; k < sizeof L / sizeof *L; k++) for (int it = 0; it < 20000; it++) {
        const int n = L[k].n; const uint32_t ng = 1 + r32() % 40;
        gif.nreg = n; gif.key = L[k].x << 16; gs.prim = L[k].t; fk.mode = L[k].m;
        for (int i = 0; i + 1 < n; i++) gif.rid[i] = L[k].r[i];
        fk.kx = rf(.01f, .1f); fk.ky = rf(.01f, .1f); fk.ofx = rf(0, 30000); fk.ofy = rf(0, 30000); fk.ua = rf(-2, 2); fk.ub = rf(-1, 1); fk.va = rf(-2, 2); fk.vb = rf(-1, 1);
        fk.uf = 1.0f / 1024; fk.vf = 1.0f / 512; fk.zok = r32() & 1; fk.zsub = fk.zok ? rf(0, 5000) : 0; fk.zmul = rf(1e-8f, 1e-6f); fk.zadd = fk.zok ? 0 : 1e-6f;
        fk.zmax = r32() & 1 ? 0xFFFFFF : 0xFFFF; fk.fogmask = r32() & 1 ? 0xFF000000u : 0; fk.rgbor = r32() & 3 ? 0 : 0xFFFFFF; fk.alut = c8lut; rs_z = r32() & 1 ? 1.0f : .5f;
        for (uint32_t g = 0; g < ng; g++) for (int i = 0; i < n; i++) {
            uint32_t *p = w + 4 * (g * n + i); const int id = i == n - 1 ? 5 : L[k].r[i];
            for (int j = 0; j < 4; j++) p[j] = r32();
            if (id == 2) { p[0] = fb(rf(-4, 4)); p[1] = fb(rf(-4, 4)); p[2] = r32() % 6 ? fb(rf(-.1f, 2)) : fb(1.0f); }
            if (id == 5) { p[0] &= 0xFFFF; p[1] &= 0xFFFF; if (r32() % 5) p[3] &= ~0x8000u; }
        }
        pf_io_t a, b; memset(&a, 0, sizeof a);
        a.col = r32(); a.u = r32() & 0x3FFF; a.v = r32() & 0x3FFF; a.fog = r32() & 255; a.s = rf(-1, 1); a.t = rf(-1, 1); a.q = rf(.1f, 1); a.qlo = rf(.2f, .5f); a.zlo = 9; a.qhi = rf(.5f, .9f); a.zhi = 99;
        a.pre = L[k].t == 4 ? r32() % 4 : 0;
        for (int i = 0; i < 80 * 32; i++) o1[i] = o2[i] = r32();
        b = a; const uint32_t room = r32() % 4 ? 8 * 160 : 8 * (r32() % 30 + 2);
        a.d = o1 + 32; a.last = o1 + 24; a.dend = o1 + 32 + room; b.d = o2 + 32; b.last = o2 + 24; b.dend = o2 + 32 + room;
        const uint32_t ra = L[k].f(w, ng, &a), rb = pf_generic(w, ng, &b);
        const int same = ra == rb && !memcmp(o1, o2, sizeof o1) && a.d - o1 == b.d - o2 && a.last - o1 == b.last - o2 && a.cw == b.cw && !memcmp(&a, &b, offsetof(pf_io_t, cw)) && a.pre == b.pre && a.ntri == b.ntri;
        if (!same) { printf("DIFFER: layout %u (%d regs %x %x %x, xyzf %d, type %d, mode %d), packet %d: %u and %u groups\n", k, n, L[k].r[0], L[k].r[1], L[k].r[2], L[k].x, L[k].t, L[k].m, it, ra, rb); return 1; }
        verts += ra; tris += a.ntri;
    }
    printf("pf_host: %u layouts x 20000 packets, %llu groups, %lu triangles: all equal\n", (unsigned)(sizeof L / sizeof *L), (unsigned long long)verts, tris);
    return 0;
}
