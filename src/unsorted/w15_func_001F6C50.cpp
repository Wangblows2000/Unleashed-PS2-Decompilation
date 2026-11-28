// func_001F6C50 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001F75F0(void*);
extern "C" u8* func_001F6C50(u8* p0) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    func_001FA490(p0 + 0x10, D_007C2DE0);
    *(u32*)(p0 + 0x50) = 0;
    func_001F75F0(p0 + 0x58);
    return p0;
}
