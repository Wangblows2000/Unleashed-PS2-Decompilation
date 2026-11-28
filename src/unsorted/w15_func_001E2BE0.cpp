// func_001E2BE0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00184920(void*);
extern "C" s32 func_0018E7C0(void*, s32);
extern "C" s32 func_001E2BE0(u8* p0, s32 p1) {
    s32 r0 = func_00184920(p0);
    *(u8*)(p0 + 0x12B4) = r0;
    s32 r1 = func_0018E7C0(p0, p1);
    return r1;
}
