/* 0x6461B0 for eight points (src/platform/dc_island.c hu_*) against the translated original on memory full of junk: the original's result must depend on the points
 * alone, and the kept one must be the same arrays, sizes and capacities.  tests/asm_c/test_hull.sh */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint32_t u32; typedef float f32;
#define P(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)P(a))
void ch_map(const char *psdata);
extern "C" u32 __wrap_func_006461B0(u32, u32, u32, u32);
extern "C" u32 func_006461B0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 heap, live, calls; static uint64_t rs = 88172645463325252ull;
static u32 rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 fr(f32 a, f32 b) { return a + (b - a) * (rnd() % 100001) / 100000.f; }
extern "C" u32 __real_func_006461B0(u32 a, u32 b, u32 c, u32 d) { calls++; return func_006461B0(a, b, c, d, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
extern "C" u32 func_00552A30(u32, u32 n, u32) { u32 p = heap; heap += (n + 31) & ~15u; live++; for (u32 i = 0; i < n; i += 4) W(p + i) = rnd(); if (heap > 0x01F00000u) { puts("heap"); exit(2); } return p; }
extern "C" u32 func_00552AF0(u32, u32 p, u32 n, u32) { live--; for (u32 i = 0; i + 4 <= n; i += 4) W(p + i) = rnd(); return 0; }
extern "C" u32 func_00552630(u32, u32, u32) { puts("552630"); exit(2); }
extern "C" u32 func_0067EB10(u32 d, u32 s, u32 n) { memcpy(P(d), P(s), n); return d; }
struct Out { u32 n[3], cap[3]; u32 v[3][512]; };
static const u32 wd[3] = { 4, 3, 4 };
static const u32 IN = 0x01000000u, PTS = 0x01000100u, GEO = 0x01000200u, PL = 0x01000300u, TM = 0x01001000u, ST = 0x01010000u;
static void run(const f32 (*p)[3], int memo, Out *o, u32 np = 8) {
    heap = 0x01200000u + (rnd() % 64) * 16; live = 0;
    for (u32 i = 0; i < 0x4000; i += 4) W(ST + i) = rnd();
    for (u32 i = 0; i < 0x8000; i += 4) W(0x300F8000u + i) = rnd();                       /* the stack the original's locals lie on */
    memset(P(TM), 0, 0x400); W(0x872F58) = TM; W(TM + 0xC) = ST + 0x100; W(TM + 0x14) = ST; W(TM + 0x18) = ST + 0x40000; W(0x872F68) = TM + 0x800; W(TM + 0x804) = 16; W(TM + 0x80C) = 0;
    memcpy(P(PTS), p, 12 * np); W(IN) = PTS; W(IN + 4) = np; W(IN + 8) = 12;
    const u32 a[3] = { GEO, GEO + 12, PL };
    for (int k = 0; k < 3; k++) { W(a[k]) = 0; W(a[k] + 4) = 0; W(a[k] + 8) = 0x80000000u; }
    if (memo) __wrap_func_006461B0(IN, GEO, PL, 1); else __real_func_006461B0(IN, GEO, PL, 1);
    memset(o, 0, sizeof *o);
    for (int k = 0; k < 3; k++) {
        o->n[k] = W(a[k] + 4); o->cap[k] = W(a[k] + 8);
        if (o->n[k] * wd[k] > 512) { puts("size"); exit(2); }
        memcpy(o->v[k], P(W(a[k])), 4 * wd[k] * o->n[k]);
    }
    for (u32 i = 0; i < o->n[0]; i++) o->v[0][4 * i + 3] = 0;                              /* sometimes never written by the original: whatever was there */
    u32 own = 0;
    for (int k = 0; k < 3; k++) own += !(o->cap[k] >> 31);
    if (live != own) { printf("%u blocks left, %u arrays with one: %u/%x %u/%x %u/%x\n", live, own, o->n[0], o->cap[0], o->n[1], o->cap[1], o->n[2], o->cap[2]); exit(1); }
}
static int diff(const Out &a, const Out &b) { return memcmp(&a, &b, sizeof a); }
int main(int argc, char **argv) {
    const int N = argc > 1 ? atoi(argv[1]) : 2000; int junk = 0, bad = 0, over = 0; u32 mf[2] = { 0, 0 }, hits = 0, asks = 0;
    ch_map(getenv("PSDATA") ? getenv("PSDATA") : "build/psdata.bin");
    static f32 set[6][8][3]; static Out a, b, c;
    for (int t = 0; t < N; t++) {
        const int q = rnd() % 6;
        if (t < 6 || !(rnd() % 4)) {
            const int s = t < 6 ? t : q; const f32 k = tanf(fr(5, 80) * 3.14159265f / 180), z0 = fr(.1f, 3), z1 = z0 + fr(1, 60), r = fr(.3f, 2);
            for (int i = 0; i < 8; i++) {
                const f32 z = i < 4 ? z0 : z1, x = k * z, y = r * x;
                const f32 v[3] = { (i & 3) == 0 || (i & 3) == 3 ? -x : x, (i & 3) < 2 ? -y : y, z };
                for (int j = 0; j < 3; j++) set[s][i][j] = v[j];
                if (s == 5) for (int j = 0; j < 3; j++) set[s][i][j] = fr(-5, 5);              /* any eight points */
            }
        }
        if (t >= 6 && !(rnd() % 6)) set[q][7][rnd() % 3] *= fr(1.01f, 1.2f);                /* one corner moved, the rest as kept */
        run(set[q], 0, &a); run(set[q], 0, &b);
        if (diff(a, b)) junk++;
        const u32 c0 = calls; run(set[q], 1, &c); asks++; hits += calls == c0;
        if (diff(a, c)) { if (!bad++) for (int k = 0; k < 3; k++) printf("case %d set %d array %d: %u/%x, kept %u/%x\n", t, q, k, a.n[k], a.cap[k], c.n[k], c.cap[k]); }
        if (q < 5) { if (a.n[1] > mf[0]) mf[0] = a.n[1]; if (a.n[2] > mf[1]) mf[1] = a.n[2]; if (a.n[0] != 8) over++; }
    }
    printf("test_hull: %d cases, %u of %u from the kept ones, volumes up to %u triangles and %u planes, %d not of 8 corners; the original gave two results %d times, %d differ\n", N, hits, asks, mf[0], mf[1], over, junk, bad);
    return bad || junk || !hits;
}
