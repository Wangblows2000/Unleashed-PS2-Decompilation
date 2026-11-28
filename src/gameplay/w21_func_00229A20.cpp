// unk4 is volatile only to reproduce the original reloads of the member between uses.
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
struct W21Ptee {
    virtual void v0(); virtual void v1(); virtual void v2(f32 a, void* b, void* c, void* d);
    virtual void v3(); virtual f32 v4(f32 a);
};
struct W21Sp : UnkSharedPtr { W21Ptee* operator->() const { return (W21Ptee*)px; } };
struct W21Self { u32 unk0; volatile u32 unk4; u8 pad8[0xC]; f32 unk14; u8 pad18[8]; u8 unk20[16]; u8 unk30[16]; u8 unk40[16]; };
extern "C" W21Sp func_002297F0(u32 a);
extern "C" s32 func_00229A20(W21Self* self, f32 f) {
    if (!self->unk4) return 0;
    f32 r = func_002297F0(self->unk4)->v4(f);
    if (self->unk14 != r) {
        self->unk14 = r;
        func_002297F0(self->unk4)->v2(r, self->unk20, self->unk30, self->unk40);
    }
    return 1;
}
