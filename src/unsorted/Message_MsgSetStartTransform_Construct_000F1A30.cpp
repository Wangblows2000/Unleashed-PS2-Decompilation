// Message_MsgSetStartTransform_Construct (SLUS_218.46, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A630[];
extern "C" u8 D_0084A640[];
extern "C" u8 D_0084A758[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F9760(void*);
extern "C" u8* Message_MsgSetStartTransform_Construct(u8* p0, s32 p1, u8* p2) {
    *(void**)(p0 + 0xC) = D_0084A630;
    *(u32*)p0 = 0;
    *(void**)(p0 + 0xC) = D_0084A640;
    *(void**)(p0 + 0xC) = D_0084A758;
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F9760(p0 + 0x10);
    *(f32*)(p0 + 0x20) = *(f32*)p2;
    *(f32*)(p0 + 0x24) = *(f32*)(p2 + 0x4);
    *(f32*)(p0 + 0x28) = *(f32*)(p2 + 0x8);
    *(f32*)(p0 + 0x2C) = *(f32*)(p2 + 0xC);
    return p0;
}
/* Message_MsgSetStartTransform_Construct was func_000F1A30 (address 0x000F1A30); evidence: analysis/naming/names.csv */
