// func_001FA130 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00521110(s32, f32, f32, f32);
extern "C" void func_001FA1B0(void*, s32);
extern "C" void Matrix4_Multiply(s32, s32, void*);
extern "C" s32 func_005188A0(s32, s32, f32, f32, f32);
extern "C" s32 func_001FA130(s32 p0, u8* p1, s32 p2, u8* p3) {
    u32 l40[16];
    func_00521110(p0, *(f32*)p3, *(f32*)(p3 + 0x4), *(f32*)(p3 + 0x8));
    func_001FA1B0((u8*)&l40, p2);
    Matrix4_Multiply(p0, p0, (u8*)&l40);
    s32 r3 = func_005188A0(p0, p0, *(f32*)p1, *(f32*)(p1 + 0x4), *(f32*)(p1 + 0x8));
    return r3;
}
