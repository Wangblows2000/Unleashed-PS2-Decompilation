// func_004F76F0 (SLUS_218.46, 156 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00815340[];
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_004F9340(s32, s32, s32);
extern "C" void func_00681230(void*, void*, s32);
extern "C" void func_00681F90(void*, s32, s32);
extern "C" void func_004F76F0(u8* p0, s32 p1, s32 p2, s32 p3, s32 p4) {
    func_0067ECC8(p0 + 0x14, 0, 0x6EC);
    func_004F9340(*(u32*)p0, p1, 0);
    func_00681230(p0 + 0x14, D_00815340, p2);
    func_00681F90(p0 + 0x4D0, p2, 0x1F);
    *(u32*)(p0 + 0x4F0) = p4;
    *(u32*)(p0 + 0x4F4) = p3;
}
