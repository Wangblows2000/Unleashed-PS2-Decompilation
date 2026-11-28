// func_003BCF90 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DC0[];
extern "C" u8 D_007C2DC4[];
extern "C" u8 D_007C2DC8[];
extern "C" u8 D_007C2DCC[];
extern "C" s32 func_00170A40(void*);
extern "C" void func_001856D0(s32, s32);
extern "C" void func_00191B50(s32);
extern "C" void func_003BCF90(u8* p0) {
    s32 r0 = func_00170A40(p0);
    func_001856D0(r0, 5);
    func_00191B50(r0);
    *(u8*)(p0 + 0x5E) = 0;
    *(f32*)(p0 + 0x60) = *(f32*)D_007C2DC0;
    *(f32*)(p0 + 0x64) = *(f32*)D_007C2DC4;
    *(f32*)(p0 + 0x68) = *(f32*)D_007C2DC8;
    *(f32*)(p0 + 0x6C) = *(f32*)D_007C2DCC;
    *(u32*)(p0 + 0x70) = 0x3F800000;
}
