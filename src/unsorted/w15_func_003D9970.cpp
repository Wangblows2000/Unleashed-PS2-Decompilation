// func_003D9970 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D99B0(void*);
extern "C" u8* func_003D9970(u8* p0) {
    func_003D99B0(p0);
    *(u32*)p0 = 0x42C80000;
    *(u32*)(p0 + 0x4) = 0x42C80000;
    *(u32*)(p0 + 0x8) = 0x42C80000;
    *(f32*)(p0 + 0xC) = *(f32*)(p0 + 0x4);
    return p0;
}
