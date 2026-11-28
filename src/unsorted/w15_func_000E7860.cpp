// func_000E7860 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000FD090(void*);
extern "C" u8* func_000E7860(u8* p0) {
    func_000FD090(p0);
    *(u32*)(p0 + 0x2C) = -1;
    *(u32*)(p0 + 0x30) = 9;
    return p0;
}
