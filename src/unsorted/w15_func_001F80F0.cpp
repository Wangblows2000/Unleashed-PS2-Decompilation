// func_001F80F0 (SLUS_218.46, 20 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002EA830(void*, void*, s32);
extern "C" s32 func_001F80F0(u8* p0, s32 p1) {
    s32 r0 = func_002EA830(p0 + 0xA8, p0, p1);
    return r0;
}
