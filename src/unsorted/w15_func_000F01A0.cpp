// func_000F01A0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0087F7B0[];
extern "C" s32 func_000E77C0(void*);
extern "C" s32 func_00115680(void*, s32);
extern "C" s32 func_000F01A0(u8* p0) {
    s32 r0 = func_000E77C0(D_0087F7B0);
    s32 r1 = func_00115680(p0 + 0x250, r0);
    return r1;
}
