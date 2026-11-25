// Family template (TENTATIVE): e = &this->unk@N0@->unk10[idx] (64-byte entries, s16 kind first); if e->kind == 0:
// unk@N1@ = 0, unk@N2@ = 0; else unk@N1@ = e and unk@N2@ = kind 3 -> 4, 2 -> 2, 1 -> 1, otherwise 0.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Entry {
    s16 kind;
    u8 unk2[0x3E];
};
struct W9Table {
    u8 unk0[0x10];
    W9Entry* unk10;
};
extern "C" void func_@SELF@(u8* self, s32 idx) {
    W9Entry* e = &(*(W9Table**)(self + @N0@))->unk10[idx];
    if (e->kind == 0) {
        *(W9Entry**)(self + @N1@) = 0;
        *(u32*)(self + @N2@) = 0;
        return;
    }
    *(W9Entry**)(self + @N1@) = e;
    switch (e->kind) {
    case 1:
        *(u32*)(self + @N2@) = 1;
        break;
    case 2:
        *(u32*)(self + @N2@) = 2;
        break;
    case 3:
        *(u32*)(self + @N2@) = 4;
        break;
    default:
        *(u32*)(self + @N2@) = 0;
        break;
    }
}
