// func_00536CA0 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008A4300[];
extern "C" u8 D_008A4304[];
extern "C" u8 D_008A4310[];
extern "C" u8 D_008A4314[];
extern "C" void func_00536CA0(f32 f0, f32 f1, f32 f2, f32 f3) {
    *(f32*)D_008A4300 = f0;
    *(f32*)D_008A4304 = f1;
    *(f32*)D_008A4310 = f2;
    *(f32*)D_008A4314 = f3;
}
