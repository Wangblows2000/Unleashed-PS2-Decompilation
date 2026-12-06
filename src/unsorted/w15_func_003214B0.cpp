// func_003214B0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007D4358[];
extern "C" void SqPlus_CreateNativeClassInstance(s32, void*, s32, s32);
extern "C" s32 func_003214B0(s32 p0, s32 p1) {
    s32 r0 = ((s32 (*)())p0)();
    SqPlus_CreateNativeClassInstance(p1, D_007D4358, r0, 0);
    return 1;
}
