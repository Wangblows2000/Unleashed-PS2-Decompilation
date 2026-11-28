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
#endif
struct W21Pair {
    u32 first;
    W11SharedPtr second;
    ~W21Pair() {}
};
struct W21ListNode {
    W21ListNode* prev;
    W21ListNode* next;
    W21Pair value;
};
struct W21ListIter {
    W21ListNode* node;
    W21ListIter(const W21ListIter& o) : node(o.node) {}
};
struct W21List {
    u32 size;
};
extern "C" W21ListIter func_0010C8A0(W21List* self, W21ListIter pos) {
    W21ListNode* n = pos.node;
    pos.node = n->next;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->value.~W21Pair();
    ::operator delete(n);
    --self->size;
    return pos;
}
