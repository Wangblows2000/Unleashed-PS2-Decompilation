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
// e = func_00164070(); func_0098C3B0(e); e->fA84 += func_001640A0(self); if (e->u32BE8 == 1) { discarded-shared_ptr func_001620C0(e + 0xA88, CO(D_009A5060[0]), 0.0f); func_009862B0(e, 0); }
struct CO_00990B00_00991A50 { u32 unk0, unk4, unk8; CO_00990B00_00991A50(u32 a); ~CO_00990B00_00991A50(); };
struct W21E {
    u8 unk0[0xA84];
    f32 unkA84;
    u8 pad[0xBE8 - 0xA88];
    s32 unkBE8;
};
extern u32 D_009A5060[];
extern "C" W21E* func_00164070();
extern "C" void func_0098C3B0(void* e);
extern "C" f32 func_001640A0(void* p);
extern "C" void func_009862B0(void* e, s32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00990B00_00991A50& a, f32 f);
extern "C" void BossMoray_CStateDrop_vfunc05_MORAY(void* self) {
    W21E* e = func_00164070();
    func_0098C3B0(e);
    e->unkA84 += func_001640A0(self);
    if (e->unkBE8 == 1) {
        func_001620C0((u8*)e + 0xA88, CO_00990B00_00991A50(D_009A5060[0]), 0.0f);
        func_009862B0(e, 0);
    }
}
