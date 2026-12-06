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
struct W21Ev {
    f32 a;
    s32 b;
    W21Ev() : a(0.0f), b(0) {}
};
struct W21Self {
    u8 unk0[0xD0];
    void* unkD0;
    u8 padD4[0x4D0 - 0xD4];
    u8 unk4D0[0x50];
    u8 unk520[0x9EC - 0x520];
    s32 unk9EC;
    u8 pad9F0[0x9F8 - 0x9F0];
    u8 unk9F8[0xA80 - 0x9F8];
    u8 unkA80[16];
};
struct CC_001F9D00 {
    u32 unk0, unk4, unk8;
    CC_001F9D00(const void* b);
};
struct CVector_ENM_DAY : CC_001F9D00 {
    virtual void unk_v0();
    CVector_ENM_DAY(const void* b) : CC_001F9D00(b) {}
};
extern u32 D_0093E788[];
extern u32 D_0093E798[];
extern "C" s32 func_00164710(void* p);
extern "C" void func_008E85F0(void* p);
extern "C" void func_008E86C0(void* p, u32 a);
extern "C" void func_00161D50(void* p, void* q);
extern "C" void func_00279180(void* p);
extern "C" void func_00417580(void* p);
extern "C" void func_00214F30(void* p, void* q);
extern "C" void func_0023B010(void* p, void* q);
extern "C" void func_00388EA0(void* p, void* q);
extern "C" void func_008E8780(void* p);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void func_008E8150(W21Self* self, f32 dt) {
    if (func_00164710(self->unk9F8)) {
        func_008E85F0(self);
        func_008E86C0(self, D_0093E788[0]);
        func_001620C0(self->unk9F8, CO_008D2510_008D3660(D_0093E798[0]), 0.0f);
    }
    self->unk9EC = (s32)((f32)self->unk9EC + dt);
    W21Ev ev;
    ev.a = dt;
    ev.b = self->unk9EC;
    func_00161D50(self->unk9F8, &ev);
    func_00279180(self);
    func_00417580(self);
    if (self->unkD0) {
        func_00214F30(self->unkD0, self->unk520);
    }
    func_0023B010(self, self->unk4D0);
    CVector_ENM_DAY t(self->unk4D0);
    func_00388EA0(self->unkA80, self->unk520);
    func_008E8780(self);
}
