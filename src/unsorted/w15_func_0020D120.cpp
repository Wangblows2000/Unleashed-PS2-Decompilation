// func_0020D120 (SLUS_218.46, 40 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00170A40(s32);
extern "C" s32 func_00183050(s32, f32);
extern "C" s32 func_0020D120(s32 p0) {
    s32 r0 = func_00170A40(p0);
    s32 r1 = func_00183050(r0, 0.0f);
    return r1;
}
