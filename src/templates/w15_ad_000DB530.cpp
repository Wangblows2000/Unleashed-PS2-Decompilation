// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void*);
extern "C" s32 func_@A1@(s32, s32, s32, s32);
extern "C" s32 func_@A2@(s32, s32);
extern "C" s32 func_@SELF@(u8* p0) {
    func_@A0@(p0);
    s32 r1 = func_@A1@(((s32)(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 1) + *(u32*)((*(u8**)(p0 + 0x4)) + 0x28)) << 4), 0, 0, 0);
    *(u32*)(p0 + 0xF0) = r1;
    s32 r2 = func_@A1@(((s32)(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 1) + *(u32*)((*(u8**)(p0 + 0x4)) + 0x28)) << 4), 0, 0, 0);
    *(u32*)(p0 + 0xF4) = r2;
    s32 r3 = func_@A1@(((s32)(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 1) + *(u32*)((*(u8**)(p0 + 0x4)) + 0x28)) << 4), 0, 0, 0);
    *(u32*)(p0 + 0xF8) = r3;
    s32 r4 = func_@A2@(*(u32*)(p0 + 0xF0), *(u32*)(p0 + 0x4));
    return r4;
}
