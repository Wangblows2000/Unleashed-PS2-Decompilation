// func_0046EA20 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007FCD50[];
extern "C" u8 D_007FCF58[];
extern "C" u8 D_007FCD70[];
extern "C" s32 func_00218A70(void*, void*, void*, s32);
extern "C" s32 func_0046EA20(u8* p0, s32 p1) {
    func_00218A70(p0 + 0x430, D_007FCD50, D_007FCF58, p1);
    s32 r1 = func_00218A70(p0 + 0x430, D_007FCD70, D_007FCF58, p1);
    return r1;
}
