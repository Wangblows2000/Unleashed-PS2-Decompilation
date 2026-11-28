// func_0025A7F0 (SLUS_218.46, 20 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00257450(void*);
extern "C" s32 func_0025A7F0(u8* p0) {
    *(u32*)p0 = -1;
    *(u32*)(p0 + 0x4) = 0;
    s32 r0 = func_00257450(p0 + 0x50);
    return r0;
}
