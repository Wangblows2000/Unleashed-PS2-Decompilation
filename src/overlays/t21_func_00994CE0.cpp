#include "common.h"
struct D { s32 u0; s32 u4; s32 u8; s32 uC; };
struct X { u8 p0[0x10]; D* u10; };
struct T { u8 p0[0x5B4]; s32 u5B4; f32 u5B8; f32 u5BC; u8 p5C0[0x654 - 0x5C0]; s32 u654; };
extern "C" void func_002F3740(D*, s32);
extern "C" s32 func_00994CE0(T* t, X* x) {
    if (t->u654 == 0) {
        x->u10->uC = t->u5B4;
        x->u10->u8 = (s32)t->u5B8;
        func_002F3740(x->u10, 0);
        x->u10->u4 = 0;
    } else if (t->u654 == 1) {
        x->u10->uC = t->u5B4;
        x->u10->u8 = (s32)t->u5BC;
        func_002F3740(x->u10, 1);
        x->u10->u4 = 0;
    }
    return 1;
}
