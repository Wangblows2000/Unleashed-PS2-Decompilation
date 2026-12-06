/* t26: ENM_NIGH 0x00963920, 404 bytes. Three-state update on self+0x5C: idle timer, start, finish; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_0087006C;
extern "C" u8 D_009816A8[];
extern "C" u8 D_009816B0[];
extern "C" u8* func_00164070();
extern "C" f32* func_00164090(u8* self);
extern "C" s32 func_002F9560();
extern "C" s32 func_0095F680(u8* o);
extern "C" void func_0095F6F0(u8* o, s32 a, s32 b, s32 c, f32 t);
extern "C" s32 func_0095F380(u8* o);
extern "C" s32 func_00680488();
extern "C" f32 func_0095F940(u8* o);
extern "C" void func_0095E930(u8* o, void* p);
extern "C" void EnmReckLess_CStateIdle_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        if (func_002F9560() != 0) return;
        if (func_0095F680(o)) {
            *(s32*)(self + 0x5C) = 2;
            return;
        }
        f32 t = *(f32*)(self + 0x60) + D_0087006C * *func_00164090(self);
        *(f32*)(self + 0x60) = t;
        if (t > *(f32*)(self + 0x64)) {
            func_0095F6F0(o, 0x18, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 1;
        }
    } else if (st == 1) {
        if (func_0095F380(o)) {
            func_0095F6F0(o, 0x1A, 1, 0, 0.2f);
            *(f32*)(o + 0xB1C) = 1.0f;
            *(f32*)(self + 0x60) = 0.0f;
            *(f32*)(self + 0x64) = 2.0f + 8.0f * ((1.0f / 2147483648.0f) * (f32)func_00680488());
            *(s32*)(self + 0x5C) = 0;
        }
    } else if (st == 2) {
        if (func_0095F380(o)) {
            if (func_0095F940(o) < *(f32*)(o + 0x9F8)) {
                func_0095E930(o, D_009816A8);
            } else {
                func_0095E930(o, D_009816B0);
            }
        }
    }
}
