// FadeAdaptor_Construct (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A200[];
extern "C" u8* FadeAdaptor_Construct(u8* p0) {
    *(void**)(p0 + 0x10) = D_0084A200;
    *(f32*)(p0 + 0x4) = 0.025f;
    *(u32*)p0 = 0;
    *(u8*)(p0 + 0x8) = 0;
    *(u8*)(p0 + 0x9) = 0;
    *(u8*)(p0 + 0xA) = 0;
    *(u8*)(p0 + 0xB) = 0xFF;
    *(u32*)(p0 + 0xC) = 0;
    return p0;
}
/* FadeAdaptor_Construct was func_000D3160 (address 0x000D3160); evidence: analysis/naming/names.csv */
