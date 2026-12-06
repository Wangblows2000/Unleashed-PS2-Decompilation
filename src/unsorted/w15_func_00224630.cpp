// func_00224630 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00224790(void*);
extern "C" void func_00224690(void*, s32, s32, s32);
extern "C" void SquirrelObject_OperatorAssign(void*, void*);
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" u8* func_00224630(u8* p0) {
    u32 l20[4];
    func_00224790(p0);
    func_00224690((u8*)&l20, *(u32*)p0, *(u32*)(p0 + 0x4), *(u32*)(p0 + 0x14));
    SquirrelObject_OperatorAssign(p0 + 0x8, (u8*)&l20);
    SquirrelObject_Destruct((u8*)&l20, -1);
    return p0;
}
