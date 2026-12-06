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
class CVector_ENM_DAY;
extern "C" void func_001F94C0(CVector_ENM_DAY* v);
extern "C" void func_001F9760(CVector_ENM_DAY* v, const CVector_ENM_DAY* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(const CVector_ENM_DAY& s) { func_001F9760(this, &s); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q8F72B0 { f32 v[4]; };
struct M8F72B0 { f32 m[16]; };
extern "C" {
extern u32 D_0093FA38[];
extern u8 D_0093FB50[];
extern u8 D_0093FB60[];
extern u8 D_007C2DD0[];
u8* func_00164070(void* p);
CVector_ENM_DAY func_008D0AE0(CVector_ENM_DAY a, const void* b);
s32 func_00279020(void* o, CVector_ENM_DAY* v);
s32 func_00279060(void* o, s32 a, s32 b, s32 c);
Q8F72B0 func_001F8AC0(const void* p, s32 a);
void func_00278BB0(void* o, const Q8F72B0& q);
M8F72B0 func_001F8A30(const void* p);
CVector_ENM_DAY func_008D5DE0(const M8F72B0& m, const void* p);
s32 func_008F2160(void* o, void* p, f32 f);
void Vec3_Normalize(CVector_ENM_DAY* v);
CVector_ENM_DAY func_008CF260(void* d, const CVector_ENM_DAY& s);
void func_008F2FF0(void* o, s32 a, f32 b, f32 c);
UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
}
struct K8F72B0 { u8 pad[0x28]; s32 i28; u8 pad2[0x34 - 0x2C]; f32 f34, f38; };
struct O8F72B0 {
    u8 pad0[0x520];
    u8 v520[0x10];
    u8 v530[0x548 - 0x530];
    s32 i548;
    u8 pad54C[0xAF0 - 0x54C];
    CVector_ENM_DAY vAF0;
    f32 fB00;
    u8 padB04[4];
    f32 fB08;
    u8 padB0C[4];
    f32 fB10;
    u8 padB14[4];
    f32 fB18;
    u8 padB1C[0xB84 - 0xB1C];
    s32 iB84;
    u8 padB88[0xB90 - 0xB88];
    u8 vB90[0xC34 - 0xB90];
    K8F72B0* kC34;
    u8 vC38[4];
};
struct A8F72B0 { u8 pad[0x5C]; f32 f5C; s32 i60; };
extern "C" void EnmEggFighterNormal_CStateReturn_vfunc05_ENM_DAY(A8F72B0* arg) {
    O8F72B0* o = (O8F72B0*)func_00164070(arg);
    CVector_ENM_DAY v;
    CVector_ENM_DAY u;
    func_008CF260(&v, func_008D0AE0(o->vAF0, o->v520));
    v.y = 0.0f;
    s32 r = func_00279020(o, &v);
    o->i548 += func_00279060(o, o->i548, r, o->kC34->i28);
    func_00278BB0(o, func_001F8AC0(D_0093FB50, o->i548));
    func_008CF260(&o->fB10, func_008D5DE0(func_001F8A30(o->v530), D_0093FB60));
    if (arg->i60 != 0) {
        o->fB00 = o->fB10 * arg->f5C;
        o->fB08 = o->fB18 * arg->f5C;
    } else {
        Vec3_Normalize(&v);
        o->fB00 = v.x * arg->f5C;
        o->fB08 = v.z * arg->f5C;
    }
    if (!func_008F2160(o, &o->vAF0, 0.099999994f)) {
        o->iB84 = 0;
        func_008CF260(o->vB90, *(const CVector_ENM_DAY*)D_007C2DD0);
        func_001620C0(o->vC38, CO_008D2510_008D3660(D_0093FA38[0]), 0.0f);
    }
    func_008F2FF0(o, 1, o->kC34->f34, o->kC34->f38);
}
