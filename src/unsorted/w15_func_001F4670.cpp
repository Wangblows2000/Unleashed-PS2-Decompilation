// func_001F4670 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001192E0(s32, s32, void*);
extern "C" s32 func_000DCC90(s32, s32);
extern "C" s32 func_001F4670(s32 p0, s32 p1, s32 p2, s32 p3) {
    u32 l2C;
    func_001192E0(p2, p3, (u8*)&l2C);
    s32 r1 = func_000DCC90(p0, l2C);
    return r1;
}
