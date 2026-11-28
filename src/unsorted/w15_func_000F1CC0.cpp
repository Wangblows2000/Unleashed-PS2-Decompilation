// func_000F1CC0 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000F1E80(void*, s32, s32);
extern "C" s32 func_000F1E70(void*, s32);
extern "C" void func_000F1DE0(void*, s32);
extern "C" void func_000F1D70(void*, s32);
extern "C" s32 func_000EA100(void*);
extern "C" u8* func_000F1D50(void*);
extern "C" u8* func_000F1CC0(u8* p0, s32 p1, s32 p2) {
    u32 l4C;
    func_000F1E80(p0, p2, 0);
    s32 r1 = func_000F1E70((u8*)&l4C, p2);
    func_000F1DE0(p0 + 0x4, r1);
    func_000F1D70(p0 + 0x8, p1);
    s32 r4 = func_000EA100(p0);
    u8* r5 = func_000F1D50(p0);
    *(u32*)r5 = r4;
    return p0;
}
