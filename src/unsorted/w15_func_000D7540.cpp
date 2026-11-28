// func_000D7540 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" s32 func_000D7540(f32 f0, f32 f1) {
    f32 r0 = func_0067B4B8(f1, f0);
    return ((s16)((0 - (((s32)(10430.381f * r0)) + -16384)) & 0xFFFF));
}
