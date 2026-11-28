// func_00316710 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003124F0(void*, void*);
extern "C" void func_00316770(s32, void*);
extern "C" void func_00312490(void*, s32);
extern "C" s32 func_00316710(s32 p0, s32 p1) {
    u32 l2C;
    u32 l28;
    ((void (*)(void*))p0)((u8*)&l2C);
    func_003124F0((u8*)&l28, (u8*)&l2C);
    func_00316770(p1, (u8*)&l28);
    func_00312490((u8*)&l28, -1);
    func_00312490((u8*)&l2C, -1);
    return 1;
}
