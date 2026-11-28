// Family template: e = func_00164070(); if (func_00278970(e, e->f@N0@, 1000.0f, 180.0f) && e->u32@N1@) func_001620C0(e + @N2@,
// CO_@A0@_@A1@(D_@A2@[0]), 0.0f) with the boost::shared_ptr result discarded. Roles UNKNOWN (TENTATIVE).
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
struct CO_@A0@_@A1@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_@A0@_@A1@(u32 a);
    ~CO_@A0@_@A1@();
};
extern u32 D_@A2@[];
extern "C" u8* func_00164070();
extern "C" s32 func_00278970(void* p, f32 a, f32 b, f32 c);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_@A0@_@A1@& a, f32 f);
extern "C" void func_@SELF@() {
    u8* e = func_00164070();
    if (func_00278970(e, *(f32*)(e + @N0@), 1000.0f, 180.0f)) {
        if (*(u32*)(e + @N1@)) func_001620C0(e + @N2@, CO_@A0@_@A1@(D_@A2@[0]), 0.0f);
    }
}
