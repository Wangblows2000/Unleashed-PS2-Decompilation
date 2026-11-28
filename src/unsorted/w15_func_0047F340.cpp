// func_0047F340 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007FE3E0[];
extern "C" s32 func_003D7DA0(void*, void*);
extern "C" f32 func_001F81C0(s32);
extern "C" s32 func_003D83D0(void*, f32);
extern "C" s32 func_0047F340(u8* p0) {
    s32 r0 = func_003D7DA0(p0 + 0x1A4, D_007FE3E0);
    *(u32*)(p0 + 0x208) = r0;
    f32 r1 = func_001F81C0(*(u32*)(p0 + 0x1A0));
    *(f32*)(p0 + 0x20C) = r1;
    s32 r2 = func_003D83D0(p0 + 0x1DC, *(f32*)(p0 + 0x20C));
    return r2;
}
