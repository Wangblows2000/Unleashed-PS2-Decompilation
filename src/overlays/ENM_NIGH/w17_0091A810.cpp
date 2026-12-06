/* w17: ENM_NIGH 0x0091A810, 156 bytes. Constructor on an out-of-line base, vtable pointer at +8, two embedded vector members, counters and two 4-word arrays cleared; roles TENTATIVE. */
#include "common.h"
extern "C" u8 D_008689D0[];
extern "C" u8 D_00866548[];
extern "C" void func_002A34D0(u8* self);
extern "C" void func_001F94C0(void* p);
extern "C" u8* CNutsTitanBattle_Construct_ENM_NIGH(u8* self) {
    func_002A34D0(self);
    *(void**)(self + 0x8) = D_008689D0;
    u8* m = self + 0x40;
    *(void**)(self + 0x6C) = D_00866548;
    func_001F94C0(m + 0x20);
    *(void**)(m + 0x5C) = D_00866548;
    func_001F94C0(m + 0x50);
    *(u32*)(self + 0xC) = 0;
    *(u32*)(self + 0x10) = 0;
    *(u32*)(self + 0x14) = 0;
    *(u32*)(self + 0x38) = 0;
    *(u32*)(self + 0x3C) = 0;
    for (s32 i = 0; i < 4; i++) {
        *(u32*)(self + 0x18 + i * 4) = 0;
        *(u32*)(self + 0x28 + i * 4) = 0;
    }
    return self;
}
