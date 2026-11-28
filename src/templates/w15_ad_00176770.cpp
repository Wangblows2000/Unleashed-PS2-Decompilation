// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A0@;
extern "C" void func_@A1@(void*, s32);
extern "C" s32 func_@A2@(s32);
extern "C" void func_@A3@(s32, void*);
extern "C" void func_@A4@(void*, s32);
extern "C" s32 func_@A5@(s32);
extern "C" s32 func_@SELF@(s32 p0) {
    u32 l20[4];
    func_@A1@((u8*)&l20, D_@A0@);
    s32 r1 = func_@A2@(p0);
    func_@A3@(r1, (u8*)&l20);
    func_@A4@((u8*)&l20, -1);
    s32 r4 = func_@A5@(p0);
    return r4;
}
