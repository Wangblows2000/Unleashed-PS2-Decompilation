// func_000FE420 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007A8E50[];
extern "C" u8 D_007A8E58[];
extern "C" void func_00681230(void*, void*, void*, s32);
extern "C" s32 func_000E41C0(void*);
extern "C" s32 func_000FE420(s32 p0) {
    u32 l10[64];
    func_00681230((u8*)&l10, D_007A8E50, D_007A8E58, p0);
    s32 r1 = func_000E41C0((u8*)&l10);
    return r1;
}
