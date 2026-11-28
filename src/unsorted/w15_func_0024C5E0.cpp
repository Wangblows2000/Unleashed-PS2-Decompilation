// func_0024C5E0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00260890(void*);
extern "C" void func_001FA500(void*, void*, s32);
extern "C" s32 func_001FA490(s32, void*);
extern "C" s32 func_0024C5E0(u8* p0, s32 p1) {
    u32 l30[16];
    func_00260890(p0 + 0x860);
    func_001FA500((u8*)&l30, p0 + 0x80, p1);
    s32 r2 = func_001FA490(p1, (u8*)&l30);
    return r2;
}
