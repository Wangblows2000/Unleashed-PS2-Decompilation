// func_002F3B20 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_002F3B20(u8* p0) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(f32*)(p0 + 0x8) = 0.3f;
    *(f32*)(p0 + 0xC) = 0.4f;
    *(f32*)(p0 + 0x10) = 0.002048f;
    *(u32*)(p0 + 0x14) = -5;
    *(f32*)(p0 + 0x18) = 0.001f;
    *(f32*)(p0 + 0x1C) = 0.005f;
    *(u32*)(p0 + 0x20) = 0x3F000000;
    return p0;
}
