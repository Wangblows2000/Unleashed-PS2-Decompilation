// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void*, void*);
extern "C" void func_@A1@(s32, void*);
extern "C" void func_@A2@(void*, s32);
extern "C" s32 func_@SELF@(s32 p0, s32 p1) {
    u32 l2C;
    u32 l28;
    ((void (*)(void*))p0)((u8*)&l2C);
    func_@A0@((u8*)&l28, (u8*)&l2C);
    func_@A1@(p1, (u8*)&l28);
    func_@A2@((u8*)&l28, -1);
    func_@A2@((u8*)&l2C, -1);
    return 1;
}
