// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: if bit 0x08000000 of the word at +0
// is set, decrement the count at +4 of the object at +4 and, when it reaches zero, call its virtual slot 1.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7RefObj {
    virtual void v0();
    virtual void Destroy();
    s32 refs;
};
struct CD_@SELF@ {
    u32 flags;
    W7RefObj* obj;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (flags & 0x08000000) {
        if (--obj->refs == 0) obj->Destroy();
    }
}
