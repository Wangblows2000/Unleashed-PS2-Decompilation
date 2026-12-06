#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    virtual ~CVector_KEEPER() {}
};
struct O {
    u8 p0[0x9B0]; s32 u9B0; s32 u9B4;
    u8 p1[0xD50 - 0x9B8]; u8 uD50[0x10]; f32 uD60; f32 uD64; f32 uD68; u8 pD6C[4]; u8 uD70[0x20]; u8 uD90[0x10];
    u8 p2[0x1190 - 0xDA0]; u8 u1190[0x10];
};
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" f32 func_00984AF0(O*);
extern "C" s32 func_00680488();
extern "C" s32 func_00984B00(O*, void*, f32);
extern "C" void func_00987DA0(O*, s32, s32);
extern "C" void func_00984210(O*, u32, s32, s32, f32);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984850(void*);
extern "C" void func_00994DE0(O*);
static inline void reset(O* s) { func_00984890(s->uD50, D_007C2DD0); }
extern "C" void func_00995B30(O* s) {
    s->uD60 = 2.0f;
    s->uD64 = 3.0f;
    s->uD68 = 0.1f;
    f32 t = func_00984AF0(s);
    if (t <= 7.0f) {
        s->u9B0 = 0;
        if (s->u9B4 == s->u9B0) {
            s32 arr[2] = { 0, 6 };
            s32 r = func_00680488() & 1;
            s->u9B0 = 4;
            func_00987DA0(s, arr[r], 2);
        } else {
            reset(s);
            func_00984890(s->uD90, func_00984850(s->uD70));
            func_00984210(s, 8, 0, 1, 0.2f);
        }
    } else if (!func_00984B00(s, s->u1190, 150.0f)) {
        reset(s);
        s->u9B0 = 1;
        func_00984210(s, 8, 0, 1, 0.2f);
    } else if (t >= 50.0f) {
        s->uD64 = 4.0f;
        s->uD68 = 0.1f;
        func_00984210(s, 0x1D, 1, 1, 0.2f);
        s->u9B0 = 3;
    } else {
        func_00994DE0(s);
    }
}
