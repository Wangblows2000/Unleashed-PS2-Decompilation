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
struct W21E {
    u8 unk0[0xA00];
    u32 unkA00;
    u8 padA04[0xA20 - 0xA04];
    u8 unkA20[16];
    u8 padA30[0xC34 - 0xA30];
    u32 unkC34;
};
struct W21Self { u8 unk0[0x5C]; u32 unk5C; };
extern u32 D_0097EFF0[];
extern f32 D_00870468;
extern "C" W21E* func_00164070();
extern "C" s32 func_002F9570();
extern "C" s32 func_002F9560();
extern "C" void func_009431F0(void* e, s32 a, s32 b, s32 c, s32 d, f32 f);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
extern "C" void EnmEggTyphoonNight_CStateIdle_vfunc04_ENM_NIGH(W21Self* self) {
    W21E* e = func_00164070();
    u32 v = e->unkA00;
    if (v == 0 || v == 3 || func_002F9570() || func_002F9560()) {
        f32 f = D_00870468;
        self->unk5C = 0;
        func_009431F0(e, 9, 1, 0, 0, f);
    } else {
        u32 g = *(volatile u32*)&D_0097EFF0[0];
        func_001620C0(e->unkA20, CO_008D6760_008D7720(g), 0.0f);
    }
    e->unkC34 = 0;
}
