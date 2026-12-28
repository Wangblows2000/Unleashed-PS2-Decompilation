/* Host part of tests/asm_c/test_particle.sh: src/platform/dc_particle.c against the translated originals 00101890 / 00101120 with their
 * call trees, at their own addresses (PS2 window 0x00700000-0x01100000, packet alias 0x30700000 on the same pages).  Random nodes, particles,
 * quad models of the four layouts, matrices, stacks near capacity, pending packets, and mesh models / lit drawing / other classes that
 * the native hands back.  Compared: all memory but the matrix stack above its top.  Particles of size 0 or
 * behind the eye (all corners w <= 0 by the matrix the original sends): the native with them == the original without them.
 * Argument CAPTURE.cap: also the particles of a RAM dump (records of struct cap). */
#include <initializer_list>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef __sh__
#include <arch/mmu.h>
#include <malloc.h>
#else
#include <sys/mman.h>
#endif
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define WLO 0x00700000u
#define WSZ 0x00A00000u
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *f, u32 t) { printf("bad jump %s %08x\n", f, t); abort(); }
void mips_trap_insn(const char *i, const char *f) { printf("trap %s %s\n", i, f); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_00101890(u32, u32, u32, u32); u32 __wrap_func_00101890(u32, u32, u32, u32); u32 __wrap_func_00101E20(u32);
u32 func_00101120(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32); u32 __wrap_func_00101120(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_000FFD20(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32); u32 func_000FF6E0(u32, u32, u32, u32);
u32 func_00537B60(u32, u32); u32 Matrix4_Multiply(u32, u32, u32);
u32 func_005184C0(u32 a, u32 b, u32 c) { return Matrix4_Multiply(a, b, c); }
static long back, other;
u32 __real_func_00101890(u32 a, u32 b, u32 c, u32 d) { back++; return func_00101890(a, b, c, d); }
u32 __real_func_00101120(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h) { back++; return func_00101120(a, b, c, d, e, f, g, h, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 NeParticle_Model_vfunc05(u32 a, u32 b, u32 c, u32 d) { return func_000FF6E0(a, b, c, d); }
u32 __wrap_func_00537B60(u32 a, u32 b) { return func_00537B60(a, b); }
u32 func_00101610(u32, u32, u32, u32); u32 __wrap_func_00101610(u32, u32, u32, u32);
u32 __real_func_00101610(u32 a, u32 b, u32 c, u32 d) { back++; return func_00101610(a, b, c, d); }
u32 func_00101AB0(u32, u32, u32, u32); u32 __wrap_func_00101AB0(u32, u32, u32, u32);
u32 __real_func_00101AB0(u32 a, u32 b, u32 c, u32 d) { back++; return func_00101AB0(a, b, c, d); }
#define ST(n) u32 n(u32 a, u32 b) { other++; M32(0x00C17000u + 4 * (other & 63)) = 1; return 0; }
/* another class' draw, and callees only it reaches */
ST(func_0051E4E0) ST(func_00536840) ST(func_00526050) ST(func_005265A0) ST(func_005267A0) ST(func_00527EB0) ST(func_00527F50) ST(func_00528130) ST(func_00525660) ST(func_00525EF0) ST(func_00537AE0)
u32 mesh_draw(u32 a, u32 b, u32 c, u32 d) { other++; for (int k = 0; k < 16; k++) M32(0x00C16000u + 4 * k) = M32(d + 4 * k); return 0; }
void *mips_resolve(u32 t) {
    switch (t) { case 0x000FFD20: return (void *)func_000FFD20; case 0x000FF6E0: return (void *)func_000FF6E0; case 0x000FFB30: return (void *)mesh_draw; }
    return (void *)(uintptr_t)t;
}
void *mips_resolve_w(u32 t, u32, u32, u32) { return mips_resolve(t); }
}
extern "C" {   /* the update's callees (same source file): not reached here, tests/asm_c/test_partupd.sh */
#define NO(r, f, ...) r f(__VA_ARGS__) { abort(); }
#define A16 u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
NO(u32, func_005187D0, u32, u32, u32, u32, u32)
#ifndef __sh__
NO(u32, __wrap_func_00518850, u32, u32, f32, f32, f32)
#else   /* dc_drawsub.c is linked: what its node walk calls */
NO(u32, func_0051DE70, u32) NO(u32, func_0051E0E0, u32) NO(u32, func_00518AB0, u32, u32) NO(u32, func_0051A470, u32, u32) NO(f32, func_00516C70, u32) NO(u32, func_005165D0, u32, u32, u32, u32, u32, f32)
#endif
 NO(f32, func_0067B090, f32) NO(u32, dc_emit_late, u32, u32, u32, u32) void dc_emit_now(u32, u32) { abort(); }
NO(u32, func_001053F0, u32, u32) NO(u32, func_000D6BD0, u32) NO(u32, func_00104DB0, u32) NO(u32, func_00104E30, A16) NO(u32, func_000D6C10, u32)
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(void) {
    switch (rnd() & 15) { case 0: return 0.0f; case 1: return -0.0f; case 2: return 1.0f; case 3: return -1.0f; }
    const u32 u = (rnd() & 0x807FFFFFu) | (118 + rnd() % 18) << 23; f32 f; memcpy(&f, &u, 4); return f;
}
static f32 r01(void) { return rnd() % 5 ? (f32)(rnd() % 1001) * 0.001f : rf(); }
#define NODE 0x00C00000u
#define ARR 0x00C01000u
#define MODEL 0x00C08000u
#define VERT 0x00C08100u
#define UV 0x00C08300u
#define VTAB 0x00C08400u
#define STKO 0x00C09000u
#define SBUF 0x00C0A000u
#define SMAX 16
#define SIZEV 0x00C0B000u
#define TURNV 0x00C0B100u
#define GCTX 0x00C0C000u
#define TAGS 0x00C10000u
#define PKT 0x00C12000u
#define RLO 0x00C00000u
#define RSZ 0x00018000u
static void mat(u32 a) { for (int k = 0; k < 16; k++) MF(a + 4 * k) = rf(); if (rnd() & 1) { MF(a + 12) = MF(a + 28) = MF(a + 44) = 0.0f; MF(a + 60) = 1.0f; } }
struct cap { u32 n, type; u8 node[0x140]; f32 size, turn; f32 vert[32], uv[8]; u8 e[8 * 0xC0]; f32 k[16], proj[16], top[16]; };
#define PARTM 0x00C0D000u
/* 0x101AB0 (one case in 3): its matrices are products by FTRV and in another order: equal within 2e-5 of the largest element; then the native's take the original's bits */
static long spaces, flats, off;
static void smat(u32 a) { for (int k = 0; k < 16; k++) MF(a + 4 * k) = (k & 3) == 3 ? (k == 15 ? 1.0f : 0.0f) : ((int)(rnd() % 40001) - 20000) * (k > 11 ? 1e-3f : 1e-4f); }
static void near_mats(const u8 *a, u8 *b, u32 n) {
    static const u32 h[4] = { 0x01000404u, 0, 0, 0x6C0401FCu };
    for (u32 i = 0; i + 80 <= n; i += 16) {
        if (memcmp(a + i, h, 16) || memcmp(b + i, h, 16)) continue;
        const f32 *x = (const f32 *)(a + i + 16), *y = (const f32 *)(b + i + 16); f32 top = 0, d = 0;
        for (int k = 0; k < 16; k++) { if (fabsf(x[k]) > top) top = fabsf(x[k]); if (!(fabsf(x[k] - y[k]) <= d)) d = fabsf(x[k] - y[k]); }
        if (d <= 2e-5f * top) memcpy(b + i + 16, a + i + 16, 64); else if (off++ < 3) printf("matrix off by %g of %g\n", d, top);
        i += 64;
    }
}
/* a chain: the node's particles shared out over up to 4 nodes of one emitter or more (node+0x130), drawn by the effect's own walk */
#define FX 0x00C0E000u
#define LINK(i) (0x00C0E100u + 0x200u * (i))
static int chain, ends[4], ids[4];
extern "C" u32 __real_func_00101E20(u32 fx) {
    for (u32 n = M32(fx + 0x14); n; n = M32(n + 0x13C)) switch (M32(n + 4)) {
        case 2: __wrap_func_00101AB0(1, n, MODEL, 0); break; case 3: __wrap_func_00101890(1, n, MODEL, 0); break; case 4: __wrap_func_00101610(1, n, MODEL, 0); }
    return 0;
}
static void links(int kind) {   /* from NODE */
    const u32 n = M32(NODE + 0x128); int at = 0;
    M32(FX + 0x14) = LINK(0);
    for (int i = 0; i < chain; i++) {
        const u32 l = LINK(i); memcpy((void *)(uintptr_t)l, (void *)(uintptr_t)NODE, 0x140);
        const int end = i + 1 == chain ? n : at + rnd() % (n - at + 1);
        ids[i] = i ? ids[i - 1] + !(rnd() & 3) : 5;
        M32(l + 4) = kind; M32(l + 0x5C) = 0; M32(l + 0x128) = end - at; M32(l + 0x12C) = ARR + 0xC0 * at; M32(l + 0x130) = ids[i];
        M32(l + 0x13C) = i + 1 < chain ? LINK(i + 1) : 0; M32(l + 0x140) = i ? LINK(i - 1) : 0; ends[i] = at = end;
    }
}
static u32 groups(u32 z) {   /* emitters with something to be seen: a tag each */
    u32 g = 0; int at = 0, last = -1;
    for (int i = 0; i < chain; i++) for (; at < ends[i]; at++) if (!(z >> at & 1) && ids[i] != last) { g++; last = ids[i]; }
    return g;
}
static __attribute__((noinline)) void native(u32 seed, int one, const int sp, u32 col, u32 ofs) {   /* at every stack alignment */
    volatile u8 *room = (volatile u8 *)__builtin_alloca(4 + 4 * (seed & 15)); room[0] = 0;
    if (chain) __wrap_func_00101E20(FX); else if (one) __wrap_func_00101120(1, MODEL, 0, col, ofs, 7, 1, 0); else if (sp == 2) __wrap_func_00101610(1, NODE, MODEL, 0); else if (sp) __wrap_func_00101AB0(1, NODE, MODEL, 0); else __wrap_func_00101890(1, NODE, MODEL, 0);
}
static u8 s0[RSZ], s1[RSZ], g0[0x2000], g1[0x2000];
static void save(u8 *r, u8 *g) { memcpy(r, (void *)(uintptr_t)RLO, RSZ); memcpy(g, (void *)(uintptr_t)0x00872000u, 0x2000); }
static void load(const u8 *r, const u8 *g) { memcpy((void *)(uintptr_t)RLO, r, RSZ); memcpy((void *)(uintptr_t)0x00872000u, g, 0x2000); }
/* the native's matrix lives on the host's 64-bit stack: main runs on a stack below 4 GiB */
static int run(int argc, char **argv) {
#ifdef __sh__   /* the pages used, 1 MiB each, and their packet alias */
    mmu_init_basic();
    for (int i = 0; i < 3; i++) {
        static const u32 at[3] = { 0x00700000u, 0x00800000u, 0x00C00000u };
        u8 *q = (u8 *)memalign(0x100000, 0x100000); if (!q) { printf("test_particle: no memory\n"); return 2; }
        for (u32 v = 0; v <= 0x30000000u; v += 0x30000000u) if (mmu_page_map_static(v | at[i], (u32)q & 0x1FFFFFFFu, PAGE_SIZE_1M, MMU_ALL_RDWR, true)) { printf("test_particle: map\n"); return 2; }
    }
#else
    char nm[] = "/tmp/tpXXXXXX"; int fd = mkstemp(nm); unlink(nm); if (ftruncate(fd, WSZ)) return 2;
    if (mmap((void *)(uintptr_t)WLO, WSZ, 3, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != (void *)(uintptr_t)WLO || mmap((void *)(uintptr_t)(0x30000000u + WLO), WSZ, 3, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != (void *)(uintptr_t)(0x30000000u + WLO)) { printf("map\n"); return 2; }
#endif
    for (int i = 0; i < 1026; i++) MF(0x00816C10u + 4 * i) = sinf(i * (3.14159265f / 2048.0f));
    for (int i = 0; i < 16; i++) MF(0x00768BB0u + 4 * i) = i / 16.0f;
    dc_vu0_vf[0][3] = 1.0f;
    long bad = 0, parts = 0, zero = 0, single = 0; static u8 e1[RSZ], eg[0x2000];
    const u32 N = argc > 1 ? atoi(argv[1]) : 60000; long behind = 0, caps = 0, joined = 0, chains = 0, tags = 0;
    static cap *cp = 0; u32 ncap = 0;
    if (argc > 2) { FILE *f = fopen(argv[2], "rb"); if (!f) { printf("no capture\n"); return 2; } cp = (cap *)malloc(1 << 20); ncap = fread(cp, sizeof(cap), (1 << 20) / sizeof(cap), f); fclose(f); }
    for (u32 seed = 1; seed <= N + ncap; seed++) {
        const cap *cc = seed > N ? &cp[seed - N - 1] : 0;
        rs = seed * 0x9E3779B97F4A7C15ull; h_sp = 0;
        memset((void *)(uintptr_t)RLO, 0, 0xD000); memset((void *)(uintptr_t)0x00872000u, 0, 0x2000);
        memset((void *)(uintptr_t)TAGS, 0x5A, 0x800); memset((void *)(uintptr_t)PKT, 0xA5, 0x2000); memset((void *)(uintptr_t)0x00C16000u, 0, 0x2000);
        const u32 n = rnd() % 6, type = 1 + rnd() % 4, odd = rnd() % 16; const int zeros = !(rnd() & 3);
        for (u32 k = 0; k < 0x140; k += 4) MF(NODE + k) = rf();
        M32(NODE + 0x64) = SIZEV; MF(SIZEV) = rf(); M32(NODE + 0x74) = TURNV; MF(TURNV + 8) = (f32)(int)(rnd() % 400000) - 200000 + 0.5f * (rnd() & 1);
        M32(NODE + 0x84) = rnd() % 5; M32(NODE + 0x88) = rnd() & 31; for (int k = 0; k < 4; k++) MF(NODE + 0x90 + 4 * k) = r01();
        M32(NODE + 0x128) = n; M32(NODE + 0x12C) = ARR;
        u32 z = 0;
        for (u32 i = 0; i < n; i++) {
            const u32 e = ARR + 0xC0 * i;
            mat(e); for (u32 k = 0x40; k < 0xC0; k += 4) MF(e + k) = rf();
            for (u32 k = 0x70; k < 0x90; k += 4) MF(e + k) = r01();
            M32(e + 0x60) = rnd() & 1 ? rnd() : rnd() & 0xFFFF0u;
            if (zeros && (rnd() & 1)) { MF(e + 0x40) = 0.0f; MF(e + 0x50) = 0.0f; }
            if (MF(e + 0x50) + MF(SIZEV) * MF(e + 0x40) == 0.0f) z |= 1u << i;
        }
        M32(MODEL + 0x10) = odd == 1 ? 1 : 0; M32(MODEL + 0x14) = odd == 2 ? 5 : type; M32(MODEL + 0x18) = odd == 3 ? 0 : VERT; M32(MODEL + 0x1C) = UV; M32(MODEL + 0x24) = VTAB;
        for (u32 k = 0; k < 0x80; k += 4) MF(VERT + k) = rf(); for (u32 k = 0; k < 0x20; k += 4) MF(UV + k) = r01();
        M32(VTAB + 0x18) = 0x000FFB30u; M32(VTAB + 0x1C) = 0x000FF6E0u; M32(VTAB + 0x28) = 0x000FFD20u;
        const u32 cap = 2 + rnd() % (SMAX - 2), cnt = rnd() % 8 ? rnd() % cap : cap;
        M32(0x00872D78u) = STKO; M32(STKO) = cap; M32(STKO + 4) = cnt; M32(STKO + 12) = SBUF + 0x40 * cnt;
        for (u32 i = 0; i <= cnt; i++) mat(SBUF + 0x40 * i);
        static u8 fixed; if (!fixed) { fixed = 1; } mat(0x0087F750u); mat(0x0089C6E0u);
        M32(0x00873F48u) = GCTX; M32(GCTX) = 0; *(volatile uint16_t *)(uintptr_t)(GCTX + 4) = rnd() % 3;
        const u32 ch = GCTX + (*(volatile uint16_t *)(uintptr_t)(GCTX + 4) << 6);
        M32(ch + 0x24) = TAGS; M32(ch + 0x2C) = PKT; M32(ch + 0x3C) = rnd() & 63; M32(ch + 0x44) = rnd() & 1; M32(ch + 0x48) = rnd() & 1 ? 0x11000000u : 0;
        M32(0x00873DC0u) = odd == 4 ? 1 : odd == 5 ? 3 : (rnd() & 1) * 2; M32(0x00873DA0u) = rnd() & 1; M32(0x0089C960u) = rnd() & 1;
        if (!(rnd() & 3)) { M32(ch + 0x30) = PKT; M32(GCTX + 0x10) = rnd() & 3; M32(0x00873DCCu) = 0x30000000u | (PKT + 16 * (rnd() % 4) + 4 * (rnd() & 3)); }
        if (cc) {   /* the captured particles, model and matrices in place of the random ones */
            caps++; memcpy((void *)(uintptr_t)NODE, cc->node, 0x140); M32(NODE + 0x64) = SIZEV; MF(SIZEV) = cc->size; M32(NODE + 0x74) = TURNV; MF(TURNV + 8) = cc->turn; M32(NODE + 0x12C) = ARR;
            memcpy((void *)(uintptr_t)ARR, cc->e, 0xC0 * 8); M32(MODEL + 0x10) = 0; M32(MODEL + 0x14) = cc->type; M32(MODEL + 0x18) = VERT; memcpy((void *)(uintptr_t)VERT, cc->vert, 0x80); memcpy((void *)(uintptr_t)UV, cc->uv, 0x20);
            memcpy((void *)(uintptr_t)0x0087F750u, cc->k, 64); memcpy((void *)(uintptr_t)0x0089C6E0u, cc->proj, 64); memcpy((void *)(uintptr_t)(SBUF + 0x40 * cnt), cc->top, 64); M32(0x00873DC0u) = 0;
            z = 0;
        }
        const u32 np = M32(NODE + 0x128);
        const int one = !cc && !(rnd() & 3); const u32 col = NODE + 0x400, ofs = NODE + 0x420;
        if (one) for (u32 k = 0; k < 0x40; k += 4) MF(col + k) = rnd() & 1 ? r01() : rf();
        const int handed = !cc && odd >= 1 && odd <= 5;
        const int kind = !cc && !one ? seed % 4 : 3, flat = kind == 1, sp = kind == 0;
        const auto draw = [&]() { if (flat) func_00101610(1, NODE, MODEL, 0); else if (sp) func_00101AB0(1, NODE, MODEL, 0); else func_00101890(1, NODE, MODEL, 0); };
        if (flat) {   /* 0x101610: two sizes, no turn */
            flats++; z = 0; M32(NODE + 0x60) = rnd() & 7; MF(SIZEV + 4) = rf(); MF(SIZEV + 8) = rf();
            for (u32 i = 0; i < n; i++) {
                const u32 e = ARR + 0xC0 * i, q = rnd() % 8;
                if (zeros) { if (q & 1) MF(e + 0x44) = MF(e + 0x54) = 0.0f; if (q & 2) MF(e + 0x48) = MF(e + 0x58) = 0.0f; if (q & 4) MF(e + 0x40) = MF(e + 0x50) = 0.0f; }
                const f32 s = MF(e + 0x50) + MF(SIZEV) * MF(e + 0x40), x = M32(NODE + 0x60) & 1 ? s : MF(e + 0x54) + MF(SIZEV + 4) * MF(e + 0x44), y = M32(NODE + 0x60) & 2 ? s : MF(e + 0x58) + MF(SIZEV + 8) * MF(e + 0x48);
                if (x == 0.0f && y == 0.0f) z |= 1u << i;
            }
        }
        if (sp) {
            spaces++; z = 0; M32(NODE + 0x124) = PARTM; for (int k = 0; k < 3; k++) smat(PARTM + 64 * k);
            for (u32 i = 0; i < n; i++) { smat(ARR + 0xC0 * i); M32(ARR + 0xC0 * i + 0x64) = rnd() % 3; }
            smat(0x0087F750u); smat(SBUF + 0x40 * cnt); for (int k = 0; k < 16; k++) MF(0x0089C6E0u + 4 * k) = ((int)(rnd() % 40001) - 20000) * 1e-4f;
            for (u32 k = 0; k < 0x80; k += 4) MF(VERT + k) = ((int)(rnd() % 40001) - 20000) * 1e-4f;
        }
        chain = !cc && !one && cnt < cap && seed % 5 < 3 ? 1 + rnd() % 4 : 0;   /* (a full stack loses a level at every call) */
        if (chain) links(sp ? 2 : flat ? 4 : 3);
        else { M32(NODE + 0x13C) = LINK(0); M32(LINK(0) + 4) = 3; M32(LINK(0) + 0x130) = M32(NODE + 0x130); M32(LINK(0) + 0x140) = NODE; }   /* a node drawn from elsewhere: by itself, whatever follows it */
        save(s0, g0);
        /* the matrix the original sends for each quad alone -> behind the eye? */
        const auto hid = [&]() {
            const f32 *t = (const f32 *)(uintptr_t)(PKT + 16), *v = (const f32 *)(uintptr_t)VERT; const u32 ty = M32(MODEL + 0x14), st = ty == 2 ? 4 : ty == 3 ? 8 : 6; int h = 1;
            for (int i = 0; i < 4; i++, v += st) h &= ((v[0] * t[3] + v[1] * t[7]) + v[2] * t[11]) + t[15] <= 0.0f;
            return h;
        };
        int gone1 = 0;
        if (!handed && one) { M32(0x00873DCCu) = 0; func_00101120(1, MODEL, 0, col, ofs, 7, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0); gone1 = hid(); load(s0, g0); behind += gone1; }
        if (!handed && !one && cnt < cap) for (u32 i = 0; i < np; i++) {
            M32(0x00873DCCu) = 0; M32(NODE + 0x128) = 1; M32(NODE + 0x12C) = ARR + 0xC0 * i; draw();
            if (!(z >> i & 1) && hid()) { z |= 1u << i; behind++; }
            load(s0, g0);
        }
        if (!one && z && !handed && cnt < cap) {   /* the original without the particles of size 0 */
            u32 m = 0; for (u32 i = 0; i < np; i++) if (!(z >> i & 1)) { if (m != i) memmove((void *)(uintptr_t)(ARR + 0xC0 * m), (void *)(uintptr_t)(ARR + 0xC0 * i), 0xC0); m++; }
            M32(NODE + 0x128) = m;
            if (!m || (z & 1)) { if (M32(0x00873DCCu)) { func_00537B60(GCTX, M32(0x00873DCCu)); M32(0x00873DCCu) = 0; } M32(0x00873DC8u) = 1; }
            zero++;
        }
        other = 0;
        if (one && gone1) {   /* only its clamped colour and the flush */
            func_00101120(1, MODEL, 0, col, ofs, 7, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0); u8 cl[16]; memcpy(cl, (void *)(uintptr_t)col, 16); load(s0, g0); memcpy((void *)(uintptr_t)col, cl, 16);
            if (M32(0x00873DCCu)) { func_00537B60(GCTX, M32(0x00873DCCu)); M32(0x00873DCCu) = 0; } M32(0x00873DC8u) = 1; single++;
        } else if (one) func_00101120(1, MODEL, 0, col, ofs, 7, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0), single++;
        else if (chain && handed) {   /* handed back: the original node by node */
            for (int i = 0; i < chain; i++) { const u32 l = LINK(i); if (flat) func_00101610(1, l, MODEL, 0); else if (sp) func_00101AB0(1, l, MODEL, 0); else func_00101890(1, l, MODEL, 0); } parts += np;
        } else draw(), parts += np;
        save(s1, g1); load(s0, g0); other = 0;
        native(seed, one, flat ? 2 : sp, col, ofs);
        save(e1, eg);
        /* not compared: the stack above the top, the particle list (closed up above) */
        for (u8 *r : { s1, e1 }) { memset(r + (SBUF - RLO) + 0x40 * (cnt + 1), 0, 0x40); memset(r + (ARR - RLO), 0, 0xC0 * 8); memset(r + (NODE - RLO) + 0x128, 0, 4); }
        if (sp) near_mats(s1 + (PKT - RLO), e1 + (PKT - RLO), 0x2000);
        /* layout 4: the native's one DMA tag a quad against the original's three: the same codes in a row, then the rest of memory without tags, packets and their counters */
        if (!handed && M32(MODEL + 0x14) == 4) {
            static u8 q[2][0x2000]; u32 qn[2] = { 0, 0 }, tn[2] = { 0, 0 }, fl[2], mx[2], less = 0, nodes = 0;   /* fl: the last tag's VIF code; mx: ctx+0x14, the last matrix in its packet */
            for (int k = 0; k < 2; k++) {
                u8 *const r = k ? e1 : s1; fl[k] = 0; mx[k] = *(u32 *)(r + (GCTX - RLO) + 0x14); *(u32 *)(r + (GCTX - RLO) + 0x14) = 0;
                if (mx[k] >> 28 == 3) { const u32 at = (mx[k] & 0x0FFFFFFFu) - RLO; mx[k] = 0; for (int j = 0; j < 16; j++) mx[k] = mx[k] * 31 + *(u32 *)(r + at + 4 * j); }
                for (u8 *t = r + (TAGS - RLO); t < r + (TAGS - RLO) + 0x800 && *(u32 *)t != 0x5A5A5A5Au; t += 16, tn[k]++) {
                    const u32 n = 16 * (*(u32 *)t & 0xFFFF), at = (((u32 *)t)[1] & 0x0FFFFFFFu) - RLO;
                    if (qn[k] + n > sizeof q[0] || at + n > RSZ) { printf("test_particle: tag\n"); return 2; }
                    const u32 *const s = (u32 *)(r + at);
                    if (k && s[0] == 0x00005155u) {   /* a node's quads (dc_quad.h): each as the original's codes */
                        const u32 c = s[1]; nodes++; less += 3 * c - 1; fl[k] = ((u32 *)t)[2];
                        if (!c || n != 96 + 80 * c || s[2] | s[3] || qn[k] + 352 * c > sizeof q[0]) { printf("test_particle: a node's packet\n"); return 2; }
                        for (u32 i = 0; i < c; i++, qn[k] += 352) {
                            u32 *const o = (u32 *)(q[k] + qn[k]); const u32 *const e = s + 24 + 20 * i; f32 of[2]; memset(o, 0, 352); memcpy(of, e + 17, 8);
                            o[0] = o[24] = 0x01000404u; o[3] = 0x6C0401FCu; memcpy(o + 4, e, 64); o[20] = 0x03000000u; o[21] = 0x02000200u; o[22] = 0x14000000u; o[27] = 0x6C0E0200u;
                            o[28] = 4; o[31] = 832; o[32] = 0x8004; o[33] = 0x30024000u; o[34] = 0x412; o[84] = 0x17000000u; if (e[19]) o[87] = 1;
                            for (int j = 0; j < 4; j++) { u32 *const v = o + 36 + 12 * j; memcpy(v, s + 4 + 3 * j, 12); v[3] = v[10] = v[11] = 0xA5A5A5A5u;   /* (never written) */ for (int l = 0; l < 4; l++) v[4 + l] = e[16] >> 8 * l & 255;
                                f32 uv[2]; memcpy(uv, s + 16 + j, 4); memcpy(uv + 1, s + 20 + j, 4); uv[0] = of[0] + uv[0]; uv[1] = uv[1] + of[1]; memcpy(v + 8, uv, 8); }
                        }
                        continue;
                    }
                    if (k && n == 352) less += 2;
                    memcpy(q[k] + qn[k], r + at, n); qn[k] += n; fl[k] = ((u32 *)t)[2];
                }
            }
            if (sp) { near_mats(q[0], q[1], qn[0]); mx[1] = mx[0]; }
            if (qn[0] != qn[1] || memcmp(q[0], q[1], qn[0]) || fl[0] != fl[1] || mx[0] != mx[1] || tn[0] - tn[1] != less || (chain ? nodes != groups(z) : nodes > 1)) { if (bad++ < 5) printf("seed %u: packets of layout 4: %u %u bytes, %u %u tags\n", seed, qn[0], qn[1], tn[0], tn[1]); for (u32 j = 0; j < qn[0]; j += 4) if (*(u32 *)(q[0] + j) != *(u32 *)(q[1] + j)) { printf("  word %u of a quad: %08x %08x\n", j % 352 / 4, *(u32 *)(q[0] + j), *(u32 *)(q[1] + j)); break; } continue; }
            joined += (less + nodes) / 3; chains += chain > 1; if (chain > 1) tags += nodes;
            for (u8 *r : { s1, e1 }) {
                memset(r + (TAGS - RLO), 0, 0x800); memset(r + (PKT - RLO), 0, 0x2000);
                for (u32 o : { 0x24u, 0x2Cu, 0x30u, 0x3Cu, 0x40u }) *(u32 *)(r + (ch - RLO) + o) = 0;
            }
        }
        if (memcmp(s1, e1, RSZ) || memcmp(g1, eg, 0x2000)) {
            if (bad++ < 5) { u32 k = 0; while (k < RSZ && s1[k] == e1[k]) k++; if (bad == 1) for (u32 j = k & ~15u, q = 0; j < RSZ && q < 24; j += 4) if (*(u32 *)(s1 + j) != *(u32 *)(e1 + j)) printf("  %x: %08x %08x\n", RLO + j, *(u32 *)(s1 + j), *(u32 *)(e1 + j)), q++; printf("seed %u one %d n %u type %u odd %u zero %x: first difference %x (globals %d)\n", seed, one, n, type, odd, z, k < RSZ ? RLO + (k & ~3u) : 0, memcmp(g1, eg, 0x2000)); }
        }
    }
    printf("test_particle: %s, %u cases (%ld particles, %ld single draws, %ld lists shortened, %ld quads behind the eye, %ld captured nodes, %ld quads in one packet), %ld handed to the original, %ld differ\n", bad ? "FAIL" : "OK", N, parts, single, zero, behind, caps, joined, back, bad);
    printf("test_particle: %ld lists of particles in space, %ld matrices off; %ld lists without a turn\n", spaces, off, flats);
    printf("test_particle: %ld chains of nodes in %ld packets\n", chains, tags);
    return bad != 0;
}
#ifdef __sh__
int main(void) { char *v[] = { 0, (char *)"4000" }; run(2, v); printf("PARTICLE_SH4 DONE\n"); return 0; }
#else
#include <ucontext.h>
static ucontext_t uc0, uc1; static int gc, rc; static char **gv;
static void entry(void) { rc = run(gc, gv); }
int main(int argc, char **argv) {
    void *st = mmap(0, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); gc = argc; gv = argv;
    getcontext(&uc1); uc1.uc_stack.ss_sp = st; uc1.uc_stack.ss_size = 1 << 20; uc1.uc_link = &uc0; makecontext(&uc1, entry, 0); swapcontext(&uc0, &uc1); return rc;
}
#endif
