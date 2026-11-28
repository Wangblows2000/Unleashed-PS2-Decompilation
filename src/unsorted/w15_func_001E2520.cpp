// func_001E2520 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_001E9F30(void*, void*, void*, void*);
extern "C" s32 func_001E2520(u8* p0) {
    u32 l1C;
    u32 l18;
    u32 l14;
    l14 = (s32)(p0 + 0x1004);
    l18 = *(u32*)(p0 + 0x1008);
    s32 r0 = func_001E9F30((u8*)&l1C, p0 + 0x1000, (u8*)&l18, (u8*)&l14);
    return r0;
}
