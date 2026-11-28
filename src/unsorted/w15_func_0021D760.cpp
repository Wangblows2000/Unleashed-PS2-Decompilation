// func_0021D760 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002864C0(s32);
extern "C" s32 func_00286EE0(s32);
extern "C" void func_00286F00(s32, s32, void*, s32);
extern "C" s32 func_000DCC90(s32, void*);
extern "C" s32 func_0021D760(s32 p0, s32 p1) {
    u32 l30[64];
    s32 r0 = func_002864C0(p1);
    s32 r1 = func_00286EE0(r0);
    s32 r2 = func_002864C0(p1);
    func_00286F00(r2, r1, (u8*)&l30, 0xFF);
    s32 r4 = func_000DCC90(p0, (u8*)&l30);
    return r4;
}
