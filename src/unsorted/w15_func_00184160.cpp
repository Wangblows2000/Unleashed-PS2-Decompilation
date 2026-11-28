// func_00184160 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_001841A0(void*);
extern "C" void func_001F8840(void*, void*, s32);
extern "C" s32 func_0016DF00(void*, void*);
extern "C" s32 func_00184160(u8* p0) {
    u32 l20[4];
    s32 r0 = func_001841A0(p0);
    func_001F8840((u8*)&l20, p0 + 0x330, r0);
    s32 r2 = func_0016DF00(p0, (u8*)&l20);
    return r2;
}
