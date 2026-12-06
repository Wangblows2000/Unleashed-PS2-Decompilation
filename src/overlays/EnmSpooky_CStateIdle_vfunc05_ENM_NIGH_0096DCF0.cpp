#include "common.h"
struct S96DCF0 { u8 p0[0x5C]; s32 u5C; f32 u60; f32 u64; };
extern "C" u8 D_00982618[];
extern "C" u8* func_00164070(void* s);
extern "C" f32* func_00164090(void* s);
extern "C" s32 func_002F9560();
extern "C" s32 func_00969B80(u8* o);
extern "C" s32 func_00680488();
extern "C" void func_00969D60(u8* o, s32 a, s32 b);
extern "C" void func_00969BF0(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" s32 func_00969840(u8* o);
extern "C" void func_00968ED0(u8* o, void* p);
extern "C" void EnmSpooky_CStateIdle_vfunc05_ENM_NIGH(S96DCF0* self) {
    u8* o = func_00164070(self);
    *(f32*)(o + 0xA70) *= 0.9f;
    *(f32*)(o + 0xA78) *= 0.9f;
    s32 st = self->u5C;
    if (st == 0) {
        if (func_002F9560()) return;
        if (func_00969B80(o)) {
            if ((s32)(2.0f * (4.656613e-10f * (f32)func_00680488())) == 0) {
                func_00969D60(o, 0x137AE, 0);
            }
            self->u5C = 2;
        } else {
            self->u60 = self->u60 + 0.016666668f * *func_00164090(self);
            if (self->u60 > self->u64) {
                func_00969BF0(o, 0x14, 0, 0, 0.2f);
                self->u5C = 1;
            }
        }
    } else if (st == 1) {
        if (func_00969840(o)) {
            func_00969BF0(o, 0xB, 1, 0, 0.2f);
            self->u60 = 0.0f;
            self->u64 = 4.0f + 3.0f * (4.656613e-10f * (f32)func_00680488());
            self->u5C = 0;
        }
    } else if (st == 2) {
        if (func_00969840(o)) func_00968ED0(o, D_00982618);
    }
}
