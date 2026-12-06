// func_0047A450 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007FE038[];
extern "C" u8 D_007FDE70[];
extern "C" u8 D_00850390[];
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void*, void*, void*, void*, s32);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" s32 BasicString_AssignCStr(void*, void*);
extern "C" s32 func_0047A450(u8* p0) {
    u32 l28[2];
    func_00217920(p0 + 0x1F4, D_007FE038);
    func_002194A0((u8*)&l28, p0 + 0x1F4, D_007FE038, D_007FDE70, 3);
    (*(u32*)l28) = (s32)(D_00850390);
    CSDLIB_RCPtrAbs_Construct2((u8*)&l28, 0);
    s32 r3 = BasicString_AssignCStr(p0 + 0x20C, D_007FDE70);
    return r3;
}
