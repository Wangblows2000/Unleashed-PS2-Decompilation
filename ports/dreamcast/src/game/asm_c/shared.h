/* The game's containers as its MW C++ library lays them out: shared pointer { object, count }, count block { u64 users, u64 watchers, table },
 * list node { prev, next, value }, list { count, end { prev, next } }, tree node { left, right, parent | colour, value }. */
#pragma once
#include <stdint.h>
#include "ic.h"
typedef uint8_t u8; typedef int32_t s32; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define B(a) (*(u8 *)(uintptr_t)(a))
#define Q(a) (*(u64 *)(uintptr_t)(a))
#define SH_INL static inline __attribute__((always_inline))
SH_INL void sh_hold(u32 ref) { if (ref) Q(ref)++; }
static __attribute__((noinline)) void sh_drop(u32 ref) {   /* destroys the object with its last user, the block with the last watcher */
    static dc_ic_t ic[2];
    if (!ref || --Q(ref)) return;
    ((u32 (*)(u32))mips_ic(&ic[0], W(W(ref + 0x10) + 0xC)))(ref);
    if (--Q(ref + 8)) return;
    ((u32 (*)(u32))mips_ic(&ic[1], W(W(ref + 0x10) + 0x10)))(ref);
}
/* neighbour in a tree, down = 0 (left) / 4 (right) child tried first: next 0xFEA60 = (4), previous 0x1660F0 = (0) */
static __attribute__((noinline)) u32 tree_step(u32 n, u32 down) {
    const u32 up = 4 - down;
    u32 c = W(n + down);
    if (c) { do n = c; while ((c = W(n + up))); return n; }
    for (;;) { c = W(n + 8) & ~1u; if (W(c + up) == n) return c; n = c; }
}
