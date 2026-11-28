// func_0016C050 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001EF2E0(void*, s32);
extern "C" void func_001FA500(void*, s32, void*);
extern "C" s32 func_0023AD70(s32, s32, s32, s32, void*);
extern "C" s32 func_0016C050(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4) {
    u32 lA0[16];
    u32 l60[16];
    func_001EF2E0((u8*)&l60, p0);
    func_001FA500((u8*)&lA0, p4, (u8*)&l60);
    s32 r2 = func_0023AD70(p0, p1, p2, p3, (u8*)&lA0);
    return r2;
}
