// CPlayerSpeed_CPostPlayer_Construct (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084BF50[];
extern "C" void TObject_Construct(void*);
extern "C" u8* CPlayerSpeed_CPostPlayer_Construct(u8* p0, s32 p1, s32 p2) {
    TObject_Construct(p0);
    *(void**)(p0 + 0x1C) = D_0084BF50;
    *(u32*)(p0 + 0x20) = p2;
    return p0;
}
/* CPlayerSpeed_CPostPlayer_Construct was func_0017B520 (address 0x0017B520); evidence: analysis/naming/names.csv */
