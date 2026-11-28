// Family template: func_@A0@(*(s32*)(self+8)); this->slot1() with vptr at +4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vl_@SELF@ {
    s32 pad0;
    virtual void unk_v0();
    virtual void unk_v1();
    s32 m;
};
extern "C" void func_@A0@(s32 a);
extern "C" void func_@SELF@(W19Vl_@SELF@* self) {
    func_@A0@(self->m);
    self->unk_v1();
}
