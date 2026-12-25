/* The observer and callback lists of a CSD scene, for func_00287070 (step) and func_002875F0 (draw), about 85 calls an update. Around the
 * frame update (0x2896A0) and the draw (0x28C0A0) both walk a list of observers (+0x18) and lists of callbacks (+0x20 .. +0x70), nearly
 * always empty; the originals go through __ptmf_scall with a copied pointer to member (this + 0, vtable slot 0xC .. 0x20) and 0x2864C0.
 * Verification: tests/asm_c/test_csdlists.sh. */
#pragma once
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
extern "C" {
u32 func_000FEA60(u32), func_002884B0(u32, u32), func_00282810(u32), func_00282BD0(u32), func_00280F70(u32), func_0027F570(void), func_0027F580(u32), func_0027F5D0(u32);
u32 func_002896A0(u32, u32, u32, u32, u32, u32, f32), func_0028C0A0(u32, u32, u32, u32);
}
static dc_ic_t csd_ic[2];
static inline u32 vcall(int c, u32 vt, u32 slot, u32 self, u32 s) { return ((u32 (*)(u32, u32))mips_ic(&csd_ic[c], W(vt + slot)))(self, s); }
static inline u32 held(u32 a) { const u32 p = W(a + 4); return p ? W(p) : 0; }   /* 0x2864C0 */
static __attribute__((noinline)) void observers(u32 s, u32 slot) { for (u32 n = W(s + 0x1C); n != s + 0x18; n = W(n + 4)) { const u32 o = W(n + 8); vcall(0, W(o), slot, o, s); } }
static __attribute__((noinline)) void callbacks(u32 s, u32 list) {
    volatile u32 it = W(list + 0xC);
    while (it != list + 4) {
        const u32 c = held(it + 0x10), at = it;
        const u32 keep = vcall(1, W(c), 8, c, s);
        func_000FEA60((u32)(uintptr_t)&it);
        if (!keep) { volatile u32 e = at; func_002884B0(list, (u32)(uintptr_t)&e); }
    }
}
static inline void around(u32 s, u32 slot, u32 list) {
    if (W(s + 0x1C) != s + 0x18) observers(s, slot);
    if (W(list + 0xC) != list + 4) callbacks(s, list);
}
