// func_003FC110 (SLUS_218.46, 40 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00682FF8(s32, void*);
extern "C" s32 func_00689188(s32);
extern "C" s32 func_003FC110(s32 p0, s32 p1) {
    u32 l1C;
    s32 r0 = func_00682FF8(p1, (u8*)&l1C);
    s32 r1 = func_00689188(r0);
    return r1;
}
