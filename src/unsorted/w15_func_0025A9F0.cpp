// CAnalysisPadBase_Construct (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00851680[];
extern "C" u8* CAnalysisPadBase_Construct(u8* p0) {
    *(void**)(p0 + 0x110) = D_00851680;
    *(u32*)p0 = -1;
    *(u32*)(p0 + 0x4) = 0;
    *(u8*)(p0 + 0x8) = 0x20;
    *(u8*)(p0 + 0x9) = 4;
    *(u32*)(p0 + 0x104) = -1;
    *(u8*)(p0 + 0x108) = 0;
    *(u8*)(p0 + 0x109) = 0;
    *(u8*)(p0 + 0x10A) = 0;
    *(u8*)(p0 + 0x10C) = 0;
    return p0;
}
/* CAnalysisPadBase_Construct was func_0025A9F0 (address 0x0025A9F0); evidence: analysis/naming/names.csv */
