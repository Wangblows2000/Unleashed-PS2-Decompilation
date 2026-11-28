// func_00166ED0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00167BA0(void*, void*, void*);
extern "C" void func_00167E30(void*, void*, void*);
extern "C" u8* func_00166ED0(u8* p0) {
    u32 l2C;
    u32 l28;
    u32 l24;
    u32 l20;
    func_00167BA0(p0, (u8*)&l2C, (u8*)&l28);
    func_00167E30(p0 + 0x10, (u8*)&l24, (u8*)&l20);
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = 0;
    return p0;
}
