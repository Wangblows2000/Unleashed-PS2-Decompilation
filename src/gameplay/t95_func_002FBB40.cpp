#include "common.h"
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
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
struct Range { u32 lo, hi; };
struct Cont { char pad[0x1C]; s32 n; UnkSharedPtr* items; };
struct It {
    UnkSharedPtr* p;
    It(UnkSharedPtr* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    void operator++() { ++p; }
};
extern "C" UnkSharedPtr func_002FBB40(Cont* c, u32 v) {
    UnkSharedPtr empty;
    UnkSharedPtr* e = c->items + c->n;
    for (It it(c->items); it != It(e); ++it) {
        Range* r = (Range*)it.p->px;
        if (v >= r->lo && v <= r->hi) return *it.p;
    }
    return empty;
}
