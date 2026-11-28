// Family template: this->slot10() with vptr at +@N0@ (offset 0x30); func_@A0@(self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vk_@SELF@ {
    u8 pad[@N0@];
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
    virtual void unk_v10();
};
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(W19Vk_@SELF@* self) {
    self->unk_v10();
    func_@A0@(self);
}
