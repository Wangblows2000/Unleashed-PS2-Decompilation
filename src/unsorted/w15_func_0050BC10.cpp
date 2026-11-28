// func_0050BC10 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F48;
extern "C" s32 func_001ED970(s32);
extern "C" void func_005152B0(s32, s32);
extern "C" s32 func_00513B40(s32, s32);
extern "C" s32 func_0050BC10(s32 p0) {
    s32 r0 = func_001ED970(D_00872F48);
    func_005152B0(r0, 6);
    s32 r2 = func_00513B40(p0, 0xC);
    return r2;
}
