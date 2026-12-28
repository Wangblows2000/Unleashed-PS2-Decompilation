/* func_003B4E00 (HUD h): the boost gauge's cells "ef_boost_cell01" on: a shown one whose opening motion is over goes on to "idle", then the
 * number of full cells. Test: tests/asm_c/test_hudname.sh. */
#include "hud_name.h"
extern "C" u32 func_002194A0(u32, u32, u32, u32, u32), func_00286430(u32, u32), func_003B4B80(u32), func_00445700(u32), func_003B4C50(u32);
static __attribute__((noinline)) void play(u32 h, u32 k, u32 x) {
    u32 ref[2];
    func_002194A0((u32)(uintptr_t)ref, W(h + 0x86C), k, x, 1);
    ref[0] = 0x00850390;
    func_00286430((u32)(uintptr_t)ref, 0);
}
extern "C" u32 func_003B4E00(u32 h) {   /* argmask: 1 0 0 - */
    numbered name(0x007F0668);
    for (u32 i = 0; i < W(h + 0xAFC); i++) {
        const u32 k = name.at(i);
        if (!func_002173B0(W(h + 0x86C), k)) continue;
        if (func_00217440(W(h + 0x86C), k, 0x007EFED8) || func_00217440(W(h + 0x86C), k, 0x007EFEE8)) play(h, k, 0x007EFEE8);
        if (func_00217440(W(h + 0x86C), k, 0x007F0A48)) play(h, k, 0x007F0A48);
    }
    const u32 v = func_003B4B80(h), old = W(h + 0xB04);
    if (old == v) return 0;
    if (old < v) func_00445700(h);
    W(h + 0xB04) = v;
    func_003B4C50(h);
    return 0;
}
