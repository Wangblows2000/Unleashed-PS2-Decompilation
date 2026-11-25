// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 is a list-like container
// (inline destructor) that erases [begin(), end()) through func_@A2@; begin()/end() are out of line
// (func_@A0@/func_@A1@, iterator returned by value) and the iterators are passed by const reference.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_W7_IT
#define DEF_W7_IT
struct W7It {
    void* p;
    W7It(void* q) : p(q) {}
};
#endif
extern "C" W7It func_@A0@(void* self);
extern "C" W7It func_@A1@(void* self);
extern "C" W7It func_@A2@(void* self, const W7It& first, const W7It& last);
#ifndef DEF_W7_LISTBE_@A2@
#define DEF_W7_LISTBE_@A2@
struct W7ListBE_@A2@ {
    s32 unk0;
    ~W7ListBE_@A2@() {
        func_@A2@(this, func_@A0@(this), func_@A1@(this));
    }
};
#endif
struct CD_@SELF@ {
    W7ListBE_@A2@ m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
