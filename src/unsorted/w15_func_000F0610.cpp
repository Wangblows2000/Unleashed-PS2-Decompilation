// func_000F0610 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_001F7740(void*);
extern "C" s32 func_001F7960(s32, s32);
extern "C" s32 func_000F01E0(void*, s32);
extern "C" void func_001F6F60(s32, s32, s32, s32);
extern "C" void func_000F0610(u8* p0, s32 p1) {
    s32 r0 = func_001F7740(p0);
    s32 r1 = func_001F7960(r0, p1);
    s32 r2 = func_000F01E0(p0, p1);
    func_001F6F60(r1, r2, (((s32)*(u32*)(p0 + 0x5C) << 1) + *(u32*)(p0 + 0x5C)), 3);
    *(u32*)(p0 + 0x5C) = (*(u32*)(p0 + 0x5C) + 1);
}
