/*
 * func_00154A30 -- SLUS_218.46, 0x00154A30, 84 bytes. Names are placeholders.
 * c = n ? n : 4; self[0] = func_0013EAE0(self[0], self[2] << 4, c << 4); self[2] = c.
 * TENTATIVE: parameter types; meaning of the fields and the callee.
 */
#include "common.h"
extern "C" s32 func_0013EAE0(s32 a, s32 b, s32 c);
extern "C" void func_00154A30(s32* self, s32 n) {
    s32 c = (n != 0) ? n : 4;
    self[0] = func_0013EAE0(self[0], self[2] << 4, c << 4);
    self[2] = c;
}
