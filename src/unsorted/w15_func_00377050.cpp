// func_00377050 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003206F0(void*);
extern "C" void func_00320790(void*, s32);
extern "C" s32 MObjectSq_DeletingDestruct(void*, s32);
extern "C" s32 func_00377050(s32 p0, s32 p1) {
    u32 l20[4];
    func_003206F0((u8*)&l20);
    func_00320790((u8*)&l20, p1);
    s32 r2 = MObjectSq_DeletingDestruct((u8*)&l20, -1);
    return r2;
}
