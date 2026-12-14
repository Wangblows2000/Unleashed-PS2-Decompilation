/* Host part of tests/asm_c/test_gamefast_gc.sh: src/platform/dc_gamefast_gc.c against the translated originals
 * (bin2asm + mips2c of SLUS_218.46: func_00167170 and its call closure; the error-path sprintf 0x681230 is a recording
 * stub). PS2 window 0x00700000-0x01100000 mapped at its own address.
 * func_00167170: random parameter-set chains (1-6 levels, each a map<u32, any> at +4 and a map<u32, s32> at +0x10
 * built as random binary search trees with duplicate and absent keys, parent at +0x20), lookups of present / absent
 * keys with val / index pointers null, distinct or the same word; compared: return value, both outputs, the sprintf
 * calls, the whole object region. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define HEAP 0x00900000u
#define HSZ  0x00100000u
#define OUTW 0x00A00000u   /* val / index words */
#define FA (u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32)
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
static u32 n_sprintf, last_sprintf[3];
u32 func_00681230(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    n_sprintf++; last_sprintf[0] = a0 ? 1 : 0; last_sprintf[1] = a1; last_sprintf[2] = a2; return 0;
}
u32 func_00167170 FA; u32 __wrap_func_00167170 FA;
u32 __real_func_00167170(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14,
                         f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    extern long n_real; n_real++;
    return func_00167170(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
}
long n_real;   /* native pass: a found key must not reach the original */
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 bump;
static u32 alloc(u32 n) { u32 p = bump; bump += (n + 15) & ~15u; if (bump > HEAP + HSZ) abort(); memset((void *)(uintptr_t)p, 0, n); return p; }
static void bst_insert(u32 hdr, u32 key, u32 val) {   /* node {left, right, parent, key, value}; root at *hdr */
    u32 z = alloc(0x20), slot = hdr, p = hdr;   /* duplicates go either way */
    M32(z + 0xC) = key; M32(z + 0x10) = val; M32(z + 0x14) = 0xA11A0000u | (rnd() & 0xFFFF);
    while (M32(slot)) {
        p = M32(slot);
        slot = key < M32(p + 0xC) || (key == M32(p + 0xC) && (rnd() & 1)) ? p : p + 4;
    }
    M32(z + 8) = p; M32(slot) = z;
}
static u32 mkobj(u32 parent, u32 universe) {
    u32 o = alloc(0x40);
    M32(o) = 0xC0DE0000u | (rnd() & 0xFFFF); M32(o + 0x20) = parent;
    for (int k = rnd() % 40; k > 0; k--) bst_insert(o + 4, rnd() % universe, alloc(16));
    for (int k = rnd() % 40; k > 0; k--) bst_insert(o + 0x14, rnd() % universe, rnd() % 7 == 0 ? 0xFFFFFFFFu : rnd() % 1000);
    return o;
}
static u8 snap[HSZ + 0x1000], res[HSZ + 0x1000];
static long fails, cases, native_found, deep;
static void cmp_call(u32 obj, u32 val, u32 idx, u32 key) {
    u32 r[2], ns[2], ls[2][3];
    const u32 hn = bump - HEAP;   /* the objects built so far */
    memcpy(snap, (void *)(uintptr_t)HEAP, hn); memcpy(snap + HSZ, (void *)(uintptr_t)OUTW, 0x1000);
    for (int pass = 0; pass < 2; pass++) {
        if (pass) {
            memcpy(res, (void *)(uintptr_t)HEAP, hn); memcpy(res + HSZ, (void *)(uintptr_t)OUTW, 0x1000);
            memcpy((void *)(uintptr_t)HEAP, snap, hn); memcpy((void *)(uintptr_t)OUTW, snap + HSZ, 0x1000);
        }
        u32 n0 = n_sprintf; h_sp = 0; dc_mips_argsp = 0; n_real = 0;
        r[pass] = (pass ? __wrap_func_00167170 : func_00167170)(obj, val, idx, key, 0x51, 0x52, 0x53, 0x54, 0, 0, 0, 0, 0, 0, 0, 0);
        ns[pass] = n_sprintf - n0; memcpy(ls[pass], last_sprintf, sizeof last_sprintf);
    }
    cases++;
    native_found += r[1] == 1;
    int bad = (r[1] == 1 && n_real) || r[0] != r[1] || ns[0] != ns[1] || (ns[0] && memcmp(ls[0], ls[1], sizeof ls[0])) ||
              memcmp(res, (void *)(uintptr_t)HEAP, hn) || memcmp(res + HSZ, (void *)(uintptr_t)OUTW, 0x1000);
    if (bad && fails++ < 10)
        printf("test_gamefast_gc: 167170 MISMATCH obj %08x key %u val %08x idx %08x: ret %u / %u, sprintf %u / %u, "
               "val %08x / %08x, idx %08x / %08x\n", obj, key, val, idx, r[0], r[1], ns[0], ns[1],
               val ? *(u32 *)(res + HSZ + (val - OUTW)) : 0, val ? M32(val) : 0,
               idx ? *(u32 *)(res + HSZ + (idx - OUTW)) : 0, idx ? M32(idx) : 0);
}
static void test_167170(void) {
    for (int round = 0; round < 400; round++) {
        bump = HEAP;
        const u32 universe = 8 + rnd() % 120;
        u32 o = 0, chain[8]; int levels = 1 + rnd() % 6;
        for (int l = 0; l < levels; l++) chain[l] = o = mkobj(o, universe);   /* chain[levels-1] is the leaf */
        for (int q = 0; q < 200; q++) {
            u32 obj = chain[rnd() % levels], key = rnd() % (universe + 4);
            u32 sel = rnd() % 5, val = 0, idx = 0;
            if (sel & 1) val = OUTW + 4 * (rnd() % 16);
            if (sel & 2) idx = OUTW + 0x100 + 4 * (rnd() % 16);
            if (sel == 4) val = idx = OUTW + 0x200;   /* the same word: index written first */
            if (rnd() % 50 == 0) key = 0xFFFFFFFFu - rnd() % 3;
            cmp_call(obj, val, idx, key);
            deep += levels > 3;
        }
    }
    printf("test_gamefast_gc: 167170 %ld lookups (%ld found), %s (%ld mismatches)\n", cases, native_found,
           fails ? "FAIL" : "PASS", fails);
}
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_gamefast_gc: cannot map the PS2 window\n"); return 2; }
    test_167170();
    return fails != 0 || native_found < cases / 4;
}
