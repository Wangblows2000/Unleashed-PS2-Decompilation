// func_004A3C30 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00801E50[];
extern "C" void func_00681230(void*, void*, s32);
extern "C" s32 func_000DCC90(s32, void*);
extern "C" s32 func_004A3C30(s32 p0, s32 p1) {
    u32 l20[64];
    func_00681230((u8*)&l20, D_00801E50, p1);
    s32 r1 = func_000DCC90(p0, (u8*)&l20);
    return r1;
}
