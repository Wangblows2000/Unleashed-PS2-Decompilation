// func_004DE730 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D8320(void*, f32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_004DE730(u8* p0) {
    func_003D82B0(p0 + 0x1DC, 0);
    func_003D8320(p0 + 0x1DC, 0.0f);
    func_003D84C0(p0 + 0x1DC, 1.0f);
    *(u8*)(p0 + 0x205) = (*(u8*)(p0 + 0x205) + 1);
}
