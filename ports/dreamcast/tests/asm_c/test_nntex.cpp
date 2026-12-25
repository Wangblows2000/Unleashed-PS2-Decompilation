/* Host part of tests/asm_c/test_nntex.sh: src/platform/dc_nntex.c against the translated originals func_005242A0 /
 * func_0052AAC0 (bin2asm + mips2c of SLUS_218.46 with their leaves). PS2 window 0x00700000-0x01100000 at its own
 * address. The upload callback (through mips_resolve_w) and 0x537D40 are recording stubs; the callback returns < 0, 0, 1
 * or 2, may put another texture in the slot, add packet entries and change the registers of the texture it was given.
 * Compared: the touched memory ranges, v0, the call log. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define FA u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define TAB 0x00900000u
#define TEX 0x00900100u   /* 8 x 80 */
#define BLK 0x00900800u
#define CB  0x00123450u
static const u32 rng[][2] = { { 0x00873C80u, 0x100 }, { 0x0089C0C0u, 0x100 }, { 0x0089C8C0u, 0x100 }, { 0x0089EB80u, 0x200 },
                              { 0x0076B540u, 0x40 }, { 0x0076B9A0u, 0x40 }, { 0x008A4300u, 0x20 }, { TAB, 0x900 } };
#define NR (sizeof rng / sizeof rng[0])
static u8 s0[NR][0x900], sa[NR][0x900];
static u32 lg[2][16], nl[2], pass_, seed;
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static void lgc(u32 v) { if (nl[pass_] < 16) lg[pass_][nl[pass_]] = v; nl[pass_]++; }
static u32 h(u32 k) { u32 x = (seed + k * 7919u) * 0x9E3779B1u; x ^= x >> 15; x *= 0x2C1B3C6Du; return x ^ x >> 12; }
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
static u32 upload(u32 slot, u32 one) {
    const u32 e = M32(slot);
    lgc(1); lgc(e); lgc(one);
    if (h(1) % 3 == 0) M32(slot) = TEX + 80 * (h(2) & 7);
    if (h(3) % 4 == 0) M32(0x00873D44u) = M32(0x00873D44u) + 1;
    if (h(4) % 4 == 0) M32(e + 0x10) = h(5);
    const u32 r = h(6) % 5;
    return r == 0 ? 0xFFFFFFFFu - h(7) % 3 : r < 3 ? 2 : r - 3;
}
void *mips_resolve_w(u32 a, u32, u32, u32);
void *dc_ic_miss_w(void *, u32 a, u32 b, u32 c, u32 d) { return mips_resolve_w(a, b, c, d); }
void *mips_resolve_w(u32 a, u32, u32, u32) { if (a != CB) { printf("indirect call %08x\n", a); abort(); } return (void *)upload; }
u32 func_00537D40(u32 g, u32 vu, u32 s, u32 n) { lgc(2); lgc(g); lgc(vu); lgc(s); lgc(n); lgc(M32(s)); lgc(M32(s + 4)); return 5; }
u32 func_005242A0(FA); u32 func_0052AAC0(FA);
u32 __wrap_func_005242A0(u32); u32 __wrap_func_0052AAC0(u32);
}
static u32 ff(void) {
    static const u32 v[8] = { 0, 0x80000000u, 0x3F800000u, 0x3F000000u, 0x7FC00000u, 0xBE800000u, 0x3F000000u, 0 };
    return v[rnd() & 7];
}
int main(void) {
    if (mmap((void *)0x00700000, 0x00A00000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) { perror("mmap"); return 1; }
    long bad = 0, cov[8] = { 0 };
    for (u32 it = 0; it < 600000; it++) {
        const int b = it & 1;
        seed = it;
        for (u32 i = 0; i < NR; i++) if (it % 64 < 2 || i != 7) for (u32 k = 0; k < rng[i][1]; k += 4) M32(rng[i][0] + k) = rnd();
        for (u32 k = 0; k < 0x20; k += 4) M32(BLK + k) = rnd();
        const u32 id = rnd() & 7;
        M32(TAB + 4) = rnd() % 16 ? TEX : 0;
        M32(0x00873CC8u) = rnd() % 16 ? TAB : 0;
        M32(0x00873D48u) = rnd() % 4 ? CB : 0;
        M32(0x00873D40u) = 0x0089EB80u; M32(0x00873D44u) = rnd() % 6;
        M32(0x0089C964u) = rnd() % 2 ? id : rnd() & 7;
        M32(0x0089C918u) = rnd() % 3 == 0;
        M32(0x0089C938u) = rnd() % 2 ? rnd() : 0;
        const u32 wr = rnd() % 2 ? rnd() & 5 : rnd() & 0xF;
        M32(BLK + 4) = wr | id << 16;
        M32(0x0089C96Cu) = rnd() % 2 ? wr : rnd() & 0xF;
        M32(BLK + 8) = ff(); M32(BLK + 0xC) = ff(); M32(0x0089C974u) = ff(); M32(0x0089C978u) = ff();
        const u32 e = TEX + 80 * id;
        M32(e + 8) = (M32(e + 8) & ~0xFFu) | (rnd() % 4 + 7);
        if (rnd() % 2) M32(e + 0x10) = (M32(e + 0x10) & ~0xFu) | (rnd() % 3 * 2);
        if (rnd() % 4 == 0) M32(e + 0x10) &= ~0x1Cu;
        for (u32 i = 0; i < NR; i++) memcpy(s0[i], (void *)(uintptr_t)rng[i][0], rng[i][1]);
        pass_ = 0; nl[0] = nl[1] = 0; h_sp = 0;
        const u32 ro = (b ? func_0052AAC0 : func_005242A0)(BLK, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        for (u32 i = 0; i < NR; i++) { memcpy(sa[i], (void *)(uintptr_t)rng[i][0], rng[i][1]); memcpy((void *)(uintptr_t)rng[i][0], s0[i], rng[i][1]); }
        pass_ = 1;
        const u32 rn = (b ? __wrap_func_0052AAC0 : __wrap_func_005242A0)(BLK);
        cov[0] += ro == 0xFFFFFFFFu; cov[1] += nl[0] && lg[0][0] == 1; cov[2] += (int32_t)ro < -1; cov[3] += nl[0] >= 7 && lg[0][nl[0] - 7] == 2;
        cov[4] += b && M32(0x0089C918u); cov[5] += (M32(0x0089C938u) & 0x18) != 0;
        int d = ro != rn || nl[0] != nl[1] || memcmp(lg[0], lg[1], sizeof lg[0]);
        for (u32 i = 0; i < NR && !d; i++) if (memcmp(sa[i], (void *)(uintptr_t)rng[i][0], rng[i][1])) {
            u32 k = 0; while (sa[i][k] == ((u8 *)(uintptr_t)rng[i][0])[k]) k++;
            if (bad < 5) printf("case %u (%d): memory differs at %08x: %08x / %08x\n", it, b, rng[i][0] + k, *(u32 *)(sa[i] + (k & ~3u)), M32((rng[i][0] + k) & ~3u));
            d = 1;
        }
        if (d && bad++ < 5) printf("case %u (%d): v0 %x / %x, log %u / %u\n", it, b, ro, rn, nl[0], nl[1]);
    }
    printf("nntex: 600000 cases, %ld mismatches; no texture %ld, uploads %ld, other negative results %ld, offsets sent %ld, fixed registers %ld, "
           "environment offsets %ld\n", bad, cov[0], cov[1], cov[2], cov[3], cov[4], cov[5]);
    for (int i = 0; i < 6; i++) if (cov[i] < 1000) { printf("coverage too thin (%d)\n", i); return 1; }
    puts(bad ? "test_nntex: FAIL" : "test_nntex: PASS");
    return bad != 0;
}
