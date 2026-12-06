// func_0051E640 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00873C90;
extern "C" void Matrix4_Multiply(void*, s32, s32);
extern "C" s32 func_00536A60(s32, void*);
extern "C" s32 func_0051E640(s32 p0, s32 p1) {
    u32 l20[16];
    Matrix4_Multiply((u8*)&l20, D_00873C90, p0);
    s32 r1 = func_00536A60(p1, (u8*)&l20);
    return r1;
}
