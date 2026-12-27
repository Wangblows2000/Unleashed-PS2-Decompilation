/* see gp_rec.sh: random calls of the packet builders, then the chain walked to the list of what it does, on stdout */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "dc_gspacket.h"
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define G 0x008A4260u
uint32_t __wrap_func_00536390(uint32_t), __wrap_func_005363A0(uint32_t), __wrap_func_00536410(uint32_t), __wrap_func_00536960(uint32_t, uint32_t, uint32_t), dc_gp_mvp(uint32_t, uint32_t), __wrap_func_00538210(uint32_t), __wrap_func_00536B00(uint32_t), __wrap_func_00537220(uint32_t, uint32_t, uint32_t), __wrap_func_00537210(uint32_t), __wrap_func_000DF3A0(uint32_t),
    __wrap_func_00528A10(uint32_t), __wrap_func_00527CE0(float, float, float), dc_gp_reg0(uint32_t), __wrap_func_005371F0(void), __wrap_func_00523B80(void), __wrap_func_00523060(uint32_t), __wrap_func_005380D0(uint32_t), __wrap_func_00537960(uint32_t, uint32_t);
uint32_t __real_func_00522E50(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t __real_func_00528A10(uint32_t a) { abort(); } uint32_t __real_func_0052CF60(uint32_t a) { abort(); }
uint32_t __real_func_004E4930(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t __real_func_004E5E40(uint32_t a) { abort(); } uint32_t func_00222AB0(uint32_t a) { abort(); }
uint32_t func_00537AE0(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t func_005184C0(uint32_t d, uint32_t a, uint32_t b) { for (uint32_t i = 0; i < 64; i += 4) W(d + i) = W(a + i) * 3 + W(b + i); return d; } void *mips_resolve(uint32_t a) { abort(); }
float dc_vu0_vf[32][4];
static uint64_t rs; static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static const uint8_t at[0x50] = GP_REG_AT; static uint64_t gs[0x50]; static uint8_t gk[0x50];
/* what a write changes (the registers gs_pvr.c drops equal values of): the same value again and TEXFLUSH are nothing */
static void ad(uint32_t r, uint64_t v) {
    if (r == 0x3F) return;
    if (r < 0x50 && (at[r] || r == 0x1B)) { if (gk[r] && gs[r] == v) return; gk[r] = 1; gs[r] = v; }
    if (r - 0x16 < 2) { const uint64_t m = 0x3Full << 20 | ~0ull << 37; gs[r - 0x10] = (gs[r - 0x10] & ~m) | (v & m); }   /* TEX2: a part of TEX0 */
    printf("reg %02x %016llx\n", r, (unsigned long long)v);
}
static int kept(uint32_t sum, uint32_t which) {
    uint32_t x = 0;
    for (uint32_t i = 0; i < GP_REGS; i++) if (which >> i & 1) for (uint32_t r = 0; r < 0x50; r++) if (at[r] == i + 1) x = GP_SUM(x, (uint32_t)gs[r], (uint32_t)(gs[r] >> 32));
    return x == sum;
}
static void packet(uint32_t p, uint32_t q) {
    const uint32_t n = W(p) & 0x7FFF;
    if (W(p + 4) != 0x10000000u || W(p + 8) != 0xE || n + 1 != q) { for (uint32_t i = 0; i < q; i += (W(p + 16 * i) & 0x7FFF) * (W(p + 16 * i + 4) >> 28) + 1) if (W(p + 16 * i + 8) != 0x412) { memset(gk, 0, sizeof gk); break; }   /* it may have set any register */ printf("packet"); for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", W(p + 4 * i)); puts(""); return; }
    for (uint32_t i = 1; i <= n; i++) ad(W(p + 16 * i + 8), W(p + 16 * i) | (uint64_t)W(p + 16 * i + 4) << 32);
}
static void code0(uint32_t c) { if (c && c >> 24 != 0x11) printf("code %08x\n", c); }
int main(int argc, char **argv) {
    const int fd = memfd_create("m", 0); const uint32_t lo = 0x00700000, sz = 0x00800000; ftruncate(fd, sz);
    if (mmap((void *)(uintptr_t)lo, sz, 3, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED || mmap((void *)(uintptr_t)(lo | 0x30000000u), sz, 3, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED) return 2;
    static const uint8_t regs[] = { 0x3F, 0x3D, 0x47, 0x47, 0x4E, 0x4E, 0x1A, 0x1B, 0x42, 0x06, 0x14, 0x40, 0x49, 0x00, 0x50, 0x53, 0x3B, 0x18, 0x4C, 0x08, 0x61, 0x48, 0x4F, 0x4B, 0x16, 0x07, 0x09, 0x15, 0x43, 0x19, 0x41, 0x4D };
    static const uint8_t mat[4][8] = { { 0x42, 0x47, 0x4E, 0x3B, 0x14, 0x06 }, { 0x42, 0x47, 0x4E, 0x3B, 0x08, 0x14, 0x06 }, { 0x42, 0x3B, 0x14, 0x06, 0x08, 0x1B, 0x47, 0x4E }, { 0x4C, 0x4E, 0x18, 0x40 } }, matn[4] = { 6, 7, 8, 4 };   /* the game's */
    static const uint8_t ok[] = { 0x14, 0x15, 0x18, 0x19, 0x1A, 0x1B, 0x3B, 0x3D, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x47, 0x48, 0x4C, 0x4D, 0x4E, 0x4F, 0x06, 0x07, 0x08, 0x09 };   /* what a record may name */
    uint32_t nt = 0, nr = 0, nc = 0, nk = 0;
    for (uint32_t run = 0; run < 3000; run++) {
        rs = run + 77; memset((void *)(uintptr_t)lo, 0, sz); dc_gp_at = 0;   /* a new chain: as the kick does */
        const uint32_t c = G + 64 * rnd(2), T = 0x00900000, B = 0x00A00000, S = 0x00B00000;
        W(0x00873F48u) = G; W(G) = 2; W(G + 4) = (c != G); W(c + 0x24) = T; uint32_t un = !rnd(8);
#ifdef DC_NOSTATS
        un = 0;   /* off 64 bytes the slow way keeps no constants, so the two builds would leave out different ones; the statistics pair has these starts */
#endif
        W(c + 0x2C) = B + 16 * un;
        W(0x00873E80u) = 0x0089EB40u; W(0x0076BA1Cu) = 0x3F800000u;
        const uint32_t odd = !rnd(6);      /* the end packet of the textures: TEXFLUSH, or another one */
        W(0x0089EB40u) = 0x8001 + (odd && rnd(2)); W(0x0089EB44u) = 0x10000000u; W(0x0089EB48u) = 0xE; W(0x0089EB58u) = odd ? 0x3D : 0x3F; W(0x0089EB68u) = 0x47;
        for (uint32_t i = 0; i < 64; i++) W(S + 0x4000 + 4 * i) = rnd(1u << 31);
        for (uint32_t k = 0, n = 1 + rnd(40); k < n; k++) {
            const uint32_t s = S + 0x100 * k;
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
            case 6: W(s) = rnd(4); W(s + 0xC) = s + 0x20; for (uint32_t i = 0; i < 4; i++) W(s + 0x20 + 4 * i) = S + 0x5000 + 0x100 * rnd(5); __wrap_func_00528A10(s); break;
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
                default: W(0x0089C934u) = 0x1C000u; W(s + 4) = s + 0x20; W(s + 0x20) = 0; W(s + 0x24) = 4; W(s + 0x28) = S + 0x4000; __wrap_func_00523060(s); break;   /* a mesh */
                } break;
            }
        }
        const uint32_t e = W(c + 0x24);
        if (W(c + 0x3C) * 16 != e - T) { printf("run %u: tag count\n", run); return 1; }
        printf("run %u open %u kind %u\n", run, W(c + 0x44), W(c + 0x44) ? W(G + 0x10) & 0 : 0);
        memset(gk, 0, sizeof gk);
        for (uint32_t t = T; t < e; t += 16) {
            const uint32_t q = W(t) & 0xFFFF, id = W(t) >> 28, a = W(t + 4), c0 = W(t + 8); uint32_t c1 = W(t + 12);
            nt++;
            if (c0 & 0x80FFFFFFu || !(0xB00C1u >> (c0 >> 24) & 1)) { printf("first code %08x\n", c0); return 1; }
            code0(c0);
            if (c1 >> 24 == 0x08) { if (id != 3 || q) return 1; nr++; for (uint32_t k = 0; k <= (c1 >> 8 & 1); k++) if (!memchr(ok, (c1 & 0xFF) + k, sizeof ok)) { printf("record of register %02x\n", (c1 & 0xFF) + k); return 1; } else ad((c1 & 0xFF) + k, (uint64_t)(c1 >> 16 & 0xFF) << 32 | a); }
            else if (c1 >> 24 == 0x09) { nr++; if (id != 3 || !memchr(ok, q >> 8, sizeof ok)) return 1; ad(q >> 8, (uint64_t)((q & 0xFF) << 24 | (c1 & 0xFFFFFF)) << 32 | a); }
            else if (c1 >> 24 == 0x0A) { nc++; if (id != 3 || q || !kept(a, c1 & 0xFFFFFF)) { printf("run %u: kept registers differ\n", run); return 1; } }
            else if (id == 3 && !q && !c1 && c0) ;                    /* the waiting code alone */
            else if (id == 5) printf("call %08x\n", a);
            else if (c1 >> 24 == 0x51) { if ((c1 & 0xFFFF) != q) return 1; packet(a, q); }
            else if (c1 >> 24 == GP_CONST_CODE) {                     /* constants: as the packet with STCYCL and UNPACK in front */
                nk++;
                if (id != 3 || q != (c1 >> 16 & 0xFF) || !q || c1 & 0x7C00 || (c1 & 0x3FF) + q > 0x400 || a & 63) { printf("constants %08x\n", c1); return 1; }
                printf("ref %u code 00000000 01000404 %08x 00000000 %08x", q + 1, c1 & GP_CONST_SAME && !un ? GP_SAME : 0, 0x6C000000u | (c1 & 0xFF03FF));
                for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", W(a + 4 * i)); puts(""); }
            else {
                   if (c1 >> 24 == 0x0B) {                               /* a program start or a mask, then the data: as the packet and a tag of the data */
                       if (id != 3 || c1 & 0xFFFFFE) return 1;
                       puts(c1 & 1 ? "ref 1 code 00000000 20000000 00000000 00000000 00000000" : "ref 1 code 00000000 03000000 02000200 14000000 00000000");
                       nr++; if (!q) continue; c1 = 0; }
                   printf("ref %u code %08x", q, c1); /* the mark "VU1 has these already": a start off 64 bytes (the game has none) is aligned by the first packet, not by a record, and until then the slow way marks nothing */
                   for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", un && i == 1 && W(a + 4) == 0x5A4D ? 0 : W(a + 4 * i)); puts(""); }
        }
        code0(W(c + 0x48));
    }
    fprintf(stderr, "%u tags, %u records, %u comparisons, %u constants\n", nt, nr, nc, nk);
    return 0;
}
