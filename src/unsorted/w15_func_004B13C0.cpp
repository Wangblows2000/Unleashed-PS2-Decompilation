// func_004B13C0 (SLUS_218.46, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850380[];
extern "C" u8 D_00850390[];
extern "C" void func_00218A10(void*, void*);
extern "C" s32 func_002864C0(void*);
extern "C" void func_00287870(void*, s32, s32);
extern "C" void func_002825F0(s32, s32);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" s32 func_004B13C0(s32 p0, u8* p1, s32 p2, s32 p3) {
    u32 l38[2];
    u32 l30[2];
    func_00218A10((u8*)&l38, p1 + 0x2E4);
    s32 r1 = func_002864C0((u8*)&l38);
    func_00287870((u8*)&l30, r1, p3);
    s32 r3 = func_002864C0((u8*)&l30);
    func_002825F0(p0, r3);
    (*(u32*)l30) = (s32)(D_00850380);
    CSDLIB_RCPtrAbs_Construct2((u8*)&l30, 0);
    (*(u32*)l38) = (s32)(D_00850390);
    CSDLIB_RCPtrAbs_Construct2((u8*)&l38, 0);
    return 0;
}
