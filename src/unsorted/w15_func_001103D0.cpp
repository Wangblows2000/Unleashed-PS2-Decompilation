// func_001103D0 (SLUS_218.46, 28 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0075A1E0[];
extern "C" s32 func_000D2990(void*, void*, s32, void*, s32);
extern "C" s32 func_001103D0(u8* p0) {
    s32 r0 = func_000D2990(p0 + 0x198, p0, 2, D_0075A1E0, 0);
    return r0;
}
