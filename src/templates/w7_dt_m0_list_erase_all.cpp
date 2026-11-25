// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 is a list-like container
// (two nested inline destructors) that erases [begin, end) through func_@A0@ (iterators by const reference, returned
// by value): begin = word at +8, end = address of the sentinel at +4.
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
extern "C" W7It func_@A0@(void* self, const W7It& first, const W7It& last);
#ifndef DEF_W7_LIST_@A0@
#define DEF_W7_LIST_@A0@
struct W7ListImp_@A0@ {
    s32 unk0;
    s32 end_;
    void* begin_;
    ~W7ListImp_@A0@() {
        func_@A0@(this, W7It(begin_), W7It(&end_));
    }
};
struct W7List_@A0@ {
    W7ListImp_@A0@ imp;
    ~W7List_@A0@() {}
};
#endif
struct CD_@SELF@ {
    W7List_@A0@ m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
