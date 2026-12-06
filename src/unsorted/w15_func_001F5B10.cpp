// func_001F5B10 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F70;
extern "C" void SquirrelObject_Construct(void*);
extern "C" void func_00117010(s32);
extern "C" void func_001F48E0(void*, s32);
extern "C" void func_00119B60(s32, s32);
extern "C" void SquirrelObject_CopyConstruct(s32, void*);
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" s32 func_001F5B10(s32 p0) {
    u32 l20[4];
    SquirrelObject_Construct((u8*)&l20);
    func_00117010(D_00872F70);
    func_001F48E0((u8*)&l20, -1);
    func_00119B60(D_00872F70, 1);
    SquirrelObject_CopyConstruct(p0, (u8*)&l20);
    SquirrelObject_Destruct((u8*)&l20, -1);
    return 0;
}
