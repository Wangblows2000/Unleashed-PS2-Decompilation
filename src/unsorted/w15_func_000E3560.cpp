// func_000E3560 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0029E0D0();
extern "C" void func_0051F240();
struct W15V000E3560_0 { u8 pad[0x4]; virtual void v0(); virtual void v1(); virtual s32 v2(); };
extern "C" s32 func_000E3560(u8* p0) {
    s32 r0 = ((W15V000E3560_0*)p0)->v2();
    *(u8*)(p0 + 0x1) = r0;
    func_0029E0D0();
    func_0051F240();
    return *(u8*)(p0 + 0x1);
}
