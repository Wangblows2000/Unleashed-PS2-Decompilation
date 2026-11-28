// func_0016F040 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(void*);
extern "C" f32 func_001856F0(s32);
extern "C" s32 func_001856D0(s32, s32);
extern "C" s32 func_0016F040(u8* p0) {
    s32 r0 = func_00164070(p0);
    f32 r1 = func_001856F0(r0);
    *(f32*)(p0 + 0x5C) = r1;
    s32 r2 = func_001856D0(r0, 7);
    return r2;
}
