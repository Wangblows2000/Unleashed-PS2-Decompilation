// func_00224DB0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0077F760[];
extern "C" void func_0067D008(s32, s32);
extern "C" s32 func_0067B560();
extern "C" s32 func_00224DB0(s32 p0) {
    func_0067D008(*(u32*)((*(u8**)D_0077F760) + 0xC), p0);
    s32 r1 = func_0067B560();
    return r1;
}
