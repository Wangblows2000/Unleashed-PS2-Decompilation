// func_00223900 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00119AD0(s32);
extern "C" u8* func_00223900(u8* p0, s32 p1) {
    s32 r0 = func_00119AD0(p1);
    *(u32*)p0 = r0;
    *(u32*)(p0 + 0x4) = p1;
    return p0;
}
