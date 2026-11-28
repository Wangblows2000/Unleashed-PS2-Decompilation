// func_0042A610 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D8320(void*, f32);
extern "C" void func_0042A760(void*);
extern "C" void func_0042A7C0(void*);
extern "C" void func_0042A610(u8* p0) {
    *(u32*)(p0 + 0x240) = 0x41F80000;
    func_003D8320(p0 + 0x210, *(f32*)(p0 + 0x240));
    func_0042A760(p0);
    func_0042A7C0(p0);
    *(u8*)(p0 + 0x239) = (*(u8*)(p0 + 0x239) + 1);
}
