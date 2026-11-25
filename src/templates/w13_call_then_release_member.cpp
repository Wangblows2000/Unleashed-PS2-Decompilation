// Family template: calls func_@A0@(this), then releases an intrusively reference-counted object held at
// this+@N0@: if the pointer is set, and the object's u16 at +4 (counting enabled) is non-zero, its s16 count at +6
// is decremented and the object deleted through its virtual destructor (vptr at 0, first slot) when it reaches
// zero; the member is cleared in either case. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_RELEASE_MEMBER
#define DEF_W13_RELEASE_MEMBER
struct W13RefObj {
    virtual ~W13RefObj();
    u16 unk4;
    s16 unk6;
};
#endif
struct W13RefHolder_@SELF@ {
    u8 unk0[@N0@];
    W13RefObj* ref;
};
extern "C" void func_@A0@(W13RefHolder_@SELF@* self);
extern "C" void func_@SELF@(W13RefHolder_@SELF@* self) {
    func_@A0@(self);
    W13RefObj* p = self->ref;
    if (p) {
        if (p->unk4) {
            if (--p->unk6 == 0) delete p;
        }
        self->ref = 0;
    }
}
