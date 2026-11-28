// func_00312A20 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00317830(s32);
extern "C" void func_001F8BE0(void*, s32, s32);
extern "C" s32 func_00312B80(s32, void*);
extern "C" s32 func_00312A20(s32 p0, s32 p1, s32 p2) {
    u32 l30[4];
    s32 r0 = func_00317830(p1);
    s32 r1 = func_00317830(p2);
    func_001F8BE0((u8*)&l30, r0, r1);
    s32 r3 = func_00312B80(p0, (u8*)&l30);
    return r3;
}
