// func_0024C2E0 (SLUS_218.46, 16 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0025FEA0(void*, s32);
extern "C" s32 func_0024C2E0(u8* p0, s32 p1) {
    *(u32*)(p0 + 0x3B4) = p1;
    s32 r0 = func_0025FEA0(p0 + 0x860, 0);
    return r0;
}
