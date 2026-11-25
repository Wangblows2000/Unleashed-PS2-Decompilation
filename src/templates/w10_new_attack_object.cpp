// Family template: word at +@N1@ = new CC_@A1@(func_@A0@(&this->unk20), &this->unk4D0, a, b, this->unk594)
// (operator new(@N0@), out-of-line constructor); word at +@N2@ = 1. Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct CC_@A1@ {
    u8 unk0[@N0@];
    CC_@A1@(void* a, void* b, void* c, void* d, u32 e);
};
struct W10NaObj_@SELF@ {
    u8 unk0[0x20];
    u8 unk20[0x4D0 - 0x20];
    u8 unk4D0[0x594 - 0x4D0];
    u32 unk594;
};
extern "C" void* func_@A0@(void* p);
extern "C" void func_@SELF@(W10NaObj_@SELF@* self, void* a, void* b) {
    *(CC_@A1@**)((u8*)self + @N1@) = new CC_@A1@(func_@A0@(self->unk20), self->unk4D0, a, b, self->unk594);
    *(u32*)((u8*)self + @N2@) = 1;
}
