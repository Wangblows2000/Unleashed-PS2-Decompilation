// func_001F8660 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F8740(void*, s32);
extern "C" s32 func_001F8840(s32, void*, s32);
extern "C" s32 func_001F8660(s32 p0, s32 p1, s32 p2) {
    u32 l30[4];
    func_001F8740((u8*)&l30, p2);
    s32 r1 = func_001F8840(p0, (u8*)&l30, p1);
    return r1;
}
