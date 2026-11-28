// func_00114B10 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00114B10(u8* p0, f32 f0, f32 f1) {
    *(u32*)(p0 + 0x70) = 1;
    *(u32*)(p0 + 0x74) = 0;
    *(f32*)(p0 + 0x78) = (60.0f * f0);
    *(f32*)(p0 + 0x7C) = (60.0f * (f1 - f0));
    *(u32*)(p0 + 0x10) = 1;
}
