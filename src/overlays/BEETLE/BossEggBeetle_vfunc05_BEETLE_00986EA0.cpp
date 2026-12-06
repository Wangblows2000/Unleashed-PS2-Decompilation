#include "common.h"
struct O {
    u8 u0[0x4B0]; u8 u4B0[0x20]; u8 u4D0[0x598 - 0x4D0]; s32 u598; u8 p1[0xD74 - 0x59C]; s32 uD74; u8 p2[0xD8C - 0xD78]; s32 uD8C;
    u8 p3[0xF28 - 0xD90]; void* uF28;
};
extern s32 D_00873190;
extern "C" void func_00388EE0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D98A0(void*, s32, s32, s32, s32, s32);
extern "C" void BossEggBeetle_vfunc05_BEETLE(O* s) {
    if (s->uD8C != 0 && s->u598 != 0) {
        if (s->uD74 > 0) {
            if (s->uD74 % 8 >= 3) D_00873190 = 1;
            s->uD74 = s->uD74 - 1;
        }
        func_00388EE0(s->uF28);
        func_000D9530(s->u4B0);
        func_000D98A0(s->u4D0, s->u598, s->u598, 0x80000000, 0, 1);
        D_00873190 = 0;
    }
}
