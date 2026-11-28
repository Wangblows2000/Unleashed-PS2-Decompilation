// func_003850D0 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(void*);
extern "C" void func_0037E600(s32, s32);
extern "C" s32 func_0037F060(s32, s32, s32, s32, f32);
extern "C" s32 func_003850D0(u8* p0) {
    s32 r0 = func_00164070(p0);
    *(u32*)(p0 + 0x5C) = 0;
    *(u32*)(p0 + 0x60) = 0x3F800000;
    func_0037E600(r0, 1);
    s32 r2 = func_0037F060(r0, 7, 1, 0, 0.2f);
    return r2;
}
