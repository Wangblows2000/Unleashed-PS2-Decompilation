// CMessageTypeSet_Construct (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A630[];
extern "C" u8 D_0084A640[];
extern "C" u8* CMessageTypeSet_Construct(u8* p0) {
    *(void**)(p0 + 0xC) = D_0084A630;
    *(u32*)p0 = 0;
    *(void**)(p0 + 0xC) = D_0084A640;
    return p0;
}
/* CMessageTypeSet_Construct was func_001CF7C0 (address 0x001CF7C0); evidence: analysis/naming/names.csv */
