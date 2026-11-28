// func_00223330 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002233A0(s32);
extern "C" s32 func_00224B20(s32, s32, s32, s32, s32);
extern "C" s32 func_00223330(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 r0 = func_002233A0(p1);
    s32 r1 = func_00224B20(p0, p1, p2, p3, r0);
    return r1;
}
