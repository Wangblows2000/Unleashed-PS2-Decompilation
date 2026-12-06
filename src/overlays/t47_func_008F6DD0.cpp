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
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
extern "C" {
extern u32 D_0093FA98[];
extern u32 D_0093FAB8[];
u8* func_00164070(void* p);
CVector_ENM_DAY func_008D0AE0(const void* a, const void* b);
s32 func_00279020(void* o, CVector_ENM_DAY* v);
s32 func_00279060(void* o, s32 a, s32 b, s32 c);
void func_008F3430(void* o);
s32 func_008F2160(void* o, void* p, f32 f);
void Vec3_Normalize(CVector_ENM_DAY* v);
CVector_ENM_DAY func_008CF260(void* d, const void* s);
s32 func_008F2350(void* o);
s32 func_008F24D0(void* o);
void func_008F2FF0(void* o, s32 a, f32 b, f32 c);
UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
}
struct K8F6DD0 { u8 pad[0x28]; s32 i28; f32 f2C, f30; };
struct O8F6DD0 {
    u8 pad0[0x520];
    u8 v520[0x548 - 0x520];
    s32 i548;
    u8 pad54C[0x99C - 0x54C];
    u8 v99C[0xA04 - 0x99C];
    f32 fA04;
    u8 padA08[0xAF0 - 0xA08];
    u8 vAF0[0xB00 - 0xAF0];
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
    u8 vB90[0x10];
    u8 vBA0[0xC34 - 0xBA0];
    K8F6DD0* kC34;
    u8 vC38[4];
};
struct A8F6DD0 { u8 pad[0x5C]; f32 f5C; u8 pad60[0x80 - 0x60]; s32 i80; };
extern "C" void EnmEggFighterNormal_CStateChase_vfunc05_ENM_DAY(A8F6DD0* arg) {
    O8F6DD0* o = (O8F6DD0*)func_00164070(arg);
    CVector_ENM_DAY v = func_008D0AE0(o->vBA0, o->v520);
    s32 r = func_00279020(o, &v);
    s32 d = func_00279060(o, o->i548, r, o->kC34->i28);
    o->i548 = o->i548 + d;
    func_008F3430(o);
    if (arg->i80 != 0) {
        o->fB00 = o->fB10 * arg->f5C;
        o->fB08 = o->fB18 * arg->f5C;
    } else {
        Vec3_Normalize(&v);
        o->fB00 = v.x * arg->f5C;
        o->fB08 = v.z * arg->f5C;
    }
    if (func_008F2160(o, o->vAF0, o->fA04)) {
        if (o->iB84 == 0) {
            o->iB84 = 1;
            func_008CF260(o->vB90, o->v520);
            func_001620C0(o->vC38, CO_008D2510_008D3660(D_0093FA98[0]), 0.0f);
        }
    } else if (func_008F2350(o) && func_008F24D0(o)) {
        func_001620C0(o->vC38, CO_008D2510_008D3660(D_0093FAB8[0]), 0.0f);
    }
    func_008F2FF0(o, 0, o->kC34->f2C, o->kC34->f30);
}
