// Family template: owner e = func_00164070() (vptr at +0x1C); if (e->unkA98 && self->unk60 == 0) { func_008F2D70(e, 1); e->v26(@N0@, 1.0f, 0, 0); self->unk60 = 1; }
// else if (self->unk60 != 0 && e->v28()) fire func_001620C0(e + 0xC38, CO_008D2510_008D3660(func_008F0260(e->unk9D4)), 0.0f) (shared_ptr result discarded).
// Roles UNKNOWN (TENTATIVE).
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
    void* get() const { return px; }
};
#endif
struct CO_008D2510_008D3660 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_008D2510_008D3660(u32 a);
    ~CO_008D2510_008D3660();
};
struct W21OwnerB {
    u8 unk0[0x1C];
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(s32 a, f32 f, s32 b, s32 c); virtual void v27();
    virtual s32 v28();
    u8 unk20[0x9D4 - 0x20];
    u32 unk9D4;
    u8 unk9D8[0xA98 - 0x9D8];
    s32 unkA98;
    u8 unkA9C[0xC38 - 0xA9C];
    u8 unkC38[16];
};
struct W21SelfB { u8 unk0[0x60]; s32 unk60; };
extern "C" W21OwnerB* func_00164070();
extern "C" void func_008F2D70(void* e, s32 a);
extern "C" u32 func_008F0260(u32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void func_@SELF@(W21SelfB* self) {
    W21OwnerB* e = func_00164070();
    if (e->unkA98 && self->unk60 == 0) {
        func_008F2D70(e, 1);
        e->v26(@N0@, 1.0f, 0, 0);
        self->unk60 = 1;
    } else if (self->unk60 != 0) {
        if (e->v28()) {
            func_001620C0(e->unkC38, CO_008D2510_008D3660(func_008F0260(e->unk9D4)), 0.0f);
        }
    }
}
