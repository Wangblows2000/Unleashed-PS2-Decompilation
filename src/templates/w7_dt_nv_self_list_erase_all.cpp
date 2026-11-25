// Family template: MW C++ non-virtual destructor of CD_@SELF@ (a list-like container) with a user body that
// erases [begin, end) through func_@A0@ (iterators by const reference, returned by value): begin = word at +8,
// end = address of the sentinel at +4. Deleting path calls operator delete (__dl__FPv). Placeholder names.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7It {
    void* p;
    W7It(void* q) : p(q) {}
};
extern "C" W7It func_@A0@(void* self, const W7It& first, const W7It& last);
struct CD_@SELF@ {
    s32 unk0;
    s32 end_;
    void* begin_;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(this, W7It(begin_), W7It(&end_));
}
