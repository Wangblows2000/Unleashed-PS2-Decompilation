/* func_000F60E0 of src/platform/dc_matobj.c == the translated original with 0x29D780, 0x29D950, 0x29E010 (tests/asm_c/test_camset.sh): the same
 * memory and globals behind it, for cameras that come round again or differ in one word.  The mathematics below are stubs that read and
 * write what the originals do (0x521160, 0x521B10, 0x5290F0, 0x5220B0, 0x5202E0, 0x521F40, 0x29DA80) and put a sum of what they read there. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef uint8_t u8; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define A16 u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32 f0, f32 f1, f32 f2, f32, f32, f32, f32, f32
#define LO 0x00760000u
#define SCR 0x00900000u
#define SZ 0x2000u
static u32 calls[2], side, fog;
static u32 bits(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u32 sum(u32 h, u32 a, u32 n) { for (u32 i = 0; i < n; i++) h = (h ^ M32(a + 4 * i)) * 0x01000193u + (h >> 15); return h; }
static void put(u32 a, u32 n, u32 h) { for (u32 i = 0; i < n; i++) M32(a + 4 * i) = h = h * 1664525u + 1013904223u; }
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_00521160(A16) { calls[side]++; put(a0, 16, ((a1 * 31u ^ bits(f0)) * 31u ^ bits(f1)) * 31u ^ bits(f2)); return 0; }
u32 func_00521B10(A16) { put(0x0089C6E0u, 16, sum(a1, a0, 16)); put(0x0089C0A0u, 16, sum(a1 + 1, a0, 16)); return 0; }
u32 func_005290F0(A16) { M32(0x0089C794u) = bits(f0); M32(0x0089C790u) = bits(f1); return 0; }
u32 func_005220B0(A16) { put(a0, 16, sum(3, a1, 12)); return 0; }
u32 func_00521F40(A16) { put(a0, 16, sum(4, a1 + 0x14, 9)); return 0; }
u32 func_005202E0(A16) { put(0x00768BF0u, 16, sum(5, a0, 16)); return 0; }
u32 func_0029DA80(A16) { put(a0, 36, sum(sum(6, a0 + 0x100, 16), a0 + 0x9C, 4)); return 0; }
u32 func_005182E0(A16) { u32 t[16]; memcpy(t, (void *)(uintptr_t)a1, 64); memcpy((void *)(uintptr_t)a0, t, 64); return 0; }
u32 func_000DF3A0(A16) { fog = sum(sum(sum(a0 ^ a1, 0x00768BF0u, 16), 0x0089C6E0u, 48), a1, 0x50); return 0; }   /* it finds everything set */
u32 func_000E3AF0(A16) { M32(a0) = 0x3FAAAAABu; return a0; }
u32 func_00539F80(A16) { return 0; }
u32 func_000E3860(A16) { return 0; }
u32 func_0029DF10(A16) { return 0; }   /* jr ra */
static u32 v_cam(A16) { return a0 + 0x400; }
void *mips_resolve(u32 a) { if (a != 0x00123450u) abort(); return (void *)v_cam; }
void *mips_resolve_w(u32 a) { return mips_resolve(a); }
u32 func_000F60E0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32); u32 __wrap_func_000F60E0(u32);
static u32 real; u32 __real_func_000F60E0(u32 s) { real++; return func_000F60E0(s, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 rf(void) { return bits((f32)(int)(rnd() % 2001 - 1000) / 8.0f); }
/* the memory that both sides touch */
static const u32 R[] = { 0x00768000u, 0x00872000u, 0x0089C000u, SCR, SCR + 0x1000 }; enum { NR = 5, ALL = NR * 0x1000 };
static void save(u8 *d) { for (int i = 0; i < NR; i++) memcpy(d + 0x1000 * i, (void *)(uintptr_t)R[i], 0x1000); }
static void load(const u8 *d) { for (int i = 0; i < NR; i++) memcpy((void *)(uintptr_t)R[i], d + 0x1000 * i, 0x1000); }
int main(void) {
    if (mmap((void *)(uintptr_t)LO, 0x00200000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) return 2;
    static u8 s0[ALL], s1[ALL], s2[ALL]; long bad = 0; const long N = 6000;
    rs = 77; for (u32 k = 0; k < SZ; k += 4) M32(SCR + k) = rf();
    const u32 V = SCR + 0x1800; M32(0x00872CACu) = V; M32(V) = SCR + 0x1F00; M32(SCR + 0x1F30) = 0x00123450u;
    for (long it = 0; it < N; it++) {
        rs = (u64)(it + 1) * 0x9E3779B97F4A7C15ull + 5;
        const u32 i = rnd() % 6, s = SCR + 0x200 * i, c = SCR + 0xC00 + 0x200 * (rnd() % 3);
        M32(s + 0xDC) = c;
        if (rnd() % 3 == 0) M32(s + 0x14C + 4 * (rnd() % 16)) = rf();                                  /* one word of the scene's camera */
        M32(s + 0x170) = rnd() % 8 ? 0x2000 + 0x100 * (rnd() % 2) : 0xFFFFFFFFu;
        if (rnd() % 4 == 0) { const u32 k = c + 0x98 + 4 * (rnd() % 24); M32(k) = rf(); }            /* or of the camera */
        else { M32(c + 0xD4) = bits(1.0f); M32(c + 0xD8) = bits(3000.0f); if (rnd() % 2) M32(c + 0x9C) = 0x2000; }
        put(c, 36, rnd()); put(c + 0x100, 16, rnd()); put(0x00768BF0u, 16, rnd());                      /* the last results are gone */
        M32(0x00872CC8u) = rnd() % 50 ? 0x00872CD0u : 0; *(volatile u8 *)0x00872CCCul = rnd() % 2; M32(0x00872CD0u) = rnd() % 30 ? 0x3FAAAAABu : rf();
        save(s0);
        side = 0; h_sp = 0; func_000F60E0(s, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const u32 f1 = fog; save(s1); load(s0);
        side = 1; h_sp = 0; __wrap_func_000F60E0(s); save(s2);
        if ((fog != f1 || memcmp(s1, s2, ALL)) && bad++ < 4) printf("test_camset: MISMATCH case %ld\n", it);
    }
    if (!real || calls[1] * 10 > calls[0] * 6) bad++;
    printf("test_camset: %ld calls, projections %u -> %u, %u without the screen object, %s (%ld mismatches)\n", N, calls[0], calls[1], real, bad ? "FAIL" : "PASS", bad);
    return bad != 0;
}
