// func_003E3C00 (SLUS_218.46, 252 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F48F0[];
extern "C" u8 D_007F48C0[];
extern "C" u8 D_007F4CC0[];
extern "C" u8 D_007F4CD0[];
extern "C" u8 D_007F4AA8[];
extern "C" u8 D_007F4AB8[];
extern "C" u8 D_007F4AC0[];
extern "C" u8 D_007F4AC8[];
extern "C" u8 D_007F4AD0[];
extern "C" u8 D_007F4AE0[];
extern "C" void func_00681230(void*, void*, void*, void*);
extern "C" s32 func_00218A70(void*, void*, void*, s32);
extern "C" s32 func_003E3C00(u8* p0, u8* p1) {
    u32 l20[8];
    func_00681230((u8*)&l20, D_007F48F0, D_007F48C0, p1 + 0x1);
    func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4CC0, 0);
    func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4CD0, 0);
    func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4AA8, 0);
    func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4AB8, 1);
    func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4AC0, 1);
    func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4AC8, 0);
    func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4AD0, 2);
    s32 r8 = func_00218A70(p0 + 0x4FC, (u8*)&l20, D_007F4AE0, 2);
    return r8;
}
