/* Host part of tests/asm_c/test_hkachunk.sh: hkaWaveletSkeletalAnimation::sampleTracks (func_00540010) with the decoded
 * blocks kept by src/platform/dc_hkachunk.c against the translated original called as the game calls it (no cache).
 * Four animations (random widths, scales and compressed data; 1-90 tracks, blocks of 8 / 16 / 32 frames) sampled over many
 * updates with a time that mostly moves on by a part of a frame, jumps now and then and runs over block ends; now and
 * then an animation's data is freed (dc_hkachunk_freed) and new data loaded at the same address, or an animation words
 * change, or a block is rewritten in place. Random track masks and constants.
 * Compared per update: the pose written, the frame allocator, the VU0 registers when every track is sampled. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define FT u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define ANIM(i)  (0x00900000u + 0x100u * (i))
#define VTAB     0x00900800u
#define ALLOC    0x00900900u
#define TEMP     0x00A00000u
#define DATA(i)  (0x00B00000u + 0x40000u * (i))
#define NB 6u    /* blocks an animation */
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; volatile u32 dc_rmemo[4096];
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_00540010(FT); u32 __wrap_func_00540010(FT);
void dc_hkachunk_freed(u32 lo, u32 hi);
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u32 lg[2][4096], nl[2], pass_, decodes[2];
static void L(u32 v) { if (nl[pass_] < 4096) lg[pass_][nl[pass_]++] = v; else abort(); }
extern "C" {
u32 func_0053F600(FA) { return M32(a0 + 0x20); }
static u32 v_grow(FA) { abort(); }
static u32 v_empty(FA) { return 0x20; }
static void *target(u32 a) {
    if (a == 0x0053F600u || a == (u32)(uintptr_t)func_0053F600) return (void *)func_0053F600;
    if (a == 0x00F0011Cu) return (void *)v_grow;
    if (a == 0x00F00120u) return (void *)v_empty;
    printf("test_hkachunk: computed call to %08x\n", a); abort();
}
void *mips_resolve(u32 a) { return target(a); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return target(a); }
void *dc_ic_miss(void *, u32 a) { return target(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return target(a); }
u32 func_00546DE0(FA) { M8(0x008A4658u) = 1; return 0; }
u32 __real_func_0053FD00(FT);
u32 func_0053FA20(FT); u32 __wrap_func_0053FA20(u32, u32);
static u32 reals, natives; static u8 wide[4 * 64 * 90 + 64] __attribute__((aligned(32)));
/* the native could not: the original (it asks for the temporary buffers) */
u32 h_real(u32 a0, u32 a1) { reals++; return func_0053FA20(a0, a1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
static long dbad;
/* 0x53FA20 as 0x53FD00 calls it: update by the original; by the native with the original beside it */
u32 h_decoder(FA) {
    if (!pass_) return func_0053FA20(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    f32 v0[32][4], a_[4], v1[32][4], a1_[4]; const u32 n = M32(a0) * M32(a0 + 4);
    memcpy(v0, dc_vu0_vf, sizeof v0); memcpy(a_, dc_vu0_acc, 16);
    const u32 w = (u32)(uintptr_t)wide + (a1 & 31), cur = M32(ALLOC + 0xC);
    func_0053FA20(a0, w, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    memcpy(v1, dc_vu0_vf, sizeof v0); memcpy(a1_, dc_vu0_acc, 16); memcpy(dc_vu0_vf, v0, sizeof v0); memcpy(dc_vu0_acc, a_, 16);
    natives++; __wrap_func_0053FA20(a0, a1);
    u32 d = memcmp(v1, dc_vu0_vf, sizeof v1) || memcmp(a1_, dc_vu0_acc, 16) || cur != M32(ALLOC + 0xC);
    for (u32 k = 0; k < n; k++) { const u32 x = M32(w + 4 * k), y = M32(a1 + 4 * k); if (x != y && (x | y) << 1) d |= 2; }
    if (d && dbad++ < 4) printf("test_hkachunk: DECODER differs (%u): %u tracks x %u, raw %u\n", d, M32(a0), M32(a0 + 4), M8(a0 + 8));
    return 0;
}
u32 __wrap_func_0053FD00(FA) { decodes[pass_]++; return __real_func_0053FD00(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19); }
}
static u16 masks[4][60];
static void load(u32 i, int same_shape) {   /* new contents for animation i at the same addresses */
    static const u32 wid[8] = { 8, 8, 8, 16, 5, 11, 3, 14 };
    const u32 an = ANIM(i), d = DATA(i);
    if (!same_shape) {
        M32(an) = 0x00F00000u; M32(an + 0x10) = 1 + rnd() % 60; M32(an + 0xC) = fb(1.0f + (rnd() % 40) * 0.1f);
        M32(an + 0x24) = 8u << rnd() % 3; 
        u32 nt = 0; for (u32 k = 0; k < 60; k++) masks[i][k] = 0xAA;
        for (u32 k = 0; k < M32(an + 0x10); k++) {
            u32 m = rnd() & 0xFFFF, c = 0; for (u32 j = 6; j < 16; j++) c += m >> j & 1;
            for (u32 j = 0; j < 6; j += 2) if ((m >> j & 3) == 2) { const u32 f = j == 0 ? 0x1C0 : j == 2 ? 0x1E00 : 0xE000; c -= __builtin_popcount(m & f); m &= ~f; }
            if (nt + c > 90) { m &= 0x3F; c = 0; }
            masks[i][k] = m; nt += c;
        }
        if (!nt) { masks[i][0] = 0x40; nt = 1; }
        M32(an + 0x2C) = nt;
        M32(an + 0x28) = rnd(); M8(an + 0x28) = wid[rnd() % 8]; M8(an + 0x29) = rnd() % 4 ? 4 * (rnd() % 2) : rnd() % 8;
        M32(an + 0x30) = 0x400; M32(an + 0x34) = 0x800; M32(an + 0x38) = 0xC00; M32(an + 0x3C) = 0x40; M32(an + 0x40) = 0x30000;
        M32(an + 0x44) = 0x100; M32(an + 0x4C) = 0x1000; M32(an + 0x54) = d;
    }
    for (u32 k = 0; k < NB; k++) M32(d + 0x100 + 4 * k) = k * 0x6000 + 4 * (rnd() % 8);
    for (u32 k = 0; k < 90; k++) {
        const f32 s = (f32)(1 + rnd() % 1000) * 0.01f; M32(d + 0x800 + 4 * k) = fb(s);
        M32(d + 0x400 + 4 * k) = fb(rnd() % 1000 ? s * (f32)(rnd() % 1001) * -0.001f : (f32)(rnd() % 1000) * 0.01f - 5.0f);   /* zero is one of the codes, but for a few */
        M8(d + 0xC00 + k) = wid[rnd() % 8];
    }
    for (u32 k = 0x1000; k < 0x1000 + NB * 0x6000 + 0x40; k += 4) M32(d + k) = rnd() & (rnd() % 20000 ? 0xBFBFBFBFu : ~0u);   /* (raw values are numbers) */
    for (u32 k = 0; k < 60; k++) *(volatile u16 *)(uintptr_t)(d + 0x40 + 2 * k) = masks[i][k];
    for (u32 k = 0; k < 60 * 11; k++) M32(d + 0x30000 + 4 * k) = rnd() % 6 == 0 ? fb(rnd() % 2 ? 2.0f : -2.0f) : fb((f32)(rnd() % 2000) * 0.001f - 1.0f);
}
static const f32 ty_[64] = {   /* the wavelet's coefficients, SLUS_218.46 0x819400 */
    1, 1, 1, 1, -0.5f, -0.25f, 0, 0.25f, -0.5f, 0.0625f, 0.625f, 0.1875f, 0, -0.0625f, -0.125f, -0.1875f,
    -0.5f, 0.625f, -0.25f, -0.125f, 0, -0.125f, -0.25f, 0.75f, 0, 0, 0, -0.125f, 0, 0, 0, 0,
    1, 1, 1, 1, 0.5f, 0.5f, 0.5f, 0.5f, -0.25f, -0.25f, -0.25f, -0.25f, -0.25f, 0.25f, 0.75f, 0.75f,
    0, 0, 0, 0, -0.25f, -0.125f, 0, 0, -0.25f, 0.75f, -0.25f, -0.25f, 0, -0.125f, -0.25f, 0.75f, };
int main(void) {
    if (mmap((void *)0x00700000, 0x00900000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)0x00700000) return 2;
    rs = 0x9E3779B97F4A7C15ull;
    for (u32 k = 0; k < 0x400; k += 4) M32(0x00819390u + k) = fb((f32)(rnd() % 1000) * 0.001f - 0.5f);
    static const f32 tb[17] = { 1, .5f, .25f, .125f, .0625f, .03125f, .015625f, .0078125f, .00390625f, .001953125f, .0009765625f, .00048828125f, .000244140625f, .0001220703125f,
        6.103515625e-05f, 3.0517578125e-05f, 1.52587890625e-05f }, *const ty = ty_;    /* 0x819390 and 0x819400-0x8194FF as the game has them */
    for (u32 k = 0; k < 17; k++) M32(0x00819390u + 4 * k) = fb(tb[k]);
    for (u32 k = 0; k < 64; k++) M32(0x00819400u + 4 * k) = fb(ty[k]);
    M32(0x00872F58u) = ALLOC; M32(0x00872F68u) = ALLOC + 0x40;
    M8(0x008A4658u) = 1;
    M32(ALLOC) = 0x00F00100u; M32(0x00872C7Cu) = 0x00B00000u; M32(0x00872C80u) = 0x00100000u;
    M32(0x00F0001Cu) = (u32)(uintptr_t)func_0053F600;   /* as the build patches it */ M32(0x00F0011Cu) = 0x00F0011Cu; M32(0x00F00120u) = 0x00F00120u;
    dc_vu0_vf[0][3] = 1.0f;
    for (u32 i = 0; i < 4; i++) load(i, 0);
    f32 t[4] = { 0 }; long bad = 0, n = 0, evs[4] = { 0 };
    for (u32 u = 0; u < 60000; u++) {
        const u32 i = rnd() % 64 ? (u >> 10) % 3 : rnd() % 4, an = ANIM(i), ev = rnd() % 512;
        if (ev < 2) { dc_hkachunk_freed(DATA(i) - 0x20, DATA(i) + 0x40000); load(i, ev); evs[ev]++; }   /* freed, loaded anew */
        else if (ev == 2) { M32(an + 0x30) = M32(an + 0x30) == 0x400 ? 0x404 : 0x400; evs[2]++; }      /* other animation words */
        else if (ev == 3) { const u32 a = DATA(i) + 0x1000; for (u32 k = 0; k < NB * 0x6000; k += 4) M32(a + k) = rnd() & 0xBFBFBFBFu; evs[3]++; }   /* rewritten in place */
        const u32 bs = M32(an + 0x24), nt = M32(an + 0x2C), nb = M32(an + 0x10), all = rnd() % 8 != 0;
        const u32 nframes = bs * NB - rnd() % 3; M32(an + 0x20) = nframes; const f32 dur = *(volatile f32 *)(uintptr_t)(an + 0xC);
        t[i] += dur / (f32)nframes * 0.4f; if (rnd() % 100 == 0) t[i] = dur * (f32)(rnd() % 1000) * 0.001f; if (t[i] > dur) t[i] = 0; if (rnd() % 60 == 0) t[i] = dur;   /* held on the last frame */
        M32(ALLOC + 0xC) = TEMP + 0x40; M32(ALLOC + 0x14) = TEMP + (rnd() % 4 ? 0x40 : 0); M32(ALLOC + 0x18) = TEMP + 0x80000;
        const u32 want = all ? nb : 1 + rnd() % nb;
        f32 vf0[32][4], ac0[4], vfA[32][4], acA[4];
        for (u32 k = 4; k < 128; k++) ((u32 *)dc_vu0_vf)[k] = rnd();
        for (u32 k = 0; k < 4; k++) ((u32 *)dc_vu0_acc)[k] = rnd();
        memcpy(vf0, dc_vu0_vf, sizeof vf0); memcpy(ac0, dc_vu0_acc, 16);
        u32 rv[2], cur = 0;
        for (pass_ = 0; pass_ < 2; pass_++) {
            memcpy(dc_vu0_vf, vf0, sizeof vf0); memcpy(dc_vu0_acc, ac0, 16);
            for (u32 k = 0; k < 60 * 12; k++) M32(0x00901000u + 4 * k) = k * 0x01010101u;
            h_sp = 0; nl[pass_] = 0; M32(ALLOC + 0xC) = TEMP + 0x40;
            rv[pass_] = (pass_ ? __wrap_func_00540010 : func_00540010)(an, want, 0x00901000u, 0, 1, 2, 3, 4, t[i], 1, 2, 3, 4, 5, 6, 7);
            for (u32 k = 0; k < 60 * 12; k++) { u32 v = M32(0x00901000u + 4 * k); L(v << 1 ? v : 0); }
            if (!pass_) { memcpy(vfA, dc_vu0_vf, sizeof vfA); memcpy(acA, dc_vu0_acc, 16); cur = M32(ALLOC + 0xC); }
        }
        n++;
        const int vu = all && (memcmp(vfA, dc_vu0_vf, sizeof vfA) || memcmp(acA, dc_vu0_acc, 16));
        if ((cur != M32(ALLOC + 0xC) || nl[0] != nl[1] || memcmp(lg[0], lg[1], 4 * nl[0]) || vu) && bad++ < 5)
            printf("test_hkachunk: MISMATCH update %u anim %u (%u tracks x %u, %u sampled) v0 %08x/%08x log %u/%u vu %d\n", u, i, nt, bs, want, rv[0], rv[1], nl[0], nl[1], vu);
    }
    printf("test_hkachunk: %ld updates (%ld + %ld reloads, %ld word changes, %ld rewrites), decodes %u -> %u, %ld different\n", n, evs[0], evs[1], evs[2], evs[3], decodes[0], decodes[1], bad);
    if (decodes[1] * 3 > decodes[0]) { printf("test_hkachunk: too many decodes\n"); return 1; }
    printf("test_hkachunk: %u decodes by both, %u of them left to the original, %ld different\n", natives, reals, dbad);
    if (reals * 2 > natives) { printf("test_hkachunk: too many left to the original\n"); return 1; }
    return bad != 0 || dbad != 0;
}
