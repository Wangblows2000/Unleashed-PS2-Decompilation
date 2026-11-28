// func_0024F770 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_001EF2D0(s32);
extern "C" s32 func_0024F770(s32 p0, u8* p1) {
    u8* r0 = func_001EF2D0(p0);
    u8* t1 = *(u8**)(p1 + 0x10);
    f32 t2 = *(f32*)r0;
    *(f32*)t1 = t2;
    f32 t4 = *(f32*)(r0 + 0x4);
    *(f32*)(t1 + 0x4) = t4;
    f32 t6 = *(f32*)(r0 + 0x8);
    *(f32*)(t1 + 0x8) = t6;
    f32 t8 = *(f32*)(r0 + 0xC);
    *(f32*)(t1 + 0xC) = t8;
    return 1;
}
