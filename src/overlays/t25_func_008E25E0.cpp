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
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct T8E25E0 { f32 t; s32 n; T8E25E0() : t(0), n(0) {} };
extern "C" s32 func_00164710(void* p);
extern "C" void func_008E2C00(void* o);
extern "C" void func_00161D50(void* p, T8E25E0* t);
extern "C" s32 func_008E2D10(void* o, f32 f);
extern "C" void func_008E2CB0(void* o);
extern "C" void func_00279180(void* o);
extern "C" void func_00417580(void* o);
extern "C" void func_0023B010(void* o, void* p);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" void func_00388EA0(void* a, void* b);
extern "C" void func_008E3020(void* o);
extern "C" u32 D_0093DE18[];
extern "C" u32 D_0093DE80[];
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" UnkSharedPtr func_00162B50(void* p, const CO_008D2510_008D3660& a, f32 f, s32 b);
extern "C" void func_008E25E0(u8* self, f32 dt) {
    if (func_00164710(self + 0xA24)) {
        func_001620C0(self + 0xA24, CO_008D2510_008D3660(D_0093DE18[0]), 0.0f);
        func_008E2C00(self);
    }
    *(s32*)(self + 0xA7C) += dt;
    T8E25E0 t;
    t.t = dt;
    t.n = *(s32*)(self + 0xA7C);
    func_00161D50(self + 0xA24, &t);
    if (func_008E2D10(self, dt)) {
        func_00162B50(self + 0xA24, CO_008D2510_008D3660(D_0093DE80[0]), 0.0f, 0);
    }
    func_008E2CB0(self);
    func_00279180(self);
    func_00417580(self);
    func_0023B010(self, self + 0x4D0);
    func_001F9D00(self + 0x4D0);
    func_00388EA0(self + 0xB0C, self + 0x520);
    func_008E3020(self);
}
