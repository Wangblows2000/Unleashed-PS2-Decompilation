/* func_003B1A00 (HUD h): the pictures "athletic_action_01" .. "08" that are shown and no longer open go on to "idle". Test: tests/asm_c/test_hudname.sh. */
#include "hud_name.h"
extern "C" u32 func_00324B20(u32), func_002194A0(u32, u32, u32, u32, u32), func_00286430(u32, u32);
extern "C" u32 func_003B1A00(u32 h) {   /* argmask: 1 0 0 - */
    if (func_00324B20(2)) return 0;
    numbered name(0x007EFF30);
    for (int i = 0; i < 8; i++) {
        const u32 k = name.at(i);
        if (!func_002173B0(h + 0x7C4, k)) continue;
        if (!func_00217440(h + 0x7C4, k, 0x007EFED8) && !func_00217440(h + 0x7C4, k, 0x007EFEE8)) continue;
        if (B(h + 0xB88)) continue;
        u32 ref[2];
        func_002194A0((u32)(uintptr_t)ref, h + 0x7C4, k, 0x007EFEE8, 1);
        ref[0] = 0x00850390;
        func_00286430((u32)(uintptr_t)ref, 0);
    }
    return 0;
}
