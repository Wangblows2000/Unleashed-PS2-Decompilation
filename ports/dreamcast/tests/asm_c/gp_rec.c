/* A register's new value waits for the next tag that draws, and goes again if the old one comes back: every draw (a mesh, a packet, a program start) and the end of the chain
 * print the registers that changed since the last one, whenever and however often they were written.
 * (runs of kind "mat" also call the material set-ups 0x52AF30 / 0x5246B0 with their texture part, dc_nnmat.c and dc_nntex.c: the packet build against records from the
 * set-up itself, whose order among constants is free: there the constants are printed that way too)
 * see gp_rec.sh: random calls of the packet builders, then the chain walked to the list of what it does, on stdout */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "dc_gspacket.h"
#include "dc_nnmesh.h"
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define G 0x008A4260u
uint32_t __wrap_func_00536390(uint32_t), __wrap_func_005363A0(uint32_t), __wrap_func_00536410(uint32_t), __wrap_func_00536960(uint32_t, uint32_t, uint32_t), dc_gp_mvp(uint32_t, uint32_t), __wrap_func_00538210(uint32_t), __wrap_func_00536B00(uint32_t), __wrap_func_00537220(uint32_t, uint32_t, uint32_t), __wrap_func_00537210(uint32_t), __wrap_func_000DF3A0(uint32_t),
    __wrap_func_00528A10(uint32_t), __wrap_func_00527CE0(float, float, float), dc_gp_reg0(uint32_t), __wrap_func_005371F0(void), __wrap_func_00523B80(void), __wrap_func_00523060(uint32_t), __wrap_func_005380D0(uint32_t), __wrap_func_00537960(uint32_t, uint32_t);
uint32_t __real_func_00522E50(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t __real_func_00528A10(uint32_t a) { abort(); } uint32_t __real_func_0052CF60(uint32_t a) { abort(); }
uint32_t __real_func_004E4930(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t __real_func_004E5E40(uint32_t a) { abort(); } uint32_t func_00222AB0(uint32_t a) { abort(); }
uint32_t func_00537AE0(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t func_005184C0(uint32_t d, uint32_t a, uint32_t b) { for (uint32_t i = 0; i < 64; i += 4) W(d + i) = W(a + i) * 3 + W(b + i); return d; } void *mips_resolve(uint32_t a) { abort(); }
float dc_vu0_vf[32][4]; void dc_gp_flush(void); uint32_t __real_func_00537650(uint32_t a, uint32_t b) { abort(); }
static uint64_t rs; static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static const uint8_t at[0x50] = GP_REG_AT; static uint64_t gs[0x50]; static uint8_t gk[0x50];
/* what a write changes (the registers gs_pvr.c drops equal values of): the same value again and TEXFLUSH are nothing */
static int mrun; static uint64_t shown[0x50]; static uint8_t sk[0x50]; static uint32_t vm[1024][4], vs[1024][4]; static uint8_t vk[1024];
static void draw(void) {   /* a run with materials: what this draw sees */
    for (uint32_t r = 0; r < 0x50; r++) if (gk[r] && (!sk[r] || shown[r] != gs[r])) { printf("at draw: reg %02x %016llx\n", r, (unsigned long long)gs[r]); sk[r] = 1; shown[r] = gs[r]; }
    if (mrun) for (uint32_t a = 0; a < 1024; a++) if (vk[a] == 1 && memcmp(vm[a], vs[a], 16)) { printf("at draw: vu %03x %08x %08x %08x %08x\n", a, vm[a][0], vm[a][1], vm[a][2], vm[a][3]); memcpy(vs[a], vm[a], 16); }
}
static void vu(uint32_t a, uint32_t q, uint32_t n) { for (uint32_t i = 0; i < n; i++) { memcpy(vm[a + i], (void *)(uintptr_t)(q + 16 * i), 16); vk[a + i] = 1; } }
static void ad(uint32_t r, uint64_t v) {
    if (r == 0x3F) return;
    if (r < 0x50 && (at[r] || r == 0x1B)) { if (gk[r] && gs[r] == v) return; gk[r] = 1; gs[r] = v; }
    if (r - 0x16 < 2) { const uint64_t m = 0x3Full << 20 | ~0ull << 37; gs[r - 0x10] = (gs[r - 0x10] & ~m) | (v & m); }   /* TEX2: a part of TEX0 */
    if (r >= 0x50 || !(at[r] || r == 0x1B)) printf("reg %02x %016llx\n", r, (unsigned long long)v);
}
static int kept(uint32_t sum, uint32_t which) {
    uint32_t x = 0;
    for (uint32_t i = 0; i < GP_REGS; i++) if (which >> i & 1) for (uint32_t r = 0; r < 0x50; r++) if (at[r] == i + 1) x = GP_SUM(x, (uint32_t)gs[r], (uint32_t)(gs[r] >> 32));
    return x == sum;
}
static void packet(uint32_t p, uint32_t q) {
    const uint32_t n = W(p) & 0x7FFF;
    if (W(p + 4) != 0x10000000u || W(p + 8) != 0xE || n + 1 != q) draw();
    if (W(p + 4) != 0x10000000u || W(p + 8) != 0xE || n + 1 != q) { for (uint32_t i = 0; i < q; i += (W(p + 16 * i) & 0x7FFF) * (W(p + 16 * i + 4) >> 28) + 1) if (W(p + 16 * i + 8) != 0x412) { memset(gk, 0, sizeof gk); memset(sk, 0, sizeof sk); break; }   /* it may have set any register: what comes next must be sent, equal or not */ printf("packet"); for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", W(p + 4 * i)); puts(""); return; }
    for (uint32_t i = 1; i <= n; i++) ad(W(p + 16 * i + 8), W(p + 16 * i) | (uint64_t)W(p + 16 * i + 4) << 32);
}
static void code0(uint32_t c) { if (c && c >> 24 != 0x11) printf("code %08x\n", c); }
uint32_t __wrap_func_0052AF30(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float), __wrap_func_005246B0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
uint32_t func_00531770(uint32_t a) { abort(); } uint32_t func_00529DB0(uint32_t a) { return 0; } uint32_t func_00529C50(float a, float b, float c, float d) { return 0; } uint32_t func_00520B00(uint32_t a) { return 0; }
uint32_t __wrap_func_00528130(uint32_t), __wrap_func_00527F50(uint32_t, uint32_t, uint32_t, uint32_t), __wrap_func_00527EB0(uint32_t);
uint32_t func_00524A50(uint32_t a) { return 0; }
uint32_t func_0052A450(uint32_t a, uint32_t b) { const uint32_t i = W(0x00873D44u), e = W(0x00873D40u) + 16 * i; W(e + 0x10) = W(a); W(e + 0x14) = 0; W(e + 0x18) = 6; W(e + 0x1C) = 0; W(0x00873D44u) = i + 1; return 0; }
/* the upload callback: a call tag for the picture, sometimes another slot, a failure, a TEXFLUSH, or a tag nobody has announced */
static uint32_t up(uint32_t slot) {
    const uint32_t e = W(slot), id = (e - 0x00B80000u) / 80, k = W(0x00B7F000u) = W(0x00B7F000u) * 1103515245u + 12345u;
    __wrap_func_00537210(e);
    if (id == 3) return -1u;
    if (id == 4) W(slot) = e + 80;
    if (id == 5 && k >> 20 & 1) { const uint32_t c = G + 64 * *(uint16_t *)(uintptr_t)(G + 4), t = W(c + 0x24); const uint32_t q = 0x00B7F100u;
        W(q) = 0x8001; W(q + 4) = 0x10000000u; W(q + 8) = 0xE; W(q + 12) = 0; W(q + 16) = 0x7F; W(q + 20) = 0; W(q + 24) = 0x14; W(q + 28) = 0;   /* (it sets TEX1) */
        W(t) = 0x30000002u; W(t + 4) = q; W(t + 8) = 0; W(t + 12) = 0x51000002u; W(c + 0x24) = t + 16; W(c + 0x3C)++; }
    return 1 + (k >> 16 & 1);
}
void *dc_ic_miss_w(void *ic, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { return (void *)up; }
static void material(uint32_t s) {   /* object s, its block, the material: eight kinds, mostly as they were */
    const uint32_t i = rnd(8), bl = 0x00B70000u + 0x200 * i, m = bl + 0x100, o = s;
    if (!W(m + 0x3C) || !rnd(4)) {
        for (uint32_t k = 0; k < 16; k++) if (!rnd(3) || !W(m + 0x3C)) W(m + 4 * k) = 0x3F000000u + rnd(4);
        W(bl) = rnd(9) ? 0x400 : 0x800; W(bl + 4) = m; W(m + 0x3C) = 0x5000D + rnd(3); W(m + 0x40) = (rnd(12) ? 0 : 8) | (rnd(3) ? 0 : 0x10000) | (rnd(9) ? 0 : 0x20) | (rnd(9) ? 0 : 0x1000000);
        W(m + 0x44) = rnd(8) ? 0x10 : 0; W(m + 0x48) = 0x44 | rnd(3) << 16;
        W(m + 0x50) = (rnd(4) ? 1 : 0x12) | (rnd(5) ? 0x20000000u : 0) | (rnd(8) ? 0 : 0x2000) | rnd(2) << 6; W(m + 0x54) = rnd(3) | rnd(8) << 16; W(m + 0x58) = rnd(3) << 24; W(m + 0x5C) = 0x3F000000u; W(m + 0x60) = rnd(3) ? 0x800080 : 0x7F0080;
        W(m + 0x64) = rnd(4) | rnd(3) << 16; W(m + 0x68) = 0x00200010u; W(m + 0x6C) = 0x00400030u; W(m + 0xB0) = 0; W(m + 0xB4) = 0; W(m + 0xB8) = 0x44; W(m + 0xC0) = 1;
    }
    W(o) = rnd(2); W(o + 4) = 7; W(o + 0x1C) = bl; W(o + 0x34) = 0; W(o + 0x38) = !rnd(4);
    if (!rnd(6)) W(0x0089C914u) = rnd(2);
    if (!rnd(6)) W(0x0089EE10u) = 0;
    (rnd(2) ? __wrap_func_0052AF30 : __wrap_func_005246B0)(o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    if (!rnd(3)) switch (rnd(3)) {     /* a draw mode */
    case 0: __wrap_func_00528130(rnd(4)); break;
    case 1: __wrap_func_00527F50(rnd(2), rnd(8), rnd(3), rnd(4)); break;
    default: __wrap_func_00527EB0(rnd(2)); break;
    }
}
int main(int argc, char **argv);
static int run_all(void);
#include <ucontext.h>
static ucontext_t u0, u1; static int rc; static void tramp(void) { rc = run_all(); }
int main(int argc, char **argv) {   /* on a stack below 4 GB: blocks on it go to the builders by address */
    void *const st = mmap((void *)0x40000000, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); if (st == MAP_FAILED) return 2;
    getcontext(&u1); u1.uc_stack.ss_sp = st; u1.uc_stack.ss_size = 1 << 20; u1.uc_link = &u0; makecontext(&u1, tramp, 0); swapcontext(&u0, &u1); return rc;
}
static int run_all(void) {
    const int fd = memfd_create("m", 0); const uint32_t lo = 0x00700000, sz = 0x00800000; ftruncate(fd, sz);
    if (mmap((void *)(uintptr_t)lo, sz, 3, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED || mmap((void *)(uintptr_t)(lo | 0x30000000u), sz, 3, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED) return 2;
    static const uint8_t regs[] = { 0x3F, 0x3D, 0x47, 0x47, 0x4E, 0x4E, 0x1A, 0x1B, 0x42, 0x06, 0x14, 0x40, 0x49, 0x00, 0x50, 0x53, 0x3B, 0x18, 0x4C, 0x08, 0x61, 0x48, 0x4F, 0x4B, 0x16, 0x07, 0x09, 0x15, 0x43, 0x19, 0x41, 0x4D };
    static const uint8_t mat[4][8] = { { 0x42, 0x47, 0x4E, 0x3B, 0x14, 0x06 }, { 0x42, 0x47, 0x4E, 0x3B, 0x08, 0x14, 0x06 }, { 0x42, 0x3B, 0x14, 0x06, 0x08, 0x1B, 0x47, 0x4E }, { 0x4C, 0x4E, 0x18, 0x40 } }, matn[4] = { 6, 7, 8, 4 };   /* the game's */
    static const uint8_t ok[] = { 0x14, 0x15, 0x18, 0x19, 0x1A, 0x1B, 0x3B, 0x3D, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x47, 0x48, 0x4C, 0x4D, 0x4E, 0x4F, 0x06, 0x07, 0x08, 0x09 };   /* what a record may name */
    uint32_t nt = 0, nr = 0, nc = 0, nk = 0, nm = 0, ng = 0;
    for (uint32_t run = 0; run < 3000; run++) {
        rs = run + 77; memset((void *)(uintptr_t)lo, 0, sz); dc_gp_at = 0; mrun = run % 3 == 2;
        memset(sk, 0, sizeof sk); memset(vk, 0, sizeof vk); memset(vs, 0, sizeof vs);
        W(0x00873CC8u) = 0x00B7E000u; W(0x00B7E004u) = 0x00B80000u; W(0x00873D48u) = 0x00123450u; W(0x0089C964u) = ~0u; W(0x00873E24u) = 0x20; W(0x00768C88u) = 0x31000118u; W(0x00768C90u) = 0x31000118u; W(0x00768C94u) = 1; W(0x0089C6A0u) = 5;
        for (uint32_t i = 0; i < 10; i++) for (uint32_t j = 4; j < 20; j++) W(0x00B80000u + 80 * i + 4 * j) = j == 19 ? rnd(2) << 12 : j == 4 ? rnd(3) << 2 | 0x20 : j & 1 ? 0x20000000u + rnd(3) : 0x1000 * i + j;   /* a new chain: as the kick does */
        uint32_t c = G + 64 * rnd(2); const uint32_t c1st = c, T = 0x00900000, B = 0x00A00000, S = 0x00B00000;
        W(0x00873F48u) = G; W(G) = 2; W(G + 4) = (c != G); W(c + 0x24) = T; uint32_t un = !rnd(8);
#ifdef DC_NOSTATS
        un = 0;   /* off 64 bytes the slow way keeps no constants, so the two builds would leave out different ones; the statistics pair has these starts */
#endif
        W(c + 0x2C) = B + 16 * un;
        const uint32_t cb = 2 * G + 64 - c, sw = rnd(3) ? ~0u : rnd(30), kick = rnd(2);   /* a third of the runs change to the other channel before call sw: behind a kick, as the game does, or with values waiting */
        W(cb + 0x24) = T + 0x80000; W(cb + 0x2C) = B + 0x80000;
        W(0x00873E80u) = 0x0089EB40u; W(0x0076BA1Cu) = 0x3F800000u;
        const uint32_t odd = !rnd(6);      /* the end packet of the textures: TEXFLUSH, or another one */
        W(0x0089EB40u) = 0x8001 + (odd && rnd(2)); W(0x0089EB44u) = 0x10000000u; W(0x0089EB48u) = 0xE; W(0x0089EB58u) = odd ? 0x3D : 0x3F; W(0x0089EB68u) = 0x47;
        for (uint32_t i = 0; i < 64; i++) W(S + 0x4000 + 4 * i) = rnd(1u << 31);
        for (uint32_t k = 0, n = 1 + rnd(40); k < n; k++) {
            const uint32_t s = S + 0x100 * k;
            if (k == sw) { if (kick) dc_gp_flush(); c = cb; W(G + 4) = (c != G); }
            if (mrun && rnd(3)) { if (W(c + 0x48) != 0x11000000u) W(c + 0x48) = 0; material(s); continue; }
            switch (rnd(14)) {
            case 0: case 1: case 2: {
                const uint32_t m = 1 + rnd(rnd(3) ? 2 : 6), r = regs[rnd(sizeof regs)], v = rnd(4) ? 0x5000D : rnd(1u << 31), hi = rnd(3) ? rnd(3) : rnd(1024);
                W(s) = m | (rnd(2) ? 0x8000 : 0); W(s + 4) = rnd(12) ? 0x10000000u : 0x10004000u; W(s + 8) = 0xE;
                for (uint32_t i = 0; i < m; i++) { W(s + 16 + 16 * i) = v ^ !rnd(12); W(s + 20 + 16 * i) = hi ^ !rnd(12); W(s + 24 + 16 * i) = r + (rnd(12) ? i : 0); }
                __wrap_func_00538210(s); break; }
            case 3: {            /* constants at every address the game sends to, mostly the words sent last */
                const uint32_t j = rnd(5), q = S + 0x4000 + 0x100 * j;
                if (!rnd(3)) W(q + 4 * rnd(16)) = rnd(5);
                if (j == 0) __wrap_func_00536B00(q); else if (j == 1) __wrap_func_00536390(q); else if (j == 2) __wrap_func_005363A0(q); else if (j == 3) __wrap_func_00536410(q);
                else if (rnd(2)) __wrap_func_00536960(rnd(0x300), q, rnd(9) ? 1 + rnd(40) : 230 + rnd(60)); else dc_gp_mvp(q, S + 0x4000);
                break; }
            case 4: __wrap_func_00537220(S + 0x4000, 4, rnd(2)); break;
            case 5: for (uint32_t i = 0; i < 9; i++) W(s + 0xC + 4 * i) = 0; W(s) = rnd(5) != 0;
                    { float *f = (float *)(uintptr_t)(s + 0xC); const float z = rnd(3) * 0.25f; f[0] = z; f[1] = 0.5f; f[2] = 0.8f; f[4] = 0.1f; f[5] = 0.7f; f[6] = 1.0f; f[7] = 100.0f + z; } __wrap_func_000DF3A0(s); break;
            case 6: W(s) = rnd(rnd(2) ? 4 : 12); W(s + 0xC) = s + 0x20; for (uint32_t i = 0; i < 12; i++) W(s + 0x20 + 4 * i) = S + 0x5000 + 0x100 * rnd(5); __wrap_func_00528A10(s); break;
            case 7: __wrap_func_00527CE0(rnd(5) * 0.25f, 0.5f, 1.0f); break;
            case 9: case 10: {   /* a material: mostly what the last one had */
                const uint32_t i = rnd(4), m = matn[i];
                W(s) = 0x8000 | m; W(s + 4) = 0x10000000u; W(s + 8) = 0xE;
                for (uint32_t j = 0; j < m; j++) { const uint32_t r = mat[i][j], x = rnd(r == 6 ? 2 : 9) ? 0 : 1 + rnd(3); W(s + 16 + 16 * j) = r * 77 + x; W(s + 20 + 16 * j) = r == 6 ? 0x20000000u + x : x == 3; W(s + 24 + 16 * j) = r; }
                __wrap_func_00538210(s); break; }
            case 12: {           /* the registers marked in a shadow set, now and then one that only a packet can hold */
                const uint32_t i = rnd(2), at = 0x008A4350u + 0x160 * i;
                for (uint32_t j = 0; j < 8; j++) if (rnd(4)) { const uint32_t w = at + 16 * (2 * j + i); W(w) = rnd(4) ? 0x5000D : rnd(1u << 31); W(w + 4) = rnd(3) ? 0xA0000005u : rnd(1u << 31) * 2;
                                                               W(w + 8) = rnd(40) ? mat[2][j] + (i && mat[2][j] != 0x1B && mat[2][j] != 0x3B) : regs[rnd(sizeof regs)]; }
                __wrap_func_005380D0(i);
                for (uint32_t j = 0; j < 22; j++) if (W(at + 16 * j + 8) | W(at + 16 * j + 12)) { puts("a mark is left"); return 1; }
                break; }
            case 13: if (!rnd(3)) W(c + 0x48) = 0x13000000u; break;   /* a code that does something waits */
            case 11: {           /* a packet the game fills: one to four tags of vertices, or a tag with registers among them */
                const uint32_t g = G, nt = rnd(2) ? 1 : 1 + rnd(4), at = rnd(4) ? ~0u : rnd(nt); uint32_t d = __wrap_func_00537960(g, 0);
                for (uint32_t t = 0; t < nt; t++) {
                    const uint32_t bad = t == at, m = 1 + rnd(3), l = m * (bad ? 2 : 3);
                    W(d) = 0x8000 | m; W(d + 4) = (bad ? 2u : 3u) << 28; W(d + 8) = bad ? 0x6E : 0x412; W(d + 12) = 0;
                    for (uint32_t i = 0; i < l; i++) { W(d + 16 + 16 * i) = rnd(9); W(d + 20 + 16 * i) = rnd(3); W(d + 24 + 16 * i) = 0x47; W(d + 28 + 16 * i) = 0; }
                    d += 16 + 16 * l;
                }
                extern uint32_t __wrap_func_00537B60(uint32_t, uint32_t); __wrap_func_00537B60(g, d); break; }
            default: switch (rnd(4)) {
                case 0: dc_gp_reg0(0x1A); break;
                case 1: __wrap_func_005371F0(); break;
                case 2: __wrap_func_00523B80(); break;
                default: W(0x0089C934u) = 0x1C000u; W(s + 4) = s + 0x20; W(s + 0x20) = 0; W(s + 0x24) = 4; W(s + 0x28) = S + 0x4000; __wrap_func_00523060(s);         /* a mesh */
                    if (rnd(2)) {          /* and others behind it that differ in registers alone (GP_CALL_NEXT), one behind the other in one tag, or something between them */
                        extern uint32_t dc_gp_kick_next(uint32_t, uint32_t);
                        for (uint32_t j = rnd(12); j; j--) {
                            const uint32_t u = S + 0x6000 + 0x40 * rnd(4), v = s + 0x40;
                            if (!W(u)) { W(u) = DC_NM1_MAGIC; W(u + 4) = 16; for (uint32_t i = 2; i < 16; i++) W(u + 4 * i) = rnd(9); }
                            if (rnd(4)) { static const uint8_t R[] = { 0x06, 0x06, 0x14, 0x08, 0x1B }; const uint32_t m = 1 + rnd(3); W(v) = 0x8000 | m; W(v + 4) = 0x10000000u; W(v + 8) = 0xE;
                                for (uint32_t i = 0; i < m; i++) { const uint32_t r = R[rnd(5)]; W(v + 16 + 16 * i) = r * 77 + rnd(3); W(v + 20 + 16 * i) = r == 6 ? 0x20000000u + rnd(2) : 0; W(v + 24 + 16 * i) = r; }
                                __wrap_func_00538210(v); }
                            if (!rnd(9)) __wrap_func_00536390(S + 0x4100);                          /* constants between them */
                            if (!rnd(12)) __wrap_func_00537220(S + 0x4000, 4, rnd(2));              /* a packet */
                            if (!rnd(12)) W(c + 0x48) = 0x13000000u;                                /* a code that does something waits */
                            W(s + 0x20) = 0; W(s + 0x24) = 4; W(s + 0x28) = u; dc_gp_kick_next(s, rnd(9) ? GP_CALL_NEXT : GP_CALL_NEXTM);
                        }
                    }
                    break;
                } break;
            }
        }
        dc_gp_flush();                       /* 0x537650 */
        for (uint32_t part = 0; part <= (c != c1st); part++) {   /* the chain of each channel; the second one with nothing known of the first */
        const uint32_t ch = part ? c : c1st, t0 = part ? T + 0x80000 : T, e = W(ch + 0x24);
        if (part) { un = 0; memset(sk, 0, sizeof sk); }
        if (W(ch + 0x3C) * 16 != e - t0) { printf("run %u: tag count\n", run); return 1; }
        printf("run %u open %u kind %u\n", run, W(ch + 0x44), W(ch + 0x44) ? W(G + 0x10) & 0 : 0);
        memset(gk, 0, sizeof gk);
        for (uint32_t t = t0; t < e; t += 16) {
            const uint32_t q = W(t) & 0xFFFF, id = W(t) >> 28, a = W(t + 4), c0 = W(t + 8) >> 24 == 0x11 ? 0x11000000u : W(t + 8); /* (test builds: a sum in a material's FLUSH) */ uint32_t c1 = W(t + 12);
            nt++;
            if (c0 & 0x80FFFFFFu || !(0xB00C1u >> (c0 >> 24) & 1)) { printf("first code %08x\n", c0); return 1; }
            code0(c0);
            if (c1 >> 24 == 0x08) { if (id != 3 || q) return 1; nr++; for (uint32_t k = 0; k <= (c1 >> 8 & 1); k++) if (!memchr(ok, (c1 & 0xFF) + k, sizeof ok)) { printf("record of register %02x\n", (c1 & 0xFF) + k); return 1; } else ad((c1 & 0xFF) + k, (uint64_t)(c1 >> 16 & 0xFF) << 32 | a); }
            else if (c1 >> 24 == 0x09) { nr++; if (id != 3 || !memchr(ok, q >> 8, sizeof ok)) return 1; ad(q >> 8, (uint64_t)((q & 0xFF) << 24 | (c1 & 0xFFFFFF)) << 32 | a); }
            else if (c1 >> 24 == 0x0A) { nc++; if (id != 3 || q || !kept(a, c1 & 0xFFFFFF)) { printf("run %u: kept registers differ\n", run); return 1; } }
            else if (id == 3 && !q && !c1 && c0) ;                    /* the waiting code alone */
            else if (id == 5) printf("call %08x\n", a);
            else if (c1 >> 24 == GP_TEX_CODE) { const uint32_t n = c1 & 0xFFFF; if (id != 1 || a || n < 2 || q != (n + 3) / 4) return 1; nr++; for (uint32_t i = 0; i < n; i++) printf("call %08x\n", W(t + 16 + 4 * i)); t += 16 * q; }
            else if (c1 >> 24 == GP_REGS_CODE) {                      /* registers together, by place */
                static const uint8_t at[0x50] = GP_REG_AT; uint32_t v = t + 16, n = 0;
                if (id != 1 || a || c1 >> 22 & 3) return 1;
                nr++;
                for (uint32_t k = 0; k <= GP_REGS; k++) if (c1 >> k & 1) { uint32_t r = 0x1B; for (uint32_t x = 0; x < 0x50; x++) if (at[x] == k + 1) r = x;
                    if (!memchr(ok, r, sizeof ok)) return 1; ad(r, (uint64_t)W(v + 4) << 32 | W(v)); v += 8; n++; }
                if (n < 2 || q != (n + 1) / 2) return 1; t += 16 * q; }
            else if (c1 >> 24 == GP_MESHES_CODE) {                    /* meshes with registers in front of each: as the registers, a program start and the mesh, each */
                static const uint8_t at[0x50] = GP_REG_AT; uint32_t v = t + 16, n = c1 & 0xFFFF;
                if (id != 1 || a || !n || (c0 && c0 != 0x11000000u)) return 1;
                nr++; nm += n; ng++;
                for (; n; n--) {
                    const uint32_t p = W(v), h = W(v + 4), *const nx = gp_mesh_next((const uint32_t *)(uintptr_t)v); v += 8;
                    if (p >> 22 & 0x1FF || !dc_nnmesh_is((const uint32_t *)(uintptr_t)h, 16)) return 1;
                    for (uint32_t k = 0; k <= GP_REGS; k++) if (p >> k & 1) { uint32_t r = 0x1B; for (uint32_t x = 0; x < 0x50; x++) if (at[x] == k + 1) r = x;
                        if (!memchr(ok, r, sizeof ok)) return 1; ad(r, (uint64_t)W(v + 4) << 32 | W(v)); v += 8; }
                    if (p >> 31) { nc++; if (!kept(W(v + 4), W(v))) { printf("run %u: kept registers differ in a run of meshes\n", run); return 1; } v += 8; }
                    if ((uint32_t)(uintptr_t)nx != v) return 1;
                    draw(); puts("ref 1 code 00000000 03000000 02000200 14000000 00000000"); gk[0x1B] = sk[0x1B] = 0; draw();
                    printf("ref 4 code 00000000"); for (uint32_t i = 0; i < 16; i++) printf(" %08x", W(h + 4 * i)); puts(""); }
                if (((v + 15) & ~15u) != t + 16 + 16 * q || (v & 8 && (W(v) | W(v + 4)))) return 1;
                t += 16 * q; }
            else if (c1 >> 24 == 0x51) { if ((c1 & 0xFFFF) != q) return 1; packet(a, q); }
            else if (c1 >> 24 == GP_CONST_CODE) {                     /* constants: as the packet with STCYCL and UNPACK in front */
                nk++;
                if (id != 3 || q != (c1 >> 16 & 0xFF) || !q || c1 & 0x7C00 || (c1 & 0x3FF) + q > 0x400 || a & 63) { printf("constants %08x\n", c1); return 1; }
                if (mrun) { vu(c1 & 0x3FF, a, q); continue; }
                printf("ref %u code 00000000 01000404 %08x 00000000 %08x", q + 1, c1 & GP_CONST_SAME && !un ? GP_SAME : 0, 0x6C000000u | (c1 & 0xFF03FF));
                for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", W(a + 4 * i)); puts(""); }
            else {
                   if (c1 >> 24 == 0x0B) {                               /* a program start or a mask, then the data: as the packet and a tag of the data */
                        if (id != 3 || c1 & (c1 & 1 ? 0xFFFFF0 : 0xFFFFF8) || (c1 & 7 & (c1 & 7) - 1)) return 1;
                       if (!(c1 & 1)) draw(); puts(c1 & 1 ? "ref 1 code 00000000 20000000 00000000 00000000 00000000" : "ref 1 code 00000000 03000000 02000200 14000000 00000000"); if (!(c1 & 1)) gk[0x1B] = sk[0x1B] = 0;   /* (the program sends PRMODE) */
                       nr++; if (!q) continue; c1 = 0; }
                   if (mrun && q && W(a) == 0x01000404u && W(a + 12) >> 24 == 0x6C && (W(a + 12) >> 16 & 0xFF) == q - 1) { vu(W(a + 12) & 0x3FF, a + 16, q - 1); continue; }   /* the packet of constants */
                   if (mrun && c1 >> 24 == 0x6C) { vu(c1 & 0x3FF, a, q); continue; }
                   const int mask = q == 1 && W(a) == 0x20000000u;
                   if (!mask && W(a) != 0x01000404u) draw();
                   if (q == 1 && W(a + 8) == 0x14000000u) gk[0x1B] = sk[0x1B] = 0;
                   printf("ref %u code %08x", q, c1); /* the mark "VU1 has these already": a start off 64 bytes (the game has none) is aligned by the first packet, not by a record, and until then the slow way marks nothing */
                   for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", un && i == 1 && W(a + 4) == 0x5A4D ? 0 : W(a + 4 * i)); puts(""); }
        }
        code0(W(ch + 0x48)); draw();
        }
    }
    fprintf(stderr, "%u tags, %u records, %u comparisons, %u constants, %u meshes in %u runs\n", nt, nr, nc, nk, nm, ng);
    return 0;
}
