// func_005316E0 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0089ED00[];
extern "C" u8 D_0089ED04[];
extern "C" u8 D_0089ED08[];
extern "C" u8 D_0089ED0C[];
extern "C" void func_005316E0(s32 p0, f32 f0, f32 f1, f32 f2) {
    *(u32*)D_0089ED00 = p0;
    *(f32*)D_0089ED04 = f0;
    *(f32*)D_0089ED08 = f1;
    *(f32*)D_0089ED0C = f2;
}
