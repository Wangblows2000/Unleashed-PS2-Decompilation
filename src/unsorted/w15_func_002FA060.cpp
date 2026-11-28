// func_002FA060 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_0067B4B8(void*, f32, f32);
extern "C" s32 func_002FA060(u8* p0) {
    f32 r0 = func_0067B4B8(p0, *(f32*)(p0 + 0x8), *(f32*)p0);
    return ((s32)(10430.378f * r0));
}
