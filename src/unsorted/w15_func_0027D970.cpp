// func_0027D970 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0027DB80(void*, s32, s32);
extern "C" void func_0027D970(u8* p0) {
    func_0027DB80(p0, *(u32*)(p0 + 0x8), 3);
    *(u8*)(p0 + 0xE) = 0;
}
