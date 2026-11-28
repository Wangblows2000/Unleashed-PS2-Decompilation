// func_00222DC0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00222D90[];
extern "C" void func_000E5690();
extern "C" void func_00224E70(s32);
extern "C" void func_00222E20(s32, void*);
extern "C" void func_00222E10(s32, void*);
extern "C" s32 func_00222DC0(s32 p0) {
    func_00224E70(p0);
    func_00222E20(p0, D_00222D90);
    func_00222E10(p0, (u8*)func_000E5690);
    return p0;
}
