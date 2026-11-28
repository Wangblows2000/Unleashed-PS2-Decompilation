// func_003B1580 (SLUS_218.46, 196 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F0F88[];
extern "C" u8 D_007F0160[];
extern "C" u8 D_007F0F10[];
extern "C" u8 D_007F0F30[];
extern "C" u8 D_007F0F50[];
extern "C" u8 D_007F0F70[];
extern "C" void func_00681230(void*, void*, void*);
extern "C" s32 func_00218D20(s32, void*, void*, void*);
extern "C" s32 func_003B1580(u8* p0, u8* p1) {
    u32 l30[8];
    func_00681230((u8*)&l30, D_007F0F88, p1);
    func_00218D20(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F10, (u8*)&l30);
    func_00218D20(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F30, (u8*)&l30);
    func_00681230((u8*)&l30, D_007F0F88, p1 + 0x1);
    func_00218D20(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F50, (u8*)&l30);
    s32 r5 = func_00218D20(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F70, (u8*)&l30);
    return r5;
}
