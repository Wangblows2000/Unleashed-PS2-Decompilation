// func_002AF2C0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0027A070(void*);
extern "C" s32 func_0027CEC0(void*, f32);
extern "C" s32 func_002AF2C0(u8* p0, f32 f0) {
    func_0027A070(p0 + 0x30);
    s32 r1 = func_0027CEC0(p0 + 0x70, f0);
    return r1;
}
