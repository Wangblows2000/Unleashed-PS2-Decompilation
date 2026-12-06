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
struct W21EBase { u8 unk0[0x1C]; };
struct W21E : W21EBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27(s32 a, s32 b, s32 c, f32 f);
    u8 pad20[0x9D8 - 0x20];
    s32 unk9D8;
    u8 pad9DC[0xAB8 - 0x9DC];
    s32 unkAB8;
    u8 padABC[0xB00 - 0xABC];
    u8 unkB00[16];
    u8 padB10[0xB84 - 0xB10];
    s32 unkB84;
    u8 padB88[0xC38 - 0xB88];
    u8 unkC38[16];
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
extern u32 D_0093FAA8[];
extern u32 D_0093FA78[];
extern f32 D_0087082C;
extern "C" W21E* func_00164070();
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmEggFighterShield_CStateIdle_vfunc04_ENM_DAY() {
    W21E* e = func_00164070();
    CVector_ENM_DAY t(e->unkB00, D_007C2DD0);
    if (e->unkB84) {
        func_001620C0(e->unkC38, CO_008D2510_008D3660(D_0093FAA8[0]), 0.0f);
    } else if (e->unk9D8 && !e->unkAB8) {
        func_001620C0(e->unkC38, CO_008D2510_008D3660(D_0093FA78[0]), 0.0f);
    } else {
        e->unk_v27(e->unkAB8 ? 0x11 : 7, 1, 0, D_0087082C);
    }
}
