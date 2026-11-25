// Family template: MSL red-black tree subtree destroy for a map<K, V> whose value_type pair (CD_@A4@, out-of-line
// destructor) holds a word key and a class wrapping a boost::shared_ptr: erase(x) { erase(x->left); erase(x->right);
// value_alloc().destroy(&x->value); node_alloc().deallocate(x, 1); } with node {left 0, right 4, parent 8, value 0xC}.
// The original inlines the recursion exactly two levels with helpers inlined to different depths (level 0: all
// inline; level 1: getters @A0@/@A2@ and ~pair called, destroy/deallocate inline; level 2: getters, destroy @A1@ and
// deallocate @A3@ called, recursion calls itself). -inline level=8 recurses 8 deep; #pragma inline_depth(2)
// reproduces levels 1-2 exactly but stops inlining the level-0 ~pair chain (X-log: w8 tree experiment). This
// template therefore writes the two levels out explicitly (w8_erase1/w8_erase2 inline helpers). STRUCTURE
// CONFIRMED by byte match; the explicit unrolling is a reconstruction device, not the original source form.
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
};
#endif
void operator delete(void* p);
struct W8Holds_@SELF@ {
    UnkSharedPtr unk0;
};
struct CD_@A4@ {
    u32 first;
    W8Holds_@SELF@ second;
    ~CD_@A4@();
};
struct W8Node_@SELF@ {
    W8Node_@SELF@* left;
    W8Node_@SELF@* right;
    W8Node_@SELF@* parent;
    CD_@A4@ value;
};
struct W8Tree_@SELF@;
extern "C" void* func_@A0@(W8Tree_@SELF@* t);
extern "C" void* func_@A2@(W8Tree_@SELF@* t);
extern "C" void func_@A1@(void* alloc, CD_@A4@* p);
extern "C" void func_@A3@(void* alloc, W8Node_@SELF@* p, u32 n);
extern "C" void func_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n);
inline void w8_erase2_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n) {
    if (n->left) func_@SELF@(t, n->left);
    if (n->right) func_@SELF@(t, n->right);
    func_@A1@(func_@A0@(t), &n->value);
    func_@A3@(func_@A2@(t), n, 1);
}
inline void w8_erase1_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n) {
    if (n->left) w8_erase2_@SELF@(t, n->left);
    if (n->right) w8_erase2_@SELF@(t, n->right);
    func_@A0@(t);
    n->value.~CD_@A4@();
    func_@A2@(t);
    operator delete(n);
}
extern "C" void func_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n) {
    if (n->left) w8_erase1_@SELF@(t, n->left);
    if (n->right) w8_erase1_@SELF@(t, n->right);
    if (&n->value) n->value.second.~W8Holds_@SELF@();
    operator delete(n);
}
