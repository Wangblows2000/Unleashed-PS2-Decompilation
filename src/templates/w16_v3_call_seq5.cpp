// Family template: f(h, S8 s /* unused */, a, Vec3 v, x): local copy of v, then func_@A0@(h), func_@A1@(h, x, -1),
// func_@A2@(h, a, copy /* by value */, 0), func_@A3@(h, -3, 0), func_@A4@(h). Callee of w16_fwd_v3_s8_call.
// Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16VsV3 {
    float x;
    float y;
    float z;
};
struct W16VsS8 {
    u32 a;
    u32 b;
};
extern "C" void func_@A0@(u32 h);
extern "C" void func_@A1@(u32 h, u32 x, s32 m);
extern "C" void func_@A2@(u32 h, u32 a, W16VsV3 v, u32 z);
extern "C" void func_@A3@(u32 h, s32 m, u32 z);
extern "C" void func_@A4@(u32 h);
extern "C" void func_@SELF@(u32 h, W16VsS8 s, u32 a, const W16VsV3* v, u32 x) {
    W16VsV3 t = *v;
    func_@A0@(h);
    func_@A1@(h, x, -1);
    func_@A2@(h, a, t, 0);
    func_@A3@(h, -3, 0);
    func_@A4@(h);
}
