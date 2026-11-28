// func_00523B80 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_005371A0(s32);
extern "C" s32 func_005371B0(void*);
extern "C" s32 func_00523B80() {
    u8* r0 = func_005371A0(1);
    *(u32*)r0 = 0x20000000;
    *(u32*)(r0 + 0x4) = 0;
    *(u32*)(r0 + 0x8) = 0;
    *(u32*)(r0 + 0xC) = 0;
    s32 r1 = func_005371B0(r0 + 0x10);
    return r1;
}
