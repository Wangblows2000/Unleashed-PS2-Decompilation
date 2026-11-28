// func_00420350 (SLUS_218.46, 236 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_00420790(void*);
extern "C" void func_00420850(void*);
extern "C" s32 func_00364F90();
extern "C" void func_0036C1F0(s32);
extern "C" s32 func_0036F790(s32, s32);
extern "C" s32 func_00420350(u8* p0) {
    func_0067ECC8(p0, 0, 0x2D04);
    *(u32*)(p0 + 0x2D04) = 3;
    *(u32*)(p0 + 0x2D08) = 0;
    func_0067ECC8(p0 + 0x2D0C, 0, 0x44);
    func_0067ECC8(p0 + 0x2D50, 0, 0x180);
    func_0067ECC8(p0 + 0x2ED0, 0, 0x90);
    func_0067ECC8(p0 + 0x2F60, 0, 0xC0);
    func_0067ECC8(p0 + 0x3020, 0, 0x90);
    func_0067ECC8(p0 + 0x30B0, 0, 4);
    func_0067ECC8(p0 + 0x30B4, 0, 4);
    func_0067ECC8(p0 + 0x30B8, 0, 0x14);
    func_00420790(p0 + 0x30CC);
    func_00420850(p0 + 0x369C);
    s32 r11 = func_00364F90();
    func_0036C1F0(r11);
    s32 r13 = func_00364F90();
    s32 r14 = func_0036F790(r13, 1);
    return r14;
}
