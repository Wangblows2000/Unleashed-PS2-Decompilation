// func_00486130 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_001F7E30(void*);
extern "C" void func_003D80C0(void*, f32);
extern "C" s32 func_001090D0(void*, s32);
extern "C" void func_002152F0(s32, void*);
extern "C" s32 func_00109540(void*, s32);
extern "C" void func_001FE260(s32, void*);
extern "C" s32 func_00461CC0(void*);
extern "C" s32 func_00486130(u8* p0) {
    f32 r0 = func_001F7E30(p0);
    func_003D80C0(p0 + 0x1F0, r0);
    s32 r2 = func_001090D0(p0, 0);
    func_002152F0(r2, p0 + 0xC0);
    s32 r4 = func_00109540(p0, 0);
    func_001FE260(r4, p0 + 0xC0);
    s32 r6 = func_00461CC0(p0);
    return r6;
}
