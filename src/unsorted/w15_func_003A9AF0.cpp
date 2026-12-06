// func_003A9AF0 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F0780[];
extern "C" u8 D_007EFED8[];
extern "C" u8 D_00850390[];
extern "C" void func_002194A0(void*, s32, void*, void*, s32);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" s32 func_00217920(s32, void*);
extern "C" s32 func_003A9AF0(u8* p0) {
    u32 l28[2];
    func_002194A0((u8*)&l28, (*(u32*)(p0 + 0x50) + 2132), D_007F0780, D_007EFED8, 1);
    (*(u32*)l28) = (s32)(D_00850390);
    CSDLIB_RCPtrAbs_Construct2((u8*)&l28, 0);
    s32 r2 = func_00217920((*(u32*)(p0 + 0x50) + 2132), D_007F0780);
    return r2;
}
