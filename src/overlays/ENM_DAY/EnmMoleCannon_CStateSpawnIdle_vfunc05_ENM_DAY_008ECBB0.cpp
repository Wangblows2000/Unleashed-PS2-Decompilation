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
struct W21P { u8 unk0[0x18]; f32 unk18; };
struct W21E {
    u8 unk0[0x9D8];
    f32 unk9D8;
    f32 unk9DC;
    f32 unk9E0;
    u8 unk9E4[16];
    u8 pad9F4[0xA3C - 0x9F4];
    W21P* unkA3C;
    s32 unkA40;
};
struct W21Self { u8 unk0[0x5C]; f32 unk5C; };
extern u32 D_0093EDC0[];
extern u32 D_0093EDD0[];
extern "C" W21E* func_00164070();
extern "C" f32 func_001640A0(void* p);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" s32 func_00278970(void* e, f32 a, f32 b, f32 c);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmMoleCannon_CStateSpawnIdle_vfunc05_ENM_DAY(W21Self* self) {
    W21E* e = func_00164070();
    self->unk5C += func_001EC4E0(func_001640A0(self));
    if (e->unkA40 == 0 && !(u8)func_00278970(e, e->unk9D8, e->unk9DC, e->unk9E0)) {
        func_001620C0(e->unk9E4, CO_008D2510_008D3660(D_0093EDC0[0]), 0.0f);
    } else if (self->unk5C >= e->unkA3C->unk18) {
        func_001620C0(e->unk9E4, CO_008D2510_008D3660(D_0093EDD0[0]), 0.0f);
    }
}
