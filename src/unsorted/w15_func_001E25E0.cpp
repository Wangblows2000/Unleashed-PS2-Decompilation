// func_001E25E0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008710A4;
extern "C" s32 func_0016E820(s32);
extern "C" s32 func_00100740(s32, s32);
extern "C" s32 func_001E25E0(s32 p0) {
    u32 t0 = D_008710A4;
    s32 r0 = func_0016E820(p0);
    s32 r1 = func_00100740(r0, t0);
    return ((r1 ^ 0) == 0);
}
