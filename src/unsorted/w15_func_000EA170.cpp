// func_000EA170 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000EA1D0(void*);
extern "C" void func_000EA1B0(void*, s32);
extern "C" s32 func_000E8770(void*, s32);
extern "C" s32 func_000EA170(s32 p0) {
    u32 l2C;
    func_000EA1D0((u8*)&l2C);
    func_000EA1B0((u8*)&l2C, p0);
    s32 r2 = func_000E8770((u8*)&l2C, -1);
    return r2;
}
