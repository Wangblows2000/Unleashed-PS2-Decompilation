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
struct C_008621F8 {
    f32 x, y, z;
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8& o);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* d, const C_008621F8* s);
inline C_008621F8::C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
extern "C" u8* func_00164070(void* s);
class DV : public C_008621F8 { public: DV(); };
extern "C" DV func_008D0AE0(void* a, void* b);
extern "C" C_008621F8 func_008CF260(void* a, const C_008621F8& b);
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008E4F30(const C_008621F8& a, f32 f);
extern "C" f32 func_001F93A0(C_008621F8 v);
extern "C" void func_008E2E80(void* o, s32 a);
extern "C" C_008621F8 D_007C2DD0;
extern "C" u32 D_0093DE88[];
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmSpinnerBase_CStateFindMoveJump_vfunc04_ENM_DAY(u8* self) {
    u8* p = func_00164070(self);
    if (*(s32*)(p + 0x9DC) == 0) {
        func_001620C0(p + 0xA24, CO_008D2510_008D3660(D_0093DE88[*(s32*)(p + 0x9E0)]), 0.0f);
    }
    *(s32*)(self + 0x8C) = 0;
    *(f32*)(self + 0x80) = *(f32*)(p + 0xA08);
    func_008CF260(self + 0x70, *(C_008621F8*)(p + 0xAD0));
    *(s32*)(self + 0xC4) = 0;
    func_008CF260(self + 0xA0, *(C_008621F8*)(p + 0x520));
    f32 t = func_001F93A0(func_008D0AE0(self + 0x70, self + 0xA0)) / *(f32*)(self + 0x80);
    *(f32*)(self + 0xC0) = t / 0.016666668f;
    func_008CF260(self + 0xB0, func_008D0870(func_008E4F30(func_008D0870(*(C_008621F8*)(self + 0xA0), *(C_008621F8*)(self + 0x70)), 2.0f), C_008621F8(0.0f, *(f32*)(p + 0xA04), 0.0f)));
    func_008CF260(p + 0xAB0, D_007C2DD0);
    func_008E2E80(p, 2);
}
