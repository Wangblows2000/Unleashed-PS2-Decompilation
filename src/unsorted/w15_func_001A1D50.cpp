// func_001A1D50 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00109BB0(void*, void*, void*, s32);
extern "C" s32 func_001A1D50(u8* p0, s32 p1) {
    u32 l1C;
    u32 l18;
    l18 = (s32)(p0 + 0x4);
    s32 r0 = func_00109BB0((u8*)&l1C, p0, (u8*)&l18, p1);
    return r0;
}
