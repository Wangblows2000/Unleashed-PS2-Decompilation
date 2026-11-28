// func_00312680 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00312BF0(s32);
extern "C" void func_001F8660(void*, s32, s32);
extern "C" s32 func_00312B80(s32, void*);
extern "C" s32 func_00312680(s32 p0, u8* p1, s32 p2) {
    u32 l30[4];
    s32 r0 = func_00312BF0(p2);
    func_001F8660((u8*)&l30, *(u32*)p1, r0);
    s32 r2 = func_00312B80(p0, (u8*)&l30);
    return r2;
}
