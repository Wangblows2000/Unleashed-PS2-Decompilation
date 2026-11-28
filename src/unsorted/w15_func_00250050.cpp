// func_00250050 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F48;
extern "C" s32 func_001EDFE0(s32);
extern "C" s32 func_00250050(u8* p0, u8* p1) {
    *(u32*)(p1 + 0x10) = *(u32*)(p0 + 0x3C8);
    s32 r0 = func_001EDFE0(D_00872F48);
    *(u32*)(p1 + 0x14) = r0;
    return 1;
}
