// D_008717D0 is read through a volatile lvalue only to reproduce the original load order (loaded before the virtual call, kept in $s0).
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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
struct W21Pointee {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void* v9();
};
struct W21Sp { W21Pointee* px; UnkSharedCount pn; W21Pointee* operator->() const { return px; } };
extern u32 D_008717D8;
extern void* volatile D_008717D0;
extern "C" void* func_00164070();
extern "C" void func_0016E590(void* e, const CO_000DCC90_000D2760& a);
extern "C" void func_00185AB0(void* e, f32 f);
extern "C" W21Sp func_00164410(void* self);
extern "C" s32 func_00100740(void* a, void* b);
extern "C" void func_0016E2C0(void* e, s32 a);
extern "C" void func_002DF720(void* self) {
    void* e = func_00164070();
    {
        CO_000DCC90_000D2760 c(D_008717D8);
        func_0016E590(e, c);
    }
    func_00185AB0(e, -1.0f);
    bool r;
    {
        W21Sp sp = func_00164410(self);
        void* d = D_008717D0;
        r = func_00100740(sp->v9(), d) != 0;
    }
    if (r) func_0016E2C0(e, 5);
}
