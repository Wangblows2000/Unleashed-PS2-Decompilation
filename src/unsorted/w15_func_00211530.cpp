// func_00211530 (SLUS_218.46, 32 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00211530(u8* p0, s32 p1) {
    *(void**)p0 = p0 + 0x10;
    *(u32*)(p0 + 0x4) = p1;
    *(u32*)(p0 + 0x8) = 0x80000008;
    return p0;
}
