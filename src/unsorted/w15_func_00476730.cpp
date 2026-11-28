// func_00476730 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000D9530(void*);
extern "C" s32 func_000D99E0(void*, s32, s32, s32, s32, s32);
extern "C" s32 func_00476730(u8* p0) {
    func_000D9530(p0 + 0x2C0);
    s32 r1 = func_000D99E0(p0 + 0xC0, *(u32*)(p0 + 0x374), *(u32*)(p0 + 0x374), 0x80000000, 0, 1);
    return r1;
}
