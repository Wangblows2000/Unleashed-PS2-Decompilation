// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) with a list-like member at +4
// (three nested inline destructors) that erases [begin, end) through func_@A1@ (iterators by const reference,
// returned by value): begin = word at member+8, end = address of the sentinel at member+4.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_W7_IT
#define DEF_W7_IT
struct W7It {
    void* p;
    W7It(void* q) : p(q) {}
};
#endif
extern "C" W7It func_@A1@(void* self, const W7It& first, const W7It& last);
#ifndef DEF_W7_LIST3_@A1@
#define DEF_W7_LIST3_@A1@
struct W7ListImp3_@A1@ {
    s32 unk0;
    s32 end_;
    void* begin_;
    ~W7ListImp3_@A1@() {
        func_@A1@(this, W7It(begin_), W7It(&end_));
    }
};
struct W7ListMid3_@A1@ {
    W7ListImp3_@A1@ imp;
    ~W7ListMid3_@A1@() {}
};
struct W7List3_@A1@ {
    W7ListMid3_@A1@ mid;
    ~W7List3_@A1@() {}
};
#endif
struct C_@A0@ {
    virtual ~C_@A0@();
    W7List3_@A1@ m4;
};
C_@A0@::~C_@A0@() {}
