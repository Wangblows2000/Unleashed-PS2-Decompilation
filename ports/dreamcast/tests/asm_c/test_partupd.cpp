/* Host part of tests/asm_c/test_partupd.sh: __wrap_func_001054A0 (src/platform/dc_particle.c) against the translated original with its real
 * matrix, floor and list functions.  Random effects: 0-7 nodes with 1-3 parts, key tracks, links and emitter heads, 0-3 emitters; the
 * node's allocation, set-up, start and deletion are stand-ins that record their arguments and change the node the same way in both.
 * Compared: all memory of the effect, the call record, the rate globals, the result.  The native steps a node when the effect is drawn: its
 * draw follows each update here, and the content of a deleted node does not count (test_fxlate.sh: many updates between draws). */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define RLO 0x00C00000u
#define RSZ 0x00012000u
#define FX RLO
#define HEADS (RLO + 0x40u)
#define EMIT (RLO + 0x100u)        /* 3 x 0xBE0 */
#define NODES (RLO + 0x3000u)      /* 0x400 each: node 0x150, its arrays behind it */
#define KEYS (RLO + 0xB000u)       /* 64 tracks of 4 keys */
#define LOG (RLO + 0x10000u)
#define NN 32
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(void) {
    switch (rnd() & 15) { case 0: return 0.0f; case 1: return -0.0f; case 2: return 1.0f; case 3: return -1.0f; }
    const u32 u = (rnd() & 0x807FFFFFu) | (118 + rnd() % 18) << 23; f32 f; memcpy(&f, &u, 4); return f;
}
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) h_sp = n; return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *f, u32 t) { printf("bad jump %s %08x\n", f, t); abort(); }
void mips_trap_insn(const char *i, const char *f) { printf("trap %s %s\n", i, f); abort(); }
void dc_mips_cache_line(u32) {}
#define A16 u32 a, u32 b, u32 c, u32 d, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
u32 func_001054A0(A16); u32 __wrap_func_001054A0(u32, u32, u32, u32);
u32 func_00518850(u32, u32, f32, f32, f32); u32 __wrap_func_00518850(u32 a, u32 b, f32 x, f32 y, f32 z) { return func_00518850(a, b, x, y, z); }
static u32 logn, pool;
static void rec(u32 k, u32 a, u32 b, u32 c, u32 d) { const u32 l = LOG + 20 * (logn++ & 255); M32(l) = k; M32(l + 4) = a; M32(l + 8) = b; M32(l + 12) = c; M32(l + 16) = d; }
u32 func_000D6BD0(u32 n) { rec(1, n, 0, 0, 0); return pool < NN && rnd() % 8 ? NODES + 0x400 * pool++ : 0; }
u32 func_000D6C10(u32 p) { rec(2, p, 0, 0, 0); return 0; }
static void node(u32);
u32 func_00104DB0(u32 n) { rec(3, n, 0, 0, 0); node(n); return n; }
u32 func_00104E30(A16) { rec(4, a, b, 0, 0); M32(a + 0x148) = rnd() % 4 != 0; return 0; }
u32 func_00102DC0(A16) { rec(5, a, b, c, d); MF(a + 0x20) = rf(); return 0; }
u32 dc_emit_late(u32 a, u32 b, u32 c, u32 d) { rec(5, a, b, c, d); MF(a + 0x20) = rf(); return 0; }
void dc_emit_now(u32, u32) { abort(); }
u32 __real_func_00101E20(u32) { return 0; } u32 __wrap_func_00101E20(u32);
u32 h_delete(A16) { rec(6, a, b, 0, 0); memset((void *)(uintptr_t)(a + 4), 0, 0x3BC); M32(a + 0x13C) = 0xDEAD0000u; M32(a + 0x140) = 0xDEAD0004u; return 0; }
void *mips_resolve(u32 t) { if (t == 0x00104D30) return (void *)h_delete; return (void *)(uintptr_t)t; }
void *mips_resolve_w(u32 t, u32, u32, u32) { return mips_resolve(t); }
/* the draw's callees: not reached here */
#define NO(r, f, ...) r f(__VA_ARGS__) { abort(); }
NO(u32, __real_func_00101890, u32, u32, u32, u32) NO(u32, __real_func_00101610, u32, u32, u32, u32) NO(u32, __real_func_00101AB0, u32, u32, u32, u32) NO(u32, __real_func_00101120, u32, u32, u32, u32, u32, u32, u32, u32) NO(u32, func_000FFD20, u32)
NO(u32, func_000FF6E0, u32, u32, u32, u32) NO(u32, __wrap_func_00537B60, u32, u32) NO(u32, Matrix4_Multiply, u32, u32, u32) NO(u32, func_005184C0, u32, u32, u32)
}
#define TRACK (KEYS + 0x100 * (rnd() % 64))
static void node(u32 n) {
    for (u32 k = 0; k < 0x3C0; k += 4) MF(n + k) = rf();
    const u32 parts = 1 + rnd() % 3;
    M32(n + 0x5C) = 0; M32(n) = RLO + 0x80; M32(n + 4) = 1 + rnd() % 4; M32(n + 8) = 0;
    M32(n + 0x60) = rnd() & 7; M32(n + 0x11C) = parts; M32(n + 0x114) = rnd() % 4 == 0;
    M32(n + 0x64) = n + 0x150; M32(n + 0x68) = n + 0x180; M32(n + 0x74) = n + 0x1B0; M32(n + 0x78) = n + 0x1E0;
    M32(n + 0x6C) = n + 0x210; M32(n + 0x70) = n + 0x220; M32(n + 0x7C) = n + 0x230; M32(n + 0x80) = n + 0x240; M32(n + 0x124) = n + 0x280;
    for (u32 i = 0; i < parts; i++) {
        M32(n + 0x210 + 4 * i) = rnd() % 3; M32(n + 0x220 + 4 * i) = TRACK; M32(n + 0x230 + 4 * i) = rnd() % 3; M32(n + 0x240 + 4 * i) = TRACK;
        for (u32 k = 0; k < 12; k += 4) MF(n + 0x1B0 + 16 * i + k) = rnd() % 4 ? (f32)(int)(rnd() % 200000) - 100000.0f : 0.0f;
    }
    M32(n + 0xB0) = rnd() % 3; M32(n + 0xB4) = TRACK; M32(n + 0x118) = rnd() % 3; M32(n + 0x110) = TRACK;
    M32(n + 0xC) = rnd() % 40; M32(n + 0x10) = rnd() % 10 ? M32(n + 0xC) + rnd() % 12 : 0;
    M32(n + 0x130) = rnd() % 4; M32(n + 0x144) = rnd() % 3; M32(n + 0x13C) = M32(n + 0x140) = 0;
}
static u8 s0[RSZ], s1[RSZ], e1[RSZ];
static int run(int argc, char **argv) {
    char nm[] = "/tmp/tpXXXXXX"; int fd = mkstemp(nm); unlink(nm); if (ftruncate(fd, WSZ)) return 2;
    if (mmap((void *)(uintptr_t)WLO, WSZ, 3, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != (void *)(uintptr_t)WLO) { printf("map\n"); return 2; }
    for (int i = 0; i < 1026; i++) MF(0x00816C10u + 4 * i) = sinf(i * (3.14159265f / 2048.0f));
    for (int i = 0; i < 16; i++) MF(0x00768BB0u + 4 * i) = i / 16.0f;
    MF(0x0082DBDCu) = 1e30f;   /* floor's "huge" */
    dc_vu0_vf[0][3] = 1.0f;
    const u32 N = argc > 1 ? atoi(argv[1]) : 100000; long bad = 0, nodes = 0, gone = 0, born = 0, ends = 0;
    for (u32 seed = 1; seed <= N; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull; h_sp = 0; logn = 0; memset((void *)(uintptr_t)RLO, 0, RSZ);
        M32(RLO + 0x88) = 0x00104D30;
        for (u32 t = 0; t < 64; t++) for (u32 k = 0; k < 4; k++) { const u32 q = KEYS + 0x100 * t + 0x40 * k; M32(q) = rnd() % 50; for (u32 j = 4; j < 0x40; j += 4) MF(q + j) = rf(); }
        const u32 n = rnd() % 8, em = rnd() % 4;
        M32(FX + 4) = rnd() % 60; M32(FX + 8) = rnd() % 3 ? rnd() % 64 : 0xFFFFFFFFu; M32(FX + 0xC) = em; M32(FX + 0x10) = rnd() % 10 ? EMIT : 0; M32(FX + 0x18) = rnd() % 10 ? HEADS : 0;
        M32(FX + 0x1C) = (rnd() % 5 ? 0 : 8) | (rnd() & 1) << 7 | (rnd() & 7);
        if (!M32(FX + 0x18)) M32(FX + 0x1C) = M32(FX + 0x1C) | 8;   /* births need the heads */
        for (u32 i = 0; i < 3; i++) {
            const u32 e = EMIT + 0xBE0 * i;
            M32(e) = rnd() % 4; M32(e + 0xC) = rnd() % 40; M32(e + 0x10) = M32(e + 0xC) + rnd() % 40; M32(e + 0x14) = 1 + rnd() % 30; M32(e + 0x18) = rnd() % 4;
            for (u32 k = 0; k < 4; k++) { const u32 q = e + 16 * k; M32(q + 0x1C) = rnd() % 16; MF(q + 0x20) = rnd() % 100 * 0.05f; MF(q + 0x24) = rnd() % 100 * 0.01f; MF(q + 0x28) = ((int)(rnd() % 100) - 50) * 0.002f; }
            MF(e + 0x264) = rnd() % 200 * 0.5f; M32(e + 0x274) = rnd() % 8;
        }
        pool = 0; u32 prev = 0;
        for (u32 i = 0; i < n; i++) {
            const u32 q = NODES + 0x400 * pool++; node(q); M32(q + 0x140) = prev; if (prev) M32(prev + 0x13C) = q; else M32(FX + 0x14) = q; prev = q;
            if (rnd() & 1) M32(HEADS + 4 * M32(q + 0x144)) = q;
        }
        /* rate 0: the quotient is beyond an int; the console saturates, this host does not */
        const u32 a1 = rnd(), a2 = rnd(), rate = rnd() % 16 ? (rnd() & 1 ? 60 : 30) : 1 + rnd() % 3, pool0 = pool; const u64 rs0 = rs;
        memcpy(s0, (void *)(uintptr_t)RLO, RSZ);
        M32(0x00870A24u) = M32(0x00870A28u) = M32(0x00870A2Cu) = 0;
        const u32 r0 = func_001054A0(FX, a1, a2, rate, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), g0 = M32(0x00870A24u), g1 = M32(0x00870A28u), g2 = M32(0x00870A2Cu), l0 = logn;
        memcpy(s1, (void *)(uintptr_t)RLO, RSZ); memcpy((void *)(uintptr_t)RLO, s0, RSZ);
        nodes += n; for (u32 k = 0; k < l0 && k < 256; k++) { const u32 c = *(u32 *)(s1 + (LOG - RLO) + 20 * k); gone += c == 6; born += c == 5; ends += c == 2; }
        rs = rs0; pool = pool0; logn = 0; h_sp = 0; M32(0x00870A24u) = M32(0x00870A28u) = M32(0x00870A2Cu) = 0;
        const u32 r1 = __wrap_func_001054A0(FX, a1, a2, rate);
        __wrap_func_00101E20(FX);
        memcpy(e1, (void *)(uintptr_t)RLO, RSZ);
        const int g = g0 != M32(0x00870A24u) || g1 != M32(0x00870A28u) || g2 != M32(0x00870A2Cu) || l0 != logn;
        if (r0 != r1 || g || memcmp(s1, e1, RSZ)) {
            if (bad++ < 5) { u32 k = 0; while (k < RSZ && s1[k] == e1[k]) k++; k &= ~3u; printf("seed %u: result %u %u, globals %d, first difference %x: %08x %08x\n", seed, r0, r1, g, RLO + k, k < RSZ ? *(u32 *)(s1 + k) : 0, k < RSZ ? *(u32 *)(e1 + k) : 0); }
        }
    }
    printf("test_partupd: %s, %u effects (%ld nodes, %ld deletions, %ld births, %ld arrays freed), %ld differ\n", bad ? "FAIL" : "OK", N, nodes, gone, born, ends, bad);
    return bad != 0;
}
static ucontext_t uc0, uc1; static int gc, rc; static char **gv;
static void entry(void) { rc = run(gc, gv); }
int main(int argc, char **argv) {
    void *st = mmap(0, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); gc = argc; gv = argv;
    getcontext(&uc1); uc1.uc_stack.ss_sp = st; uc1.uc_stack.ss_size = 1 << 20; uc1.uc_link = &uc0; makecontext(&uc1, entry, 0); swapcontext(&uc0, &uc1); return rc;
}
