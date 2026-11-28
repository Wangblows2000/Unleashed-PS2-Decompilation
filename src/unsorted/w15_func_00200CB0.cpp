// func_00200CB0 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002012B0(void*, void*);
extern "C" s32 func_00200CB0(u8* p0, s32 p1) {
    u32 l1C;
    l1C = p1;
    s32 r0 = func_002012B0(p0 + 0x4, (u8*)&l1C);
    return r0;
}
