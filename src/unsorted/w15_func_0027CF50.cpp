// func_0027CF50 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0027CF50(u8* p0, u8* p1) {
    *(f32*)(p0 + 0xA4) = *(f32*)p1;
    *(f32*)(p0 + 0xA8) = *(f32*)(p1 + 0x4);
    *(u32*)(p0 + 0xB4) = (*(u32*)(p1 + 0x14) | (((s32)*(u32*)(p1 + 0x10) << 8) | (((s32)*(u32*)(p1 + 0x8) << 24) | ((s32)*(u32*)(p1 + 0xC) << 16))));
    *(u32*)(p0 + 0xB8) = (*(u32*)(p1 + 0x24) | (((s32)*(u32*)(p1 + 0x20) << 8) | (((s32)*(u32*)(p1 + 0x18) << 24) | ((s32)*(u32*)(p1 + 0x1C) << 16))));
    *(u8*)(p0 + 0x80) = 1;
}
