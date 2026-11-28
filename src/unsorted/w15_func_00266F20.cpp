// func_00266F20 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(s32);
extern "C" f32 func_001640A0(s32);
extern "C" s32 func_001EF530(s32, f32);
extern "C" s32 func_00266F20(s32 p0) {
    s32 r0 = func_00164070(p0);
    f32 r1 = func_001640A0(p0);
    s32 r2 = func_001EF530(r0, r1);
    return r2;
}
