// Family template: calls func(this, this->virtual_1()) where virtual_1 returns a float; the object's vptr is
// at +0x1C (vtable +0xC = second virtual). Real class and function names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_CALL_WITH_VSLOT1_FLOAT
#define DEF_W3_CALL_WITH_VSLOT1_FLOAT
struct UnkVptr1CFloat {
    u8 unk0[0x1C];
    virtual void unk_v0();
    virtual f32 unk_v1();
};
#endif
extern "C" void func_@A0@(UnkVptr1CFloat* self, f32 v);
extern "C" void func_@SELF@(UnkVptr1CFloat* self) {
    func_@A0@(self, self->unk_v1());
}
