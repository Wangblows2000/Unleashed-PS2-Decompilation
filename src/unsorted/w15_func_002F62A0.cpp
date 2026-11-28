// func_002F62A0 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872CE8;
extern "C" s32 func_000F01E0(s32, s32);
extern "C" void func_005182E0(void*, s32);
extern "C" s32 func_002F6340(s32, s32, s32, s32, s32, void*);
extern "C" s32 func_002F62A0(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4) {
    u32 l60[16];
    s32 r0 = func_000F01E0(D_00872CE8, p3);
    func_005182E0((u8*)&l60, r0);
    s32 r2 = func_002F6340(p0, p1, p2, p3, p4, (u8*)&l60);
    return r2;
}
