// func_00253A10 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00253A10(u8* p0, u8* p1, s32 p2, s32 p3) {
    f32 t0 = *(f32*)(p1 + 0x8);
    f32 t1 = *(f32*)(p1 + 0x4);
    f32 t2 = *(f32*)p1;
    *(f32*)p0 = t2;
    *(f32*)(p0 + 0x4) = t1;
    *(f32*)(p0 + 0x8) = t0;
    *(u32*)(p0 + 0x14) = 2;
    *(u32*)(p0 + 0x10) = p2;
    *(u32*)(p0 + 0x18) = p3;
}
