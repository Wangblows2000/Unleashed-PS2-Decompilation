// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32);
extern "C" void func_@A1@(void*, s32, s32, s32);
extern "C" s32 func_@A2@(s32, void*);
extern "C" s32 func_@SELF@(s32 p0, s32 p1, s32 p2, s32 p3) {
    u32 l40[4];
    s32 r0 = func_@A0@(p1);
    s32 r1 = func_@A0@(p2);
    s32 r2 = func_@A0@(p3);
    func_@A1@((u8*)&l40, r0, r1, r2);
    s32 r4 = func_@A2@(p0, (u8*)&l40);
    return r4;
}
