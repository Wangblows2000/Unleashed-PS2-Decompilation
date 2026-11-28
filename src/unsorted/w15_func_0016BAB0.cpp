// func_0016BAB0 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000F98C0(void*);
extern "C" void func_001633B0(void*, void*, f32);
extern "C" s32 func_000D2760(void*, s32);
extern "C" s32 func_0016BAB0(u8* p0) {
    u32 l20[4];
    func_000F98C0((u8*)&l20);
    func_001633B0(p0 + 0x240, (u8*)&l20, 0.0f);
    s32 r2 = func_000D2760((u8*)&l20, -1);
    return r2;
}
