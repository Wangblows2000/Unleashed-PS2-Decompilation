// func_00282FC0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0028F5D0(void*, void*);
extern "C" s32 func_00283000(s32, f32);
extern "C" s32 func_00282FC0(s32 p0, f32 f0) {
    u32 l2C;
    f32 l28;
    l2C = 0;
    l28 = f0;
    func_0028F5D0((u8*)&l2C, (u8*)&l28);
    s32 r1 = func_00283000(p0, l28);
    return r1;
}
