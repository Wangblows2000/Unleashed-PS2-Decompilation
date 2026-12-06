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
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct W21OwnerC {
    u8 unk0[0x520];
    u8 unk520[0x28];
    s32 unk548;
    u8 unk54C[0xBA0 - 0x54C];
    u8 unkBA0[0x98];
    u8 unkC38[16];
};
struct W21SelfC { u8 unk0[0x5C]; f32 unk5C; };
extern u32 D_0093FA38[];
extern "C" W21OwnerC* func_00164070();
extern "C" CVector_ENM_DAY func_008D0AE0(void* a, void* b);
extern "C" s32 func_00279020(void* e, void* v);
extern "C" s32 func_00279060(void* e, s32 a, s32 b, s32 lim);
extern "C" void func_008F3430(void* e);
extern "C" f32 func_001640A0(void* p);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmEggFighterSword_CStateGuard_vfunc05_ENM_DAY(W21SelfC* self) {
    W21OwnerC* e = func_00164070();
    CVector_ENM_DAY v = func_008D0AE0(e->unkBA0, e->unk520);
    e->unk548 += func_00279060(e, e->unk548, func_00279020(e, &v), 0x8000);
    func_008F3430(e);
    self->unk5C = self->unk5C - func_001EC4E0(func_001640A0(self));
    if (self->unk5C <= 0.0f) {
        func_001620C0(e->unkC38, CO_008D2510_008D3660(D_0093FA38[0]), 0.0f);
    }
}
