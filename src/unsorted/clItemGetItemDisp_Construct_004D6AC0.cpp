// clItemGetItemDisp_Construct (SLUS_218.46, 160 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0085CA10[];
extern "C" void TObject_Construct(void*);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void func_000E5580(void*, s32);
extern "C" u8* clItemGetItemDisp_Construct(u8* p0) {
    TObject_Construct(p0);
    *(void**)(p0 + 0x1C) = D_0085CA10;
    DisplayerBase_Construct2(p0 + 0x20);
    *(u8*)(p0 + 0x60) = 0;
    *(u32*)(p0 + 0x64) = 0;
    *(u32*)(p0 + 0x68) = 0;
    *(u32*)(p0 + 0x6C) = 0;
    *(u32*)(p0 + 0x70) = 0;
    *(u32*)(p0 + 0x74) = 0;
    *(u32*)(p0 + 0x78) = 0;
    *(u32*)(p0 + 0x7C) = 0;
    *(u8*)(p0 + 0x190) = 0;
    *(u32*)(p0 + 0x194) = 0;
    *(u32*)(p0 + 0x198) = 0;
    *(u32*)(p0 + 0x19C) = 0;
    *(u32*)(p0 + 0x1A0) = 0;
    *(u32*)(p0 + 0x1A4) = 0;
    *(u32*)(p0 + 0x1A8) = 0;
    *(u32*)(p0 + 0x1AC) = 0;
    func_000E5580(p0, 2);
    *(u8*)(p0 + 0x4C) = 0;
    *(u8*)(p0 + 0x4D) = 0;
    *(u32*)(p0 + 0x50) = 0;
    *(u32*)(p0 + 0x54) = 0;
    *(u32*)(p0 + 0x58) = -1;
    return p0;
}
/* clItemGetItemDisp_Construct was func_004D6AC0 (address 0x004D6AC0); evidence: analysis/naming/names.csv */
