/* Host part of tests/asm_c/test_gspacket.sh: src/platform/dc_gspacket.c against the translated originals (bin2asm +
 * mips2c of SLUS_218.46), the packet close 0x537B60 included on both sides. PS2 window 0x00700000-0x00B00000 mapped at its
 * own address and at 0x20000000 / 0x30000000 more (one memory), as on the console. Random contexts, channels, packets,
 * overlapping sources, unaligned addresses. Compared: the whole window, the return value where the original has one,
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
#define TBL 0x0076B000u
#define GLO 0x00873000u
#define SHD 0x008A4000u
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
            X(005380D0, 1, 1) X(00536110, 1, 0) X(00537210, 1, 0) X(00537220, 3, 0) X(00536980, 3, 0)
#define X(n, a, r) u32 func_##n(SIG); u32 __wrap_func_##n(u32, u32, u32, u32);
FNS
#undef X
u32 func_00537B60(SIG); u32 __wrap_func_00537B60(u32, u32);
static u32 tr[4];
u32 func_00537AE0(u32 a, u32 b, u32 c) { tr[0]++; tr[1] = a; tr[2] = b; tr[3] = c; return a ^ b * 3 ^ c * 7; }
u32 func_00222AB0(u32) { return 0; } u32 __real_func_004E4930(u32, u32, u32) { return 0; } u32 __real_func_004E5E40(u32) { return 0; }   /* the radar wrappers: not run here */
}
typedef u32 (*ofn)(SIG); typedef u32 (*nfn)(u32, u32, u32, u32);
static const struct { const char *name; ofn o; nfn n; int ret; } F[] = {
#define X(n, a, r) { #n, func_##n, __wrap_func_##n, r },
FNS
#undef X
};
enum { NF = sizeof F / sizeof *F };
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static const struct { u32 a, n; } R[] = { { TBL, 0x2000 }, { GLO, 0x1000 }, { SHD, 0x2000 }, { CTX, END - CTX } };
static u8 S0[4][0xC000], S1[4][0xC000], S2[4][0xC000];
static void save(u8 (*d)[0xC000]) { for (int k = 0; k < 4; k++) memcpy(d[k], (void *)(uintptr_t)R[k].a, R[k].n); }
static void load(u8 (*d)[0xC000]) { for (int k = 0; k < 4; k++) memcpy((void *)(uintptr_t)R[k].a, d[k], R[k].n); }
int main(void) {
    const int fd = memfd_create("w", 0);
    if (fd < 0 || ftruncate(fd, WSZ)) return 2;
    for (u32 b = 0; b <= 0x30000000u; b += 0x10000000u) if (b != 0x10000000u &&
        mmap((void *)(uintptr_t)(b + WLO), WSZ, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != (void *)(uintptr_t)(b + WLO)) {
        printf("test_gspacket: cannot map the PS2 window\n"); return 2; }
    const long N = getenv("CASES") ? atol(getenv("CASES")) : 1100000;
    long bad = 0, notice = 0, per[NF] = {0};
    for (long it = 1; it <= N; it++) {
        rs = (u64)it * 0x9E3779B97F4A7C15ull + 11;
        if (it % 16 == 1) for (int k = 0; k < 4; k++) for (u32 a = R[k].a; a < R[k].a + R[k].n; a += 4) M32(a) = rnd();
        const int f = it % NF;
        const u32 g = CTX + 16 * (rnd() % 8), ch = rnd() % 4, c = g + 64 * ch;
        for (u32 k = 0; k < 0x60; k++) M32(CTX + 4 * k) = rnd();
        M16(g + 4) = (u16)ch;
        M32(c + 0x24) = TAG + 16 * (rnd() % 64);
        M32(c + 0x2C) = (BUF + 16 * (rnd() % 256) + (rnd() % 8 == 0 ? 4 * (rnd() % 4) : 0)) | (rnd() % 4 == 0 ? 0x20000000u : 0);
        M32(c + 0x30) = M32(c + 0x2C);
        M32(g + 0x10) = rnd() % 16;
        M32(0x00873F48u) = g;
        u32 a[4] = { rnd(), rnd(), rnd(), rnd() };
        u32 src = rnd() % 4 ? SRC + 16 * (rnd() % 256) + (rnd() % 8 == 0 ? rnd() % 16 & ~3u : 0) : BUF + 16 * (rnd() % 300);
        if (f >= 3 && f <= 5) {   /* a source in the very line the copy takes without a fill (movca.l): left out, it would be destroyed */
            const u32 dd = (M32(c + 0x2C) & 0x0FFFFFF0u) + (f == 3 ? 0 : 16), e = (src & ~15u) - dd;
            if (e == 0 || e == (u32)-16) src += 64;
        }
        switch (f) {
        case 0: a[0] = g; break;
        case 2: a[0] = M32(c + 0x30) + 4 * (rnd() % 200); if (rnd() % 2) a[0] |= 0x30000000u; break;
        case 3: a[0] = src; M32(src) = (M32(src) & 0xFFFF8000u) | (rnd() % 8 ? rnd() % 40 : rnd() % 260); break;
        case 4: a[0] = g; if (rnd() % 2) a[1] &= 0x3FF; a[2] = src; a[3] = 1 + rnd() % (rnd() % 8 ? 8 : 200); break;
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
        }
        save(S0);
        tr[0] = 0; h_sp = 0;
        const u32 r0 = F[f].o(a[0], a[1], a[2], a[3], rnd(), rnd(), rnd(), rnd(), 0, 0, 0, 0, 0, 0, 0, 0);
        u32 t0[4]; memcpy(t0, tr, 16); save(S1); load(S0);
        tr[0] = 0;
        const u32 r1 = F[f].n(a[0], a[1], a[2], a[3]);
        save(S2);
        per[f]++; notice += t0[0];
        int d = 0; for (int k = 0; k < 4; k++) d |= memcmp(S1[k], S2[k], R[k].n);
        if ((d || t0[0] != tr[0] || (t0[0] && memcmp(t0, tr, 16)) || (F[f].ret && r0 != r1)) && bad++ < 8)
            printf("test_gspacket: %s MISMATCH case %ld: v0 %08x / %08x, notices %u / %u, memory %s\n", F[f].name, it, r0, r1, t0[0], tr[0], d ? "differs" : "same");
    }
    printf("test_gspacket: %ld calls (%ld each), %ld with the shared-buffer notice, %s (%ld mismatches)\n", N, per[1], notice, bad ? "FAIL" : "PASS", bad);
    return bad != 0;
}
