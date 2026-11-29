#include "common.h"
struct RGBA52 { u8 r, g, b, a; };
extern "C" RGBA52 D_008728C8;
extern "C" f32 D_00873E94;
extern "C" void func_00680470(u32);
extern "C" s32 func_00680488();
extern "C" void func_00529F80();
extern "C" void func_00529DB0(s32 seed) {
    func_00680470(seed * 7);
    D_008728C8.r = (u8)(255.0f * (4.656612873077393e-10f * (f32)func_00680488()));
    D_008728C8.g = (u8)(255.0f * (4.656612873077393e-10f * (f32)func_00680488()));
    D_008728C8.b = (u8)(255.0f * (4.656612873077393e-10f * (f32)func_00680488()));
    D_008728C8.a = (u8)(128.0f * D_00873E94);
    func_00529F80();
}
