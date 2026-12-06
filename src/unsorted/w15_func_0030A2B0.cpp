// func_0030A2B0 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002E2150(s32);
extern "C" void SquirrelObject_CompileScript(void*, s32, s32);
extern "C" void func_001F5A30(s32, void*, s32);
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" s32 func_0030A2B0(s32 p0, s32 p1, s32 p2, s32 p3) {
    u32 l40[4];
    s32 r0 = func_002E2150(p1);
    SquirrelObject_CompileScript((u8*)&l40, r0, p2);
    func_001F5A30(p0, (u8*)&l40, p3);
    SquirrelObject_Destruct((u8*)&l40, -1);
    return 0;
}
