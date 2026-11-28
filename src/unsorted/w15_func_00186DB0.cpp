// func_00186DB0 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0016B8F0(s32);
extern "C" s32 func_00176C10(s32, s32);
extern "C" s32 func_00186DB0(u8* p0, s32 p1) {
    s32 r0 = func_0016B8F0(*(u32*)(p0 + 0xD0));
    s32 r1 = func_00176C10(r0, p1);
    return r1;
}
