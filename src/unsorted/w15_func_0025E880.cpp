// func_0025E880 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_0025E880(u8* p0, u8* p1, u8* p2) {
    f32 t0 = *(f32*)p1;
    f32 t1 = *(f32*)p2;
    *(f32*)p0 = (t0 * t1);
    f32 t3 = *(f32*)(p1 + 0x4);
    f32 t4 = *(f32*)(p2 + 0x4);
    *(f32*)(p0 + 0x4) = (t3 * t4);
    f32 t6 = *(f32*)(p1 + 0x8);
    f32 t7 = *(f32*)(p2 + 0x8);
    *(f32*)(p0 + 0x8) = (t6 * t7);
    f32 t9 = *(f32*)(p1 + 0xC);
    f32 t10 = *(f32*)(p2 + 0xC);
    *(f32*)(p0 + 0xC) = (t9 * t10);
    return (t9 * t10);
}
