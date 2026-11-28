// func_003ED2F0 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003ED2F0(u8* p0, u8* p1, f32 f0) {
    *(f32*)p0 = f0;
    *(f32*)(p0 + 0x4) = (0.9f * f0);
    *(f32*)(p0 + 0x8) = *(f32*)p1;
    *(f32*)(p0 + 0xC) = (0.07f + *(f32*)(p1 + 0x4));
    *(f32*)(p0 + 0x10) = *(f32*)(p1 + 0x8);
}
