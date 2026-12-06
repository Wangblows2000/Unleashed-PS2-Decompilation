// MoveLineSystem_Construct (SLUS_218.46, 172 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00854C50[];
extern "C" u8 D_00854C30[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F9760(void*, void*);
extern "C" u8* MoveLineSystem_Construct(u8* p0) {
    *(void**)p0 = D_00854C50;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0;
    *(u32*)(p0 + 0x18) = 0;
    *(u32*)(p0 + 0x1C) = 0;
    *(void**)p0 = D_00854C30;
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F9760(p0 + 0x20, D_007C2DD0);
    *(void**)(p0 + 0x3C) = D_0084A2C0;
    func_001F9760(p0 + 0x30, D_007C2DD0);
    *(void**)(p0 + 0x4C) = D_0084A2C0;
    func_001F9760(p0 + 0x40, D_007C2DD0);
    return p0;
}
/* MoveLineSystem_Construct was func_0035C180 (address 0x0035C180); evidence: analysis/naming/names.csv */
