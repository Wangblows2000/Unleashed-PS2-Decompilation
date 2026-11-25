// Family template: if virtual slot 28 (vtable +0x78; vptr at +0x1C after 0x1C bytes of data) returns
// non-zero, stores 1 into the 32-bit member at offset @N0@. Class unknown; declared with dummy virtuals.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W6VS28
#define DEF_W6VS28
#define W6VPAD4(n) virtual void unk_v##n##_0(); virtual void unk_v##n##_1(); virtual void unk_v##n##_2(); virtual void unk_v##n##_3();
struct W6VSlot28 {
    u8 unk0[0x1C];
    W6VPAD4(0) W6VPAD4(1) W6VPAD4(2) W6VPAD4(3) W6VPAD4(4) W6VPAD4(5) W6VPAD4(6)
    virtual s32 unk_v78();
};
#endif
extern "C" void func_@SELF@(W6VSlot28* self) {
    if (self->unk_v78()) {
        *(s32*)((u8*)self + @N0@) = 1;
    }
}
