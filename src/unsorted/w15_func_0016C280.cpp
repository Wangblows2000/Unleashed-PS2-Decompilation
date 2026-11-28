// func_0016C280 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001EF2E0(void*, s32);
extern "C" s32 func_0016C2E0(s32, s32, s32, void*);
extern "C" s32 func_0016C280(s32 p0, s32 p1, s32 p2) {
    u32 l40[16];
    func_001EF2E0((u8*)&l40, p0);
    s32 r1 = func_0016C2E0(p0, p1, p2, (u8*)&l40);
    return r1;
}
