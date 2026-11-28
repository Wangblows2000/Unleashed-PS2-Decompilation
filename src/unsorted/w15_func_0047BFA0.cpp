// func_0047BFA0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_0047BFA0(u8* p0, u8* p1) {
    *(f32*)p0 = *(f32*)p1;
    *(u32*)(p0 + 0x4) = *(u32*)(p1 + 0x4);
    *(u8*)(p0 + 0x8) = *(u8*)(p1 + 0x8);
    *(u32*)(p0 + 0xC) = *(u32*)(p1 + 0xC);
    *(u32*)(p0 + 0x10) = *(u32*)(p1 + 0x10);
    *(u32*)(p0 + 0x14) = *(u32*)(p1 + 0x14);
    *(f32*)(p0 + 0x18) = *(f32*)(p1 + 0x18);
    return p0;
}
