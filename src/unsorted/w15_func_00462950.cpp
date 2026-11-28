// func_00462950 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00463210(s32, s32);
extern "C" void func_00462D20(s32);
extern "C" void func_00463230(s32);
extern "C" s32 func_00462F40(s32);
extern "C" s32 func_00462950(u8* p0) {
    func_00463210(*(u32*)(p0 + 0x50), 1);
    func_00462D20(*(u32*)(p0 + 0x50));
    func_00463230(*(u32*)(p0 + 0x50));
    s32 r3 = func_00462F40(*(u32*)(p0 + 0x50));
    return r3;
}
