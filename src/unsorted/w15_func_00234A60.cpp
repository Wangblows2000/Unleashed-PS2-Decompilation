// func_00234A60 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_00238390(s32);
extern "C" f32 func_00234A60(u8* p0, u8* p1) {
    u32 t0 = *(u32*)(p0 + 0x120);
    f32 r0 = func_00238390(t0);
    f32 t2 = *(f32*)(p0 + 0x1C0);
    f32 t3 = *(f32*)(p0 + 0x1C4);
    *(f32*)(p1 + 0x10) = (t3 * (t2 * r0));
    return (t3 * (t2 * r0));
}
