// func_00208AD0 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(s32);
extern "C" s32 func_0018A420(s32);
extern "C" s32 func_0027D140(s32);
extern "C" s32 func_00208AD0(s32 p0) {
    s32 r0 = func_00164070(p0);
    s32 r1 = func_00164070(r0);
    s32 r2 = func_0018A420(r1);
    s32 r3 = func_0027D140(r2);
    return r3;
}
