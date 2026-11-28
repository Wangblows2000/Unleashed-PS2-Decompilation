// func_000E2BC0 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A430[];
extern "C" u8 D_007540B0[];
extern "C" void func_000E2000(void*);
extern "C" void func_000E2350(void*, s32, void*, s32);
extern "C" u8* func_000E2BC0(u8* p0) {
    func_000E2000(p0);
    *(void**)(p0 + 0x114) = D_0084A430;
    *(u32*)(p0 + 0x118) = 0;
    *(u32*)(p0 + 0x11C) = 0;
    *(u8*)(p0 + 0x120) = 0;
    func_000E2350(p0, 0, D_007540B0, 0x13);
    return p0;
}
