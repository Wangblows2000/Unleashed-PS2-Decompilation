// func_00538290 (SLUS_218.46, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" u8* func_00538290(u8* p0, s32 p1, s32 p2) {
    func_0067ECC8(p0, 0, 0x40);
    *(u8*)p0 = 0x50;
    *(u8*)(p0 + 0x1) = 0x58;
    *(u8*)(p0 + 0x2) = 0x56;
    *(u8*)(p0 + 0x3) = 0x42;
    *(u32*)(p0 + 0x4) = 0x10;
    *(void**)(p0 + 0x10) = p0 + 0x40;
    *(u32*)(p0 + 0x8) = p1;
    *(u32*)(p0 + 0xC) = p2;
    *(u32*)(p0 + 0x14) = 0;
    *(u32*)(p0 + 0x18) = *(u32*)(p0 + 0x10);
    *(u32*)(p0 + 0x1C) = 0;
    *(u32*)(p0 + 0x20) = 1;
    return p0;
}
