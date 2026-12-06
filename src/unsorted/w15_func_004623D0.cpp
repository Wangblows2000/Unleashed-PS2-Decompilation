// func_004623D0 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00765C60[];
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void func_00216C70(void*);
extern "C" void func_00222DC0(void*);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_000D2990(void*, s32, s32, void*, s32);
extern "C" u8* func_004623D0(u8* p0, s32 p1) {
    *(u32*)p0 = p1;
    DisplayerBase_Construct2(p0 + 0xC);
    func_00216C70(p0 + 0x38);
    func_00222DC0(p0 + 0x50);
    *(u8*)(p0 + 0x60) = 0;
    func_0067ECC8(p0 + 0x4, 0, 8);
    func_000D2990(p0 + 0xC, *(u32*)p0, 0xB, D_00765C60, 0x64);
    return p0;
}
