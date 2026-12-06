#include "common.h"
struct Q { u8 b[0x40]; };
struct O {
    u8 u0[0x4B0]; u8 u4B0[0x20]; u8 u4D0[0x598 - 0x4D0]; s32 u598; u8 p1[0x9DC - 0x59C]; s32 u9DC; u8 p2[0x9FC - 0x9E0]; s32 u9FC;
    u8 p3[0xF70 - 0xA00]; u8 uF70[0x10]; u8 p4[0x11A8 - 0xF80]; f32 u11A8;
};
extern s32 D_00873190;
extern "C" void func_00388EE0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_001FA490(Q*, void*);
extern "C" void func_001FA090(Q*, f32, f32, f32);
extern "C" void func_000D98A0(Q*, s32, s32, s32, s32, s32);
extern "C" void BossEggLancer_vfunc05_LANCER(O* s) {
    if (s->u598 != 0 && s->u9DC != 0) {
        if (s->u9FC > 0) {
            if (s->u9FC % 8 >= 3) D_00873190 = 1;
            s->u9FC = s->u9FC - 1;
        }
        Q q;
        func_001FA490(&q, s->u4D0);
        func_001FA090(&q, s->u11A8, s->u11A8, s->u11A8);
        func_00388EE0(s->uF70);
        func_000D9530(s->u4B0);
        func_000D98A0(&q, s->u598, s->u598, 0x80000000, 0, 1);
        D_00873190 = 0;
    }
}
