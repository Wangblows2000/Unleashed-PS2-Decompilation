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
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
extern "C" u8* func_00164070(void* s);
extern "C" f32 func_001640A0(void* s);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" CVector_ENM_DAY func_008D0AE0(void* a, void* b);
extern "C" void Vec3_Normalize(CVector_ENM_DAY* v);
extern "C" s32 func_00279020(void* o, CVector_ENM_DAY* v);
extern "C" s32 func_009040C0(void* s);
extern "C" void func_008F2D70(void* o, s32 a);
extern "C" s32 func_008F20F0(void* o, const CVector_ENM_DAY& p, f32 f);
extern "C" u32 func_008F0260(s32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
inline u8 Far(u8* self) {
    u8* o = func_00164070(self);
    CVector_ENM_DAY c(*(CVector_ENM_DAY*)(self + 0x60));
    c.y = *(f32*)(o + 0x524);
    return !func_008F20F0(o, c, 0.29999998f);
}
extern "C" void EnmEggFighterSpring_CStateSideSlideAppear_vfunc05_ENM_DAY(u8* self) {
    u8* o = func_00164070(self);
    CVector_ENM_DAY v = func_008D0AE0(self + 0x60, o + 0x520);
    v.y = 0.0f;
    Vec3_Normalize(&v);
    func_00279020(o, &v);
    if (*(s32*)(self + 0x88) == 0) {
        if ((*(s32*)(self + 0x88) = func_009040C0(self)) != 0) {
            func_008F2D70(o, 2);
        }
    }
    if (*(s32*)(self + 0x70) == 0) {
        if (Far(self) != 0) *(s32*)(self + 0x70) = 1;
    }
    if (*(s32*)(self + 0x70)) {
        *(f32*)(self + 0x84) = *(f32*)(self + 0x84) - func_001EC4E0(func_001640A0(self));
        if (*(f32*)(self + 0x84) <= 0.0f) {
            func_001620C0(o + 0xC38, CO_008D2510_008D3660(func_008F0260(*(s32*)(o + 0x9D4))), 0.0f);
        }
    }
    if (*(s32*)(self + 0x88)) *(f32*)(self + 0x5C) = *(f32*)(self + 0x5C) * *(f32*)(self + 0x80);
    *(f32*)(o + 0xB00) = *(s32*)(self + 0x70) ? 0.0f : v.x * *(f32*)(self + 0x5C);
    *(f32*)(o + 0xB08) = *(s32*)(self + 0x70) ? 0.0f : v.z * *(f32*)(self + 0x5C);
}
