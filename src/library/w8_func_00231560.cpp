// o->m10 = this->m114 (boost::shared_ptr assignment inlined); o->unk18 = this->unk11C; o->unk1C = this->unk120; func_001FA490(o + 0x20, func_00238EF0(this->unk124)); o->unk60 = func_00238FD0(this->unk124).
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
    u8 unk0[0x114];
    UnkSharedPtr m114;
    u32 unk11C;
    u32 unk120;
    u32 unk124;
};
struct W8Obj {
    u8 unk0[0x10];
    UnkSharedPtr m10;
    u32 unk18;
    u32 unk1C;
    u8 unk20[0x40];
    u32 unk60;
};
extern "C" u32 func_00238EF0(u32 a);
extern "C" void func_001FA490(void* p, u32 a);
extern "C" u32 func_00238FD0(u32 a);
extern "C" void func_00231560(W8Self* self, W8Obj* o) {
    o->m10 = self->m114;
    o->unk18 = self->unk11C;
    o->unk1C = self->unk120;
    func_001FA490(o->unk20, func_00238EF0(self->unk124));
    o->unk60 = func_00238FD0(self->unk124);
}
