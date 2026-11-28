// func_003C5930 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003C6130(void*, s32);
extern "C" f32 func_003D8810(void*);
extern "C" void func_003D87F0(void*, f32);
extern "C" void func_003D8750(void*);
extern "C" void func_001099B0(void*, s32, s32);
extern "C" void func_003C5930(u8* p0) {
    func_003C6130(p0, 1);
    f32 r1 = func_003D8810(p0 + 0x26C);
    func_003D87F0(p0 + 0x26C, r1);
    func_003D8750(p0 + 0x26C);
    *(void**)(p0 + 0x20C) = p0 + 0x1CC;
    *(void**)(p0 + 0x258) = p0 + 0x228;
    func_001099B0(p0, 2, 1);
    func_001099B0(p0, 4, 1);
    *(u8*)(p0 + 0x295) = (*(u8*)(p0 + 0x295) + 1);
}
