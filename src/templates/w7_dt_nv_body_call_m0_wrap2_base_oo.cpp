// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls func_@A1@(this); the
// member at +0 has two nested inline destructor levels; the inner class derives from CD_@A0@ (destructor out of
// line, called with flags 0). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    s32 unk0;
    ~CD_@A0@();
};
#endif
struct W7Inner_@A0@ : CD_@A0@ {
    ~W7Inner_@A0@() {}
};
struct W7Outer_@A0@ {
    W7Inner_@A0@ i;
    ~W7Outer_@A0@() {}
};
struct CD_@SELF@ {
    W7Outer_@A0@ m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A1@(this);
}
