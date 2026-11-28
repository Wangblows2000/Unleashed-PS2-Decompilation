// Family template: tail virtual call b->slot1(b, self) (vtable offset 0xc). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vb_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1(void* p);
    virtual void unk_v2(void* p);
};
extern "C" void func_@SELF@(void* self, W19Vb_@SELF@* b) {
    b->unk_v1(self);
}
