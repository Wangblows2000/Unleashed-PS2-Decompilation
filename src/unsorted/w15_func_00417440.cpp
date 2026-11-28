// func_00417440 (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008581D0[];
extern "C" u8 D_00858200[];
extern "C" void func_00277820(void*, s32);
extern "C" void func_0039BCD0(void*);
extern "C" u8* func_00417440(u8* p0, s32 p1, s32 p2) {
    func_00277820(p0, p2);
    *(void**)(p0 + 0x1C) = D_008581D0;
    *(void**)(p0 + 0x48) = D_00858200;
    *(u32*)(p0 + 0x590) = p1;
    func_0039BCD0(p0 + 0x5A0);
    func_0039BCD0(p0 + 0x6F0);
    func_0039BCD0(p0 + 0x840);
    return p0;
}
