// If func_001E6A50(this): unk11F0 = 0; if (mDC8.get()) { mDC8.reset(); func_00184850(this, func_00184920(this)); unkEA4 = 0; unkDD4 = 0; }
// (boost::shared_ptr get() and reset() inlined; the inline get() call makes MW reload px and fill the delay slot with nop).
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
struct W8Self {
    u8 unk0[0xDC8];
    UnkSharedPtr mDC8;
    u8 pad[0xDD4 - 0xDD0];
    u32 unkDD4;
    u8 pad2[0xEA4 - 0xDD8];
    u32 unkEA4;
    u8 pad3[0x11F0 - 0xEA8];
    u32 unk11F0;
};
extern "C" s32 func_001E6A50(W8Self* self);
extern "C" s32 func_00184920(W8Self* self);
extern "C" void func_00184850(W8Self* self, s32 on);
extern "C" void func_001E5C50(W8Self* self) {
    if (func_001E6A50(self)) {
        self->unk11F0 = 0;
        if (self->mDC8.get() != 0) {
            self->mDC8.reset();
            func_00184850(self, func_00184920(self));
            self->unkEA4 = 0;
            self->unkDD4 = 0;
        }
    }
}
