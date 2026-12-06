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
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(u32 a); ~CO_008D6760_008D7720(); };
struct O939720 {
    u8 p0[0x530]; f32 u530, u534, u538, u53C;
    u8 p1[0xA20 - 0x540]; u8 uA20[0xAC0 - 0xA20];
    f32 uAC0, uAC4, uAC8, uACC;
    u8 p2[0xAE0 - 0xAD0]; s32 uAE0;
    u8 p3[0xC34 - 0xAE4]; s32 uC34;
    u8 p4[0xC84 - 0xC38]; s32 uC84;
};
extern "C" const u32 D_0097E3E8[];
extern "C" O939720* func_00164070(void* s);
extern "C" s32 func_002F9560();
extern "C" s32 func_002F9570();
extern "C" void func_009431F0(O939720* o, f32 f, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 func_00943280(O939720* o, s32 a, s32 b, s32 c);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
extern "C" void EnmEggBlizzardNight_CStateAttack_vfunc04_ENM_NIGH(u8* self) {
    O939720* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    if (func_002F9560()) {
        func_001620C0(o->uA20, CO_008D6760_008D7720(D_0097E3E8[0]), 0.0f);
    } else if (func_002F9570()) {
        func_001620C0(o->uA20, CO_008D6760_008D7720(D_0097E3E8[0]), 0.0f);
    } else {
        o->uAC0 = o->u530;
        o->uAC4 = o->u534;
        o->uAC8 = o->u538;
        o->uACC = o->u53C;
        o->uAE0 = 0;
        func_009431F0(o, 0.2f, 0, 1, 0, 0);
        o->uC84 = func_00943280(o, 0x33EAE, 0, -1);
        o->uC34 = 0;
    }
}
