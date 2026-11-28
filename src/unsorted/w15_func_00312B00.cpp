// func_00312B00 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00317830(s32);
extern "C" void func_001F90B0(void*, s32, s32, s32);
extern "C" s32 func_00312B80(s32, void*);
extern "C" s32 func_00312B00(s32 p0, s32 p1, s32 p2, s32 p3) {
    u32 l40[4];
    s32 r0 = func_00317830(p1);
    s32 r1 = func_00317830(p2);
    s32 r2 = func_00317830(p3);
    func_001F90B0((u8*)&l40, r0, r1, r2);
    s32 r4 = func_00312B80(p0, (u8*)&l40);
    return r4;
}
