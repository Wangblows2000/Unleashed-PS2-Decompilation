// CSonicMotionExtend_Construct (SLUS_218.46, 184 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084B370[];
extern "C" u8 D_0084B388[];
extern "C" u8 D_0084B3B0[];
extern "C" void NNOptMotionObject_Construct(void*);
extern "C" void CSonicAnimationInfo_Construct(void*);
extern "C" u8* CSonicMotionExtend_Construct(u8* p0) {
    NNOptMotionObject_Construct(p0);
    CSonicAnimationInfo_Construct(p0 + 0x150);
    *(void**)p0 = D_0084B370;
    *(void**)(p0 + 0xE4) = D_0084B388;
    *(void**)(p0 + 0x160) = D_0084B3B0;
    *(u32*)(p0 + 0x164) = 8;
    *(u32*)(p0 + 0x168) = 0;
    *(u32*)(p0 + 0x16C) = 0;
    *(u32*)(p0 + 0x170) = 0;
    *(u32*)(p0 + 0x178) = 0x3F800000;
    *(u32*)(p0 + 0x17C) = 0;
    *(u32*)(p0 + 0x180) = 0;
    *(u32*)(p0 + 0x184) = 0;
    *(u8*)(p0 + 0x188) = 0;
    *(u32*)(p0 + 0x18C) = 0;
    *(u32*)(p0 + 0x190) = 8;
    *(u32*)(p0 + 0x194) = 0;
    *(u32*)(p0 + 0x198) = 0;
    *(u32*)(p0 + 0x19C) = 0;
    *(u32*)(p0 + 0x1A4) = 0x3F800000;
    *(u32*)(p0 + 0x1A8) = 0;
    *(u32*)(p0 + 0x1AC) = 0;
    *(u32*)(p0 + 0x1B0) = 0;
    *(u8*)(p0 + 0x1B4) = 0;
    *(u32*)(p0 + 0x1B8) = 0;
    *(u32*)(p0 + 0x1BC) = 0;
    *(u32*)(p0 + 0x1C0) = 0;
    *(u8*)(p0 + 0x1C4) = 0;
    return p0;
}
/* CSonicMotionExtend_Construct was func_00161170 (address 0x00161170); evidence: analysis/naming/names.csv */
