// Family template: tail virtual call slot 6 (vtable offset 0x20) on this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vd_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
};
extern "C" void func_@SELF@(W19Vd_@SELF@* self) {
    self->unk_v6();
}
