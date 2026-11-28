// func_003ED5B0 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_001EF220(s32);
extern "C" f32 func_003ED5B0(u8* p0, u8* p1, s32 p2) {
    *(u32*)p0 = 1;
    u8* r0 = func_001EF220(p2);
    f32 t2 = *(f32*)r0;
    *(f32*)(p0 + 0x4) = t2;
    u8* r1 = func_001EF220(p2);
    f32 t5 = *(f32*)(r1 + 0x8);
    *(f32*)(p0 + 0x8) = t5;
    *(u32*)(p0 + 0xC) = 0;
    f32 t8 = *(f32*)p1;
    *(f32*)(p0 + 0x10) = t8;
    f32 t10 = *(f32*)(p1 + 0x4);
    *(f32*)(p0 + 0x14) = t10;
    return t10;
}
