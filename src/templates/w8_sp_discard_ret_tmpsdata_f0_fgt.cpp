// Family template: func_@A4@(); if (func_@A5@(this) > this->f @N0@) func_@A1@(this, CO_@A0@_@A2@(D_@A3@), 0.0f); whose boost::shared_ptr return value is
// discarded (sp_counted_base::release() inlined). The argument is an expression temporary of an unknown 12-byte class
// (constructor @A0@ taking the small-data word D_@A3@, destructor @A2@). Names unknown.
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
};
#endif
struct CO_@A0@_@A2@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_@A0@_@A2@(u32 a);
    ~CO_@A0@_@A2@();
};
extern u32 D_@A3@;
extern "C" void* func_@A4@();
extern "C" f32 func_@A5@(void* p);
extern "C" UnkSharedPtr func_@A1@(void* p, const CO_@A0@_@A2@& a, f32 f);
extern "C" void func_@SELF@(u8* self) {
    func_@A4@();
    if (func_@A5@(self) > *(f32*)(self + @N0@)) {
        func_@A1@(self, CO_@A0@_@A2@(D_@A3@), 0.0f);
    }
}
