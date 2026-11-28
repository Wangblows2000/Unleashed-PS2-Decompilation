// func_001ECC60 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" s32 func_001FA490(void*, void*);
extern "C" s32 func_001ECC60(u8* p0) {
    *(u8*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = 0;
    *(u32*)(p0 + 0x28) = 0;
    *(u32*)(p0 + 0x2C) = 0;
    *(u32*)(p0 + 0x30) = 0;
    *(u32*)(p0 + 0x34) = 0;
    *(u32*)(p0 + 0x38) = 0;
    s32 r0 = func_001FA490(p0 + 0x40, D_007C2DE0);
    return r0;
}
