// func_00282F30 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0028F5D0(void*, void*);
extern "C" s32 func_00282F70(s32, f32);
extern "C" s32 func_00282F30(s32 p0, f32 f0) {
    f32 l2C;
    u32 l28;
    l28 = 0;
    l2C = f0;
    func_0028F5D0((u8*)&l2C, (u8*)&l28);
    s32 r1 = func_00282F70(p0, l2C);
    return r1;
}
