// func_00239FD0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00681890(s32, s32);
extern "C" s32 func_00239FD0(s32 p0, s32 p1) {
    s32 r0 = func_00681890(p1, p0);
    return (((r0 != 0) ^ 0x1) & 0xFF);
}
