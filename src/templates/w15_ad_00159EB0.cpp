// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32, s32, void*);
extern "C" s32 func_@A1@(f32);
extern "C" s32 func_@A2@(s32, s32);
extern "C" f32 func_@A3@(s32);
extern "C" void func_@A4@(s32, f32);
extern "C" s32 func_@SELF@(s32 p0) {
    f32 l3C;
    f32 l38;
    func_@A0@(p0, 2, (u8*)&l3C);
    func_@A0@(p0, 3, (u8*)&l38);
    s32 r2 = func_@A1@(l3C);
    s32 r3 = func_@A1@(l38);
    s32 r4 = func_@A2@(r2, r3);
    f32 r5 = func_@A3@(r4);
    func_@A4@(p0, r5);
    return 1;
}
