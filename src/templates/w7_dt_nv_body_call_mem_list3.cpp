// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls func_@A1@(this) and a
// list-like member at +8 (three nested inline destructors) that erases [begin, end) through func_@A0@
// (iterators by const reference, returned by value): begin = word at member+8, end = sentinel at member+4.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
struct W7It {
    void* p;
    W7It(void* q) : p(q) {}
};
extern "C" W7It func_@A0@(void* self, const W7It& first, const W7It& last);
struct W7ListImp3 {
    s32 unk0;
    s32 end_;
    void* begin_;
    ~W7ListImp3() {
        func_@A0@(this, W7It(begin_), W7It(&end_));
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
struct CD_@SELF@ {
    u8 pad0[8];
    W7List3 m;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A1@(this);
}
