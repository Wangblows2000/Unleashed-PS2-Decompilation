// Family template: clear() of a vector-like container {word; size at +4; data at +8} of 44-byte elements CD_@A0@
// with an out-of-line destructor: destroys the elements from the back (`(--e)->~T()`, non-deleting) and sets the
// size to 0. Layout read from the code; container identity TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct CD_@A0@ {
    u32 unk[11];
    ~CD_@A0@();
};
struct W16Vec44_@A0@ {
    u32 unk0;
    u32 size;
    CD_@A0@* data;
};
extern "C" void func_@SELF@(W16Vec44_@A0@* v) {
    CD_@A0@* b = v->data;
    CD_@A0@* e = b + v->size;
    while (b < e) (--e)->~CD_@A0@();
    v->size = 0;
}
