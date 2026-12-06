// func_0030A320 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F70;
extern "C" void SquirrelObject_Construct(void*);
extern "C" void func_0030A3A0(void*, s32, s32, s32);
extern "C" void SquirrelObject_OperatorAssign(void*, void*);
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" u8* func_0030A320(u8* p0, s32 p1, s32 p2) {
    u32 l30[4];
    *(u32*)p0 = D_00872F70;
    *(u32*)(p0 + 0x4) = p1;
    SquirrelObject_Construct(p0 + 0x8);
    *(u32*)(p0 + 0x14) = p2;
    func_0030A3A0((u8*)&l30, *(u32*)p0, *(u32*)(p0 + 0x4), p2);
    SquirrelObject_OperatorAssign(p0 + 0x8, (u8*)&l30);
    SquirrelObject_Destruct((u8*)&l30, -1);
    return p0;
}
