// Family template: MW C++ non-virtual destructor of CD_@SELF@, an intrusive list head deriving from a node
// {prev +0, next +4} whose inline destructor unlinks it. User body: walk the list from next until the head and
// clear each element's next and prev. Deleting path calls operator delete. Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct UnkNode_@SELF@ {
    UnkNode_@SELF@* prev;
    UnkNode_@SELF@* next;
    ~UnkNode_@SELF@() {
        if (prev) prev->next = next;
        if (next) next->prev = prev;
    }
};
struct CD_@SELF@ : UnkNode_@SELF@ {
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    UnkNode_@SELF@* p = next;
    while (p != this) {
        UnkNode_@SELF@* n = p->next;
        p->next = 0;
        p->prev = 0;
        p = n;
    }
}
