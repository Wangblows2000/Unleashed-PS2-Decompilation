// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A0@;
extern "C" void func_@A1@(s32, f32);
extern "C" void func_@A2@(void*, s32, s32, s32, f32);
extern "C" void func_@A3@(void*, s32);
extern "C" void func_@A4@(void*, void*);
extern "C" s32 func_@A5@(void*, s32);
extern "C" s32 func_@SELF@(u8* p0) {
    u32 l20[4];
    func_@A1@(*(u32*)(p0 + 0x170), 10.0f);
    func_@A2@(p0, 0, 0, 1, 0.0f);
    func_@A3@((u8*)&l20, D_@A0@);
    func_@A4@(p0, (u8*)&l20);
    s32 r4 = func_@A5@((u8*)&l20, -1);
    return r4;
}
