// func_003D8320 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_003D8540(void*);
extern "C" s32 func_0051D590(s32, s32, s32, f32);
extern "C" s32 func_003D8320(u8* p0, f32 f0) {
    *(f32*)(p0 + 0x1C) = f0;
    u8* t1 = *(u8**)(p0 + 0x4);
    u32 t2 = *(u32*)(t1 + 0x4);
    u32 t3 = *(u32*)(t1 + 0x18);
    s32 r0 = func_003D8540(p0);
    f32 t5 = *(f32*)(p0 + 0x1C);
    s32 r1 = func_0051D590(t3, t2, r0, t5);
    return r1;
}
