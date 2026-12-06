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
    u8 unk0[0x9FC];
    f32 unk9FC;
    u8 padA00[0xAB8 - 0xA00];
    s32 unkAB8;
    u8 padABC[0xC38 - 0xABC - 0x0];
    u8 unkC38[16];
    u8 padC48[0xC94 - 0xC48];
    f32 unkC94;
};
extern u32 D_0093FAE0[];
extern u32 D_0093FA88[];
extern "C" W21E* func_00164070();
extern "C" s32 func_00278970(void* e, f32 a, f32 b, f32 c);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmEggFighterShield_CStateIdle_vfunc05_ENM_DAY() {
    W21E* e = func_00164070();
    f32 lim = e->unkAB8 ? 180.0f : 360.0f;
    if (func_00278970(e, e->unk9FC, 1000.0f, lim)) {
        if (e->unkAB8) {
            if (e->unkC94 <= 0.0f) {
                func_001620C0(e->unkC38, CO_008D2510_008D3660(D_0093FAE0[0]), 0.0f);
            }
        } else {
            func_001620C0(e->unkC38, CO_008D2510_008D3660(D_0093FA88[0]), 0.0f);
        }
    }
}
