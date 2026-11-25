// if (on) func_0016EB80(this, this->unk4D4, 1); else { func_0016EB80(this, this->unk4B4, 1); this->m360.reset(); } this->flag380 = on; func_001856E0(this, 14). boost::shared_ptr reset via swap with an empty temporary.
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
struct W8Self {
    u8 unk0[0x360];
    UnkSharedPtr m360;
    u8 pad[0x380 - 0x368];
    u8 unk380;
    u8 pad2[0x4B4 - 0x381];
    UnkSharedPtr unk4B4;
    u8 pad3[0x4D4 - 0x4BC];
    UnkSharedPtr unk4D4;
};
extern "C" void func_0016EB80(W8Self* self, const UnkSharedPtr& sp, s32 notify);
extern "C" void func_001856E0(W8Self* self, s32 n);
extern "C" void func_00184850(W8Self* self, s32 on) {
    if (on) {
        func_0016EB80(self, self->unk4D4, 1);
    } else {
        func_0016EB80(self, self->unk4B4, 1);
        self->m360.reset();
    }
    self->unk380 = on;
    func_001856E0(self, 14);
}
