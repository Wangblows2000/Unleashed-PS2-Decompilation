// func_003EE060 (SLUS_218.46, 24 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_003EE060(u8* p0) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0x3F800000;
    *(u32*)(p0 + 0x8) = 0;
    return p0;
}
