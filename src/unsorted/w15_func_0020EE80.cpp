// func_0020EE80 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0020EF00(void*);
extern "C" void func_0029E6D0(void*, s32);
extern "C" s32 func_0052FB50(s32, s32);
extern "C" s32 func_000D6550(s32, s32, s32, s32);
extern "C" s32 func_0052FD70(s32, s32, s32);
extern "C" s32 func_0020EE80(u8* p0, s32 p1, s32 p2) {
    func_0020EF00(p0);
    func_0029E6D0(p0 + 0x4, p2);
    s32 r2 = func_0052FB50(p1, *(u32*)(p0 + 0x4));
    s32 r3 = func_000D6550(r2, 0, 0, 0);
    *(u32*)p0 = r3;
    s32 r4 = func_0052FD70(r3, p1, *(u32*)(p0 + 0x4));
    return r4;
}
