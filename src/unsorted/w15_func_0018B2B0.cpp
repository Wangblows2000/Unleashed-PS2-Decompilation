// func_0018B2B0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_000D71D0(void*, s32, s32, void*);
extern "C" s32 func_0018B2B0(u8* p0, f32 f0) {
    f32 l1C;
    l1C = f0;
    s32 r0 = func_000D71D0(p0 + 0x3C0, (*(u32*)(p0 + 0x3C8) + ((s32)*(u32*)(p0 + 0x3C4) << 2)), 1, (u8*)&l1C);
    return r0;
}
