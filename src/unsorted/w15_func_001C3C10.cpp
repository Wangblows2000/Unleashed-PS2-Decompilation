// func_001C3C10 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00870FC0;
extern "C" u8 D_0075C8E0[];
extern "C" void func_00160900(void*, s32, void*, s32);
extern "C" void func_0015E8F0(void*, s32);
extern "C" void func_0015F480(void*, s32);
extern "C" s32 func_0015F6E0(void*, s32);
extern "C" s32 func_001C3C10(s32 p0, u8* p1, s32 p2) {
    func_00160900(p1 + 0x150, p2, D_0075C8E0, D_00870FC0);
    func_0015E8F0(p1, 2);
    func_0015F480(p1, 0);
    func_0015F480(p1, 1);
    func_0015F6E0(p1, 0);
    s32 r5 = func_0015F6E0(p1, 1);
    return r5;
}
