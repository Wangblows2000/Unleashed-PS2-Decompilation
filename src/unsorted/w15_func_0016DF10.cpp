// func_0016DF10 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_001EF2D0(s32);
extern "C" f32 func_0016DF10(u8* p0, u8* p1) {
    u32 t0 = *(u32*)(p1 + 0xD0);
    u8* r0 = func_001EF2D0(t0);
    f32 t2 = *(f32*)r0;
    *(f32*)p0 = t2;
    f32 t4 = *(f32*)(r0 + 0x4);
    *(f32*)(p0 + 0x4) = t4;
    f32 t6 = *(f32*)(r0 + 0x8);
    *(f32*)(p0 + 0x8) = t6;
    f32 t8 = *(f32*)(r0 + 0xC);
    *(f32*)(p0 + 0xC) = t8;
    return t8;
}
