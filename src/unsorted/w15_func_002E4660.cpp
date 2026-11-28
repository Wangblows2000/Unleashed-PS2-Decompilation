// func_002E4660 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F70;
extern "C" s32 func_002E4870(s32);
extern "C" void func_002E46D0(s32, s32, s32);
extern "C" void func_001F48E0(s32, s32);
extern "C" void func_00119B70(s32);
extern "C" s32 func_002E4660(s32 p0, s32 p1) {
    u32 t0 = D_00872F70;
    s32 r0 = func_002E4870(p1);
    func_002E46D0(t0, r0, p1);
    func_001F48E0(p0, -1);
    func_00119B70(D_00872F70);
    return p0;
}
