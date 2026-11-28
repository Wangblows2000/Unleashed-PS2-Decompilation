// Family template: e = func_00164070(); { t = func_00164440(self); func_@A1@(t->v9(), D_@A0@) } p = func_00164440(self).px; if (!func_@A2@(p, @N0@)) func_@A3@(e, 0).
// D_@A0@ is declared volatile (reconstruction device: forces the load before the virtual call). Roles UNKNOWN (TENTATIVE).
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
struct W21Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void* v9();
};
struct W21SpObj {
    W21Obj* px;
    UnkSharedCount pn;
    W21Obj* operator->() const { return px; }
};
extern volatile u32 D_@A0@;
extern "C" void* func_00164070();
extern "C" W21SpObj func_00164440(void* p);
extern "C" void func_@A1@(void* a, u32 b);
extern "C" s32 func_@A2@(void* p, s32 a);
extern "C" void func_@A3@(void* e, s32 a);
extern "C" void func_@SELF@(void* self) {
    void* e = func_00164070();
    {
        W21SpObj t = func_00164440(self);
        u32 d = D_@A0@;
        func_@A1@(t->v9(), d);
    }
    void* p = func_00164440(self).px;
    if (!func_@A2@(p, @N0@)) func_@A3@(e, 0);
}
