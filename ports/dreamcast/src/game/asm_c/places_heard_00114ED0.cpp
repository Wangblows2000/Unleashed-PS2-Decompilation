/* func_00114ED0 (-, number n, places l; f12 step): the sounds that belong to places: starts one when the listener (+0xF0 of the world, GP - 0x5028)
 * comes within its radius, stops it when they leave. Place of 64 bytes: { .., number + 2 (-1 none), name + 4, sound + 8 (-1 none), flags + 0xC,
 * radius squared + 0x10, wait + 0x14, middle + 0x20 }. Test: tests/asm_c/test_places.sh. */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef int16_t s16; typedef uint8_t u8; typedef float f32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define GP 0x00877F70u
#define NONE 0xFFFFFFFFu
extern "C" u32 func_002C5D30(u32, u32, u32, u32, f32), func_002C2510(u32), func_00539F80(u32, u32, u32), func_002C5000(u32, u32, u32, u32);
static __attribute__((noinline)) void stop(u32 sound) {
    if (!W(GP - 0x4D0C)) {
        if (!*(u8 *)(uintptr_t)(GP - 0x5344)) { func_002C2510(0x00874A00); func_00539F80(0x00874A00, 0x002C2570, 0x0087FBC0); *(u8 *)(uintptr_t)(GP - 0x5344) = 1; }
        W(GP - 0x4D0C) = 0x00874A00;
    }
    const u32 m = W(GP - 0x4D0C), q = *(u8 *)(uintptr_t)m ? W(m + 4) : 0;
    if (q) func_002C5000(q, sound, NONE, NONE);
}
extern "C" u32 func_00114ED0(u32, u32 n, u32 l, f32 step) {   /* argmask: 3 1 0 - */
    const u32 w = W(GP - 0x5028) + 0xF0;
    const f32 x = F(w), y = F(w + 4), z = F(w + 8);
    for (s32 i = 0; i < (s32)n; i++, l += 64) {
        __builtin_prefetch((const void *)(uintptr_t)(l + 64));
        if (*(s16 *)(uintptr_t)(l + 2) == -1 || !W(l + 4) || (W(l + 0xC) & 6) == 6) continue;
        const f32 wait = F(l + 0x14);
        if (wait > 0.0f) { F(l + 0x14) = wait - step; continue; }
        const f32 dx = x - F(l + 0x20), dy = y - F(l + 0x24), dz = z - F(l + 0x28);
        const u32 sound = W(l + 8);
        if (dy * dy + dx * dx + dz * dz < F(l + 0x10)) {
            if (sound != NONE) continue;
            W(l + 8) = func_002C5D30(W(l + 4), l + 0x20, 0, 0, 500.0f);
            if (W(l + 0xC) & 2) W(l + 0xC) |= 4;
        } else {
            if (sound == NONE) continue;
            stop(sound);
            W(l + 8) = NONE;
        }
        F(l + 0x14) = 120.0f;
    }
    return 0;
}
