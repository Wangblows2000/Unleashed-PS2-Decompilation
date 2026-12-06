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
    CVector_ENM_DAY();
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* d);
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct Q { f32 v[4]; };
struct M { f32 m[16]; };
extern "C" u8* func_00164070(void* s);
extern "C" CVector_ENM_DAY func_008D0AE0(CVector_ENM_DAY a, void* b);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" s32 func_00279020(void* o, CVector_ENM_DAY* v);
extern "C" s32 func_00279060(void* o, s32 a, s32 b, s32 c);
extern "C" Q func_001F8AC0(void* d, s32 a);
extern "C" void func_00278BB0(void* o, const Q& q);
extern "C" M func_001F8A30(void* a);
extern "C" CVector_ENM_DAY func_008D5DE0(const M& m, void* d);
extern "C" s32 func_008F2160(void* o, void* p, f32 f);
extern "C" u8 D_0093FB50[];
extern "C" u8 D_0093FB60[];
extern "C" CVector_ENM_DAY D_007C2DD0;
extern "C" u32 D_0093FA38[];
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void func_008F2FF0(void* o, s32 f, f32 a, f32 b);
extern "C" void EnmEggFighterSword_CStateReturn_vfunc05_ENM_DAY(u8* self) {
    u8* p = func_00164070(self);
    CVector_ENM_DAY v;
    func_008CF260(&v, func_008D0AE0(*(CVector_ENM_DAY*)(p + 0xAF0), p + 0x520));
    *(s32*)(p + 0x548) += func_00279060(p, *(s32*)(p + 0x548), func_00279020(p, &v), *(s32*)(*(u8**)(p + 0xC34) + 0x28));
    func_00278BB0(p, func_001F8AC0(D_0093FB50, *(s32*)(p + 0x548)));
    func_008CF260(p + 0xB10, func_008D5DE0(func_001F8A30(p + 0x530), D_0093FB60));
    *(f32*)(p + 0xB00) = *(f32*)(p + 0xB10) * *(f32*)(self + 0x5C);
    *(f32*)(p + 0xB08) = *(f32*)(p + 0xB18) * *(f32*)(self + 0x5C);
    if (!func_008F2160(p, p + 0xAF0, 0.59999996f)) {
        *(s32*)(p + 0xB84) = 0;
        func_008CF260(p + 0xB90, D_007C2DD0);
        func_001620C0(p + 0xC38, CO_008D2510_008D3660(D_0093FA38[0]), 0.0f);
    }
    func_008F2FF0(p, 1, *(f32*)(*(u8**)(p + 0xC34) + 0x3C), *(f32*)(*(u8**)(p + 0xC34) + 0x40));
}
