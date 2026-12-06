// MovePathSystem_Construct (SLUS_218.46, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00854C50[];
extern "C" u8 D_00854C10[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" void func_00322180(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" u8* MovePathSystem_Construct(u8* p0) {
    *(void**)p0 = D_00854C50;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0;
    *(u32*)(p0 + 0x18) = 0;
    *(u32*)(p0 + 0x1C) = 0;
    *(void**)p0 = D_00854C10;
    func_00322180(p0 + 0x20);
    *(void**)(p0 + 0x7C) = D_0084A2C0;
    func_001F9760(p0 + 0x70, D_007C2DD0);
    func_001FA490(p0 + 0x80, D_007C2DE0);
    return p0;
}
/* MovePathSystem_Construct was func_0035C620 (address 0x0035C620); evidence: analysis/naming/names.csv */
