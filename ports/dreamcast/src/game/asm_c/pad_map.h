/* One action of the pad's map (pad_map_000E2160.cpp) goes on (0xE29D0) or off (0xE2B30). s: the map; row: the action's row. */
#pragma once
#include "ic.h"
typedef uint8_t u8; typedef int32_t s32; typedef uint32_t u32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define B(a) (*(u8 *)(uintptr_t)(a))
#define SH_INL static inline __attribute__((always_inline))
SH_INL void action_on(u32 m, u32 s, u32 row, u32 what) {
    const u32 b = W(row), cnt = s + 0x14 + 4u * B(row + 0x18);
    if (what & 1) W(s) |= b;
    if (what & 2) {
        const u32 old = W(m + 8) & b;
        if (!old && !W(cnt)) W(s + 8) |= b;
        else if (old) W(s + 8) &= ~b;
    }
    if (what & 4) W(cnt)++;
    u32 rep = W(s + 0x10) & ~b;
    const u32 c = W(cnt);
    if (c >= 33 ? !(c & 3) : c == 1 || c == 32) rep |= b;   /* repeats: first, 32nd, then every fourth update */
    W(s + 0x10) = rep; W(s + 4) &= ~b; W(s + 0xC) &= ~b;
}
SH_INL void action_off(u32 s, u32 row) {
    const u32 b = W(row), held = W(s);
    W(s + 0xC) = held & b ? W(s + 0xC) | b : W(s + 0xC) & ~b;
    W(s) = held & ~b; W(s + 8) &= ~b; W(s + 0x10) &= ~b;
    W(s + 0x14 + 4u * B(row + 0x18)) = 0;
    W(s + 4) |= b;
}
