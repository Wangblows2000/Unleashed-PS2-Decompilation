/* Host part of tests/asm_c/test_csdplace.sh: the cast draw 0028A380 with its whole call tree (matrix steps 0028D690 ..
 * 0028DD60, vertices 0028AA10 / 0028C280, unit scale 0028BCD0, tint 0028A8B0), translated, against src/platform/dc_csdfast.c on
 * random casts: every layout flag, dirty bits, kind, size mode, aspect source, quad stride, zero divisors, positions / scales
 * / rotations / globals of any size, stacks the native hands back to the original. Compared: all memory. cosf / sinf of the
 * game are pure stubs (host sinf / cosf). */
#include <initializer_list>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define LO 0x00870000u
#define SZ 0x00012000u
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
static u32 trig;
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *, u32) { abort(); }
void mips_trap_insn(const char *, const char *) { abort(); }
void dc_mips_cache_line(u32) {}
f32 t_cos(FA) { trig++; return cosf(f12); }
f32 t_sin(FA) { trig++; return sinf(f12); }
f32 n_cos(f32 x) { trig++; return cosf(x); }
f32 n_sin(f32 x) { trig++; return sinf(x); }
u32 func_0028A380(FA); u32 nat_func_0028A380(u32, u32, u32, u32);
static long back; static int only; u32 back_0028A380(u32 a, u32 b, u32 c, u32 d) { back++; if (only) return 0; return func_0028A380(a, b, c, d, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(void) {   /* 0, -0, 1, small integers, any normal of a sane size */
    switch (rnd() & 7) { case 0: return 0.0f; case 1: return rnd() & 1 ? 1.0f : -1.0f; case 2: return (f32)(int)(rnd() % 1300) - 640; case 3: return rnd() % 4 ? 1.0f : -0.0f; }
    const u32 u = (rnd() & 0x807FFFFFu) | (110 + rnd() % 30) << 23; f32 f; memcpy(&f, &u, 4); return f;
}
static u8 s0[SZ], s1[SZ];
#define NODE(i) (0x00874000u + 0x200u * (i))
#define MAT(i) (0x00875000u + 0x20u * (i))
#define ANIM 0x00876000u
#define CTX 0x00876200u
#define VEC 0x00876300u
#define STK 0x00876320u
#define VIN 0x00877000u
#define VOUT 0x00878000u
#define SLOT 0x00873164u
int main(void) {
    if (mmap((void *)(uintptr_t)LO, SZ + 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) { printf("map\n"); return 2; }
    long bad = 0, placed = 0, handed = 0, still = 0;
    for (u32 seed = 1; seed <= 600000 && bad < 6; seed++) {   /* a wrong version has shown itself */
        rs = seed * 0x9E3779B97F4A7C15ull;
        memset((void *)(uintptr_t)LO, 0, SZ);
        for (u32 a : { 0x008813C0u, 0x008813C4u, 0x008813D0u, 0x008813D4u, 0x008813F8u, 0x00871410u, 0x00871414u, 0x00870058u, 0x00870060u }) MF(a) = rnd() % 3 ? 1.0f + (rnd() % 7) * 0.125f : rf();
        for (u32 i = 0; i < 3; i++) {
            for (u32 k = 0; k < 0x140; k += 4) M32(NODE(i) + k) = rnd();
            for (u32 k : { 0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x2Cu, 0x30u, 0x34u, 0x38u, 0x3Cu }) MF(NODE(i) + k) = rf();
            M32(NODE(i) + 0x18) = MAT(2 * i); M32(NODE(i) + 0x1C) = MAT(2 * i + 1);
        }
        for (u32 i = 0; i < 6; i++) for (u32 k = 0; k < 0x18; k += 4) MF(MAT(i) + k) = rf();
        for (u32 k = 0; k < 0x80; k += 4) M32(ANIM + k) = rnd();
        M32(ANIM) = rnd() % 5; M32(ANIM + 0x5C) = rnd() % 5; M32(ANIM + 0x70) = rnd() % 5; M32(ANIM + 0x50) = rnd() % 700; M32(ANIM + 0x54) = rnd() % 500;
        for (u32 k = 0xC; k < 0x20; k += 4) MF(ANIM + k) = rf();
        M32(CTX) = rnd() % 3 - 1; MF(CTX + 0x40) = rnd() % 4 ? 1.0f + (rnd() % 8) * 0.111f : rf();
        const u32 n = NODE(1), q = rnd() % 4;
        M32(n + 0x7C) = rnd() % 5 ? rnd() | 0x10000 : rnd(); M32(n + 0x88) = q;
        M32(n + 0x8C) = VIN; M32(n + 0x90) = VOUT; if (rnd() & 1) M32(n + 0x94) = 0;
        if (rnd() % 6 == 0) M32(n + 0x34) = 0;
        const u32 st = M32(n + 0x94) ? 20 : 12;
        for (u32 k = 0; k < q * 4 * st; k += 4) { MF(VIN + k) = rf(); M32(VOUT + k) = rnd(); }
        M32(SLOT) = VEC; M32(VEC) = 8; M32(VEC + 4) = 2; M32(VEC + 8) = STK; M32(STK) = NODE(0); M32(STK + 4) = n; M32(SLOT + 4) = NODE(0); M32(SLOT + 8) = n;
        int odd = 0;   /* handed back: chain matrices, or something of the node below not inherited */
        if (rnd() % 8) { M32(n + 0x18) = 0; M32(n + 0x1C) = 0; M32(ANIM + 0x34) |= 0xC02; if (rnd() & 1) M32(NODE(0) + 0x18) = M32(NODE(0) + 0x1C) = 0; }
        else if (rnd() & 1) { M32(ANIM + 0x34) |= 0xC02; if (rnd() & 1) M32(n + 0x18) = 0; else M32(n + 0x1C) = 0; odd = 1; }
        else odd = 1;
        if (!M32(n + 0x18)) M32(NODE(2) + 0x18) = 0;   /* the original copies from one to the other without a look */
        if (!M32(n + 0x1C)) M32(NODE(2) + 0x1C) = 0;
        switch (rnd() % 40) {   /* stacks the native does not take */
        case 0: M32(STK + 4) = NODE(2); odd = 1; break;
        case 1: M32(SLOT + 8) = NODE(2); odd = 1; break;
        case 2: M32(SLOT + 4) = n; odd = 1; break;
        }
        const u32 par = rnd() % 4 ? NODE(0) : 0;
        placed += M32(n + 0x7C) >> 16 & 1; handed += odd && (M32(n + 0x7C) & 0x10000);
        memcpy(s0, (void *)(uintptr_t)LO, SZ);
        if (seed % 64 == 0) {   /* no chain matrices, but not everything inherited: the original goes through address 0, so only that it is asked counts */
            static const u32 part[3] = { 0xC00, 0x402, 0x802 };
            const long was = back;
            M32(n + 0x18) = M32(n + 0x1C) = 0; M32(n + 0x7C) |= 0x10000; M32(ANIM + 0x34) = (M32(ANIM + 0x34) & ~0xC02u) | part[rnd() % 3];
            only = 1; nat_func_0028A380(n, ANIM, par, CTX); only = 0;
            if (back != was + 1) { if (bad++ < 6) printf("test_csdplace: seed %u: layout %08x without chain matrices not handed back\n", seed, M32(ANIM + 0x34)); }
            back = was; memcpy((void *)(uintptr_t)LO, s0, SZ);
        }
        h_sp = 0; trig = 0; func_0028A380(n, ANIM, par, CTX, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const u32 tg = trig;
        memcpy(s1, (void *)(uintptr_t)LO, SZ); memcpy((void *)(uintptr_t)LO, s0, SZ);
        h_sp = 0; trig = 0; nat_func_0028A380(n, ANIM, par, CTX);
        const f32 rot = *(f32 *)(s0 + 0x60) * *(f32 *)(s0 + n - LO + 0x34);
        if (rot == 0.0f && !odd && trig == 0) { still += tg != 0; trig = tg; }   /* no turn: no calls */
        if ((tg != trig || memcmp(s1, (void *)(uintptr_t)LO, SZ)) && bad++ < 6) {
            u32 k = 0; while (k < SZ && s1[k] == *(u8 *)(uintptr_t)(LO + k)) k++; k &= ~3u;
            printf("test_csdplace: seed %u differs at %08x: %08x native %08x (flags %08x dirty %08x kind %u)\n", seed, LO + k, *(u32 *)(s1 + k), k < SZ ? M32(LO + k) : 0, *(u32 *)(s0 + ANIM - LO + 0x34), *(u32 *)(s0 + n - LO + 0x7C), *(u32 *)(s0 + ANIM - LO));
        }
    }
    printf("test_csdplace: 600000 casts (%ld placed, %ld of them not turned, %ld handed to the original), %ld different: %s\n", placed, still, back, bad, bad || back != handed || !still ? "FAIL" : "PASS");
    return bad != 0 || back != handed || !still;
}
