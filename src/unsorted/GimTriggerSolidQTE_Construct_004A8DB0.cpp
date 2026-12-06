// GimTriggerSolidQTE_Construct (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0085BA50[];
extern "C" u8 D_0085BA80[];
extern "C" void GimTriggerSolid_Construct(void*);
extern "C" void func_0041B450(void*, s32, s32, s32, s32);
extern "C" u8* GimTriggerSolidQTE_Construct(u8* p0, u8* p1) {
    GimTriggerSolid_Construct(p0);
    *(void**)(p0 + 0x1C) = D_0085BA50;
    *(void**)(p0 + 0x48) = D_0085BA80;
    func_0041B450(p0, 0x40, 0xFF, 0xFF, 0xFF);
    *(u32*)(p0 + 0x1AC) = *(u32*)(p1 + 0x3C);
    return p0;
}
/* GimTriggerSolidQTE_Construct was func_004A8DB0 (address 0x004A8DB0); evidence: analysis/naming/names.csv */
