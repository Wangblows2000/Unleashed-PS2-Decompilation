// func_0047A770 (SLUS_218.46, 148 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007FE038[];
extern "C" u8 D_007FE050[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_00219E90(void*, void*, void*, void*);
extern "C" f32 func_00317420(void*);
extern "C" f32 func_00317410(void*);
extern "C" f32 func_00317400(void*);
extern "C" void CVectorSq_Destruct(void*, s32);
extern "C" s32 func_0047A770(u8* p0, u8* p1) {
    u32 l38[2];
    func_00219E90((u8*)&l38, p1 + 0x1F4, D_007FE038, D_007FE050);
    f32 r1 = func_00317420((u8*)&l38);
    f32 r2 = func_00317410((u8*)&l38);
    f32 r3 = func_00317400((u8*)&l38);
    *(void**)(p0 + 0xC) = D_0084A2C0;
    *(f32*)p0 = r3;
    *(f32*)(p0 + 0x4) = r2;
    *(f32*)(p0 + 0x8) = r1;
    CVectorSq_Destruct((u8*)&l38, -1);
    return 0;
}
