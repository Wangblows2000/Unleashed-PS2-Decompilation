// func_003F1ED0 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F8130(s32, s32);
extern "C" void func_003F2110(void*, s32);
extern "C" void func_003F1FF0(void*, f32);
extern "C" void func_003F1ED0(u8* p0, f32 f0) {
    func_001F8130(*(u32*)(p0 + 0x1A4), 1);
    func_003F2110(p0, 1);
    *(u32*)(p0 + 0x248) = 0x3F800000;
    *(u32*)(p0 + 0x24C) = 0;
    func_003F1FF0(p0, f0);
    *(u8*)(p0 + 0x245) = (*(u8*)(p0 + 0x245) + 1);
}
