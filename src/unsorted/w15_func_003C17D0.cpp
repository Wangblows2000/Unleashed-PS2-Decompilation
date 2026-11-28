// func_003C17D0 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F1FF8[];
extern "C" f32 func_001F7E30(void*);
extern "C" void func_003D80C0(void*, f32);
extern "C" void func_003D7DF0(void*, void*, void*, void*);
extern "C" s32 func_001090D0(void*, s32);
extern "C" s32 func_002152F0(s32, void*);
extern "C" s32 func_003C17D0(u8* p0) {
    u32 l20[16];
    f32 r0 = func_001F7E30(p0);
    func_003D80C0(p0 + 0x1E8, r0);
    func_003D7DF0(p0 + 0x1B0, D_007F1FF8, (u8*)&l20, p0 + 0xC0);
    s32 r3 = func_001090D0(p0, 0);
    s32 r4 = func_002152F0(r3, (u8*)&l20);
    return r4;
}
