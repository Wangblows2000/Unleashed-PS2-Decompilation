// Family template: o = func_00164070(); o word +0xBF4 = 1 (optional, absent in other instances: fixed form here has o +0xDAC = 0);
// this +0x60 = this +0x5C = 0.0f; v = o float +0x9F4; if v < 0, v = table(func_@A0@()) float +@N0@ * (rand * 2^-31) with
// rand = func_00680488(); this +0x64 = v; func_@A1@(o); func_0023B0D0(o, 0). TENTATIVE roles.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_00164070();
extern "C" u8* func_@A0@();
extern "C" s32 func_00680488();
extern "C" void func_@A1@(u8* p);
extern "C" void func_0023B0D0(u8* p, s32 a);
extern "C" void func_@SELF@(u8* self) {
    u8* o = func_00164070();
    *(f32*)(o + 0xDAC) = 0.0f;
    *(f32*)(self + 0x60) = 0.0f;
    *(f32*)(self + 0x5C) = 0.0f;
    f32 v = *(f32*)(o + 0x9F4);
    if (v < 0.0f) {
        u8* r = func_@A0@();
        f32 k = 4.656613e-10f * (f32)func_00680488();
        *(f32*)(self + 0x64) = *(f32*)(r + @N0@) * k;
    } else {
        *(f32*)(self + 0x64) = v;
    }
    func_@A1@(o);
    func_0023B0D0(o, 0);
}
