// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that destroys (explicit inline
// destructor call after a null check) and frees with operator delete the object at +0 whose
// class has an inline destructor deriving from CD_@A0@ (out of line, flags 0); operator delete follows.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void __dl__FPv(void* p);
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ { s32 unk0; ~CD_@A0@(); };
#endif
struct W7Wrap_@A0@ : CD_@A0@ {
    ~W7Wrap_@A0@() {}
};
struct CD_@SELF@ {
    W7Wrap_@A0@* p;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    W7Wrap_@A0@* q = p;
    if (q) {
        q->~W7Wrap_@A0@();
        __dl__FPv(q);
    }
}
