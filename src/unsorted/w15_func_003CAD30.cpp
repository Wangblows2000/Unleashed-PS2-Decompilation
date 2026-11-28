// func_003CAD30 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_003CAD30(s32 p0, u8* p1, s32 p2, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7) {
    *(f32*)p1 = f0;
    *(f32*)(p1 + 0x4) = f1;
    *(u32*)(p1 + 0x8) = p2;
    *(f32*)(p1 + 0xC) = f4;
    *(f32*)(p1 + 0x10) = f5;
    *(f32*)(p1 + 0x14) = (f0 + f2);
    *(f32*)(p1 + 0x18) = f1;
    *(u32*)(p1 + 0x1C) = p2;
    *(f32*)(p1 + 0x20) = (f4 + f6);
    *(f32*)(p1 + 0x24) = f5;
    *(f32*)(p1 + 0x28) = f0;
    *(f32*)(p1 + 0x2C) = (f1 + f3);
    *(u32*)(p1 + 0x30) = p2;
    *(f32*)(p1 + 0x34) = f4;
    *(f32*)(p1 + 0x38) = (f5 + f7);
    *(f32*)(p1 + 0x3C) = (f0 + f2);
    *(f32*)(p1 + 0x40) = (f1 + f3);
    *(u32*)(p1 + 0x44) = p2;
    *(f32*)(p1 + 0x48) = (f4 + f6);
    *(f32*)(p1 + 0x4C) = (f5 + f7);
    return (f5 + f7);
}
