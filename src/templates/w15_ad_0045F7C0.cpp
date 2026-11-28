// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void*, s32);
extern "C" void func_@A1@(void*, f32);
extern "C" void func_@A2@(void*, s32);
extern "C" void func_@A3@(void*, s32);
extern "C" s32 func_@A4@(void*, f32);
extern "C" s32 func_@SELF@(u8* p0, f32 f0) {
    func_@A0@(p0 + 0x224, 0);
    func_@A1@(p0 + 0x224, 0.0f);
    func_@A2@(p0 + 0x224, 0);
    func_@A3@(p0 + 0x224, 0);
    *(u8*)(p0 + 0x255) = (*(u8*)(p0 + 0x255) + 1);
    *(u32*)(p0 + 0x24C) = 0;
    s32 r4 = func_@A4@(p0, f0);
    return r4;
}
