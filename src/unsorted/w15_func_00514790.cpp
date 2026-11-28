// func_00514790 (SLUS_218.46, 148 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_003422C0(s32);
extern "C" s32 func_00340820(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern "C" s32 func_00514790(s32 p0, s32 p1, s32 p2, u8* p3, u8* p4) {
    f32 t0 = *(f32*)(p3 + 0x4);
    f32 t1 = *(f32*)p3;
    s32 r0 = func_003422C0(p0);
    f32 t3 = *(f32*)p4;
    f32 t4 = *(f32*)(p4 + 0x4);
    s32 r1 = func_00340820(p0, p1, p2, r0, 1, 0, t1, t0, (t3 - t1), (t4 - t0));
    return r1;
}
