// func_0016BCF0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000F98C0(void*);
extern "C" void func_001633B0(void*, void*, f32);
extern "C" s32 func_000D2760(void*, s32);
extern "C" s32 func_0016BCF0(u8* p0, f32 f0) {
    u32 l30[4];
    func_000F98C0((u8*)&l30);
    func_001633B0(p0 + 0x298, (u8*)&l30, f0);
    s32 r2 = func_000D2760((u8*)&l30, -1);
    return r2;
}
