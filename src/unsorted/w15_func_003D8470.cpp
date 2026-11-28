// func_003D8470 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_003D8540(void*);
extern "C" f32 func_003D8470(u8* p0) {
    u8* r0 = func_003D8540(p0);
    f32 t1 = *(f32*)(r0 + 0x4);
    u8* r1 = func_003D8540(p0);
    f32 t3 = *(f32*)(p0 + 0x1C);
    f32 t4 = *(f32*)(r1 + 0x8);
    return ((t3 - t1) / (t4 - t1));
}
