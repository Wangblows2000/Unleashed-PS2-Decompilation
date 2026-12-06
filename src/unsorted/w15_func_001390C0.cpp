// SQFunctionProto_Construct (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084B1E0[];
extern "C" u8 D_0084B100[];
extern "C" u8* SQFunctionProto_Construct(u8* p0) {
    *(void**)p0 = D_0084B1E0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    *(void**)p0 = D_0084B100;
    *(u32*)(p0 + 0xC) = 0x1000001;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0x1000001;
    *(u32*)(p0 + 0x18) = 0;
    *(u32*)(p0 + 0x1C) = 0;
    *(u8*)(p0 + 0x20) = 0;
    return p0;
}
/* SQFunctionProto_Construct was func_001390C0 (address 0x001390C0); evidence: analysis/naming/names.csv */
