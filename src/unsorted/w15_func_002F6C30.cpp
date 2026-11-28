// func_002F6C30 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002F6C30(u8* p0) {
    *(u32*)p0 = 2;
    *(f32*)(p0 + 0x4) = 1.1f;
    *(u32*)(p0 + 0x8) = 0x3F000000;
    *(u32*)(p0 + 0xC) = 0x43000000;
}
