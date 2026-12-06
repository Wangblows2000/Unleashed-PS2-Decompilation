// CVector_Construct37 (SLUS_218.46, 168 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00852040[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void CVector_Construct38();
extern "C" void CVector_Destruct46();
extern "C" void func_001F9760(void*, void*);
extern "C" void __construct_array(void*, void*, void*, s32, s32);
extern "C" u8* CVector_Construct37(u8* p0, s32 p1) {
    *(void**)(p0 + 0xC4) = D_00852040;
    *(u8*)p0 = p1;
    *(u32*)(p0 + 0x4) = -1;
    *(u32*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    *(u8*)(p0 + 0x14) = 0;
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F9760(p0 + 0x20, D_007C2DD0);
    *(void**)(p0 + 0x3C) = D_0084A2C0;
    func_001F9760(p0 + 0x30, D_007C2DD0);
    __construct_array(p0 + 0x40, (u8*)CVector_Construct38, (u8*)CVector_Destruct46, 0x40, 2);
    *(u8*)(p0 + 0xC0) = 0;
    return p0;
}
/* CVector_Construct37 was func_0028F880 (address 0x0028F880); evidence: analysis/naming/names.csv */
