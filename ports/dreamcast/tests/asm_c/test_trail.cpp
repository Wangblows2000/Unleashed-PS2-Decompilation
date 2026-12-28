/* Host part of tests/asm_c/test_trail.sh: __wrap_func_003F96B0 (src/platform/dc_trail.c) against the translated original with its vector functions. Random trails, the
 * drawing calls behind it are stand-ins that write down their arguments and the vertices. Compared: the record, bit by bit, and the trail's memory. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <vector>
typedef uint8_t u8; typedef uint32_t u32; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define T 0x00C00000u
#define OB 0x00C02000u
static u32 seed = 7;
static u32 rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed >> 3; }
static f32 rf(void) { return ((f32)(int)(rnd() % 200001) - 100000.0f) / (f32)(1 + rnd() % 4000); }
static std::vector<u32> lg; static u32 verts;
static u32 rec(u32 k, u32 a, u32 b, u32 c, u32 d, u32 r) { for (u32 v : { k, a, b, c, d }) lg.push_back(v); return r; }
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
static u8 h_stack[16 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) { printf("stack\n"); abort(); } return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *f, u32 t) { printf("bad jump %s %08x\n", f, t); abort(); }
void mips_trap_insn(const char *i, const char *f) { printf("trap %s %s\n", i, f); abort(); }
void dc_mips_cache_line(u32) {}
#define A16 u32 a, u32 b, u32 c, u32 d, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
u32 func_003F96B0(A16); u32 __wrap_func_003F96B0(u32);
u32 h_get(A16) { return rec(1, a, 0, 0, 0, 0x1234); }
void *mips_resolve(u32 t) { if (t == 0x1000) return (void *)h_get; printf("resolve %x\n", t); abort(); }
void *mips_resolve_w(u32 t, u32, u32, u32) { return mips_resolve(t); }
u32 func_00525EF0(u32 a) { return rec(2, a, 0, 0, 0, 0); }
u32 func_00509170(u32 a) { return rec(3, a, 0, 0, 0, 0); }
u32 func_00539F80(u32 a, u32 b, u32 c) { return rec(4, a, b == 0x5091C0u || b > 0x40000000u, c, 0, 0); }
u32 func_00509500(u32 a, u32 b, u32 c) { return rec(5, a, b, c, 0, 0); }
u32 func_005096A0(u32 a, u32 b) { return rec(6, a, b, 0, 0, 0x4321); }
u32 func_005256E0(u32 a, u32 b) { return rec(7, a, b, 0, 0, 0); }
u32 func_00528130(u32 a) { return rec(8, a, 0, 0, 0, 0); }
u32 func_00527EB0(u32 a) { return rec(9, a, 0, 0, 0, 0); }
u32 func_00525660(u32 a) { return rec(10, a, 0, 0, 0, 0); }
u32 func_00526050(u32 a, u32 b, u32 c, u32 d) { return rec(11, a, b, c, d, 0); }
u32 func_005265A0(u32 a, u32 p, u32 n) { rec(12, a, n, 0, 0, 0); for (u32 i = 0; i < 6 * n; i++) lg.push_back((u32)M32(p + 4 * i)); verts += n; return 0; }
u32 func_005267A0(void) { return rec(13, 0, 0, 0, 0, 0); }
u32 func_0067EB10(u32 d, u32 s, u32 n) { memcpy((void *)(uintptr_t)d, (void *)(uintptr_t)s, n); return d; }
}
int main(int, char **argv) {
    for (u32 z : { 0x00870000u, T }) if (mmap((void *)(uintptr_t)z, 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    const int cases = atoi(argv[1]); static u8 in[0x10A0], out[0x10A0]; u32 drawn = 0;
    M32(0x872CAC) = OB; M32(OB) = OB + 0x100; M32(OB + 0x100 + 0x24) = 0x1000;
    for (int k = 0; k < cases; k++) {
        for (u32 i = 0; i < 0x10A0; i += 4) MF(T + i) = rf();
        const int n = rnd() % 12 == 0 ? (int)(rnd() % 4) : 1 + rnd() % 64;
        M32(T) = rnd(); M32(T + 4) = n; M32(T + 0x10) = rnd() << 8 ^ rnd(); M32(T + 0x18) = rnd() % 16 != 0; M32(T + 0x1C) = rnd() % 2; M32(T + 0x20) = rnd() % 4; M32(T + 0x109C) = rnd() % 4;
        M32(0x871FEC) = rnd() % 8 == 0 ? rnd() % 3 : 0; for (u32 a : { 0x871FE4u, 0x871FE8u, 0x871FF0u, 0x870074u }) MF(a) = rf() / 100.0f;
        const bool made = rnd() % 4 != 0, known = made && rnd() % 2; memcpy(in, (void *)(uintptr_t)T, sizeof in);
        std::vector<u32> l[2];
        for (int s = 0; s < 2; s++) {
            memcpy((void *)(uintptr_t)T, in, sizeof in); M32(0x873C08) = known ? 0x877240 : 0; *(volatile u8 *)0x872C60 = made; lg.clear(); h_sp = 0;   /* frames are never given back: a new stack for each call */
            if (s) __wrap_func_003F96B0(T); else func_003F96B0(T, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            lg.push_back((u32)M32(0x873C08)); lg.push_back((u32)*(volatile u8 *)0x872C60); l[s] = lg;
            if (!s) memcpy(out, (void *)(uintptr_t)T, sizeof out);
        }
        drawn += l[0].size() > 2;
        if (l[0] != l[1]) { size_t i = 0; while (i < l[0].size() && i < l[1].size() && l[0][i] == l[1][i]) i++; printf("case %d (n %d): record differs at %zu of %zu / %zu\n", k, n, i, l[0].size(), l[1].size());
            for (size_t j = i > 30 ? i - 30 : 0; j < i + 8 && j < l[0].size() && j < l[1].size(); j++) printf("%zu %08x %08x%s\n", j, l[0][j], l[1][j], l[0][j] == l[1][j] ? "" : " <"); return 1; }
        for (u32 i = 0; i < 0x10A0; i += 4) if (M32(T + i) != *(u32 *)(out + i)) { printf("case %d (n %d): trail +%x differs\n", k, n, i); return 1; }
    }
    printf("test_trail: %d trails, %u drawn, %u vertices: equal\n", cases, drawn, verts / 2);
    return 0;
}
