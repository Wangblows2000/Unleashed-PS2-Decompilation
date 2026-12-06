// KeyNavi_PlayClose (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F4F20[];
extern "C" u8 D_007F4BC0[];
extern "C" u8 D_00850390[];
extern "C" void func_002194A0(void*, void*, void*, void*, s32);
extern "C" s32 CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" s32 KeyNavi_PlayClose(u8* p0) {
    u32 l18[2];
    func_002194A0((u8*)&l18, p0 + 0x430, D_007F4F20, D_007F4BC0, 1);
    (*(u32*)l18) = (s32)(D_00850390);
    s32 r1 = CSDLIB_RCPtrAbs_Construct2((u8*)&l18, 0);
    return r1;
}
/* KeyNavi_PlayClose was func_003E7D60 (address 0x003E7D60); evidence: analysis/naming/names.csv */
