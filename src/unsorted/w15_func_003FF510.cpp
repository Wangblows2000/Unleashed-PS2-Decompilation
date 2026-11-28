// func_003FF510 (SLUS_218.46, 164 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82C0(void*, s32);
extern "C" void func_003D82F0(void*, s32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_003D87C0(void*, s32);
extern "C" void func_003D8750(void*);
extern "C" void func_00400180(void*, s32);
extern "C" s32 func_003FF5C0(void*, f32);
extern "C" s32 func_003FF510(u8* p0, f32 f0) {
    func_003D82B0(p0 + 0x1F0, 0);
    func_003D83D0(p0 + 0x1F0, 0.0f);
    func_003D82C0(p0 + 0x1F0, 0);
    func_003D82F0(p0 + 0x1F0, 0);
    func_003D84C0(p0 + 0x1F0, 1.0f);
    func_003D87C0(p0 + 0x218, 1);
    func_003D8750(p0 + 0x218);
    func_00400180(p0, 0);
    *(u8*)(p0 + 0x229) = (*(u8*)(p0 + 0x229) + 1);
    s32 r8 = func_003FF5C0(p0, f0);
    return r8;
}
