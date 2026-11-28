// func_003FF650 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_001F7E30(void*);
extern "C" s32 func_003D8670(void*, f32);
extern "C" s32 func_003FF650(u8* p0) {
    f32 r0 = func_001F7E30(p0);
    s32 r1 = func_003D8670(p0 + 0x218, r0);
    return r1;
}
