// func_003F1FF0 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F5738[];
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D7DF0(void*, void*, void*, void*);
extern "C" s32 func_001090D0(void*, s32);
extern "C" void func_002152F0(s32, void*);
extern "C" s32 func_00109540(void*, s32);
extern "C" s32 func_001FE260(s32, void*);
extern "C" s32 func_003F1FF0(u8* p0) {
    u32 l20[16];
    func_003D83D0(p0 + 0x218, *(f32*)(p0 + 0x248));
    func_003D7DF0(p0 + 0x1A8, D_007F5738, (u8*)&l20, p0 + 0xC0);
    s32 r2 = func_001090D0(p0, 1);
    func_002152F0(r2, (u8*)&l20);
    s32 r4 = func_00109540(p0, 0);
    s32 r5 = func_001FE260(r4, (u8*)&l20);
    return r5;
}
