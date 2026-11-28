// func_0051A290 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_0051A290(u8* p0, f32 f0, f32 f1, f32 f2) {
    f32 t0 = *(f32*)p0;
    *(f32*)p0 = (t0 * f0);
    f32 t2 = *(f32*)(p0 + 0x10);
    *(f32*)(p0 + 0x10) = (t2 * f1);
    f32 t4 = *(f32*)(p0 + 0x20);
    *(f32*)(p0 + 0x20) = (t4 * f2);
    f32 t6 = *(f32*)(p0 + 0x4);
    *(f32*)(p0 + 0x4) = (t6 * f0);
    f32 t8 = *(f32*)(p0 + 0x14);
    *(f32*)(p0 + 0x14) = (t8 * f1);
    f32 t10 = *(f32*)(p0 + 0x24);
    *(f32*)(p0 + 0x24) = (t10 * f2);
    f32 t12 = *(f32*)(p0 + 0x8);
    *(f32*)(p0 + 0x8) = (t12 * f0);
    f32 t14 = *(f32*)(p0 + 0x18);
    *(f32*)(p0 + 0x18) = (t14 * f1);
    f32 t16 = *(f32*)(p0 + 0x28);
    *(f32*)(p0 + 0x28) = (t16 * f2);
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x1C) = 0;
    *(u32*)(p0 + 0x2C) = 0;
    return (t16 * f2);
}
