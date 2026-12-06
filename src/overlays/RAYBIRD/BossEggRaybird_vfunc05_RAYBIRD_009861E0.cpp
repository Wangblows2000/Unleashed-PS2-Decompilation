#include "common.h"
struct S { u8 p0[0x4B0]; u8 u4B0[0x20]; u8 u4D0[0x598 - 0x4D0]; s32 u598; u8 p1[0xA50 - 0x59C]; u8 uA50[8]; u8 uA58[0x58]; s32 uAB0; u8 p2[8]; s32 uABC; };
extern s32 D_00873190;
extern "C" void func_00388EE0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9880(void*, s32, s32, s32, s32);
extern "C" void func_002F39F0(void*);
extern "C" void BossEggRaybird_vfunc05_RAYBIRD(S* s) {
    if (s->uAB0 == 0) {
        if (s->uABC > 0) {
            if (s->uABC % 8 >= 3) D_00873190 = 1;
            s->uABC = s->uABC - 1;
        }
        func_00388EE0(s->uA50);
        func_000D9530(s->u4B0);
        func_000D9880(s->u4D0, s->u598, 0x80000000, 0, 1);
        D_00873190 = 0;
        func_002F39F0(s->uA58);
    }
}
