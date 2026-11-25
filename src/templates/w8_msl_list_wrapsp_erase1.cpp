// Family template: erase(it) of an MSL-style doubly linked list of V {prev 0, next 4, value 8} where V wraps a boost::shared_ptr (one more implicit destructor level), written as
// a free function (count by reference, iterator by value with a user copy constructor, so MW passes a pointer to the
// caller copy): advance, unlink, destroy the element, free the node, decrement the count, return the next iterator. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
    void* get() const { return px; }
};
#endif
void operator delete(void* p);
#ifndef DEF_W8_WRAPSP_LIST1
#define DEF_W8_WRAPSP_LIST1
struct W8HoldsSp1 {
    UnkSharedPtr sp;
};
struct W8SpNode {
    W8SpNode* prev;
    W8SpNode* next;
    W8HoldsSp1 value;
};
struct W8SpIter {
    W8SpNode* node;
    W8SpIter(W8SpNode* n) : node(n) {}
    W8SpIter(const W8SpIter& r) : node(r.node) {}
};
#endif
extern "C" W8SpIter func_@SELF@(u32& size, W8SpIter it) {
    W8SpNode* n = it.node;
    it.node = n->next;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->value.~W8HoldsSp1();
    operator delete(n);
    --size;
    return it;
}
