// func_0018A3E0 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0016E100(void*);
extern "C" s32 func_0027D0D0(s32, s32);
extern "C" s32 func_0018A3E0(u8* p0, s32 p1) {
    *(u32*)(p0 + 0x6B8) = p1;
    s32 r0 = func_0016E100(p0);
    s32 r1 = func_0027D0D0(*(u32*)(p0 + 0x6B8), r0);
    return r1;
}
