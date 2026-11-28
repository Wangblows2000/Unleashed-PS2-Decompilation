// func_0050BD20 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00873380;
extern "C" u32 D_00872F48;
extern "C" void func_0034E540(s32);
extern "C" s32 func_001ED970(s32);
extern "C" void func_005152B0(s32, s32);
extern "C" s32 func_00513B40(s32, s32);
extern "C" s32 func_0050BD20(s32 p0) {
    func_0034E540(D_00873380);
    s32 r1 = func_001ED970(D_00872F48);
    func_005152B0(r1, 3);
    s32 r3 = func_00513B40(p0, 0xC);
    return r3;
}
