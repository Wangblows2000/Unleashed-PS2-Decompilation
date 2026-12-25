/* Host part of tests/asm_c/test_hkpose.sh: the natives of src/platform/dc_hkpose.c against the translated originals on
 * random controls and poses. Compared: the whole guest area, the call log, v0 where a caller uses it. +0 == -0. */
#include <fenv.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define M16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define BASE 0x00900000u
#define SIZE 0x00010000u
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 lo, f32 hi) { return lo + (hi - lo) * (f32)(rnd() & 0xFFFFFF) / 16777215.0f; }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u32 lg[2][65536], nl[2], pass_;
static void L(u32 v) { if (nl[pass_] < 65536) lg[pass_][nl[pass_]++] = v; else abort(); }
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & 0x7FFF0u; return h_stack + sizeof h_stack - 0x1000 - h_sp - n; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
#define DECL(f) u32 func_##f(FA); u32 __wrap_func_##f(FA);
DECL(00543E90) DECL(00542890)
u32 func_00545270(FA); u32 __wrap_func_00545270(u32, u32, u32, u32);
u32 func_0054D6C0(FA); u32 __wrap_func_0054D6C0(u32, u32);
u32 func_0025E800(FA); u32 __wrap_func_0025E800(u32, u32, u32);
u32 func_0025E3F0(FA); u32 __wrap_func_0025E3F0(u32, u32, u32, u32, f32);
DECL(002602E0)
u32 func_005432C0(FA); u32 __wrap_func_005432C0(u32, u32, u32, u32, u32, u32);
u32 func_0054D3C0(FA); u32 __wrap_func_0054D3C0(u32, u32, u32, u32, u32);
u32 func_005436F0(FA); u32 __wrap_func_005436F0(u32, u32);
u32 func_00260250(FA); u32 __wrap_func_00260250(u32, u32, u32, u32);
DECL(005447E0)
static u32 cdelta(FA) { L(0x119); L(a0); L(fb(f12)); MF(a1) = 0.25f; M32(a2) = 3; return 0; }
static u32 adelta(FA) { L(0x11A); L(a0); L(a1); L(fb(f12)); L(fb(f13)); for (u32 k = 0; k < 12; k++) MF(a2 + 4 * k) = MF(a0 + 0xC) * (f32)k - f12; return 0; }
u32 func_0054DA20(u32 a, u32 b, u32, u32, u32, u32, u32, u32, f32 f) { L(0x4DA20); L(fb(f)); for (u32 k = 0; k < 4; k++) L(M32(b + 4 * k)); MF(a) = f; return 0; }
f32 func_0067B488(f32 f) { L(0x7B488); L(fb(f)); return f * 0.5f; }
u32 func_00681890(u32 a, u32 b) { return strcmp((const char *)(uintptr_t)a, (const char *)(uintptr_t)b); }
static u32 listen(FA) { L(0x115); L(a0); L(a1); L(fb(f12)); L(MF(a1 + 8) != 0 ? M32(a1 + 8) : 0); return 0; }
static u32 listenn(FA) { L(0x116); L(a0); L(a1); L(a2); L(fb(f12)); L(MF(a1 + 8) != 0 ? M32(a1 + 8) : 0); return 0; }
static u32 other(FA) { L(0x117); L(a0); L(fb(f12)); return 0; }
static u32 view(FA) { L(0x118); L(a0); return 0x1234; }
static void *target(u32 a) {
    switch (a) {
    default: if (a == (u32)(uintptr_t)__wrap_func_00542890) return (void *)(pass_ ? __wrap_func_00542890 : func_00542890); break;
    case 0x00542890: return (void *)(pass_ ? __wrap_func_00542890 : func_00542890);
    case 0x00F00008: case 0x00F0000C: return (void *)listenn;
    case 0x00F00010: case 0x00F00014: return (void *)listen;
    case 0x00F00100: return (void *)other;
    case 0x00F00018: return (void *)cdelta;
    case 0x00F00030: return (void *)adelta;
    case 0x00F00200: return (void *)view;
    }
    printf("test_hkpose: computed call to %08x\n", a); abort();
}
void *mips_resolve(u32 a) { return target(a); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return target(a); }
void *dc_ic_miss(void *, u32 a) { return target(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return target(a); }
u32 func_005184C0(u32 d, u32 a, u32 b) { L(0x184C0); L(a); L(b); for (u32 k = 0; k < 16; k++) M32(d + 4 * k) = a * 7 + b * k; return d; }
u32 func_0051E430(u32 a, u32 b, u32 c) { L(0x1E430); L(a); L(b); L(c); return 0; }
u32 func_000D94E0(void) { L(0xD94E0); return 0x77; }
u32 func_0051D960(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) { L(0x1D960); L(a); L(b); L(c); L(d); for (u32 k = 0; k < 16; k++) L(M32(e + 4 * k)); L(f); L(g); return 0; }
u32 func_0052CA90(FA) { L(0x2CA90); L(a0); L(a1); L(a2); L(a3); L(t0); return 0x52; }
u32 func_005239A0(FA) { L(0x239A0); L(a0); L(a1); L(a2); L(a3); L(t0); return 0x23; }
}
enum { K_CTL, K_BONE, K_INV, K_REL, K_SCALE, K_NODES, K_BLEND, K_NORM, K_ADD, K_NAME, K_DELTA, K_N };
static const char *const names[K_N] = { "543E90/542890", "545270", "54D6C0", "25E800", "25E3F0", "2602E0", "5432C0", "54D3C0", "5436F0", "260250", "5447E0" };
#define CTL(i) (BASE + 0x1000u + 0xA0u * (i))
#define POSE (BASE + 0x8000u)
#define SKEL (BASE + 0x8040u)
#define PAR (BASE + 0x8100u)
#define FLG (BASE + 0x8200u)
#define LOC (BASE + 0x9000u)
#define MOD (BASE + 0xA000u)
#define ROWS (BASE + 0xB000u)
#define OBJ (BASE + 0xC000u)
#define MAP (BASE + 0xC100u)
#define BLK (BASE + 0xD000u)
#define WGT (BASE + 0xD100u)
#define BYT (BASE + 0xD300u)
#define TMAP (BASE + 0xD400u)
static u32 nc, nb, bone, dflag, t0v; static f32 dt;
static void bones(u32 a) {
    for (u32 b = 0; b < nb; b++, a += 48) {
        for (u32 k = 0; k < 4; k++) MF(a + 4 * k) = rf(-20, 20);
        for (u32 k = 4; k < 8; k++) MF(a + 4 * k) = rf(-0.7f, 0.7f);
        for (u32 k = 8; k < 12; k++) MF(a + 4 * k) = rnd() % 16 == 0 ? 0.0f : rnd() % 2 ? 1.0f : rf(0.8f, 1.2f);
    }
}
static void setup(int kind) {
    for (u32 a = BASE; a < BASE + SIZE; a += 4) M32(a) = 0;
    M32(BASE + 0x100 + 0x14) = rnd() % 4 ? (u32)(uintptr_t)__wrap_func_00542890 : 0x00542890; M32(BASE + 0x120 + 0x14) = 0x00F00100;      /* control vtables */
    for (u32 k = 8; k <= 0x14; k += 4) M32(BASE + 0x140 + k) = 0x00F00000 + k;          /* listener's */
    M32(BASE + 0x200 + 0x24) = 0x00F00200;                                              /* view's */
    M32(BASE + 0x180) = BASE + 0x140; M32(BASE + 0x184) = BASE + 0x140; M32(BASE + 0x190) = BASE + 0x180; M32(BASE + 0x194) = BASE + 0x184;
    M32(BASE + 0x1A0) = BASE + 0x200; M32(0x00877F70u - 21188u) = BASE + 0x1A0;
    M32(BASE + 0x100 + 0x18) = M32(BASE + 0x120 + 0x18) = 0x00F00018; M32(BASE + 0x240 + 0x30) = 0x00F00030; MF(BASE + 0x20) = rnd() % 2 ? 0.0f : rf(0, 1);
    if (kind == K_CTL || kind == K_DELTA) {
        nc = rnd() % 40; dt = rnd() % 8 ? rf(0, 0.05f) : rf(-2, 2);
        M32(BASE + 0x10) = BASE + 0x400; M32(BASE + 0x14) = nc;
        for (u32 i = 0; i < nc; i++) {
            const u32 c = CTL(i), an = BASE + 0x800 + 0x10 * (i % 8), bi = BASE + 0x900 + 4 * (i % 8);
            M32(BASE + 0x400 + 4 * i) = c; M32(c) = rnd() % 16 ? BASE + 0x100 : BASE + 0x120;
            MF(an + 0xC) = rf(0.1f, 3); M32(bi) = kind == K_DELTA || rnd() % 32 ? an : 0; M32(c + 0x1C) = rnd() % 32 ? bi : 0;
            MF(c + 8) = rf(-0.5f, 3); MF(c + 0x30) = rf(0, 1); MF(c + 0x34) = rnd() % 4 ? 1.0f : rf(-30, 30);
            M32(c + 0x38) = rnd() % 5; M32(c + 0x3C) = rnd() % 5; M32(c + 0x40) = rnd() % 4 ? 0 : rnd() % 6;
            for (u32 k = 0x50; k < 0x70; k += 4) MF(c + k) = rnd() % 3 ? (f32)(rnd() % 2) : rf(-1, 1);
            MF(c + 0x70) = rf(0, 40); MF(c + 0x74) = rnd() % 2 ? 1.0f : rf(0, 1); M32(c + 0x78) = rnd() % 4;
            MF(c + 0x7C) = rnd() % 4 ? 0.0f : rf(0, 1); MF(c + 0x80) = rnd() % 4 ? 0.0f : rf(0, 1.5f);
            if (kind == K_DELTA && rnd() % 8) MF(c + 0xC) = 0; else MF(c + 0xC) = rf(-0.2f, 1);
            M32(an) = BASE + 0x240; M32(an + 4) = rnd() % 4;
            M32(c + 0x84) = BASE + 0x190; M32(c + 0x88) = rnd() % 4 ? 0 : 1 + rnd() % 2;
        }
        return;
    }
    nb = 1 + rnd() % 80; bone = rnd() % nb; dt = rnd() % 4 ? 1.0f : rf(0.5f, 10);
    M32(POSE) = SKEL; M32(SKEL + 4) = PAR; M32(SKEL + 0x10) = nb; M32(POSE + 4) = LOC; M32(POSE + 0x10) = MOD; M32(POSE + 0x1C) = FLG; M32(POSE + 0x28) = 0x01010101;
    for (u32 b = 0; b < nb; b++) { M16(PAR + 2 * b) = b && rnd() % 16 ? (rnd() % 2 ? b - 1 : rnd() % b) : 0xFFFF; M8(FLG + b) = dflag == 0 ? 2 : dflag == 1 ? 1 : rnd() & 3; }
    bones(LOC); bones(MOD);
    M32(OBJ + 4) = OBJ + 0x90; M32(OBJ + 0x90 + 0x28) = nb; M32(OBJ + 0x10) = 0x111; M32(OBJ + 0x14) = 0x222; M32(OBJ + 0x1C) = ROWS;
    M32(OBJ + 0x28) = SKEL; M32(OBJ + 0x30) = POSE; M32(OBJ + 0x80) = MAP;
    for (u32 i = 0; i < nb; i++) M32(MAP + 4 * i) = rnd() % 8 ? rnd() % nb : 0xFFFFFFFFu;
    t0v = rnd() % 8 != 0;
    if (kind == K_NAME) {   /* 24 names, now and then in another order */
        static u32 sw; if (rnd() % 64 == 0) sw = rnd() % 24;
        M32(OBJ + 0x7C) = BASE + 0xE000; M32(BASE + 0xE008) = BASE + 0xE100; if (nb > 24) nb = 24; M32(OBJ + 0x90 + 0x28) = nb;
        for (u32 i = 0; i < 24; i++) { M32(BASE + 0xE104 + 8 * i) = BASE + 0xE400 + 16 * i; sprintf((char *)(uintptr_t)(BASE + 0xE400 + 16 * i), "Bone_%u", (i + sw) % 24); sprintf((char *)(uintptr_t)(BASE + 0xE800 + 16 * i), "Bone_%u", i + 2); }
        bone = rnd() % 24;
    }
    M32(BLK) = LOC; M32(BLK + 4) = nb - 1 - (rnd() % 16 == 0 ? nb : 0); M32(BLK + 8) = rnd() % 4 ? nb : nb / 2; MF(BLK + 0xC) = rnd() % 2 ? 1.0f : rf(0, 1);
    M32(BLK + 0x10) = rnd() % 2 ? BYT : 0; M32(BLK + 0x14) = kind == K_ADD || rnd() % 4 ? TMAP : 0;
    for (u32 b = 0; b < nb; b++) {
        MF(WGT + 4 * b) = rnd() % 2 ? 1.0f : rnd() % 8 ? rf(0, 2) : 0.0f; M8(BYT + b) = rnd() % 3 ? rnd() : 255 * (rnd() % 2);
        M16(TMAP + 2 * b) = rnd() % 8 ? rnd() % nb : 0xFFFF;
        if (rnd() % 16 == 0) for (u32 k = 4; k < 8; k++) MF(MOD + 48 * b + 4 * k) = 0;
    }
}
static u32 run(int kind, u32 fl) {
    switch (kind) {
    case K_CTL: (pass_ ? __wrap_func_00543E90 : func_00543E90)(BASE, 0, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0); return 0;
    case K_BONE: return pass_ ? __wrap_func_00545270(POSE, bone, 0, 0) : func_00545270(POSE, bone, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    case K_INV: pass_ ? __wrap_func_0054D6C0(ROWS, LOC) : func_0054D6C0(ROWS, LOC, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); return 0;
    case K_REL: pass_ ? __wrap_func_0025E800(ROWS, LOC, MOD) : func_0025E800(ROWS, LOC, MOD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); return 0;
    case K_SCALE: pass_ ? __wrap_func_0025E3F0(OBJ, 0, 0, 0, dt) : func_0025E3F0(OBJ, 0, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0); return 0;
    case K_BLEND: { const u32 w = M32(BLK + 0x14) || nb % 2 ? WGT : 0; pass_ ? __wrap_func_005432C0(BLK, MOD, w, 0, 0, 0) : func_005432C0(BLK, MOD, w, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); return 0; }
    case K_NORM: pass_ ? __wrap_func_0054D3C0(MOD, WGT, nb, 0, 0) : func_0054D3C0(MOD, WGT, nb, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); return 0;
    case K_ADD: pass_ ? __wrap_func_005436F0(BLK, MOD) : func_005436F0(BLK, MOD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); return 0;
    case K_NAME: return pass_ ? __wrap_func_00260250(OBJ, BASE + 0xE800 + 16 * bone, 0, 0) : func_00260250(OBJ, BASE + 0xE800 + 16 * bone, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    case K_DELTA: (pass_ ? __wrap_func_005447E0 : func_005447E0)(BASE, ROWS, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0); return 0;
    default: return (pass_ ? __wrap_func_002602E0 : func_002602E0)(OBJ, 0x333, 0x444, fl, t0v, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8);
    }
}
static u32 in[SIZE / 4], out[SIZE / 4]; static long bad;
static void *body(void *) {
    fesetround(FE_TOWARDZERO);   /* as the SH-4 runs the game: an overflow gives the largest number, no infinity */
    for (int kind = 0; kind < K_N; kind++) {
        long diff = 0, logs = 0;
        for (u32 it = 0; it < 6000; it++) {
            dflag = rnd() % 4; setup(kind);
            const u32 fl = rnd() % 8; u32 rv[2];
            memcpy(in, (void *)(uintptr_t)BASE, SIZE);
            for (pass_ = 0; pass_ < 2; pass_++) {
                if (pass_) { memcpy(out, (void *)(uintptr_t)BASE, SIZE); memcpy((void *)(uintptr_t)BASE, in, SIZE); }
                h_sp = 0; nl[pass_] = 0; rv[pass_] = run(kind, fl);
            }
            u32 at = 0;
            for (u32 k = 0; k < SIZE / 4 && !at; k++) { const u32 x = out[k], y = M32(BASE + 4 * k); if (x != y && ((x | y) << 1)) at = BASE + 4 * k; }
            const int l = nl[0] != nl[1] || memcmp(lg[0], lg[1], 4 * nl[0]);
            logs += nl[0];
            if ((at || l || rv[0] != rv[1]) && diff++ < 3)
                printf("test_hkpose: %s case %u: at %08x orig %08x native %08x, log %d (%u/%u), v0 %x/%x\n", names[kind], it, at, at ? out[(at - BASE) / 4] : 0, at ? M32(at) : 0, l, nl[0], nl[1], rv[0], rv[1]);
        }
        printf("test_hkpose: %s: 6000 cases, %ld log words, %ld different\n", names[kind], logs, diff); bad += diff;
    }
    return 0;
}
int main(void) {
    if (mmap((void *)0x00800000, 0x00200000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)0x00800000) return 2;
    for (u32 k = 0; k < 4; k++) MF(0x008198B0u + 4 * k) = -0.5f;
    M32(0x00872F68u) = 0x00873000u;   /* monitor stream: empty */
    void *st = mmap(0, 1 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);   /* 32-bit stack addresses */
    setvbuf(stdout, 0, _IOLBF, 0);
    pthread_attr_t at; pthread_t th; pthread_attr_init(&at); pthread_attr_setstack(&at, st, 1 << 20);
    if (st == MAP_FAILED || pthread_create(&th, &at, body, 0)) return 2;
    pthread_join(th, 0);
    return bad != 0;
}
