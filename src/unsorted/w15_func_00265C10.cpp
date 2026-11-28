// func_00265C10 (SLUS_218.46, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_005182C0(void*, s32);
extern "C" void func_00517810(void*, s32);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_00517E30(void*, void*);
extern "C" s32 func_00516E40(void*, void*);
extern "C" s32 func_00265C10(u8* p0, s32 p1, s32 p2, s32 p3) {
    u32 l60[4];
    u32 l50[4];
    func_005182C0((u8*)&l60, p3);
    func_00517810((u8*)&l50, p3);
    func_0067ECC8(p0, 0, p1);
    *(u32*)p0 = p1;
    *(u32*)(p0 + 0x4) = p2;
    func_00517E30(p0 + 0x8, (u8*)&l60);
    s32 r4 = func_00516E40(p0 + 0x14, (u8*)&l50);
    return r4;
}
