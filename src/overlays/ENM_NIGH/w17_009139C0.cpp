/* w17: ENM_NIGH 0x009139C0, 160 bytes. Select a 64-byte entry of a table by index, record it and map its kind (switch 1,2,3,4 to 1,2,4,8, else 0) to a mode word, setting flags; roles TENTATIVE. */
#include "common.h"
extern "C" void func_009139C0(u8* self, s32 idx) {
    u8* e = *(u8**)(*(u8**)(self + 0xCF4) + 0x10) + idx * 64;
    if (*(s16*)e == 0) {
        *(u8**)(self + 0xCF8) = 0;
        *(s32*)(self + 0xCFC) = 0;
        *(s32*)(self + 0x116C) = 0;
        *(s32*)(self + 0x1170) = 0;
        *(s32*)(self + 0x1178) = 0;
        return;
    }
    *(u8**)(self + 0xCF8) = e;
    switch (*(s16*)e) {
    case 1: *(s32*)(self + 0xCFC) = 1; break;
    case 2: *(s32*)(self + 0xCFC) = 2; break;
    case 3: *(s32*)(self + 0xCFC) = 4; break;
    case 4: *(s32*)(self + 0xCFC) = 8; break;
    default: *(s32*)(self + 0xCFC) = 0; break;
    }
    *(s32*)(self + 0x116C) = 1;
    s32 j = *(s16*)e;
    if (j > 0 && j < 4) {
        *(s32*)(self + 0x1178) = 1;
    }
}
