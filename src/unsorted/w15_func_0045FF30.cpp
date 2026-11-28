// func_0045FF30 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82C0(void*, s32);
extern "C" void func_003D82F0(void*, s32);
extern "C" s32 func_0045FFB0(void*, f32);
extern "C" s32 func_0045FF30(u8* p0, f32 f0) {
    func_003D82B0(p0 + 0x224, 0);
    func_003D83D0(p0 + 0x224, 0.0f);
    func_003D82C0(p0 + 0x224, 0);
    func_003D82F0(p0 + 0x224, 0);
    *(u8*)(p0 + 0x255) = (*(u8*)(p0 + 0x255) + 1);
    *(u32*)(p0 + 0x24C) = 0;
    s32 r4 = func_0045FFB0(p0, f0);
    return r4;
}
