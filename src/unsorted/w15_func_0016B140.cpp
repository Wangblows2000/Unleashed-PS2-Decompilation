// func_0016B140 (SLUS_218.46, 156 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_000D9520(void*);
extern "C" s32 func_000D94E0();
extern "C" void func_0051E430(s32, s32, s32);
extern "C" void Matrix4_Multiply(void*, s32, s32);
extern "C" s32 func_0051D960(s32, s32, s32, s32, void*, s32, s32);
extern "C" s32 func_0016B140(u8* p0, s32 p1, u8* p2) {
    s32 r0 = func_000D9520(p0);
    s32 r1 = func_000D94E0();
    func_0051E430(*(u32*)(p2 + 0x14), *(u32*)((*(u8**)(p2 + 0x4)) + 0x28), 0);
    Matrix4_Multiply(p0 + 0x130, r0, p1);
    s32 r4 = func_0051D960(*(u32*)(p2 + 0x10), *(u32*)(p2 + 0x14), *(u32*)(p2 + 0x4), *(u32*)(p2 + 0xF0), p0 + 0x130, r1, 0);
    return r4;
}
