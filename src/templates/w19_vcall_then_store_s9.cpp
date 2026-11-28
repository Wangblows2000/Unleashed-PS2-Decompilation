// Family template: this->slot9(); *(s32*)(self+@N0@) = a (vtable offset 0x2C). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vf_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    u8 pad[@N0@];
    s32 m;
};
extern "C" void func_@SELF@(W19Vf_@SELF@* self, s32 a) {
    self->unk_v9();
    *(s32*)((u8*)self + @N0@) = a;
}
