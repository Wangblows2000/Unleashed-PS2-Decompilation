// func_0051E810 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00873E88;
extern "C" u8 D_00873E84;
extern "C" u8 D_00873E85;
extern "C" u8 D_00873E86;
extern "C" u8 D_00873E87;
extern "C" void func_00536D80(void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 func_00536DC0(void*);
extern "C" s32 func_0051E810() {
    u32 l10[12];
    func_00536D80((u8*)&l10, 1, ((D_00873E88 != 0) ^ 0x1), 2, D_00873E84, D_00873E85, D_00873E86, D_00873E87);
    s32 r1 = func_00536DC0((u8*)&l10);
    return r1;
}
