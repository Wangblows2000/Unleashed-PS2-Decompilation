// func_0024AD80 (SLUS_218.46, 32 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002C5D30(s32, void*, s32, s32, f32);
extern "C" s32 func_0024AD80(u8* p0, s32 p1) {
    s32 r0 = func_002C5D30(p1, p0 + 0x50, 0, 0, 500.0f);
    return r0;
}
