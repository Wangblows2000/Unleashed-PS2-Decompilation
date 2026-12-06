// func_00309FD0 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void SquirrelObject_CompileScript(void*);
extern "C" void func_001F5A30(s32, void*, s32);
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" s32 func_00309FD0(s32 p0, s32 p1, s32 p2, s32 p3) {
    u32 l30[4];
    SquirrelObject_CompileScript((u8*)&l30);
    func_001F5A30(p0, (u8*)&l30, p3);
    SquirrelObject_Destruct((u8*)&l30, -1);
    return 0;
}
