// func_00529F80 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008728C8;
extern "C" u8 D_008728C9;
extern "C" u8 D_008728CA;
extern "C" u8 D_008728CB;
extern "C" void func_00536D80(void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 func_00536DC0(void*);
extern "C" s32 func_00529F80() {
    u32 l10[12];
    func_00536D80((u8*)&l10, 0, 1, 4, D_008728C8, D_008728C9, D_008728CA, D_008728CB);
    s32 r1 = func_00536DC0((u8*)&l10);
    return r1;
}
