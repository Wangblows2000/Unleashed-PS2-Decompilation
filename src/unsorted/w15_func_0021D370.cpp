// func_0021D370 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void func_00218A10(void*);
extern "C" void func_00219C40(s32, void*);
extern "C" void func_00286430(void*, s32);
extern "C" s32 func_0021D370(s32 p0) {
    u32 l28[2];
    func_00218A10((u8*)&l28);
    func_00219C40(p0, (u8*)&l28);
    (*(u32*)l28) = (s32)(D_00850390);
    func_00286430((u8*)&l28, 0);
    return 0;
}
