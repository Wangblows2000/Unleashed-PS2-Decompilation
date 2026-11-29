#include "common.h"
extern "C" s32 func_005017E0(void* p);
extern "C" void func_005381F0(s32 v);
extern "C" void func_005380D0(s32 v);
extern "C" void func_00505730(void* a, void* b, void* c, f32 x, f32 y);
extern s64 D_008A43A0[2];
extern s64 D_0076BA80[2];
extern "C" void func_005063D0(char* t) {
    func_005381F0(func_005017E0(t));
    D_008A43A0[0] = 0x2A;
    D_008A43A0[1] = D_0076BA80[0];
    func_005380D0(0);
    func_00505730(t, t + 0xC0, t + 0x50, 0.0f, 0.0f);
}
