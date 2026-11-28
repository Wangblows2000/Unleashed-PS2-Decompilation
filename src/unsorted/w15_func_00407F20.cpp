// func_00407F20 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000FEAD0(void*, void*);
extern "C" u8* func_00407F20(u8* p0, u8* p1) {
    *(u32*)p0 = *(u32*)p1;
    *(u32*)(p0 + 0x4) = *(u32*)(p1 + 0x4);
    *(u32*)(p0 + 0x8) = *(u32*)(p1 + 0x8);
    *(u32*)(p0 + 0xC) = *(u32*)(p1 + 0xC);
    *(u32*)(p0 + 0x10) = *(u32*)(p1 + 0x10);
    *(f32*)(p0 + 0x14) = *(f32*)(p1 + 0x14);
    func_000FEAD0(p0 + 0x18, p1 + 0x18);
    *(u8*)(p0 + 0x24) = *(u8*)(p1 + 0x24);
    return p0;
}
