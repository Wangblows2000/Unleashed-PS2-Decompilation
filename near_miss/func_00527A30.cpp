// near miss: 1/9, GAS-style delay slots (beqz nop, b filled, j nop); likely hand asm
#include "common.h"
extern "C" void func_00527500(s32 a, s32 b, s32 c, s32 d, void* e);
extern "C" u8 D_00816B60[];
extern "C" void* D_00873E20;
#pragma schedule off
extern "C" void func_00527A30(s32 a, s32 b, s32 c, s32 d, void* e) {
    if (e) {
        D_00873E20 = e;
    } else {
        D_00873E20 = D_00816B60;
    }
    func_00527500(a, b, c, d, e);
}
