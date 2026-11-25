// Family template: p = func_@A0@(); if (func_@A1@(p)) func_@A4@(p + @N1@, CO_@A2@_@A5@(func_@A3@(p->field @N0@)), 0.0f);
// the boost::shared_ptr returned by func_@A4@ is discarded (sp_counted_base::release() inlined). Same unknown 12-byte
// argument class as w8_sp_discard_ret_tmparg_f0. Names and types unknown.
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
#ifndef DEF_W8_CO_@A2@_@A5@
#define DEF_W8_CO_@A2@_@A5@
struct CO_@A2@_@A5@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_@A2@_@A5@(u32 a);
    ~CO_@A2@_@A5@();
};
#endif
extern "C" u8* func_@A0@();
extern "C" s32 func_@A1@(u8* p);
extern "C" u32 func_@A3@(u32 v);
extern "C" UnkSharedPtr func_@A4@(void* p, const CO_@A2@_@A5@& a, f32 f);
extern "C" void func_@SELF@() {
    u8* p = func_@A0@();
    if (func_@A1@(p)) {
        func_@A4@(p + @N1@, CO_@A2@_@A5@(func_@A3@(*(u32*)(p + @N0@))), 0.0f);
    }
}
