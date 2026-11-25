// Family template (TENTATIVE): flag = !func_@A0@(this); for each of the unkA84 elements (0x80 bytes each) of the array
// at this->unkA80: func_@A1@(&elem, flag). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Elem80 {
    u8 unk0[0x80];
};
struct W9ElemOwner {
    u8 unk0[0xA80];
    W9Elem80* unkA80;
    s32 unkA84;
};
extern "C" s32 func_@A0@(void* self);
extern "C" void func_@A1@(W9Elem80* e, s32 flag);
extern "C" void func_@SELF@(W9ElemOwner* self) {
    s32 flag = 0;
    W9Elem80* p;
    s32 i;
    if (!func_@A0@(self)) {
        flag = 1;
    }
    for (i = 0, p = self->unkA80; i < self->unkA84; i++, p++) {
        func_@A1@(p, flag);
    }
}
