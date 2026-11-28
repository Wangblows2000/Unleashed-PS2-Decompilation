// func_002EA860 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002D97D0(void*);
extern "C" s32 func_002EA860(u8* p0) {
    *(u8*)(p0 + 0xE) = *(s8*)(p0 + 0xD);
    s32 r0 = func_002D97D0(p0);
    *(u8*)(p0 + 0xD) = r0;
    return 1;
}
