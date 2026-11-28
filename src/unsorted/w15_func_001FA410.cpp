// func_001FA410 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00521130(void*, f32, f32, f32);
extern "C" s32 func_001FA490(s32, void*);
extern "C" s32 func_001FA410(s32 p0, u8* p1) {
    u32 l20[16];
    func_00521130((u8*)&l20, *(f32*)p1, *(f32*)(p1 + 0x4), *(f32*)(p1 + 0x8));
    s32 r1 = func_001FA490(p0, (u8*)&l20);
    return r1;
}
