// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" u8 D_@A1@[];
extern "C" void func_@A2@(void*, void*);
extern "C" void func_@A3@(void*, s32);
extern "C" void func_@A4@(void*, void*);
extern "C" void func_@A5@(s32, void*);
extern "C" void func_@A6@(void*, s32);
extern "C" s32 func_@SELF@(s32 p0, s32 p1, u8* p2) {
    u32 l30[4];
    func_@A2@((u8*)&l30, D_@A0@);
    func_@A3@((u8*)&l30, ((s8)(s32)(p2 + 0x31)));
    func_@A4@((u8*)&l30, D_@A1@);
    func_@A5@(p0, (u8*)&l30);
    func_@A6@((u8*)&l30, -1);
    return 0;
}
