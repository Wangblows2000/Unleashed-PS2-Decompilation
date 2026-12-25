/* func_0058E520 (mesh, index, triangle) -- (bin2asm, no decomp source): builds the triangle shape (vtable 0x85FA00, type 5) of a mesh's index in
 * the caller's buffer: radius +0x3C, material (the index row's fourth short), corners from +0x18 by the three indices of the row at +0x24.
 * The original stores the vtables of the four base classes first. No buffer (never seen: it would write to address 0x20) is not handled.
 * Verification: tests/asm_c/test_phys2.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(const u32 *)(uintptr_t)(a))
extern "C" u32 func_0058E520(u32 m, u32 i, u32 t_) {   /* argmask: 3 0 0 - */
    const u32 row = W(m + 0x24) + i * 16, *r = (const u32 *)(uintptr_t)row, pts = W(m + 0x18);
    u32 *t = (u32 *)(uintptr_t)t_; uint16_t *th = (uint16_t *)t; uint8_t *tb = (uint8_t *)t;
    t[0] = 0x85FA00; th[3] = 1; t[2] = 0; t[3] = 5; t[4] = W(m + 0x3C);
    th[10] = *(const uint16_t *)(uintptr_t)(row + 0xC); tb[0x16] = *(const uint8_t *)(uintptr_t)(m + 0x40); tb[0x17] = 0;
    u32 *d = t + 8;
    for (int k = 0; k < 3; k++, d += 4) {
        const u32 *p = (const u32 *)(uintptr_t)(pts + r[k] * 16), a = p[0], b = p[1], c = p[2], e = p[3];
        d[0] = a; d[1] = b; d[2] = c; d[3] = e;
    }
    d[0] = d[1] = d[2] = d[3] = 0;
    return t_;
}
