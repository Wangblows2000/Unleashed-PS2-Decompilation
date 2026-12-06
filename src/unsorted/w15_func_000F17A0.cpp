// Message_MsgResetForRestartStage_Construct (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A630[];
extern "C" u8 D_0084A640[];
extern "C" u8 D_0084A788[];
extern "C" u8* Message_MsgResetForRestartStage_Construct(u8* p0, s32 p1) {
    *(void**)(p0 + 0xC) = D_0084A630;
    *(u32*)p0 = 0;
    *(void**)(p0 + 0xC) = D_0084A640;
    *(void**)(p0 + 0xC) = D_0084A788;
    *(u8*)(p0 + 0x10) = p1;
    return p0;
}
/* Message_MsgResetForRestartStage_Construct was func_000F17A0 (address 0x000F17A0); evidence: analysis/naming/names.csv */
