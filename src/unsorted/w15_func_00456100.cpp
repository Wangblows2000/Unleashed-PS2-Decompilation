// func_00456100 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007FB8A0[];
extern "C" u8 D_007FBA98[];
extern "C" u8 D_007FBAA0[];
extern "C" u8 D_007FBAB0[];
extern "C" s32 func_00451ED0(void*);
extern "C" s32 func_00218A70(void*, void*, void*, s32);
extern "C" s32 func_00456100(u8* p0) {
    s32 r0 = func_00451ED0(p0);
    func_00218A70(p0 + 0x124, D_007FB8A0, D_007FBA98, r0);
    func_00218A70(p0 + 0x124, D_007FB8A0, D_007FBAA0, r0);
    s32 r3 = func_00218A70(p0 + 0x124, D_007FB8A0, D_007FBAB0, r0);
    return r3;
}
