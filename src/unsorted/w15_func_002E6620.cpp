// func_002E6620 (SLUS_218.46, 32 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002E4ED0(s32, s32);
extern "C" s32 func_002E6620(s32 p0) {
    s32 r0 = func_002E4ED0(p0, 0xB);
    return (r0 & 0xFF);
}
