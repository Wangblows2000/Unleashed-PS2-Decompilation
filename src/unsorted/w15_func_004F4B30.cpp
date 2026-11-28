// func_004F4B30 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" void func_001FA490(void*, void*);
extern "C" void func_003D7DB0(void*, s32, void*, void*);
extern "C" s32 func_001090D0(void*, s32);
extern "C" s32 func_002152F0(s32, void*);
extern "C" s32 func_004F4B30(u8* p0) {
    u32 l20[16];
    func_001FA490((u8*)&l20, D_007C2DE0);
    func_003D7DB0(p0 + 0x1AC, *(u32*)(p0 + 0x21C), (u8*)&l20, p0 + 0xC0);
    s32 r2 = func_001090D0(p0, 1);
    s32 r3 = func_002152F0(r2, (u8*)&l20);
    return r3;
}
