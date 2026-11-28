// func_005290F0 (SLUS_218.46, 20 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0089C794[];
extern "C" u8 D_0089C790[];
extern "C" void func_005290F0(f32 f0, f32 f1) {
    *(f32*)D_0089C794 = f0;
    *(f32*)D_0089C790 = f1;
}
