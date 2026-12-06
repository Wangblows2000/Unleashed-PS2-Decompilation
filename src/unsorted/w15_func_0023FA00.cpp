// func_0023FA00 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_001F5C00(s32);
extern "C" void SquirrelObject_CopyConstruct(void*, s32);
extern "C" void SqPlus_RegisterVariable_func_0023FD80(void*, s32, s32);
extern "C" s32 SquirrelObject_Destruct(void*, s32);
extern "C" s32 func_0023FA00(s32 p0, s32 p1) {
    u32 l30[4];
    s32 r0 = func_001F5C00(p0);
    SquirrelObject_CopyConstruct((u8*)&l30, r0);
    SqPlus_RegisterVariable_func_0023FD80((u8*)&l30, p0, p1);
    s32 r3 = SquirrelObject_Destruct((u8*)&l30, -1);
    return r3;
}
