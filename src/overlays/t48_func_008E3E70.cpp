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
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
    bool operator!=(const CVector_ENM_DAY& o) const { return x != o.x || y != o.y || z != o.z; }
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct Q4 {
    f32 x, y, z, w;
    Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct M4 { u8 b[0x40]; };
struct Obj {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    Q4 unk530;
    u8 pad540[0x548 - 0x540];
    s32 unk548;
    u8 pad54C[0xA24 - 0x54C];
    u8 unkA24[0xAB0 - 0xA24];
    CVector_ENM_DAY unkAB0;
    CVector_ENM_DAY unkAC0;
    u8 padAD0[0xB00 - 0xAD0];
    s32 unkB00;
};
class O8E3E70 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual s32 v10(CVector_ENM_DAY* a, CVector_ENM_DAY* b);
    u8 pad4[0x60 - 0x4];
    CVector_ENM_DAY unk60;
    u8 pad70[0x80 - 0x70];
    f32 unk80;
    f32 unk84;
    f32 unk88;
    s32 unk8C;
    s32 unk90;
    u8 pad94[0xA0 - 0x94];
    CVector_ENM_DAY unkA0;
};
extern "C" Obj* func_00164070(void* s);
extern "C" CVector_ENM_DAY D_007C2DD0;
extern "C" CVector_ENM_DAY D_0093DDF0;
extern "C" CVector_ENM_DAY D_0093DE00;
extern "C" u32 D_0093DE40[];
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008CF260(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& a, f32 f);
extern "C" void Vec3_Normalize(CVector_ENM_DAY* v);
extern "C" s32 func_00279020(Obj* o, CVector_ENM_DAY* v);
extern "C" s32 func_00279060(Obj* o, s32 a, s32 b, s32 c);
extern "C" Q4 func_001F8AC0(const CVector_ENM_DAY& axis, s32 a);
extern "C" void func_00278BB0(Obj* o, Q4* q);
extern "C" M4 func_001F8A30(const Q4& q);
extern "C" CVector_ENM_DAY func_008D5DE0(const M4& m, const CVector_ENM_DAY& v);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" f32 func_001640A0(O8E3E70* self);
extern "C" f32 func_001EC4E0(f32 f);
inline void Rot(Obj* o) {
    func_00278BB0(o, &func_001F8AC0(D_0093DDF0, o->unk548));
    func_008CF260(o->unkAC0, func_008D5DE0(func_001F8A30(o->unk530), D_0093DE00));
}
extern "C" void EnmSpinnerBase_CStateMove2Points_vfunc05_ENM_DAY(O8E3E70* self) {
    Obj* o = func_00164070(self);
    func_008CF260(self->unk60, func_008D0AE0(self->unkA0, o->unk520));
    Vec3_Normalize(&self->unk60);
    s32 r = func_00279020(o, &self->unk60);
    s32 n = (s32)(self->unk88 * (f32)o->unkB00);
    if (self->unk60 != D_007C2DD0 && !self->unk90) {
        o->unk548 += func_00279060(o, o->unk548, r, n);
    }
    Rot(o);
    CVector_ENM_DAY t(D_007C2DD0);
    if (self->v10(&self->unkA0, &t)) {
        if (self->unk84 <= 0.0f) {
            func_001620C0(o->unkA24, CO_008D2510_008D3660(D_0093DE40[0]), 0.0f);
        }
        self->unk84 = self->unk84 - func_001EC4E0(func_001640A0(self));
        self->unk8C = 1;
    }
    func_008CF260(o->unkAB0, self->unk8C ? t : func_008CF250(self->unk60, self->unk80));
}
