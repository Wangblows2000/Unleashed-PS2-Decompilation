// func_002157E0 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F1180(void*, s32);
extern "C" s32 func_001EFA50(s32);
extern "C" s32 func_00210000(s32);
extern "C" void func_0020FF60(s32, void*, void*);
extern "C" s32 func_001F11E0(s32, void*);
extern "C" s32 func_002157E0(s32 p0, s32 p1, s32 p2) {
    u32 l40[4];
    u32 l30[4];
    func_001F1180((u8*)&l30, p2);
    s32 r1 = func_001EFA50(p1);
    s32 r2 = func_00210000(r1);
    func_0020FF60(r2, (u8*)&l30, (u8*)&l40);
    s32 r4 = func_001F11E0(p0, (u8*)&l40);
    return r4;
}
