/* func_00112BF0 (chip, dt) -- (CStageChip, vtable +0x14): a course model's update, with func_00112C90, func_00112D70 (is it visible) and
 * func_00115D70 (its block in the list of blocks shown) in place. The effect nodes' walks func_001140B0 (hidden) and func_00114120 (shown)
 * are called only for a chip that has nodes: without any they do nothing.
 * Verification: tests/asm_c/test_chipupdate.sh (translations of the four originals against this, host). */
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define H(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define STAGE 0x00872CE8u    /* gp-0x5288 */
#define ALL_OFF 0x0087F7D4u  /* all blocks shown unless the main object's word +0x1E4 is set */
extern "C" {
u32 func_000DAA30(u32); f32 func_002F60D0(u32, u32); u32 func_000DAB40(u32, f32); u32 func_00114ED0(u32, u32, u32, f32);
u32 func_001140B0(u32), func_00114120(u32), func_0020EF40(u32, u32, f32), func_000EFED0(u32);
}
/* func_00115D70 (list, area, block, once): the entry's 16 flags +2: `once` is shown one time an update */
static inline __attribute__((always_inline)) u32 shown(u32 l, u32 area, u32 block, u32 once) {
    if (W(ALL_OFF) && !W(func_000EFED0(W(STAGE)) + 0x1E4)) return 1;
    if (W(l + 0xA0 + 4 * area)) return 0;
    const int key = (int16_t)(block + 100 * (u32)(int16_t)(area == 8 ? 0x12 : area)), n = (int)W(l + 0x10);
    u32 e = l + 0x20;
    for (int i = 0; i < n; i++, e += 4) {
        if ((int16_t)H(e) != key) continue;
        if (!once) return 1;
        const u32 f = H(e + 2);
        if (!(f & once)) return 0;
        H(e + 2) = (uint16_t)(f & ~once);
        return 1;
    }
    return 0;
}
extern "C" u32 func_00112BF0(u32 c, f32 dt) {   /* argmask: 1 1 0 - */
    static dc_ic_t ic;
    if (W(c + 0x190)) {   /* its texture list is still being loaded */
        if (!func_000DAA30(c + 0xF8)) return 0;
        W(c + 0x190) = 0; W(c + 0x20) = 1;
        func_000DAB40(c + 0xF8, func_002F60D0(W(W(STAGE) + 0x18) + 0x2DC, c + 0x170));
        return 0;
    }
    u32 on = 1;
    if (B(c + 0x29)) on = shown(W(STAGE) + 0x5B0, W(c + 0x4C), W(c + 0x3C), (int)W(c + 0x40) < 0 ? H(c + 0x34) : 0);
    B(c + 0x28) = (uint8_t)on;
    const u32 out = W(c + 0x44);
    if (out) B(out) = (uint8_t)on;
    const int nodes = (int)W(c + 0x58);
    if (!on) { if (nodes > 0) func_001140B0(c); }
    else {
        if (nodes > 0) func_00114120(c);
        const u32 p = W(c + 0x48);
        if (p) B(c + 0x2E) = W(p) == 1;
        W(c + 0x38) = W(c + 0x38) + 1;
        if (W(c + 0x24) & 1) func_0020EF40(c + 0x110, W(c + 0x68), 2.0f);
        if (W(c + 0x24) & 2) { const u32 o = W(c + 0x70); ((u32 (*)(u32, f32))mips_ic(&ic, W(W(o) + 0x34)))(o, dt); }
    }
    const int extra = (int)W(c + 0x60);
    if (extra > 0) func_00114ED0(c, (u32)extra, W(c + 0x64), dt);
    return 0;
}
