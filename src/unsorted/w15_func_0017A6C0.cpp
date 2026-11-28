// func_0017A6C0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0016C030(s32);
extern "C" s32 func_00188B00(s32, void*);
extern "C" s32 func_0017A6C0(s32 p0, u8* p1) {
    s32 r0 = func_0016C030(p0);
    s32 r1 = func_00188B00(r0, p1 + 0x10);
    return r1;
}
