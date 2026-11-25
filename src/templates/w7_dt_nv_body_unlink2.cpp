// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that unlinks the object from a
// doubly linked list (prev at +0, next at +4): if (prev) prev->next = next; if (next) next->prev = prev.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct CD_@SELF@ {
    CD_@SELF@* prev;
    CD_@SELF@* next;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (prev) prev->next = next;
    if (next) next->prev = prev;
}
