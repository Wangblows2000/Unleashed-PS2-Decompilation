// func_0046F830 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(void*);
extern "C" void func_00185AB0(s32, f32);
extern "C" void func_0016E2C0(s32, s32);
extern "C" void func_001856D0(s32, s32);
extern "C" f32 func_0046F830(u8* p0) {
    s32 r0 = func_00164070(p0);
    func_00185AB0(r0, -1.0f);
    func_0016E2C0(r0, 0x4F);
    func_001856D0(r0, 0x15);
    *(u8*)(p0 + 0x68) = 0;
    *(f32*)(p0 + 0x6C) = 1.4f;
    return 1.4f;
}
