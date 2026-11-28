// func_00279180 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00521110(void*, f32, f32, f32);
extern "C" void func_001F8A30(void*, void*);
extern "C" void func_001FA500(void*, void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" s32 func_005188F0(void*, void*);
extern "C" s32 func_00279180(u8* p0) {
    u32 lA0[16];
    u32 l60[16];
    u32 l20[16];
    func_00521110((u8*)&lA0, *(f32*)(p0 + 0x510), *(f32*)(p0 + 0x514), *(f32*)(p0 + 0x518));
    func_001F8A30((u8*)&l20, p0 + 0x530);
    func_001FA500((u8*)&l60, (u8*)&l20, (u8*)&lA0);
    func_001FA490(p0 + 0x4D0, (u8*)&l60);
    s32 r4 = func_005188F0(p0 + 0x4D0, p0 + 0x520);
    return r4;
}
