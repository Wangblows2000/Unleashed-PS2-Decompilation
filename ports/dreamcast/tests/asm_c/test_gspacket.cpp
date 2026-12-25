/* Host part of tests/asm_c/test_gspacket.sh: src/platform/dc_gspacket.c against the translated originals (bin2asm +
 * mips2c of SLUS_218.46), the packet close 0x537B60 included on both sides. PS2 window 0x00700000-0x00B00000 mapped at its
 * own address and at 0x20000000 / 0x30000000 more (one memory), as on the console. Random contexts, channels, packets,
 * sources in the packet buffer, unaligned addresses; mesh kicks with every key, old and new programs and the other draw modes. Compared: the whole window, the return value where the original has one,
 * and the arguments of 0x537AE0 (shared-buffer notice of the close). */
#define _GNU_SOURCE 1
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef uint16_t u16;
#define WLO 0x00700000u
#define WSZ 0x00400000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile u16 *)(uintptr_t)(a))
#define TBL 0x0076A000u
#define GLO 0x00873000u
#define SHD 0x008A4000u
#define NND 0x0089C000u
#define CTX 0x00900000u
#define TAG 0x00901000u
#define BUF 0x00902000u
#define SRC 0x00906000u
#define END 0x0090C000u
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
#define SIG u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define FNS X(00537960, 2, 1) X(005371A0, 1, 1) X(005371B0, 1, 1) X(00538210, 1, 1) X(00537D40, 4, 1) X(00536B00, 1, 1) \
            X(005380D0, 1, 1) X(00536110, 1, 0) X(00537210, 1, 0) X(00537220, 3, 0) X(00536980, 3, 0) \
            X(00536960, 3, 1) X(00536390, 1, 1) X(005363A0, 1, 1) X(005363C0, 1, 0) X(005363D0, 1, 0) X(00536410, 1, 1) X(00536420, 1, 1) \
            X(00536940, 0, 1) X(00536CE0, 0, 1) X(00536A60, 2, 0) X(00537EA0, 1, 0) X(005371F0, 0, 0) X(00523B80, 0, 1) X(00523060, 1, 0) \
            X(0052CF60, 1, 0) FX(00527CE0, 3, 0) FX(00536460, 1, 1)
#define X(n, a, r) u32 func_##n(SIG); u32 __wrap_func_##n(u32, u32, u32, u32);
#define FX(n, a, r) u32 func_##n(SIG); u32 __wrap_func_##n(f32, f32, f32);
FNS
#undef X
#undef FX
u32 func_00537B60(SIG); u32 __wrap_func_00537B60(u32, u32);
static u32 tr[4];
u32 func_00537AE0(u32 a, u32 b, u32 c) { tr[0]++; tr[1] = a; tr[2] = b; tr[3] = c; return a ^ b * 3 ^ c * 7; }
u32 func_00529FC0(SIG) { return 0; } u32 func_00529DB0(SIG) { tr[3] ^= 5; return 0; } u32 func_00529C50(SIG) { tr[3] ^= 9; return 0; }   /* 0x52CF60 in the other draw modes */
u32 __real_func_0052CF60(u32 a) { return func_0052CF60(a, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 func_00222AB0(u32) { return 0; } u32 __real_func_004E4930(u32, u32, u32) { return 0; } u32 __real_func_004E5E40(u32) { return 0; }   /* the radar wrappers: not run here */
}
extern "C" {
u32 func_005371C0(SIG); u32 func_00523300(SIG); u32 func_0052BAA0(SIG); u32 __wrap_func_00523300(u32); u32 __wrap_func_0052BAA0(u32); u32 dc_gp_mvp(u32, u32); u32 dc_gp_reg0(u32);
u32 func_005184C0(u32 d, u32 a, u32 b) { u32 t[16]; for (int k = 0; k < 16; k++) t[k] = M32(a + 4 * k) * 31 ^ M32(b + 4 * k); for (int k = 0; k < 16; k++) M32(d + 4 * k) = t[k]; return 0; }
static u32 light1(u32 d, u32 n, u32 m) { for (int k = 0; k < 16; k++) M32(d + 4 * k) = M32(m + 4 * k) * 7 ^ M32(n); return 0; }
static u32 light2(u32 d, u32 n, u32 m) { for (int k = 0; k < 16; k++) M32(d + 4 * k) = M32(m + 4 * k) * 9 ^ M32(n + 4); return 0; }
void *mips_resolve(u32 a) { if (a != 1 && a != 2) abort(); return a == 1 ? (void *)light1 : (void *)light2; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
}
extern "C" {
u32 func_00528A10(SIG); u32 func_00509D80(SIG); u32 func_0051EDE0(SIG); u32 __wrap_func_00528A10(u32); u32 __wrap_func_00509D80(u32, u32); u32 __wrap_func_0051EDE0(u32);
u32 __real_func_00528A10(u32 a) { tr[2] ^= a; return 0; }
u32 func_00537310(SIG) { return 0; }   /* mode 1: not run here */
}
extern "C" { u32 func_000DF3A0(SIG); u32 __wrap_func_000DF3A0(u32); }
extern "C" { u32 func_00537E30(SIG); u32 func_005381A0(SIG); u32 func_00522E50(SIG); u32 __wrap_func_00537E30(u32, u32, u32); u32 __wrap_func_005371C0(u32, u32);
u32 __wrap_func_005381A0(u32, u32, u32); u32 __wrap_func_00522E50(u32, u32, u32);
u32 __real_func_00522E50(u32 a, u32 b, u32 c) { return func_00522E50(a, b, c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); } }
static u32 n_r3(u32 a, u32 b, u32 c, u32) { return __wrap_func_00537E30(a, b, c); }
static u32 n_r2(u32 a, u32 b, u32, u32) { return __wrap_func_005371C0(a, b); }
static u32 n_tag(u32 a, u32 b, u32 c, u32) { return __wrap_func_005381A0(a, b, c); }
static u32 n_pal(u32 a, u32 b, u32 c, u32) { return __wrap_func_00522E50(a, b, c); }
static u32 n_fog(u32 a, u32, u32, u32) { return __wrap_func_000DF3A0(a); }
static u32 n_tx(u32 a, u32, u32, u32) { return __wrap_func_00528A10(a); }
static u32 n_ts(u32 a, u32 b, u32, u32) { return __wrap_func_00509D80(a, b); }
static u32 n_tn(u32 a, u32, u32, u32) { return __wrap_func_0051EDE0(a); }
#define SG u32 a, u32 b, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
static u32 o_mvp(SG) { static u32 t[16] __attribute__((aligned(16))); func_005184C0((u32)(uintptr_t)t, a, b); return func_00536B00((u32)(uintptr_t)t, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
static u32 o_reg0(SG) { return func_005371C0(a, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
static u32 n_mvp(u32 a, u32 b, u32, u32) { return dc_gp_mvp(a, b); }
static u32 n_reg0(u32 a, u32, u32, u32) { return dc_gp_reg0(a); }
static u32 n_l1(u32 a, u32, u32, u32) { return __wrap_func_00523300(a); }
static u32 n_l2(u32 a, u32, u32, u32) { return __wrap_func_0052BAA0(a); }
typedef u32 (*ofn)(SIG); typedef u32 (*nfn)(u32, u32, u32, u32); typedef u32 (*ffn)(f32, f32, f32);
static const struct { const char *name; ofn o; nfn n; ffn f; int ret; } F[] = {
#define X(n, a, r) { #n, func_##n, __wrap_func_##n, 0, r },
#define FX(n, a, r) { #n, func_##n, 0, __wrap_func_##n, r },
FNS
#undef X
#undef FX
    { "projection * matrix", o_mvp, n_mvp, 0, 1 }, { "register packet", o_reg0, n_reg0, 0, 1 },
    { "light 523300", func_00523300, n_l1, 0, 0 }, { "light 52BAA0", func_0052BAA0, n_l2, 0, 0 },
    { "textures 528A10", func_00528A10, n_tx, 0, 0 }, { "textures 509D80", func_00509D80, n_ts, 0, 0 }, { "names 51EDE0", func_0051EDE0, n_tn, 0, 1 }, { "fog DF3A0", func_000DF3A0, n_fog, 0, 0 },
    { "register 5371C0", func_005371C0, n_r2, 0, 1 }, { "register 537E30", func_00537E30, n_r3, 0, 1 }, { "tag 5381A0", func_005381A0, n_tag, 0, 1 },
    { "matrices 522E50", func_00522E50, n_pal, 0, 1 },
};
enum { NF = sizeof F / sizeof *F };
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static const struct { u32 a, n; } R[] = { { TBL, 0x3000 }, { GLO, 0x1000 }, { SHD, 0x2000 }, { CTX, END - CTX }, { NND, 0x1000 }, { NND + 0x2000, 0x1000 } };
enum { NR = sizeof R / sizeof *R };
static u8 S0[NR][0xC000], S1[NR][0xC000], S2[NR][0xC000];
static void save(u8 (*d)[0xC000]) { for (int k = 0; k < NR; k++) memcpy(d[k], (void *)(uintptr_t)R[k].a, R[k].n); }
static void load(u8 (*d)[0xC000]) { for (int k = 0; k < NR; k++) memcpy((void *)(uintptr_t)R[k].a, d[k], R[k].n); }
int main(void) {
    const int fd = memfd_create("w", 0);
    if (fd < 0 || ftruncate(fd, WSZ)) return 2;
    for (u32 b = 0; b <= 0x30000000u; b += 0x10000000u) if (b != 0x10000000u &&
        mmap((void *)(uintptr_t)(b + WLO), WSZ, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != (void *)(uintptr_t)(b + WLO)) {
        printf("test_gspacket: cannot map the PS2 window\n"); return 2; }
    const long N = getenv("CASES") ? atol(getenv("CASES")) : 1100000;
    long bad = 0, notice = 0, same = 0, per[NF] = {0};
    for (long it = 1; it <= N; it++) {
        rs = (u64)it * 0x9E3779B97F4A7C15ull + 11;
        if (it % 16 == 1) for (int k = 0; k < NR; k++) for (u32 a = R[k].a; a < R[k].a + R[k].n; a += 4) M32(a) = rnd();
        const int f = it % NF;
        const u32 g = CTX + 16 * (rnd() % 8), ch = rnd() % 4, c = g + 64 * ch;
        for (u32 k = 0; k < 0x60; k++) M32(CTX + 4 * k) = rnd();
        M16(g + 4) = (u16)ch;
        M32(c + 0x24) = TAG + 16 * (rnd() % 64);
        M32(c + 0x2C) = (BUF + 16 * (rnd() % 256) + (rnd() % 8 == 0 ? 4 * (rnd() % 4) : 0)) | (rnd() % 4 == 0 ? 0x20000000u : 0);
        M32(c + 0x30) = M32(c + 0x2C);
        M32(g + 0x10) = rnd() % 16;
        M32(0x00873F48u) = g; M32(0x00872894u) = 1; M32(0x00872898u) = 2;
        u32 a[4] = { rnd(), rnd(), rnd(), rnd() };
        u32 src = rnd() % 4 ? SRC + 16 * (rnd() % 256) + (rnd() % 8 == 0 ? rnd() % 16 & ~3u : 0) : BUF + 16 * (rnd() % 300);
        const f32 x[3] = { (f32)(rnd() % 1001) / 1000.0f, (f32)(rnd() % 1001) / 1000.0f, (f32)(rnd() % 1001) / 1000.0f };
        u32 len = 4;
        switch (f) {
        case 0: a[0] = g; break;
        case 2: a[0] = M32(c + 0x30) + 4 * (rnd() % 200); if (rnd() % 2) a[0] |= 0x30000000u; break;
        case 3: a[0] = src; M32(src) = (M32(src) & 0xFFFF8000u) | (len = rnd() % 8 ? rnd() % 40 : rnd() % 260); len++; break;
        case 4: a[0] = g; if (rnd() % 2) a[1] &= 0x3FF; a[2] = src; a[3] = len = 1 + rnd() % (rnd() % 8 ? 8 : 200); break;
        case 5: a[0] = src; break;
        case 6: a[0] = (a[0] & ~0xFFu) | rnd() % 8;
            for (u32 k = 0, m = rnd() % 5; k < 22; k++) if (rnd() % 4 >= m) {
                const u32 s = SHD + 0x350 + (a[0] & 0xFF) * 0x160 + 16 * k;
                M32(s + 8) = 0; if (rnd() % 8) M32(s + 12) = 0;
            }
            break;
        case 7: a[0] = (rnd() & 0x80100000u) | (rnd() % 6 << 16) | (rnd() % 3 << 12) | rnd() % 24;   /* 24 entries: the tables lie together */
            for (u32 t = 0x0076BC00u; t < 0x0076C800u; t += 4) M32(t) = SRC + 4 * (rnd() % 1024);
            break;
        case 11: a[0] &= 0x3FF; a[1] = src; a[2] = len = 1 + rnd() % 8; break;
        case 12: case 13: case 16: a[0] = src; break;
        case 17: a[0] = rnd() % 3 | (rnd() & 0xFFFFFF00u); break;
        case 20: a[0] = (rnd() & 0xFFFFFF00u) | rnd() % 5; a[1] = src; break;
        case 21: a[0] = g; break;
        case 28: a[0] = 0x0089C6E0u; a[1] = SRC + 16 * (rnd() % 256); break;
        case 37: a[0] = g; break;
        case 38: a[0] = SRC + 16 * (rnd() % 256); a[2] = rnd() % 8 ? rnd() % 40 : rnd(); a[1] = rnd() % 4 ? a[2] * 16 + 16 + rnd() % 3 - 1 : rnd() % 2 ? 0xFFFFFFFFu : rnd(); break;
        case 39: a[0] = SRC; a[1] = SRC + 0x2000 + 4 * (rnd() % 16); a[2] = rnd() % 24; for (u32 k = 0; k < 24; k++) M32(a[1] + 4 * k) = rnd() % 100; break;
        case 35: {   /* often the last fog again, or one word of it changed */
            static u32 last[8]; volatile f32 *const o = (volatile f32 *)(uintptr_t)SRC; a[0] = SRC;
            for (u32 k = 1; k < 12; k++) o[k] = (f32)(int)(rnd() % 1200 - 100) / 1000.0f;
            o[9] = (f32)(rnd() % 50); o[10] = rnd() % 8 ? (f32)(rnd() % 5000) : o[9]; *(volatile f32 *)(uintptr_t)0x0076BA1Cu = rnd() % 16 ? (f32)(1 + rnd() % 4) : 0.0f;
            if (rnd() % 2) for (u32 k = 3; k < 11; k++) if (k != 6 && rnd() % 12) M32(SRC + 4 * k) = last[k - 3];
            for (u32 k = 3; k < 11; k++) last[k - 3] = M32(SRC + 4 * k);
            M32(SRC) = rnd() % 4; break; }
        case 32: case 33: {   /* list, set, the two buffers met or not */
            const u32 l = SRC + 0x100, p = SRC + 0x200, s = SRC + 0x40;
            for (u32 k = 0; k < 5; k++) { const u32 q = l + 16 * k; M32(q) = rnd() % 7; M32(q + 4) = rnd() % 64; M32(q + 8) = rnd() % 32; M32(q + 0xC) = p; }
            for (u32 k = 0; k < 8; k++) M32(p + 4 * k) = SRC + 16 * (rnd() % 256);
            M32(0x00873E48u) = 0; M32(0x00873E80u) = SRC + 0x300; M32(SRC + 0x300) = rnd();
            M32(0x0089CAC0u) = rnd(); M32(0x0089CAC4u) = rnd() % 96; *(volatile u8 *)(uintptr_t)0x0089CAE4u = rnd() % 2; M32(0x0089CACCu) = rnd() % 96; M32(0x0089CAD0u) = rnd() % 96;
            M32(0x0089EE10u) = rnd() % 2; M32(0x0089EEECu) = rnd() % 96; M32(0x0089EEF0u) = rnd() % 32; M32(0x0089EF08u) = rnd() % 3 ? SRC + 0x500 : 0;
            a[0] = l;
            if (f == 33) { a[0] = s; a[1] = rnd() % 5; M32(s + 0x24) = rnd() % 4; M32(s + 0xC) = rnd() % 4; M32(s + 0x1C) = rnd() % 5; M32(s + 0x20) = s + 0x40;
                for (u32 k = 0; k < 5; k++) M32(s + 0x40 + 4 * k) = l + 16 * k; }
            break; }
        case 30: case 31: a[0] = SRC + 16 * (rnd() % 256); break;
        case 24: case 25: {   /* the mesh's kick: key, tables of programs, last key, draw mode */
            a[0] = SRC + 0x40 * (rnd() % 16); const u32 m = SRC + 0x400 + 0x10 * (rnd() % 16); M32(a[0] + 4) = m; M32(m) = rnd() % 16; M32(m + 4) = rnd() % 300;
            for (u32 t = 0x0076A2B0u; t < 0x0076BC00u; t += 4) M32(t) = SRC + 0x800 + 4 * (rnd() % 512);
            for (u32 t = 0x0076BC00u; t < 0x0076C800u; t += 4) M32(t) = SRC + 4 * (rnd() % 1024);
            for (u32 t = SRC + 0x800; t < SRC + 0x1200; t += 4) M32(t) = (rnd() & 0x80100000u) | (rnd() % 6 << 16) | (rnd() % 3 << 12) | rnd() % 24;
            const u32 k = rnd() % 8 ? (rnd() & 0xFF7F) | (rnd() % 3 << 16) : 0x1C000u | (rnd() & 0x3FF);
            M32(0x0089C934u) = k; M32(0x0089C900u) = rnd() & 1; M32(0x0089C940u) = rnd() & 1; M32(0x0089C924u) = (rnd() & 3) | (rnd() % 8 == 0 ? 4u << rnd() % 5 : 0);
            u32 q = k; if (M32(0x0089C900u) && M32(0x0089C940u)) q |= 0x2000; q |= (M32(m) & 3) << 11 | (M32(m) & 8) << 28;
            if (rnd() & 1) M32(0x0089C954u) = q;
            same += M32(0x0089C954u) == q; break; }
        }
        if (f == 3 || f == 4 || f == 5 || f == 11 || f == 12 || f == 13 || f == 16 || f == 20) {   /* a source in the part being written: not in the game, left out (gp_fill) */
            const u32 dd = M32(c + 0x2C) & 0x0FFFFFC0u;
            if (src < dd + 16 * len + 96 && src + 16 * len + 16 > dd) { const u32 q = SRC + 16 * (rnd() % 256); if (f == 3) M32(q) = M32(src); a[f == 4 ? 2 : f == 11 || f == 20 ? 1 : 0] = q; }
        }
        save(S0);
        tr[0] = 0; h_sp = 0;
        const u32 r0 = F[f].o(a[0], a[1], a[2], a[3], rnd(), rnd(), rnd(), rnd(), x[0], x[1], x[2], 0, 0, 0, 0, 0);
        u32 t0[4]; memcpy(t0, tr, 16); save(S1); load(S0);
        tr[0] = 0;
        const u32 r1 = F[f].f ? F[f].f(x[0], x[1], x[2]) : F[f].n(a[0], a[1], a[2], a[3]);
        save(S2);
        per[f]++; notice += t0[0];
        if (bad && getenv("CASES")) break;   /* a control: one is enough */
        int d = 0; for (int k = 0; k < NR; k++) d |= memcmp(S1[k], S2[k], R[k].n);
        if ((d || t0[0] != tr[0] || (t0[0] && memcmp(t0, tr, 16)) || (F[f].ret && r0 != r1)) && bad++ < 8)
            printf("test_gspacket: %s MISMATCH case %ld: v0 %08x / %08x, notices %u / %u, memory %s\n", F[f].name, it, r0, r1, t0[0], tr[0], d ? "differs" : "same");
    }
    printf("test_gspacket: %ld calls (%ld each), %ld with the shared-buffer notice, %ld kicks of the last program, %s (%ld mismatches)\n", N, per[1], notice, same, bad ? "FAIL" : "PASS", bad);
    return bad != 0;
}
