// func_0025E580 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_0025E580(u8* p0, u8* p1) {
    *(f32*)p0 = *(f32*)p1;
    *(f32*)(p0 + 0x4) = *(f32*)(p1 + 0x4);
    *(f32*)(p0 + 0x8) = *(f32*)(p1 + 0x8);
    *(f32*)(p0 + 0xC) = *(f32*)(p1 + 0xC);
    *(f32*)(p0 + 0x10) = *(f32*)(p1 + 0x10);
    *(f32*)(p0 + 0x14) = *(f32*)(p1 + 0x14);
    *(f32*)(p0 + 0x18) = *(f32*)(p1 + 0x18);
    *(f32*)(p0 + 0x1C) = *(f32*)(p1 + 0x1C);
    *(f32*)(p0 + 0x20) = *(f32*)(p1 + 0x20);
    *(f32*)(p0 + 0x24) = *(f32*)(p1 + 0x24);
    *(f32*)(p0 + 0x28) = *(f32*)(p1 + 0x28);
    *(f32*)(p0 + 0x2C) = *(f32*)(p1 + 0x2C);
    return p0;
}
