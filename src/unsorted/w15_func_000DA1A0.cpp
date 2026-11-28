// func_000DA1A0 (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000DA210(void*);
extern "C" s32 func_0051ED40(s32);
extern "C" s32 func_000D6550(s32, s32, s32, s32);
extern "C" void func_0051ED60(void*, s32, s32);
extern "C" s32 func_000DA2F0(void*);
extern "C" s32 func_000DA1A0(u8* p0, s32 p1) {
    func_000DA210(p0);
    *(u32*)(p0 + 0x4) = p1;
    s32 r1 = func_0051ED40(p1);
    s32 r2 = func_000D6550(r1, 0, 0, 0);
    *(u32*)(p0 + 0x8) = r2;
    func_0051ED60(p0 + 0xC, *(u32*)(p0 + 0x4), r2);
    s32 r4 = func_000DA2F0(p0);
    return r4;
}
