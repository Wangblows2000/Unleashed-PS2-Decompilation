#include "common.h"
extern "C" {
char* func_005371A0(s32 n);
void func_005381A0(void* p, s32 a, s32 b);
void func_00538270(void* p, s32 a, s32 b, u64 c);
void func_005371B0(void* p);
void func_00527CE0(f32 r, f32 g, f32 b) {
    char* p = func_005371A0(0);
    func_005381A0(p, -1, 1);
    u8 R = (u8)(r * 255.0f);
    u8 G = (u8)(g * 255.0f);
    u8 B = (u8)(b * 255.0f);
    func_00538270(p, 0, 0x3D, (u64)R | ((u64)G << 8) | ((u64)B << 16));
    func_005371B0(p + 0x20);
}
}
