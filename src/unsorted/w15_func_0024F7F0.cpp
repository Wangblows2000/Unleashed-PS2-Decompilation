// func_0024F7F0 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001EF1E0(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_00253880(void*, void*);
extern "C" s32 func_0024F7F0(u8* p0, u8* p1) {
    u32 l30[16];
    func_001EF1E0(p0, p1 + 0x10);
    func_001FA490((u8*)&l30, p0 + 0x80);
    func_001F9D70((u8*)&l30, p1 + 0x10);
    func_001FA490(p0 + 0x80, (u8*)&l30);
    func_00253880(p0 + 0x2AB0, p1 + 0x10);
    return 1;
}
