// func_00224C90 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00224CE0(s32);
extern "C" void sq_getinstanceup(s32, s32, void*, s32);
extern "C" s32 func_00224C90(s32 p0, s32 p1) {
    u32 l3C;
    l3C = 0;
    s32 r0 = func_00224CE0(p0);
    sq_getinstanceup(p0, p1, (u8*)&l3C, r0);
    return l3C;
}
