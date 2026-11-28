// func_0025A810 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001FA490(void*, s32);
extern "C" s32 func_002577C0(void*, s32, s32, s32, s32);
extern "C" s32 func_0025A810(u8* p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5) {
    *(u32*)p0 = p2;
    *(u32*)(p0 + 0x4) = p3;
    func_001FA490(p0 + 0x10, p4);
    s32 r1 = func_002577C0(p0 + 0x50, p1, p3, p4, p5);
    return r1;
}
