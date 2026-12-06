/* t73: ENM_NIGH 0x008EC980, 1388 bytes. Per-frame state machine of a night enemy repeated throw attack: spawns a
 * projectile object (operator new 0x710) from a transform aimed along the stored direction, repeats a counted
 * number of times, then leaves. Field roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
    CC_001FA490& operator=(const CC_001FA490& o) { func_001FA490(this, &o); return *this; }
    inline CC_001FA490 operator*(const CC_001FA490& b) const;
};
struct Q4_008EC980 {
    f32 v[4];
    Q4_008EC980() {}
    Q4_008EC980(const Q4_008EC980& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; }
    Q4_008EC980& operator=(const Q4_008EC980& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; return *this; }
};
extern "C" {
CC_001FA490 func_001FA1B0(const Q4_008EC980& q);
CC_001FA490 func_001FA410(const CVector_ENM_NIGH& v);
CC_001FA490 func_001FA500(const CC_001FA490* a, const CC_001FA490* b);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
}
inline CC_001FA490 CC_001FA490::operator*(const CC_001FA490& b) const { return func_001FA500(this, &b); }
inline CC_001FA490 MakeM_008EC980(const Q4_008EC980& q, const CVector_ENM_NIGH& v) { return func_001FA410(v) * func_001FA1B0(q); }
inline CC_001FA490 Mul_008EC980(const CC_001FA490& a, const CC_001FA490& b) { return func_001FA500(&a, &b); }
struct Xf_008EC980 {
    Q4_008EC980 q;
    CVector_ENM_NIGH v;
    CC_001FA490 m;
    Xf_008EC980(const Q4_008EC980& a, const CVector_ENM_NIGH& b) : q(a), v(b) { Update(); }
    void Update() { m = Mul_008EC980(func_001FA410(v), func_001FA1B0(q)); }
    Xf_008EC980& operator=(const Xf_008EC980& o) {
        q = o.q;
        func_008D0250(&v, &o.v);
        func_001FA490(&m, &o.m);
        return *this;
    }
};
struct CC_002DAA20 {
    Xf_008EC980 xf;
    CVector_ENM_NIGH w;
    CVector_ENM_NIGH u;
    f32 f80;
    f32 f84;
    f32 f88;
    char pad8C[0x14];
    CC_002DAA20();
};
class Owner_008EC980;
struct CC_008E96A0 {
    u8 b[0x710];
    CC_008E96A0(const CC_002DAA20& p, Owner_008EC980* o, f32 a);
    static void* operator new(unsigned int n);
};
class Owner_008EC980 {
public:
    char pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    Q4_008EC980 q530;
    char pad540[0x9EC - 0x540];
    s32 i9EC;
    char pad9F0[0xA4C - 0x9F0];
    const char* pA4C;
    char padA50[0xAF0 - 0xA50];
    CVector_ENM_NIGH vAF0;
    char padB00[0xB10 - 0xB00];
    s32 iB10;
    char padB14[0x4];
    s32 iB18;
    char padB1C[0xBE8 - 0xB1C];
    s32 iBE8;
    char padBEC[0xC80 - 0xBEC];
    s32 iC80;
    char padC84[0xCF0 - 0xC84];
    CVector_ENM_NIGH vCF0;
};
struct T_008EC980 {
    char pad0[0x5C];
    s32 state;
    s32 i60;
    s32 i64;
    f32 f68;
};
extern "C" {
extern f32 D_0087006C;
extern const char* D_009755F0[];
Owner_008EC980* func_00164070();
f32* func_00164090(T_008EC980* s);
void* func_000D6BD0(unsigned int n);
void func_008E5A70(Owner_008EC980* o, const char* n);
CVector_ENM_NIGH func_008DFEF0(Owner_008EC980* o);
char* func_002EEC50();
void func_008DF8C0(Owner_008EC980* o, const CVector_ENM_NIGH& v, s32 a);
s32 func_008DFF30(Owner_008EC980* o);
void func_008E5C70(Owner_008EC980* o, s32 a, s32 b, s32 c, f32 f);
Q4_008EC980 func_001F8E60(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b, const CVector_ENM_NIGH& c);
void func_001F8830(Q4_008EC980* a, const Q4_008EC980* b);
CVector_ENM_NIGH func_001F9CF0(const CC_001FA490& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
void func_001F94D0(CVector_ENM_NIGH& v, f32 f);
void func_008E00F0(Owner_008EC980* o, s32 id);
}
inline void* CC_008E96A0::operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void EnmDarkFloatCannon_CStateAttack_vfunc05_ENM_NIGH(T_008EC980* s) {
    Owner_008EC980* o = func_00164070();
    o->iB10 = 0;
    o->iB18 = 0;
    if (o->iBE8) {
        if ((u32)(o->i9EC - 1) < 2) {
            func_008E5A70(o, D_009755F0[0]);
        } else {
            func_008E5A70(o, o->pA4C);
        }
        return;
    }
    if (s->state) {
        func_008DF8C0(o, func_008DFEF0(o), (s32)*(f32*)(func_002EEC50() + 0x18));
    }
    s32 st = s->state;
    if (st == 0) {
        if (func_008DFF30(o)) {
            func_008E5C70(o, 3, 0, 1, 1.0f);
            s->state = 1;
        }
    } else if (st == 1) {
        CC_002DAA20 q;
        Q4_008EC980 r(o->q530);
        Q4_008EC980 x = func_001F8E60(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), o->vAF0, CVector_ENM_NIGH(0.0f, 1.0f, 0.0f));
        func_001F8830(&r, &x);
        CC_001FA490 m(o->v24());
        CVector_ENM_NIGH pos = func_008D1D10(o->v520, func_008D29B0(func_001F9CF0(m), -0.3f));
        q.xf = Xf_008EC980(x, pos);
        if (s->i64 == 0) {
            CVector_ENM_NIGH h(o->vCF0);
            h.y += 1.0f;
            func_008D0250(&q.w, &func_008D2A00(h, o->v520));
        } else {
            func_008D0250(&q.w, &o->vCF0);
        }
        func_008D0250(&q.w, &func_001F93C0(q.w));
        func_008D0250(&o->vCF0, &q.w);
        func_001F94D0(q.w, 30.0f);
        q.f80 = *(f32*)(func_002EEC50() + 0x24);
        q.f84 = 5.0f;
        q.f88 = 1.0f;
        f32 k = *(f32*)(func_002EEC50() + 0x30);
        new CC_008E96A0(q, o, k);
        func_008E00F0(o, 0x73DAE);
        if (s->i64 < s->i60) s->state = 100;
        if (s->i64 == s->i60 - 1) o->iC80 = 0;
    } else if (st == 100) {
        if (func_008DFF30(o)) {
            func_008E5C70(o, 3, 0, 1, 1.0f);
            if (++s->i64 >= s->i60) {
                o->iC80 = 0;
                func_008E5C70(o, 2, 1, 0, 0.2f);
                s->state = 2;
            } else {
                CVector_ENM_NIGH w(o->vAF0);
                w.y = o->vCF0.y;
                func_008D0250(&w, &func_001F93C0(w));
                func_008D0250(&o->vCF0, &w);
                s->state = 1;
            }
        }
    } else if (st == 2) {
        s->f68 += D_0087006C * *func_00164090(s);
        if (s->f68 > 3.0f) func_008E5A70(o, o->pA4C);
    }
}
