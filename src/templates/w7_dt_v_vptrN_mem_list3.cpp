// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, no base) with a list-like member at +8
// (three nested inline destructors; erases [begin, end) through func_@A1@, iterators by const reference: begin =
// word at member+8, end = sentinel at member+4) followed by the vptr at +@N1@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct W7It {
    void* p;
    W7It(void* q) : p(q) {}
};
extern "C" W7It func_@A1@(void* self, const W7It& first, const W7It& last);
struct W7ListImp3 {
    s32 unk0;
    s32 end_;
    void* begin_;
    ~W7ListImp3() {
        func_@A1@(this, W7It(begin_), W7It(&end_));
    }
};
struct W7ListMid3 {
    W7ListImp3 imp;
    ~W7ListMid3() {}
};
struct W7List3 {
    W7ListMid3 mid;
    ~W7List3() {}
};
struct C_@A0@ {
    u8 pad0[8];
    W7List3 m;
#if @N1@ - 20 > 0
    u8 pad1[@N1@ - 20];
#endif
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
