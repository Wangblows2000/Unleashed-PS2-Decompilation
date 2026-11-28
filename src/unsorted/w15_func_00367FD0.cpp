// func_00367FD0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0087F7B0[];
extern "C" s32 func_0010CF00(s32);
extern "C" void func_0010D8D0(void*, s32);
extern "C" s32 func_00367FD0(u8* p0) {
    s32 r0 = func_0010CF00(*(u16*)((p0 + 0x10000) + -0x5FCA));
    func_0010D8D0(D_0087F7B0, r0);
    return 0;
}
