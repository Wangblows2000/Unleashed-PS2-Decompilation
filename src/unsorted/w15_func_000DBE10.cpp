// func_000DBE10 (SLUS_218.46, 156 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0029E220(void*, void*, s32);
extern "C" void func_0029E480(void*, s32);
extern "C" s32 func_000D6550(s32, s32, s32, s32);
extern "C" s32 func_000DBF80(void*);
struct W15V000DBE10_0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
extern "C" s32 func_000DBE10(u8* p0, s32 p1) {
    ((W15V000DBE10_0*)p0)->v3();
    func_0029E220(p0 + 0x4, p0 + 0x8, p1);
    func_0029E480(p0 + 0xC, p1);
    s32 r3 = func_000D6550(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x34) << 6), 0, 0, 0);
    *(u32*)(p0 + 0x10) = r3;
    s32 r4 = func_000D6550(((s32)*(u32*)((*(u8**)(p0 + 0x4)) + 0x28) << 2), 0, 0, 0);
    *(u32*)(p0 + 0x14) = r4;
    s32 r5 = func_000DBF80(p0);
    return r5;
}
