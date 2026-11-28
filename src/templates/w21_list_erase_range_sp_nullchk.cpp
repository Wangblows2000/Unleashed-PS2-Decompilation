// Family template: MSL-like list<boost::shared_ptr<T> >::erase(first, last) (TENTATIVE): unlink [first, last),
// then for each node destroy the shared_ptr value (inline sp_counted_base::release(): vptr at +0x10, dispose
// slot 1, destroy slot 2), free the node with operator delete and decrement the size word at +0; returns last.
// Node layout {prev, next, value}. Iterators passed by value (MW: pointer to the caller's copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W11_LIST_SP
#define DEF_W11_LIST_SP
struct W11SpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~W11SpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct W11SharedCount {
    W11SpCountedBase* pi_;
    ~W11SharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct W11SharedPtr {
    void* px;
    W11SharedCount pn;
};
struct W11ListNode {
    W11ListNode* prev;
    W11ListNode* next;
    W11SharedPtr value;
};
struct W11ListIter {
    W11ListNode* node;
    W11ListIter(const W11ListIter& o) : node(o.node) {}
};
struct W11List {
    u32 size;
};
#endif
extern "C" W11ListIter func_@SELF@(W11List* self, W11ListIter first, W11ListIter last) {
    if (first.node == last.node) return last;
    W11ListNode* lp = last.node->prev;
    first.node->prev->next = lp->next;
    lp->next->prev = first.node->prev;
    while (first.node != last.node) {
        W11SharedPtr* v = &first.node->value;
        if (v) v->~W11SharedPtr();
        W11ListNode* n = first.node;
        first.node = n->next;
        ::operator delete(n);
        --self->size;
    }
    return last;
}
