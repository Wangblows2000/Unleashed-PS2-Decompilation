/* Host part of tests/asm_c/test_pairs.sh: 0x5838C0 of src/platform/dc_island.c against the translated original: lists of up to 300 pairs, the shorter one under 32,
 * equal and turned pairs among them.  Compared: both headers, the pairs up to the new counts, the calls for room. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint8_t u8;
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
alignas(16) static u8 stk[4096]; unsigned char *h_frame(unsigned n) { return stk + 2048; }
void mips_bad_jump(const char *f, u32 t) { printf("bad jump %s %08x\n", f, t); abort(); }
void mips_trap_insn(const char *i, const char *f) { printf("trap %s %s\n", i, f); abort(); }
void *mips_resolve(u32) { abort(); } void *mips_resolve_w(u32, u32, u32, u32) { abort(); }
static u32 room[2]; static int side;
u32 func_005483E0(u32 l, u32 n, u32 z) { room[side] = room[side] * 31 + n * 8 + z; ((u32 *)(uintptr_t)l)[2] = n; return 0; }
u32 func_005838C0(u32, u32), __wrap_func_005838C0(u32, u32);
static int handed; u32 __real_func_005838C0(u32 a, u32 b) { handed++; return func_005838C0(a, b); }
#define NO(f) u32 f() { abort(); }
#include "stubs.h"
}
static uint64_t rs = 88172645463325252ull; static u32 rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
int main(int argc, char **argv) {
    u32 *m = (u32 *)mmap((void *)0x40000000, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0); if (m != (u32 *)0x40000000) return 2;
    static u32 a[2][2048], in[2048]; const u32 N = argc > 1 ? atoi(argv[1]) : 20000; long bad = 0, gone = 0, pairs = 0;
    for (u32 c = 0; c < N && bad < 5; c++) {
        const u32 few = rnd() % 32, many = rnd() % (rnd() & 1 ? 32 : 301), t = rnd() & 1, n[2] = { t ? few : many, t ? many : few }, ids = 2 + rnd() % (rnd() & 1 ? 6 : 60), step = 16u << rnd() % 6;
        u32 *h = m, *made = m + 16, *lost = m + 16 + 1000; memset(m, 0, 8192);
        h[0] = (u32)(uintptr_t)made; h[1] = n[0]; h[2] = n[0] | 0x80000000u; h[4] = (u32)(uintptr_t)lost; h[5] = n[1]; h[6] = (rnd() & 7 ? n[1] : rnd() % (n[1] + 1)) | (rnd() & 1 ? 0x80000000u : 0);
        for (int l = 0; l < 2; l++) for (u32 i = 0; i < 2 * n[l]; i++) (l ? lost : made)[i] = 0x8D001234u + step * (rnd() % ids);
        memcpy(in, m, 8192); room[0] = room[1] = 0;
        for (side = 0; side < 2; side++) { memcpy(m, in, 8192); if (side) __wrap_func_005838C0(0x40000000u, 0x40000010u); else func_005838C0(0x40000000u, 0x40000010u); memcpy(a[side], m, 8192); }
        const u32 k0 = a[0][1], k1 = a[0][5]; pairs += n[0] + n[1]; gone += n[0] - k0;
        if (memcmp(a[0], a[1], 64) || room[0] != room[1] || k0 > n[0] || k1 > n[1] || memcmp(a[0] + 16, a[1] + 16, 8 * k0) || memcmp(a[0] + 1016, a[1] + 1016, 8 * k1)) { if (!bad) printf("case %u: %u %u -> %u %u / %u %u\n", c, n[0], n[1], k0, k1, a[1][1], a[1][5]); bad++; }
    }
    if (handed) bad++;
    printf("test_pairs: %s, %u cases, %ld pairs, %ld in both lists, %ld differ\n", bad ? "FAIL" : "OK", N, pairs, gone, bad); return bad != 0;
}
