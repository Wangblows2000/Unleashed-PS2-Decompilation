// func_000D0230 (SLUS_218.46, 156 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00753E80[];
extern "C" u8 D_00753EA0[];
extern "C" u8* func_004FA780(void*);
extern "C" void func_0067EB10(void*, void*, s32);
extern "C" void func_000D0320(void*, s32, s32);
struct W15V000D0230_3 { virtual void v0(); virtual void v1(); };
extern "C" u8* func_000D0230(u8* p0) {
    u8* r0 = func_004FA780(p0);
    func_0067EB10(p0, D_00753E80, 0x1A);
    func_0067EB10(p0 + 0x1C, D_00753EA0, 0x18);
    ((W15V000D0230_3*)r0)->v1();
    func_000D0320(p0, 9, 0);
    func_000D0320(p0, 0xE, 0);
    func_000D0320(p0, 0xA, 0);
    return p0;
}
