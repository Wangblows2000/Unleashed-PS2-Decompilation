// func_00307F60 (SLUS_218.46, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007D2838[];
extern "C" void func_001F5800(s32);
extern "C" void SqVM_Initialize(s32);
extern "C" void SquirrelObject_CompileScript(void*, s32, void*);
extern "C" void func_001F5A30(void*, void*, s32);
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" s32 func_001F5C00();
extern "C" void SquirrelObject_CopyConstruct(s32, s32);
extern "C" s32 func_00307F60(s32 p0, s32 p1, s32 p2) {
    u32 l40[4];
    u32 l30[4];
    func_001F5800(p0);
    SqVM_Initialize(0);
    SquirrelObject_CompileScript((u8*)&l40, p2, D_007D2838);
    func_001F5A30((u8*)&l30, (u8*)&l40, 0);
    SquirrelObject_Destruct((u8*)&l30, -1);
    s32 r5 = func_001F5C00();
    SquirrelObject_CopyConstruct(p0, r5);
    SquirrelObject_Destruct((u8*)&l40, -1);
    return 0;
}
