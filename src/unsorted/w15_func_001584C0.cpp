// func_001584C0 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void sq_getinteger(s32, s32, void*);
extern "C" void func_00116D90(s32, f32);
extern "C" s32 func_001584C0(s32 p0) {
    f32 l2C;
    sq_getinteger(p0, 2, (u8*)&l2C);
    func_00116D90(p0, l2C);
    return 1;
}
