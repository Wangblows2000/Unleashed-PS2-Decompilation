// func_0032C3E0 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0032CA00(void*);
extern "C" s32 func_0032D250(void*);
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_0032CFF0(void*);
extern "C" s32 func_0032C460(void*, f32);
extern "C" s32 func_0032C3E0(u8* p0, f32 f0) {
    func_0032CA00(p0);
    s32 r1 = func_0032D250(p0);
    func_003D82B0(p0 + 0x1D8, r1);
    func_003D83D0(p0 + 0x1D8, 0.0f);
    func_003D84C0(p0 + 0x1D8, 1.0f);
    func_0032CFF0(p0);
    *(u8*)(p0 + 0x201) = (*(u8*)(p0 + 0x201) + 1);
    s32 r6 = func_0032C460(p0, f0);
    return r6;
}
