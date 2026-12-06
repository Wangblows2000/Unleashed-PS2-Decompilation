// NNMotionObject_Construct (SLUS_218.46, 160 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2D0[];
extern "C" u8 D_0084A2E8[];
extern "C" void NNObject_Construct(void*);
extern "C" void CVector_Construct37(void*, s32);
extern "C" u8* NNMotionObject_Construct(u8* p0) {
    NNObject_Construct(p0);
    CVector_Construct37(p0 + 0x20, 1);
    *(void**)p0 = D_0084A2D0;
    *(void**)(p0 + 0xE4) = D_0084A2E8;
    *(u32*)(p0 + 0xF0) = 0;
    *(u32*)(p0 + 0xF4) = 0;
    *(u32*)(p0 + 0xF8) = 0;
    *(u32*)(p0 + 0xFC) = 0;
    *(u32*)(p0 + 0x100) = 0;
    *(u32*)(p0 + 0x104) = 0;
    *(u32*)(p0 + 0x108) = 0;
    *(u32*)(p0 + 0x10C) = 0;
    *(u32*)(p0 + 0x110) = 0;
    *(u32*)(p0 + 0x114) = -1;
    *(u32*)(p0 + 0x118) = 8;
    *(u32*)(p0 + 0x11C) = 0;
    *(u32*)(p0 + 0x120) = 0;
    *(u32*)(p0 + 0x124) = 0;
    *(u32*)(p0 + 0x128) = 0;
    *(u32*)(p0 + 0x12C) = 0;
    *(u32*)(p0 + 0x130) = 0;
    *(u32*)(p0 + 0x118) = 0x80000000;
    return p0;
}
/* NNMotionObject_Construct was func_000DACB0 (address 0x000DACB0); evidence: analysis/naming/names.csv */
