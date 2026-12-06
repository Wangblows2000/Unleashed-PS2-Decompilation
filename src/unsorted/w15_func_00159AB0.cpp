// func_00159AB0 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void sq_getinteger(s32, s32, void*);
extern "C" s32 func_0067B578(s32);
extern "C" void func_00116CB0(s32, s32);
extern "C" s32 func_00159AB0(s32 p0) {
    u32 l2C;
    sq_getinteger(p0, 2, (u8*)&l2C);
    s32 r1 = func_0067B578(l2C);
    func_00116CB0(p0, r1);
    return 1;
}
