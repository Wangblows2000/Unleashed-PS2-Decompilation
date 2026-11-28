// func_003129E0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0030B110(s32);
extern "C" void func_001F8B90(void*, s32);
extern "C" s32 func_00312B80(s32, void*);
extern "C" s32 func_003129E0(s32 p0, s32 p1) {
    u32 l20[4];
    s32 r0 = func_0030B110(p1);
    func_001F8B90((u8*)&l20, r0);
    s32 r2 = func_00312B80(p0, (u8*)&l20);
    return r2;
}
