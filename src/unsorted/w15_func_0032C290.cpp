// func_0032C290 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" s32 func_0032C2F0(void*, f32);
extern "C" s32 func_0032C290(u8* p0, f32 f0) {
    func_003D82B0(p0 + 0x1D8, 0);
    func_003D83D0(p0 + 0x1D8, 0.0f);
    *(u8*)(p0 + 0x201) = (*(u8*)(p0 + 0x201) + 1);
    s32 r2 = func_0032C2F0(p0, f0);
    return r2;
}
