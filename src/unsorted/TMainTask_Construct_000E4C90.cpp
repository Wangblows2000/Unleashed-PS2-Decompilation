// TMainTask_Construct (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A4F0[];
extern "C" u32 D_008709D0;
extern "C" void TObject_Construct(void*, s32);
extern "C" u8* TMainTask_Construct(u8* p0) {
    TObject_Construct(p0, 0);
    *(void**)(p0 + 0x1C) = D_0084A4F0;
    *(u32*)p0 = D_008709D0;
    *(u32*)(p0 + 0x24) = 0;
    *(u16*)(p0 + 0x1A) = 0;
    return p0;
}
/* TMainTask_Construct was func_000E4C90 (address 0x000E4C90); evidence: analysis/naming/names.csv */
