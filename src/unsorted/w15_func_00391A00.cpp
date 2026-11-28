// func_00391A00 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DD0[];
extern "C" s32 func_00164070(s32);
extern "C" void func_001856D0(s32, s32);
extern "C" void func_001832D0(s32, void*);
extern "C" s32 func_00185AB0(s32, f32);
extern "C" s32 func_00391A00(s32 p0) {
    s32 r0 = func_00164070(p0);
    func_001856D0(r0, 0x56);
    func_001832D0(r0, D_007C2DD0);
    s32 r3 = func_00185AB0(r0, -1.0f);
    return r3;
}
