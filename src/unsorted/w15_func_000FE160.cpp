// func_000FE160 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0067EB10(void*, s32, s32);
extern "C" u8* func_000FE160(u8* p0, s32 p1) {
    func_0067EB10(p0, p1, 0x2C);
    *(u32*)(p0 + 0x4) = 0;
    *(u8*)(p0 + 0x24) = 0;
    *(u8*)(p0 + 0xC) = 0;
    return p0;
}
