// Message_MsgDamageSuccess_Construct_RAYBIRD (PS2ROOT/BIN/RAYBIRD.BIN, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0086D558[];
extern "C" u8 D_0086D548[];
extern "C" u8 D_0086D680[];
extern "C" u8 D_0086D618[];
extern "C" void func_001F9760(void*, s32, s32, void*);
extern "C" u8* Message_MsgDamageSuccess_Construct_RAYBIRD(u8* p0, s32 p1, s32 p2) {
    *(void**)(p0 + 0xC) = D_0086D558;
    *(u32*)p0 = 0;
    *(void**)(p0 + 0xC) = D_0086D548;
    *(void**)(p0 + 0xC) = D_0086D680;
    *(u32*)(p0 + 0x10) = p1;
    *(u8*)(p0 + 0x14) = 1;
    *(u32*)(p0 + 0x18) = 0;
    *(u32*)(p0 + 0x1C) = 0;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = 0;
    *(void**)(p0 + 0x3C) = D_0086D618;
    func_001F9760(p0 + 0x30, p2, p2, D_0086D680);
    return p0;
}
