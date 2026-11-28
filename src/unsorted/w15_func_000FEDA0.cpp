// func_000FEDA0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872D78;
extern "C" s32 func_0051CD00(s32);
extern "C" s32 func_005188A0(s32, s32, f32, f32, f32);
extern "C" s32 func_000FEDA0(u8* p0) {
    s32 r0 = func_0051CD00(D_00872D78);
    s32 r1 = func_005188A0(r0, r0, *(f32*)p0, *(f32*)(p0 + 0x4), *(f32*)(p0 + 0x8));
    return r1;
}
