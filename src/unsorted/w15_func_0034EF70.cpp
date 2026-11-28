// func_0034EF70 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0034F1E0(void*);
extern "C" void func_0034EFC0(s32, void*);
extern "C" void func_0034F410(void*, s32);
extern "C" s32 func_0034EF70(s32 p0) {
    u32 l20[4];
    func_0034F1E0((u8*)&l20);
    func_0034EFC0(p0, (u8*)&l20);
    func_0034F410((u8*)&l20, -1);
    return 0;
}
