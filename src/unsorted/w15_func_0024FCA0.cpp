// func_0024FCA0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F48;
extern "C" void func_001FA1B0(void*, void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_001EDF80(s32, void*);
extern "C" s32 func_0024FCA0(u8* p0, u8* p1) {
    u32 l20[16];
    *(u32*)(p0 + 0x2DD0) = *(u32*)(p1 + 0x10);
    func_001FA1B0((u8*)&l20, p1 + 0x30);
    func_001F9D70((u8*)&l20, p1 + 0x20);
    func_001EDF80(D_00872F48, (u8*)&l20);
    return 1;
}
