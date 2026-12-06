// func_000FEE50 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872D78;
extern "C" s32 func_0051CD00(s32);
extern "C" s32 Matrix4_Multiply(s32, s32, s32);
extern "C" s32 func_000FEE50(s32 p0) {
    s32 r0 = func_0051CD00(D_00872D78);
    s32 r1 = Matrix4_Multiply(r0, p0, r0);
    return r1;
}
