// func_003D7CD0 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D7D50(void*);
extern "C" s32 func_0052FB50(s32, void*);
extern "C" s32 func_000D6550(s32, s32, s32, s32);
extern "C" void func_0052FD70(s32, s32, void*);
extern "C" s32 func_00531620(s32, s32, void*, f32);
extern "C" s32 func_003D7CD0(u8* p0, u8* p1) {
    func_003D7D50(p0);
    s32 r1 = func_0052FB50(*(u32*)(p0 + 0x4), p1);
    s32 r2 = func_000D6550(r1, 0, 0, 0);
    *(u32*)(p0 + 0x1C) = r2;
    func_0052FD70(r2, *(u32*)(p0 + 0x4), p1);
    s32 r4 = func_00531620(*(u32*)(p0 + 0x1C), *(u32*)(p0 + 0x4), p1, *(f32*)(p1 + 0x4));
    return r4;
}
