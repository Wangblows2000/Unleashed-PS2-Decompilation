/* driver of test_padmap.sh: two worlds, the original (ref_X, its own function table) and the natives (func_X), get the same random rows and pad
 * histories; after every update the whole map object and what surrounds it must be equal, and pad and rows must be as before. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint8_t u8;
#define L(X) X(000E25C0) X(000E2820) X(000E2890) X(000E28F0) X(000E2960) X(000E29C0) X(000E29D0) X(000E2B30) X(000E2C90) X(000E2EA0) X(004E1A90) X(000E2160) X(000E1400)
#define D(a) extern "C" u32 ref_##a(u32, u32, u32, u32, u32, u32, u32, u32); extern "C" u32 func_##a(u32, u32, u32, u32, u32, u32, u32, u32);
L(D)
#define P(x) ((u32)(uintptr_t)(x))
static u8 *stk; static u32 sp;
extern "C" unsigned char *h_frame(unsigned n) { sp = (sp + n + 15) & ~15u; if (sp > 0xF0000) sp = (n + 15) & ~15u; return stk + sp - n; }
extern "C" { volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32]; }
extern "C" void *mips_resolve(u32 a) { if (a < 0x40000000) { printf("bad call %X\n", a); exit(1); } return (void *)(uintptr_t)a; }
extern "C" void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
extern "C" void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
extern "C" void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
extern "C" void mips_bad_jump(const char *f, u32 t) { printf("bad jump %s %X\n", f, t); exit(1); }
extern "C" void mips_trap_insn(const char *, const char *f) { printf("trap %s\n", f); exit(1); }
extern "C" u32 func_0067EB10(u32 d, u32 s, u32 n) { memcpy((void *)(uintptr_t)d, (void *)(uintptr_t)s, n); return d; }
extern "C" u32 func_0067ECC8(u32 d, u32 c, u32 n) { memset((void *)(uintptr_t)d, c, n); return d; }
/* a handler that no table of the game has: the native must call it through the table */
static u32 log_[2][4], who;
extern "C" u32 foreign(u32 m, u32 s, u32 p, u32 i) { u32 *l = log_[who]; l[0]++; l[1] = l[1] * 31 + (s - m); l[2] = l[2] * 31 + p; l[3] = l[3] * 31 + i; return 0; }
static u32 rs = 12345;
static u32 rnd() { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs >> 3; }
static u32 word() { return rnd() << 16 ^ rnd(); }
static u32 mask() { const u32 b = 1u << rnd() % 32; switch (rnd() % 8) { case 0: return b | 1u << rnd() % 32; case 1: return word(); case 2: return 0; case 3: return 0x90; case 4: return 0xC; } return b; }
struct world { u8 before[64]; u8 map[0x140]; u8 after[64]; };
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"); static u8 d[16 << 20]; if (!f || !fread(d, 1, sizeof d, f)) return 1; fclose(f);   /* data of the game: a handler of slot 5 reads a constant */
    const u32 *ph = (u32 *)(d + *(u32 *)(d + 28)); const u32 lo = ph[2] & ~0xFFFu, end = (ph[2] + ph[5] + 0xFFF) & ~0xFFFu;
    if (mmap((void *)(uintptr_t)lo, end - lo, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { puts("mmap"); return 1; }
    memcpy((void *)(uintptr_t)ph[2], d + ph[1], ph[4]);
    stk = (u8 *)mmap((void *)0x30000000, 1 << 21, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0); if (stk == MAP_FAILED) return 1;
    world *w = (world *)(stk + (1 << 20)); u32 *rows = (u32 *)(stk + (1 << 20) + 0x1000), *pad = rows + 0x400, *tab = pad + 0x100;
    static u32 rows0[7 * 40], pad0[64];
    const long N = atol(argv[2]); long bad = 0, upd = 0, on = 0, off = 0, rep = 0, slot5 = 0, fore = 0, resets = 0;
    const u32 five[2][4] = {{P(ref_000E29C0), P(ref_000E2C90), P(ref_000E2EA0), P(ref_004E1A90)}, {P(func_000E29C0), P(func_000E2C90), P(func_000E2EA0), P(func_004E1A90)}};
    const u32 usual[2][8] = {{P(ref_000E25C0), P(ref_000E2820), P(ref_000E2890), P(ref_000E28F0), P(ref_000E2960), 0, P(ref_000E29D0), P(ref_000E2B30)},
                             {P(func_000E25C0), P(func_000E2820), P(func_000E2890), P(func_000E28F0), P(func_000E2960), 0, P(func_000E29D0), P(func_000E2B30)}};
    for (long h = 0; h < N; h++) {
        const u32 cls = rnd() % 4, odd = rnd() % 8 ? 99 : rnd() % 6, n = rnd() % 33;
        for (int k = 0; k < 2; k++) { u32 *t = tab + 16 * k; t[0] = t[1] = 0; memcpy(t + 2, usual[k], 32); t[7] = five[k][cls]; if (odd < 6) t[2 + odd] = P(foreign); }
        for (u32 i = 0; i < n; i++) {
            u32 *r = rows + 7 * i; for (int j = 0; j < 7; j++) r[j] = mask();
            r[0] = rnd() % 16 == 0 ? word() : rnd() % 6 ? 1u << rnd() % 32 : rnd() % 3 == 0 ? 0x80000000u : rnd() % 2 ? 0x20 : 0x40;
            r[1] = rnd() % 3 ? 0 : rnd() % 8; r[2] = rnd() % 5 | (rnd() % 4) << 8 | rnd() << 16; r[6] = rnd() % 32 | rnd() << 8;
        }
        memcpy(rows0, rows, 28 * n);
        for (u32 i = 0; i < sizeof(world); i++) w[0].before[i] = rnd();
        for (int i = 0; i < 64; i++) pad[i] = word() & word();
        memcpy(&w[1], &w[0], sizeof(world)); memset(log_, 0, sizeof log_);
        if (h & 1) { bad += ref_000E1400(P(w[0].map), 0, 0, 0, 0, 0, 0, 0) - P(w[0].map) != func_000E1400(P(w[1].map), 0, 0, 0, 0, 0, 0, 0) - P(w[1].map); resets++; }
        for (int k = 0; k < 2; k++) { u32 *m = (u32 *)w[k].map; m[0x10C / 4] = P(rows); m[0x110 / 4] = n; }
        const u32 calm = rnd() % 4;
        for (int u = 0, U = 20 + rnd() % 120; u < U; u++, upd++) {
            /* buttons change seldom in most histories: held past the repeat steps 32, 36 ... */
            if (rnd() % (calm ? calm * 24 : 1) == 0) { pad[0] ^= mask(); if (rnd() % 4 == 0) pad[0] = rnd() % 2 ? 0 : word(); }
            if (rnd() % 4 == 0) pad[2] = pad[0] & word();
            if (rnd() % 8 == 0) { u8 *b = (u8 *)pad; b[0xD8] = rnd() % 3 ? rnd() : 0; b[0xE8] = rnd() % 3 ? rnd() : 0; b[0xD9] = rnd() % 3 ? 1u << rnd() % 8 : 0; b[0xE9] = rnd(); }
            pad[0x94 / 4 + rnd() % 17] = word();
            memcpy(pad0, pad, 256); const u32 old = *(u32 *)w[0].map;
            for (int k = 0; k < 2; k++) {
                u32 *m = (u32 *)w[k].map; who = k; m[0x114 / 4] = P(tab + 16 * k);
                (k ? func_000E2160 : ref_000E2160)(P(m), 0, P(pad), 0, 0, 0, 0, 0);
                if (m[0x114 / 4] != P(tab + 16 * k)) bad++;
                m[0x114 / 4] = 0;   /* the one word that differs by design */
            }
            const u32 *m = (u32 *)w[0].map; on += !!(m[0] & ~old); off += !!m[3]; rep += !!(m[4] & ~m[2]);
            if (memcmp(&w[0], &w[1], sizeof(world)) || memcmp(pad0, pad, 256) || memcmp(rows0, rows, 28 * n) || memcmp(log_[0], log_[1], 16)) {
                if (bad++ < 5) for (u32 i = 0; i < sizeof(world); i += 4) { const u32 a = *(u32 *)((u8 *)&w[0] + i), b = *(u32 *)((u8 *)&w[1] + i);
                    if (a != b) printf("history %ld update %d map+%X: %08X, native %08X\n", h, u, i - 64, a, b); }
                break;
            }
        }
        for (u32 i = 0; i < n; i++) slot5 += rows[7 * i + 1] == 5;
        fore += log_[0][0];
    }
    printf("test_padmap: %ld histories (%ld after a reset), %ld updates, with a press %ld, a release %ld, a repeat %ld; rows of kind 5 %ld, calls of a foreign handler %ld: %ld differ\n",
           N, resets, upd, on, off, rep, slot5, fore, bad);
    return bad != 0;
}
