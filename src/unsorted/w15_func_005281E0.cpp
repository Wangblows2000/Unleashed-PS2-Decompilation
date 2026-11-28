// func_005281E0 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00873E48;
extern "C" u8 D_0089EB40[];
extern "C" u32 D_00873E80;
extern "C" s32 func_005381A0(void*, s32, s32);
extern "C" s32 func_00538270(s32, s32, s32, s32);
extern "C" s32 func_005281E0() {
    D_00873E48 = 0;
    s32 r0 = func_005381A0(D_0089EB40, 0x20, 1);
    D_00873E80 = r0;
    s32 r1 = func_00538270(r0, 0, 0x3F, 0);
    return r1;
}
