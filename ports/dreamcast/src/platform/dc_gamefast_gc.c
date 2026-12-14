/* Native, exact replacements of hot game functions, gamecut stream (ld --wrap, Makefile GAME_WRAPS; same contract as
 * src/platform/dc_gamefast.c: every function returns what the translated original returns and writes the same memory;
 * host test tests/asm_c/test_gamefast_gc.sh against bin2asm + mips2c of the originals). Plain C, no KOS headers.
 *
 * func_00167170 (self, any **val, s32 *index, u32 key): parameter-set lookup up a parent chain (asm fallback, 0x220-byte
 *   frame; callers func_00167510 twice per float parameter before any_cast<float>, ~200 Sonic state / motion
 *   functions). Every level is the same object layout: map<u32, any> with root *(obj + 4), header obj + 4, key at
 *   node + 0xC (func_00167780 and its wrappers 0x1674E0 / 0x167430: lower-bound walk, then `end or key < node key` ->
 *   end), map<u32, s32> at obj + 0x10 (func_001677E0, wrappers 0x1674A0 / 0x167120, header obj + 0x14), parent at
 *   obj + 0x20. Levels 1-3 are inline in the original, level 4 recurses on the great-grandparent; the first level whose
 *   map holds key: index != 0 -> *index = find(key) in its obj + 0x10 map -> node + 0x10, or -1 at its end; then
 *   val != 0 -> *val = node + 0x10; return 1 (the recursion's `andi 0xFF` of 1). No level holds key (a null parent:
 *   the original formats an error message into a stack buffer with sprintf and returns 0), or a chain over 64 levels:
 *   the translated original, which repeats the pure finds. g97 DR (b105) gameplay windows: 167170 0.48 + 167780
 *   0.41 ms/frame self. */
#include <stdint.h>

#define GC_R32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GC_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define GC_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19

static inline uint32_t gc_find_u32(uint32_t tree, uint32_t key) {   /* func_00167780 / func_001677E0 */
    const uint32_t hdr = tree + 4u;
    uint32_t n = GC_R32(hdr), r = hdr;
    while (n) {
        if (GC_R32(n + 0xC) < key) n = GC_R32(n + 4);
        else { r = n; n = GC_R32(n); }
    }
    return r == hdr || key < GC_R32(r + 0xC) ? hdr : r;
}
uint32_t __real_func_00167170(GC_ARGS);
uint32_t __wrap_func_00167170(GC_ARGS) {
    uint32_t o = a0;
    for (int lv = 0; lv < 64; lv++) {
        const uint32_t it = gc_find_u32(o, a3);
        if (it != o + 4u) {
            if (a2) {
                const uint32_t ix = gc_find_u32(o + 0x10u, a3);
                GC_R32(a2) = ix == o + 0x14u ? 0xFFFFFFFFu : GC_R32(ix + 0x10);
            }
            if (a1) GC_R32(a1) = it + 0x10u;
            return 1;
        }
        if (!(o = GC_R32(o + 0x20))) break;
    }
    return __real_func_00167170(GC_PASS);
}
