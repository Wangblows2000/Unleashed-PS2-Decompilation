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
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct W21E {
    u8 unk0[0x9DC];
    s32 unk9DC;
    s32 unk9E0;
    f32 unk9E4;
    u8 pad9E8[0x9FC - 0x9E8];
    f32 unk9FC;
    u8 padA00[0xA24 - 0xA00];
    u8 unkA24[16];
    u8 padA34[0xA98 - 0xA34];
    s32 unkA98;
    u8 padA9C[0xAB0 - 0xA9C];
    u8 unkAB0[16];
    u8 padAC0[0xAD0 - 0xAC0];
    u8 unkAD0[16];
};
struct W21Self {
    u8 unk0[0x70];
    u8 unk70[16];
    f32 unk80;
    u8 pad84[4];
    f32 unk88;
    s32 unk8C;
    s32 unk90;
};
struct CC_008CF260 {
    u32 unk0, unk4, unk8;
    CC_008CF260(void* a, const void* b);
};
struct CVector_ENM_DAY : CC_008CF260 {
    virtual void unk_v0();
    CVector_ENM_DAY(void* a, const void* b) : CC_008CF260(a, b) {}
};
extern u8 D_007C2DD0[];
extern u32 D_0093DE88[];
extern "C" W21E* func_00164070();
extern "C" void func_008E2E80(void* e, s32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmSpinnerBase_CStateFindMoveLinear_vfunc04_ENM_DAY(W21Self* self) {
    W21E* e = func_00164070();
    if (!e->unk9DC) {
        func_001620C0(e->unkA24, CO_008D2510_008D3660(D_0093DE88[e->unk9E0]), 0.0f);
    }
    self->unk8C = 0;
    self->unk80 = e->unk9E4;
    CVector_ENM_DAY t1(self->unk70, e->unkAD0);
    self->unk88 = self->unk80;
    self->unk90 = 0;
    f32 a = e->unk9FC;
    if (a == 90.0f || a == 270.0f) {
        self->unk90 = 1;
    }
    CVector_ENM_DAY t2(e->unkAB0, D_007C2DD0);
    e->unkA98 = 0;
    func_008E2E80(e, 2);
}
