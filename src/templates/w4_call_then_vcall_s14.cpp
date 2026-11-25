// Family template: func_@A0@(this); then this->vfunc(), a virtual call through vtable slot +0x14 of
// a vptr at +0. Class and method names unknown (generated placeholder class with enough virtuals).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4V14
#define DEF_W4V14
struct W4V14 {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
};
#endif
extern "C" void func_@A0@(W4V14* self);
extern "C" void func_@SELF@(W4V14* self) {
    func_@A0@(self);
    self->unk_v3();
}
