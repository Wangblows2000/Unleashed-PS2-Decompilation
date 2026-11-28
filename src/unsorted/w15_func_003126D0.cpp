// func_003126D0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F8930(void*, s32, f32);
extern "C" s32 func_00312B80(s32, void*);
extern "C" s32 func_003126D0(s32 p0, u8* p1, f32 f0) {
    u32 l20[4];
    func_001F8930((u8*)&l20, *(u32*)p1, (1.0f / f0));
    s32 r1 = func_00312B80(p0, (u8*)&l20);
    return r1;
}
