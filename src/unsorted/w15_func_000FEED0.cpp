// func_000FEED0 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872D78;
extern "C" s32 func_0051CD00(s32);
extern "C" s32 func_00518850(s32, s32, f32, f32, f32);
extern "C" s32 func_000FEED0(f32 f0, f32 f1, f32 f2) {
    s32 r0 = func_0051CD00(D_00872D78);
    s32 r1 = func_00518850(r0, r0, f0, f1, f2);
    return r1;
}
