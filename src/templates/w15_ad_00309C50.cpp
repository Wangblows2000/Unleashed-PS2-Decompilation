// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A0@;
extern "C" void func_@A1@(void*);
extern "C" void func_@A2@(void*, s32, s32, s32);
extern "C" void func_@A3@(void*, void*);
extern "C" void func_@A4@(void*, s32);
extern "C" u8* func_@SELF@(u8* p0, s32 p1, s32 p2) {
    u32 l30[4];
    *(u32*)p0 = D_@A0@;
    *(u32*)(p0 + 0x4) = p1;
    func_@A1@(p0 + 0x8);
    *(u32*)(p0 + 0x14) = p2;
    func_@A2@((u8*)&l30, *(u32*)p0, *(u32*)(p0 + 0x4), p2);
    func_@A3@(p0 + 0x8, (u8*)&l30);
    func_@A4@((u8*)&l30, -1);
    return p0;
}
