// func_00260810 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F1180(void*, s32);
extern "C" s32 func_00545E70(s32, s32, s32);
extern "C" s32 func_00540D10(void*, s32, void*, s32, f32);
extern "C" s32 func_00260810(u8* p0, s32 p1, s32 p2, s32 p3, f32 f0) {
    u32 l6C;
    u32 l50[7];
    func_001F1180((u8*)&l50, p3);
    s32 r1 = func_00545E70(*(u32*)(p0 + 0x30), p2, 1);
    s32 r2 = func_00540D10((u8*)&l6C, p1, (u8*)&l50, r1, f0);
    return r2;
}
