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
struct W21Dst { u8 unk0[0x10]; UnkSharedPtr sp; };
struct W21Tmp { u8 pad[0x48]; };
struct W21S { u8 pad[0x120]; void* unk120; };
struct W21T { u8 pad[0x114]; u32 unk114; u32 unk118; u32 unk11C; u8 pad2[0x130 - 0x120]; f32 unk130; u32 unk134; };
extern "C" u32 func_00238EF0(void* a);
extern "C" s32 func_00238FD0(void* a);
extern "C" void func_001FA490(void* p, u32 s);
extern "C" UnkSharedPtr std_exception_Destruct7(void* a, u32 b, f32 c, u32 d, const W21Tmp& e, s32 f);
extern "C" void func_0022EF80(W21T* self, W21Dst* dst) {
    void* o = *(void**)((u8*)self + 0x120);
    W21Tmp t;
    func_001FA490(&t, func_00238EF0(o));
    dst->sp = std_exception_Destruct7((u8*)self + 0x114, self->unk11C, self->unk130, self->unk134, t, func_00238FD0(o));
}
