// Family template: e = func_00164070(); if (func_@A1@(e)) { fire(func_@A2@(e) ? D_@A0@ : D_@A3@); return 1; } return 0;
// fire = func_00163F10(self, CO_000DCC90_000D2760(D), 0.0f), result discarded. Roles UNKNOWN (TENTATIVE).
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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
extern u32 D_@A0@;
extern u32 D_@A3@;
extern "C" void* func_00164070();
extern "C" s32 func_@A1@(void* p);
extern "C" s32 func_@A2@(void* p);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" s32 func_@SELF@(u8* self) {
    void* e = func_00164070();
    if (func_@A1@(e)) {
        if (func_@A2@(e)) {
            func_00163F10(self, CO_000DCC90_000D2760(D_@A0@), 0.0f);
        } else {
            func_00163F10(self, CO_000DCC90_000D2760(D_@A3@), 0.0f);
        }
        return 1;
    }
    return 0;
}
