// func_001BA4D0 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" s32 func_00164070(void*);
extern "C" void func_00189070(s32, void*);
extern "C" void func_0016EA50(s32, void*);
extern "C" s32 func_001856E0(s32, s32);
extern "C" s32 func_001BA4D0(u8* p0) {
    s32 r0 = func_00164070(p0);
    func_00189070(r0, p0 + 0x70);
    func_0016EA50(r0, D_007C2DE0);
    s32 r3 = func_001856E0(r0, 0x17);
    return r3;
}
