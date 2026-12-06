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
    template <class Y> UnkSharedPtr(const Y& r) : px(r.px), pn(r.pn) {}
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
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY;
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q8ECDC0 { f32 x, y, z, w; Q8ECDC0() {} Q8ECDC0(const Q8ECDC0& o) { x = o.x; y = o.y; z = o.z; w = o.w; } Q8ECDC0& operator=(const Q8ECDC0& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct M8ECDC0 { f32 m[16]; M8ECDC0() {} M8ECDC0(const M8ECDC0& o) { func_001FA490(this, &o); } M8ECDC0& operator=(const M8ECDC0& o) { func_001FA490(this, &o); return *this; } };
extern "C" {
M8ECDC0 func_001FA1B0(const Q8ECDC0& q);
M8ECDC0 func_001FA410(const CVector_ENM_DAY& v);
M8ECDC0 func_001FA500(const M8ECDC0& a, const M8ECDC0& b);
}
inline M8ECDC0 operator*(const M8ECDC0& a, const M8ECDC0& b) { return func_001FA500(a, b); }
struct XM8ECDC0 { M8ECDC0 m; XM8ECDC0(const Q8ECDC0& q, const CVector_ENM_DAY& v) : m(func_001FA410(v) * func_001FA1B0(q)) {} };
struct XF8ECDC0 {
    Q8ECDC0 q;
    CVector_ENM_DAY v;
    XM8ECDC0 m;
    XF8ECDC0(const Q8ECDC0& a, const CVector_ENM_DAY& b) : q(a), v(b), m(q, v) {}
    XF8ECDC0& operator=(const XF8ECDC0& o) { q = o.q; func_008CF260(&v, o.v); m.m = o.m.m; return *this; }
};
class CC_002DAA20 {
public:
    XF8ECDC0 xf;
    CVector_ENM_DAY v60;
    CVector_ENM_DAY v70;
    s32 w80;
    f32 f84;
    f32 f88;
    s32 w8C, w90, w94;
    u8 pad98[0x10];
    CC_002DAA20();
};
class CC_008EF260 {
public:
    char pad[0x6C0];
    CC_008EF260(const CC_002DAA20& p);
    void* operator new(unsigned int n);
};
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(void* s); ~CO_008D2510_008D3660(); };
struct F3 { f32 v[3]; };
struct W3 { F3 v; W3(const F3& a) : v(a) {} };
struct A3C { u8 pad[0x1C]; f32 f1C; f32 f20; u8 pad24[4]; s32 i28; u8 pad2C[0x48 - 0x2C]; f32 f48; f32 f4C; u8 pad50[4]; f32 f54; f32 f58; f32 f5C; f32 f60; };
struct Mgr { u8 pad[0x34]; s32 i34; };
struct O8ECDC0 {
    u8 pad0[0xD0];
    void* pD0;
    u8 padD4[0x4D0 - 0xD4];
    u8 m4D0[0x50];
    CVector_ENM_DAY v520;
    Q8ECDC0 q530;
    u8 pad540[0x9D8 - 0x540];
    f32 f9D8, f9DC, f9E0;
    u8 m9E4[0xA3C - 0x9E4];
    A3C* pA3C;
    u32 iA40;
    u8 padA44[0xA5C - 0xA44];
    u8 bA5C;
};
struct St8ECDC0 { u8 pad[0x5C]; f32 f5C; f32 f60; s32 i64; u32 i68; };
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_009486E0[];
extern s32 D_008713BC;
extern Mgr* D_00872F48;
extern void* const D_0093EDC0[];
extern void* const D_0093EDB0[];
extern void* const D_0093EDD0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000D6BD0(unsigned int n);
O8ECDC0* func_00164070(void* st);
void func_00214DA0(void* p, M8ECDC0* m);
CVector_ENM_DAY func_008D5DE0(const M8ECDC0& m, const CVector_ENM_DAY& v);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& w);
M8ECDC0 func_001F8A30(const Q8ECDC0& q);
CVector_ENM_DAY func_001F9C80(const void* m);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 f);
void func_001F9D70(void* m, const CVector_ENM_DAY& v);
void func_001FA090(void* m, f32 a, f32 b, f32 c);
s32 func_002AF780(void* e, s32 id, void* m, s32 b, s32 c);
F3 func_001F97A0(const CVector_ENM_DAY& v);
s32 func_002C5D30(s32 id, W3 v, s32 a, s32 b, f32 f);
u8 func_00278970(void* o, f32 a, f32 b, f32 c);
f32 func_001640A0(void* st);
f32 func_001EC4E0(f32 v);
UnkSharedPtr func_001620C0(void* sm, const CO_008D2510_008D3660& s, f32 t);
}
inline void* CC_008EF260::operator new(unsigned int n) { return func_000D6BD0(n); }
inline void* GetEff() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_009486E0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void EnmMoleCannon_CStateAttack_vfunc05_ENM_DAY(St8ECDC0* st) {
    O8ECDC0* o = func_00164070(st);
    if (st->i64 == 0) {
        CC_002DAA20 p;
        Q8ECDC0 q(o->q530);
        CVector_ENM_DAY pos(o->v520);
        M8ECDC0 mm;
        func_00214DA0(o->pD0, &mm);
        CVector_ENM_DAY off(0.0f, o->pA3C->f54, o->pA3C->f58);
        M8ECDC0 rot = func_001FA1B0(q);
        func_008CF260(&off, func_008D5DE0(rot, off));
        func_001F92E0(&pos, off);
        f32 sc = o->pA3C->f60;
        M8ECDC0 m(rot);
        CVector_ENM_DAY fx(pos);
        func_001F92E0(&fx, func_008CF250(func_001F9C80(&func_001F8A30(q)), o->pA3C->f5C));
        func_001F9D70(&m, fx);
        func_001FA090(&m, sc, sc, sc);
        func_002AF780(GetEff(), 0x72, &m, 0, 1);
        p.xf = XF8ECDC0(q, pos);
        func_008CF260(&p.v60, func_008CF250(func_001F9C80(o->m4D0), st->f5C));
        p.f84 = o->pA3C->f4C;
        p.f88 = o->pA3C->f48;
        new CC_008EF260(p);
        if (o->bA5C == 0) {
            if (D_008713BC != 0 && D_00872F48->i34 == 0) {
                func_002C5D30(0x23AAE, func_001F97A0(o->v520), 0, 0, 0.0f);
            }
        }
        st->f60 = 0.0f;
        o->bA5C++;
        st->i64 = 1;
    }
    u8 r = func_00278970(o, o->f9D8, o->f9DC, o->f9E0);
    if (o->iA40 == r) {
        o->bA5C = 0;
        func_001620C0(o->m9E4, CO_008D2510_008D3660(D_0093EDC0[0]), 0.0f);
    } else if (st->i64 != 0) {
        st->f60 = st->f60 + func_001EC4E0(func_001640A0(st));
        if (++st->i68 > 2) {
            A3C* a = o->pA3C;
            if (o->bA5C >= a->i28) {
                if (st->f60 >= a->f1C) {
                    o->bA5C = 0;
                    func_001620C0(o->m9E4, CO_008D2510_008D3660(D_0093EDB0[0]), 0.0f);
                }
            } else {
                if (st->f60 >= a->f20) func_001620C0(o->m9E4, CO_008D2510_008D3660(D_0093EDD0[0]), 0.0f);
            }
        }
    }
}
