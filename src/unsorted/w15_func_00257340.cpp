// func_00257340 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0025A080(void*, void*, void*);
extern "C" void func_00239510(void*);
extern "C" u8* func_00257340(u8* p0) {
    u32 l2C;
    u32 l28;
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    func_0025A080(p0 + 0xC, (u8*)&l2C, (u8*)&l28);
    func_00239510(p0 + 0x1C);
    *(u8*)(p0 + 0x30) = 0;
    *(u32*)(p0 + 0x34) = 0;
    return p0;
}
