// func_00211700 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F1240(void*);
extern "C" void func_0054CCD0(void*, void*);
extern "C" s32 func_00211770(void*);
extern "C" s32 func_00211700(u8* p0, u8* p1) {
    u32 l30[4];
    func_001F1240((u8*)&l30);
    func_0054CCD0(p0 + 0x160, (u8*)&l30);
    *(f32*)(p0 + 0x190) = *(f32*)p1;
    *(f32*)(p0 + 0x194) = *(f32*)(p1 + 0x4);
    *(f32*)(p0 + 0x198) = *(f32*)(p1 + 0x8);
    *(f32*)(p0 + 0x19C) = *(f32*)(p1 + 0xC);
    s32 r2 = func_00211770(p0);
    return r2;
}
