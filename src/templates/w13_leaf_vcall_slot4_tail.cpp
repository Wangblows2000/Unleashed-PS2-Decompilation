// Family template: tail-calls the fifth virtual function (vtable +0x18) of an object whose vptr is at 0. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13VObj5 {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
};
extern "C" void func_@SELF@(W13VObj5* p) {
    p->unk_v4();
}
