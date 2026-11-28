// func_0044AF60 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0044A820(s32, s32);
extern "C" s32 func_0044AF60(s32 p0, u8* p1) {
    s32 r0 = func_0044A820(p0, *(u32*)(p1 + 0x14));
    *(u8*)(*(u8**)(p1 + 0x10)) = (r0 != 0);
    return 1;
}
