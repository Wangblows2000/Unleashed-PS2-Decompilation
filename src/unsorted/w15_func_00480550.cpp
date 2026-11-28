// func_00480550 (SLUS_218.46, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82C0(void*, s32);
extern "C" void func_003D82F0(void*, s32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_003D8790(void*, s32);
extern "C" void func_003D87F0(void*, f32);
extern "C" void func_003D87C0(void*, s32);
extern "C" s32 func_003D8750(void*);
extern "C" s32 func_00480550(u8* p0) {
    func_003D82B0(p0 + 0x1D8, 0);
    func_003D83D0(p0 + 0x1D8, 0.0f);
    func_003D82C0(p0 + 0x1D8, 0);
    func_003D82F0(p0 + 0x1D8, 0);
    func_003D84C0(p0 + 0x1D8, 1.0f);
    func_003D8790(p0 + 0x200, 1);
    func_003D87F0(p0 + 0x200, 0.0f);
    func_003D87C0(p0 + 0x200, 0);
    s32 r8 = func_003D8750(p0 + 0x200);
    return r8;
}
