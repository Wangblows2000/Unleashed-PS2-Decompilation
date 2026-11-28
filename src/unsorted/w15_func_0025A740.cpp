// func_0025A740 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" void func_001FA490(void*, void*);
extern "C" void func_00257340(void*);
extern "C" u8* func_0025A740(u8* p0) {
    *(u32*)p0 = -1;
    *(u32*)(p0 + 0x4) = 0;
    func_001FA490(p0 + 0x10, D_007C2DE0);
    func_00257340(p0 + 0x50);
    return p0;
}
