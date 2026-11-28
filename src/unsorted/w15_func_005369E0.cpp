// func_005369E0 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_005369E0(u8* p0, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    *(f32*)p0 = f0;
    *(f32*)(p0 + 0x4) = f1;
    *(f32*)(p0 + 0x8) = f4;
    *(f32*)(p0 + 0x10) = f2;
    *(f32*)(p0 + 0x14) = f3;
    *(f32*)(p0 + 0x18) = f5;
    *(u32*)(p0 + 0xC) = 0x3F800000;
    *(u32*)(p0 + 0x1C) = 0x44FF0000;
}
