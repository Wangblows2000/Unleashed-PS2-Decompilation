/* func_001159E0 (list, camera point) -- (bin2asm, no decomp source): the stage's blocks shown in this update: the cells of all zones (0xA0
 * bytes each) that hold the point, each once, at most 32; and which zone / section number the point has reached. The zone test func_001160F0
 * (sphere, then the box in the zone's own axes, one axis after the other) and the four accessors at 0x10D470.. are in place.
 * Verification: tests/asm_c/test_blocklist.sh (translations of the originals against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef int16_t s16; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define H(a) (*(volatile s16 *)(uintptr_t)(a))
#define SEC 0x0087F7B0u   /* the section object: stage number +0, zone +0xC, last +0x10, mode +0x14, section +0x1C, next +0x20, sections in use +0x28 */
static inline __attribute__((always_inline)) bool inside(const f32 *e, f32 x, f32 y, f32 z) {
    const f32 dy = e[17] - y, dx = e[16] - x, dz = e[18] - z;
    if (!((dy * dy + dx * dx) + dz * dz <= e[19])) return false;
    const f32 *m = e + 24;
    for (int i = 0; i < 3; i++) {
        const f32 v = m[12 + i] + ((m[4 + i] * y + m[i] * x) + m[8 + i] * z), h = e[20 + i];
        if (v < -h || h < v) return false;
    }
    return true;
}
extern "C" u32 func_001159E0(u32 l, u32 at) {   /* argmask: 2 0 0 - */
    s16 cell[64];   /* the original has room for 32 and none for a 33rd */
    if (!W(l)) {
        W(l + 0x10) = 32;
        for (int i = 0; i < 32; i++) { H(l + 0x20 + 4 * i) = (s16)i; H(l + 0x22 + 4 * i) = -1; }
        return 0;
    }
    const f32 *p = (const f32 *)(uintptr_t)at; const f32 x = p[0], y = p[1], z = p[2];
    int zone = -1, sec = -1, last = (int)W(l + 0x18), n = 0; bool moved = true;
    u32 e = W(l + 8);
    for (int i = 0; i < (int)W(W(l + 4) + 8); i++, e += 0xA0) {
        __builtin_prefetch((const void *)(uintptr_t)(e + 0xA0)); __builtin_prefetch((const void *)(uintptr_t)(e + 0xE0));
        if (W(SEC + 0x14) == 1 && W(SEC) != 0x57 && W(SEC) != 0x2E && H(e) != (int)W(SEC + 0xC)) continue;
        if (!inside((const f32 *)(uintptr_t)e, x, y, z) && W(l + 0xC)) continue;   /* no zone yet: every zone counts */
        for (int k = 0; k < H(e + 2); k++) {
            const s16 c = H(e + 4 + 2 * k);
            int j = 0;
            while (j < n && cell[j] != c) j++;
            if (j < n || n == 64) continue;
            cell[n++] = c;
            if ((int)W(l + 0x10) >= 32) break;
        }
        W(l + 0xC) = e;
        if (W(SEC + 0x28)) {
            const int s = H(e + 0x5C);
            if (s == (int)W(SEC + 0x1C)) moved = false; else { zone = H(e); sec = s; }
        } else {
            last = H(e);
            if (H(l + 0x18) == last) moved = false;
            if (zone < last) zone = last;
        }
    }
    if (W(SEC + 0x28)) {
        if (moved && sec >= 0) {
            const int next = (int)W(SEC + 0x1C) < sec ? sec + 1 : sec - 1;
            if (zone >= 0) { W(l + 0x18) = zone; W(l + 0x1C) = zone; W(SEC + 0xC) = zone; W(SEC + 0x10) = zone; }
            W(SEC + 0x1C) = sec; W(SEC + 0x20) = sec;
            const int m = (int)W(W(l + 4) + 8);
            e = W(l + 8);
            for (int i = 0; i < m; i++, e += 0xA0) if (H(e + 0x5C) == next) {
                const int b = H(e);
                if (b != zone) W(SEC + 0x10) = b;
                W(SEC + 0x20) = next;
                break;
            }
        }
    } else {
        if (moved && (int)W(l + 0x18) < last) { W(l + 0x18) = last; W(SEC + 0x10) = last; }
        if (zone >= 0) W(l + 0x1C) = zone;
    }
    if (n > 0) {
        W(l + 0x10) = n < 32 ? n : 32;
        for (int i = 0; i < 32; i++) { H(l + 0x20 + 4 * i) = i < n ? cell[i] : 0; H(l + 0x22 + 4 * i) = -1; }
    } else for (int i = 0; i < (int)W(l + 0x10); i++) H(l + 0x22 + 4 * i) = -1;
    return 0;
}
