// Family template: void f(W21N** out, holder h, key): e = func_@A0@(h->t + 4, key) (tree lookup, entry has a node pointer at +0xC);
// *out = new Node(out, **&e->node) where Node {owner 0, px 4, pn 8 (shared_count), 0xC, 0x10 zeroed, 0x14 copied}: px/pn copied
// via inline shared_count assignment. Interpretation TENTATIVE (names unknown).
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
struct W21N {
    void* owner;
    void* px;
    UnkSharedCount pn;
    u32 w0C;
    u32 w10;
    u32 w14;
    W21N(void* o, const W21N& s) : px(0), pn(), w0C(0), w10(0) {
        owner = o;
        px = s.px;
        pn = s.pn;
        w14 = s.w14;
    }
};
struct W21Ent { u8 pad[0xC]; W21N* node; };
struct W21Tree { u32 unk0; };
struct W21Holder { W21Tree* t; };
extern "C" W21Ent* func_@A0@(void* t, void* k);
extern "C" void func_@SELF@(W21N** out, W21Holder* h, void* key) {
    W21Ent* e = func_@A0@((u8*)h->t + 4, key);
    W21N** pp = &e->node;
    W21N* n = new W21N(out, **pp);
    *out = n;
}
