// func_000E6150 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_000E6150(u8* p0) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0x41180000;
    *(u32*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0xC) = 0;
    *(f32*)(p0 + 0x10) = 0.3f;
    *(f32*)(p0 + 0x14) = 2.8f;
    *(f32*)(p0 + 0x18) = 0.1f;
    return p0;
}
