// func_002F6330 (SLUS_218.46, 12 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" s32 func_002F6340(s32, s32, s32, s32, s32, void*);
extern "C" s32 func_002F6330(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4) {
    s32 r0 = func_002F6340(p0, p1, p2, p3, p4, D_007C2DE0);
    return r0;
}
