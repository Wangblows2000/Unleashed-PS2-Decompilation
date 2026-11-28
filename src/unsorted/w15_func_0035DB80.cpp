// func_0035DB80 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0035DB80(u8* p0, s32 p1, s32 p2, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    *(u32*)p0 = p2;
    *(f32*)(p0 + 0x4) = f0;
    *(f32*)(p0 + 0x8) = f1;
    *(f32*)(p0 + 0xC) = f3;
    *(f32*)(p0 + 0x10) = f4;
    *(f32*)(p0 + 0x14) = f2;
    *(u32*)(p0 + 0x18) = p1;
    *(u32*)(p0 + 0x20) = 0;
}
