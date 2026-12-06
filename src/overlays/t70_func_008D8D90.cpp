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
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    template <class Y> UnkSharedPtr(const Y& r) : px(r.px), pn(r.pn) {}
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
typedef CVector_ENM_DAY V;
struct Q8D8D90 { f32 x, y, z, w; Q8D8D90() {} Q8D8D90(const Q8D8D90& o) { x = o.x; y = o.y; z = o.z; w = o.w; } Q8D8D90& operator=(const Q8D8D90& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct M8D8D90 { f32 m[16]; M8D8D90() {} M8D8D90(const M8D8D90& o) { func_001FA490(this, &o); } M8D8D90& operator=(const M8D8D90& o) { func_001FA490(this, &o); return *this; } };
extern "C" {
M8D8D90 func_001FA1B0(const Q8D8D90& q);
M8D8D90 func_001FA410(const V& v);
M8D8D90 func_001FA500(const M8D8D90& a, const M8D8D90& b);
}
inline M8D8D90 operator*(const M8D8D90& a, const M8D8D90& b) { return func_001FA500(a, b); }
struct XM8D8D90 { M8D8D90 m; XM8D8D90(const Q8D8D90& q, const V& v) : m(func_001FA410(v) * func_001FA1B0(q)) {} };
struct XF8D8D90 {
    Q8D8D90 q;
    V v;
    XM8D8D90 m;
    XF8D8D90(const Q8D8D90& a, const V& b) : q(a), v(b), m(q, v) {}
    XF8D8D90& operator=(const XF8D8D90& o) { q = o.q; func_008CF260(&v, o.v); m.m = o.m.m; return *this; }
};
class CC_002DAA20 {
public:
    XF8D8D90 xf;
    V v60;
    V v70;
    s32 w80;
    f32 f84;
    f32 f88;
    s32 w8C, w90, w94;
    u8 pad98[8];
    CC_002DAA20();
};
class CC_008DA2C0 {
public:
    char pad[0xF70];
    CC_008DA2C0(const CC_002DAA20& p);
    void* operator new(unsigned int n);
};
struct P594 { u8 pad[0x110]; f32 f110; };
struct UnkObj9CA0 { u8 pad[0x10]; u8 b10; };
struct SP9CA0 { UnkObj9CA0* px; UnkSharedCount pn; };
class O {
public:
    char p0[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual s32 v28();
    u8 m20[0x4B0];
    M8D8D90 m4D0;
    u8 pad510[0x10];
    V v520;
    Q8D8D90 q530;
    u8 pad540[0x594 - 0x540];
    P594* p594;
    u8 pad598[0xA24 - 0x598];
    s32 uA24;
    u8 padA28[0xA34 - 0xA28];
    void* pA34;
    s32 uA38;
    s32 uA3C;
    s32 uA40;
    u8 padA44[0xAC0 - 0xA44];
    V vAC0;
    u8 padAD0[0xAE4 - 0xAD0];
    s32 uAE4;
    void func_008D7850(); void func_008D7A30(); void func_008D87F0(); void func_008D8A80();
    void func_008D94E0(); void func_008D9810(); void func_008D9BE0();
};
typedef void (O::*PM)();
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948450[];
extern void* D_00872F48;
extern u8 D_0093CF90[];
extern const M8D8D90 D_007C2DE0;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000D6BD0(unsigned int n);
s32 func_002AF780(void* e, s32 id, void* m, s32 b, s32 c);
V func_00212E20(void* p);
SP9CA0 Message_MsgIsPlayerDamaging_ENM_DAY_MakeSharedPtr_ENM_DAY();
s32 func_001ED750(void* p, s32 a, s32 b);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, UnkSharedPtr sp);
void func_008D59F0(O* s, void* p);
void func_008D5D00(O* s, V* p);
V func_001F9C80(const void* m);
Q8D8D90 func_001F8E60(V a, V b, V c);
void func_001F8830(Q8D8D90* a, const Q8D8D90& b);
void func_001FA090(void* m, f32 a, f32 b, f32 c);
void func_001F9D70(void* m, const V& v);
void func_001F9E80(void* m, const Q8D8D90& q);
void func_001F94D0(V* v, f32 f);
void func_001F92E0(V* v, const V& w);
s32 func_002C5D30(s32 id, V* v, s32 a, s32 b, f32 f);
}
inline void* CC_008DA2C0::operator new(unsigned int n) { return func_000D6BD0(n); }
inline void* GetEff() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948450);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
static inline void ChangeState(O* s, s32 st) {
    PM tab[7] = { &O::func_008D7850, &O::func_008D7A30, &O::func_008D87F0, &O::func_008D8A80,
                  &O::func_008D94E0, &O::func_008D9810, &O::func_008D9BE0 };
    s->uA40 = s->uA3C;
    s->uA3C = st;
    s->uA38 = 0;
    (s->*tab[s->uA3C])();
}
extern "C" void func_008D8D90(O* s) {
    Q8D8D90 q(s->q530);
    V pos = func_00212E20(s->pA34);
    SP9CA0 sp = Message_MsgIsPlayerDamaging_ENM_DAY_MakeSharedPtr_ENM_DAY();
    InvokeTargetByIdWithFileLine(s->m20, D_0093CF90, 0x1F1, func_001ED750(D_00872F48, 0, 0), sp);
    func_008D59F0(s, &s->vAC0);
    if (sp.px->b10) {
        ChangeState(s, 2);
        return;
    }
    if (2.0f == s->p594->f110) {
        CC_002DAA20 prm;
        func_008D5D00(s, &pos);
        Q8D8D90 rot = func_001F8E60(V(0.0f, 1.0f, 0.0f), func_001F9C80(&s->m4D0), V(0.0f, 1.0f, 0.0f));
        func_001F8830(&q, rot);
        M8D8D90 m(D_007C2DE0);
        func_001FA090(&m, 3.5f, 3.5f, 3.5f);
        func_001F9D70(&m, pos);
        func_001F9E80(&m, rot);
        s->uAE4 = func_002AF780(GetEff(), 0x61, &m, 0, 1);
        prm.xf = XF8D8D90(rot, pos);
        func_008CF260(&prm.v60, func_001F9C80(&s->m4D0));
        func_001F94D0(&prm.v60, 7.5f);
        func_001F92E0(&prm.v60, s->vAC0);
        prm.f84 = 2.0f;
        prm.f88 = 1.5f;
        func_002C5D30(0x22CAE, &s->v520, 0, 0, 500.0f);
        new CC_008DA2C0(prm);
    }
    if (s->v28()) {
        s->uA24--;
        ChangeState(s, 4);
    }
}
