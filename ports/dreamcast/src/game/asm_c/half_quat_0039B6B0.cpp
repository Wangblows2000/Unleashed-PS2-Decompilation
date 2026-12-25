/* func_0039B6B0 (q, key) -> next key -- (bin2asm, no decomp source): a rotation key's quaternion from 16-bit floats (bias of 0x30000000 on the
 * bits, exponent 0 = 0). Kind (key & 0xC000) 0x4000: one axis (0x3000: z, 0x2000: y, 0x1000: x) and w; else x, y, z, w. The original
 * calls 0x399DB0 a component (four calls through 0x399D50) or 0x399E70. Bits 0x3000 = 0 in a one-axis key: only w is stored (the
 * original takes the axis from a register the caller left; 0x39B510 and 0x39BAD0 leave none of 0..2).
 * Verification: compiles for SH-4; host equality run in tests/asm_c/test_other.sh. */
#include <stdint.h>
typedef uint32_t u32;
static inline __attribute__((always_inline)) u32 half(u32 v) {
    const u32 m = (v & 0x7FFFu) << 13;
    return (m & 0x0F800000u) ? (m + 0x30000000u) | (v & 0x8000u) << 16 : 0;
}
extern "C" u32 func_0039B6B0(u32 q_, u32 k_) {   /* argmask: 2 0 0 - */
    u32 *q = (u32 *)(uintptr_t)q_; const uint16_t *k = (const uint16_t *)(uintptr_t)k_;
    const u32 h = k[0];
    if ((h & 0xC000u) == 0x4000u) {
        const u32 a = half(k[1]); const u32 ax = (h >> 12) & 3;
        q[3] = half(k[2]);
        if (ax) { q[0] = 0; q[1] = 0; q[2] = 0; q[ax - 1] = a; }
        return k_ + 6;
    }
    q[0] = half(k[1]); q[1] = half(k[2]); q[2] = half(k[3]); q[3] = half(k[4]);
    return k_ + 10;
}
