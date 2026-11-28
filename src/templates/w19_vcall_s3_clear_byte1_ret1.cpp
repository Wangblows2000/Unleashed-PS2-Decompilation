// Family template: this->slot3() with vptr at +4; *(u8*)(self+1) = 0; return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vm_@SELF@ {
    s32 pad0;
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
};
extern "C" s32 func_@SELF@(W19Vm_@SELF@* self) {
    self->unk_v3();
    *(u8*)((u8*)self + 1) = 0;
    return 1;
}
