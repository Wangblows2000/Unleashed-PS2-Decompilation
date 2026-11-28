// func_00410670 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0047D8A0(s32);
extern "C" s32 func_0047DAA0(s32);
extern "C" s32 func_00410670(s32 p0) {
    s32 r0 = func_0047D8A0(p0);
    s32 r1 = func_0047DAA0(r0);
    return ((s8)r1);
}
