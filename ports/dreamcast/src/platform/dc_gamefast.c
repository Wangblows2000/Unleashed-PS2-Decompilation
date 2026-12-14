/* Native, exact replacements of small hot game functions (ld --wrap, Makefile GAME_WRAPS). Every function here
 * returns what the translated original returns for every input and writes the same memory; host-checked against the
 * translated original (tests/asm_c/test_gamefast.sh: bin2asm + mips2c of the original, or the decomp source).
 * Plain C, no KOS headers: the host test compiles this file as is.
 *
 * func_001FF820: std::map<Key, ...> comparator, Key = two std::bitset<128> (32 bytes at node + 0x10; callers
 *   func_001FF760 lower_bound, func_00200220). Original: if the first bitsets are equal (func_001E8710: 2 x u64) the
 *   second decide; then bit by bit from bit 0 (func_001FF930 size() = 128, func_001FF940 = test(i) with a range check
 *   that cannot fire for i < 128, func_002003A0 the bit read) until a and b differ; result = a's bit there, 0 when
 *   all equal. Native: xor per 32-bit word, the lowest set bit of the first non-zero xor is the first differing bit
 *   (EE and SH-4 little-endian: bit i of the u64 at 8 * (i >> 6) = bit i & 31 of the u32 at 4 * (i >> 5)).
 *   b57 DR PROF: 1FF820 + 1FF940 + 2003A0 = 706 samples, 5.4 ms/frame (1FF940 has no other caller).
 * func_0028A8B0: CSD vertex colour tint (decomp src/gameplay/t92_func_0028A8B0.cpp): 4 * n88 colours (vertex stride
 *   20 when f94 else 12, colour at +8) = per byte c * k / 255, k = tint at +0x24. Exact integer form of p / 255 for
 *   p = c * k in [0, 65025]: (p + 1 + (p >> 8)) >> 8, two bytes per 32-bit word (16-bit lanes, <= 65280: no carry);
 *   k = 0xFFFFFFFF (c * 255 / 255 = c): a plain colour copy. */
#include <stdint.h>

#define GF_U32(a) (*(const uint32_t *)(uintptr_t)(a))

uint32_t __wrap_func_001FF820(uint32_t self, uint32_t pa, uint32_t pb) {
    const uint32_t *a = (const uint32_t *)(uintptr_t)pa, *b = (const uint32_t *)(uintptr_t)pb;
    uint32_t x0 = a[0] ^ b[0], x1 = a[1] ^ b[1], x2 = a[2] ^ b[2], x3 = a[3] ^ b[3];
    (void)self;
    if (!(x0 | x1 | x2 | x3)) {   /* first bitsets equal: the second decide */
        a += 4; b += 4;
        x0 = a[0] ^ b[0]; x1 = a[1] ^ b[1]; x2 = a[2] ^ b[2]; x3 = a[3] ^ b[3];
    }
    if (x0) return (a[0] & (x0 & -x0)) != 0;
    if (x1) return (a[1] & (x1 & -x1)) != 0;
    if (x2) return (a[2] & (x2 & -x2)) != 0;
    if (x3) return (a[3] & (x3 & -x3)) != 0;
    return 0;
}

static inline uint32_t gf_tint(uint32_t c, uint32_t k) {
    uint32_t rb = (c & 0xFFu) * (k & 0xFFu) | ((c >> 16 & 0xFFu) * (k >> 16 & 0xFFu)) << 16;
    uint32_t ga = (c >> 8 & 0xFFu) * (k >> 8 & 0xFFu) | ((c >> 24) * (k >> 24)) << 16;
    rb = (rb + 0x00010001u + (rb >> 8 & 0x00FF00FFu)) >> 8 & 0x00FF00FFu;
    ga = (ga + 0x00010001u + (ga >> 8 & 0x00FF00FFu)) >> 8 & 0x00FF00FFu;
    return rb | ga << 8;
}

void __wrap_func_0028A8B0(uint32_t self) {
    uint32_t k = GF_U32(self + 0x24), st = GF_U32(self + 0x94) ? 20u : 12u;
    uintptr_t s = GF_U32(self + 0x8C) + 8u, d = GF_U32(self + 0x90) + 8u;
    for (int32_t i = 0; i < (int32_t)GF_U32(self + 0x88); i++) {   /* n88 re-read per quad, as the original */
        if (k == 0xFFFFFFFFu) {
            for (int j = 0; j < 4; j++, s += st, d += st) *(uint32_t *)d = *(const uint32_t *)s;
        } else {
            for (int j = 0; j < 4; j++, s += st, d += st) *(uint32_t *)d = gf_tint(*(const uint32_t *)s, k);
        }
    }
}
