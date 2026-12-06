// func_004A4150 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00801E90[];
extern "C" u8 D_00801EA0[];
extern "C" u8 D_00850390[];
extern "C" void func_002194A0(void*, void*, void*, void*, s32);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" void func_00217220(void*);
extern "C" void func_004A4150(u8* p0) {
    u32 l28[2];
    *(u32*)(p0 + 0x1C) = 0;
    func_002194A0((u8*)&l28, p0 + 0x9C, D_00801E90, D_00801EA0, 3);
    (*(u32*)l28) = (s32)(D_00850390);
    CSDLIB_RCPtrAbs_Construct2((u8*)&l28, 0);
    func_00217220(p0 + 0x9C);
    *(u32*)(p0 + 0x24) = 0;
    *(u8*)(p0 + 0x29) = 1;
}
