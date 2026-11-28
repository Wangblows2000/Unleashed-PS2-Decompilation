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
// if (func_00278A50(self)) { self->unkC30 = 1; discarded-shared_ptr func_001620C0(self + 0xA20, CO(D_0097E8B0), 0.0f); func_00943280(self, 0x83EAE, 0, -1); func_00942390(self); return true; }
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(const void* a); ~CO_008D6760_008D7720(); };
struct W21Self { u8 unk0[0xA20]; u8 unkA20[16]; u32 unkA30; u8 unkA34[0xC30 - 0xA34]; u32 unkC30; };
extern u32 D_0097E8B0[];
extern "C" s32 func_00278A50(void* p);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
extern "C" void func_00943280(void* p, u32 a, u32 b, s32 c);
extern "C" void func_00942390(void* p);
extern "C" bool func_00941430(W21Self* self) {
    if (func_00278A50(self)) {
        self->unkC30 = 1;
        func_001620C0(self->unkA20, CO_008D6760_008D7720(D_0097E8B0), 0.0f);
        func_00943280(self, 0x83EAE, 0, -1);
        func_00942390(self);
        return true;
    }
    return false;
}
