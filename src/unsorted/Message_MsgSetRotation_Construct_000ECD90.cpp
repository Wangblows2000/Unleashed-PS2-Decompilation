// Message_MsgSetRotation_Construct (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A630[];
extern "C" u8 D_0084A640[];
extern "C" u8 D_0084A620[];
extern "C" u8* Message_MsgSetRotation_Construct(u8* p0, u8* p1) {
    *(void**)(p0 + 0xC) = D_0084A630;
    *(u32*)p0 = 0;
    *(void**)(p0 + 0xC) = D_0084A640;
    *(void**)(p0 + 0xC) = D_0084A620;
    *(f32*)(p0 + 0x10) = *(f32*)p1;
    *(f32*)(p0 + 0x14) = *(f32*)(p1 + 0x4);
    *(f32*)(p0 + 0x18) = *(f32*)(p1 + 0x8);
    *(f32*)(p0 + 0x1C) = *(f32*)(p1 + 0xC);
    return p0;
}
/* Message_MsgSetRotation_Construct was func_000ECD90 (address 0x000ECD90); evidence: analysis/naming/names.csv */
