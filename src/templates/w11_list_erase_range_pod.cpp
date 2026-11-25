// Family template: as w11_list_erase_range_sp, for a list whose value has no destructor (e.g. list<T*>)
// (TENTATIVE): unlink [first, last), free each node with operator delete, decrement the size word at +0;
// returns last.
// Node layout {prev, next, value}. Iterators passed by value (MW: pointer to the caller's copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W11_LIST_POD
#define DEF_W11_LIST_POD
struct W11PListNode {
    W11PListNode* prev;
    W11PListNode* next;
    void* value;
};
struct W11PListIter {
    W11PListNode* node;
    W11PListIter(const W11PListIter& o) : node(o.node) {}
};
struct W11PList {
    u32 size;
};
#endif
extern "C" W11PListIter func_@SELF@(W11PList* self, W11PListIter first, W11PListIter last) {
    if (first.node == last.node) return last;
    W11PListNode* lp = last.node->prev;
    first.node->prev->next = lp->next;
    lp->next->prev = first.node->prev;
    while (first.node != last.node) {
        W11PListNode* n = first.node;
        first.node = n->next;
        ::operator delete(n);
        --self->size;
    }
    return last;
}
