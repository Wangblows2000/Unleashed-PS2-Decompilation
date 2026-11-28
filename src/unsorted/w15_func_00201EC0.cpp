// func_00201EC0 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00202010(void*, s32, s32, s32);
extern "C" void func_001FE240(s32, s32);
extern "C" void func_001FE250(s32, s32);
extern "C" u8* func_00201EC0(u8* p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    func_00202010(p0, p1, p2, p5);
    func_001FE240(*(u32*)p0, p3);
    func_001FE250(*(u32*)p0, p4);
    return p0;
}
