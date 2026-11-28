// func_002F69D0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002F69D0(u8* p0) {
    *(u32*)p0 = 0xFF;
    *(u32*)(p0 + 0x4) = 0xFF;
    *(u32*)(p0 + 0x8) = 0xFF;
    *(u32*)(p0 + 0xC) = 0x3F800000;
    *(u32*)(p0 + 0x10) = 0x43480000;
    *(u32*)(p0 + 0x14) = 0x3F800000;
    *(u32*)(p0 + 0x18) = 0x43480000;
    *(u32*)(p0 + 0x1C) = 0;
}
