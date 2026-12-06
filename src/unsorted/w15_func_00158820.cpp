// func_00158820 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007AC950[];
extern "C" u8 D_007ACA10[];
extern "C" u8 D_0075A8E0[];
extern "C" u8 D_0075A970[];
extern "C" s32 declare_stream(s32, void*, s32, void*, void*, void*);
extern "C" s32 func_00158820(s32 p0) {
    s32 r0 = declare_stream(p0, D_007AC950, 0x80000002, D_007ACA10, D_0075A8E0, D_0075A970);
    return r0;
}
