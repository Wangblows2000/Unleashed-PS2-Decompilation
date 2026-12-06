/* t73: ENM_NIGH 0x00958C00, 1844 bytes. Per-frame state machine of a night enemy throw attack: aims at the target,
 * spawns a projectile object (operator new 0x710) from a transform built from the hand matrix, then waits and
 * repeats a random number of times. Field roles TENTATIVE. */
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
struct Q4_00958C00 {
    f32 v[4];
    Q4_00958C00() {}
    Q4_00958C00(const Q4_00958C00& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; }
    Q4_00958C00& operator=(const Q4_00958C00& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; return *this; }
};
extern "C" {
CC_001FA490 func_001FA1B0(const Q4_00958C00& q);
CC_001FA490 func_001FA410(const CVector_ENM_NIGH& v);
CC_001FA490 func_001FA500(const CC_001FA490* a, const CC_001FA490* b);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
}
inline CC_001FA490 CC_001FA490::operator*(const CC_001FA490& b) const { return func_001FA500(this, &b); }
inline CC_001FA490 MakeM_00958C00(const Q4_00958C00& q, const CVector_ENM_NIGH& v) { return func_001FA410(v) * func_001FA1B0(q); }
inline CC_001FA490 Mul_00958C00(const CC_001FA490& a, const CC_001FA490& b) { return func_001FA500(&a, &b); }
struct Xf_00958C00 {
    Q4_00958C00 q;
    CVector_ENM_NIGH v;
    CC_001FA490 m;
    Xf_00958C00(const Q4_00958C00& a, const CVector_ENM_NIGH& b) : q(a), v(b) { Update(); }
    void Update() { m = Mul_00958C00(func_001FA410(v), func_001FA1B0(q)); }
    Xf_00958C00& operator=(const Xf_00958C00& o) {
        q = o.q;
        func_008D0250(&v, &o.v);
        func_001FA490(&m, &o.m);
        return *this;
    }
};
struct CC_002DAA20 {
    Xf_00958C00 xf;
    CVector_ENM_NIGH w;
    CVector_ENM_NIGH u;
    f32 f80;
    f32 f84;
    f32 f88;
    char pad8C[0x14];
    CC_002DAA20();
};
class Owner_00958C00;
struct CC_008FF8E0 {
    u8 b[0x710];
    CC_008FF8E0(const CC_002DAA20& p, Owner_00958C00* o, f32 a, f32 b2);
    static void* operator new(unsigned int n);
};
struct P594_00958C00 { char pad0[0x110]; f32 f110; };
class Owner_00958C00 {
public:
    char pad0[0x520];
    CVector_ENM_NIGH v520;
    Q4_00958C00 q530;
    char pad540[0x594 - 0x540];
    P594_00958C00* p594;
    char pad598[0xA04 - 0x598];
    f32 fA04;
    f32 fA08;
    s32 iA0C;
    s32 iA10;
    s32 iA14;
    s32 iA18;
    char padA1C[0xCB0 - 0xA1C];
    CVector_ENM_NIGH vCB0;
    char padCC0[0xD54 - 0xCC0];
    f32 fD54;
    f32 fD58;
    char padD5C[0xF30 - 0xD5C];
    char aF30[0x40];
    char padF70[0xFD0 - 0xF70];
    CVector_ENM_NIGH vFD0;
    s32 iFE0;
    s32 iFE4;
    s32 iFE8;
    char padFEC[0xFF4 - 0xFEC];
    f32 fFF4;
    s32 iFF8;
};
struct T_00958C00 {
    char pad0[0x5C];
    s32 state;
    char pad60[0x4];
    f32 f64;
    f32 f68;
    s32 i6C;
    s32 i70;
    char pad74[0x80 - 0x74];
    CC_001FA490 m80;
};
extern "C" {
extern f32 D_0087006C;
extern char D_00980658[];
Owner_00958C00* func_00164070();
f32* func_00164090(T_00958C00* s);
void* func_000D6BD0(unsigned int n);
CVector_ENM_NIGH func_00922820(Owner_00958C00* o);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
char* func_002EF490();
void func_009217F0(Owner_00958C00* o, const CVector_ENM_NIGH& v, s32 a);
void Vec3_Normalize(CVector_ENM_NIGH& v);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
s32 func_00922910(Owner_00958C00* o);
void func_00932160(Owner_00958C00* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_001FA0D0(CC_001FA490* m, f32 x, f32 y, f32 z);
Q4_00958C00 func_001F8E60(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b, const CVector_ENM_NIGH& c);
void func_001F8830(Q4_00958C00* a, const Q4_00958C00* b);
CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
void func_001F94D0(CVector_ENM_NIGH& v, f32 f);
void func_00922D30(Owner_00958C00* o, s32 id, s32 f, s32 h);
f32 func_00922CC0(Owner_00958C00* o, f32 a, f32 b);
void func_009317F0(Owner_00958C00* o, s32 a);
void func_00931600(Owner_00958C00* o, const char* n);
}
inline void* CC_008FF8E0::operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void EnmThunderMaster_CStateAttack_vfunc05_ENM_NIGH(T_00958C00* s) {
    Owner_00958C00* o = func_00164070();
    CVector_ENM_NIGH t = func_00922820(o);
    func_009217F0(o, func_008D2A00(t, o->v520), (s32)*(f32*)(func_002EF490() + 0x14));
    s32 st = s->state;
    if (st == 0) {
        if (!(o->p594->f110 < 20.0f)) {
            if (o->iFE4 >= o->iFE8) {
                o->iFF8 = 2;
            } else {
                o->iFF8 = 1;
            }
        }
        CVector_ENM_NIGH a(o->vCB0);
        CVector_ENM_NIGH b(t);
        CVector_ENM_NIGH c(o->v520);
        c.y = 0.0f;
        b.y = 0.0f;
        CVector_ENM_NIGH d = func_008D2A00(b, c);
        Vec3_Normalize(d);
        d.y = 0.0f;
        a.y = 0.0f;
        if (func_001F96E0(a, d) > 0.8f && func_00922910(o)) {
            if (s->i6C == 0) func_008D0250(&o->vFD0, &t);
            func_00932160(o, 8, 0, 1, 0, 0.2f);
            CC_001FA490 m(o->aF30);
            func_001FA0D0(&m, 0.0f, 0.0f, 0.89f);
            s->m80 = m;
            s->state = 1;
        }
    } else if (st == 1) {
        if (o->p594->f110 > 1.0f) {
            CC_002DAA20 q;
            Q4_00958C00 r(o->q530);
            Q4_00958C00 x = func_001F8E60(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), o->vCB0, CVector_ENM_NIGH(0.0f, 1.0f, 0.0f));
            func_001F8830(&r, &x);
            CVector_ENM_NIGH t3 = func_001F9D00(s->m80);
            q.xf = Xf_00958C00(x, t3);
            CVector_ENM_NIGH c3(o->vFD0);
            func_008D0250(&q.w, &func_008D2A00(c3, o->v520));
            func_008D0250(&q.w, &func_001F93C0(q.w));
            f32 k;
            if (s->i70 == 0) {
                k = *(f32*)(func_002EF490() + 0x4C);
                q.f80 = *(f32*)(func_002EF490() + 0x30);
            } else {
                k = *(f32*)(func_002EF490() + 0x50);
                q.f80 = *(f32*)(func_002EF490() + 0x34);
            }
            func_001F94D0(q.w, k);
            q.f84 = 5.0f;
            q.f88 = 2.5f;
            f32 k2 = *(f32*)(func_002EF490() + 0x38);
            new CC_008FF8E0(q, o, k2, 1.0f);
            func_00922D30(o, 0x433AE, 0, -1);
            o->iFF8 = 0;
            o->fFF4 = 1.0f;
            s->state = 100;
        }
    } else if (st == 100) {
        if (func_00922910(o)) {
            o->iFE4++;
            s->i6C++;
            if (s->i70 == 0) {
                o->fD58 = func_00922CC0(o, o->fA04, o->fA08);
                func_009317F0(o, 1);
                o->fD54 = *(f32*)(func_002EF490() + 0x44);
                func_00932160(o, 9, 0, 0, 0, 0.2f);
                s->state = 2;
            } else if (s->i6C >= o->iFE0) {
                o->iFE0 = (s32)func_00922CC0(o, (f32)o->iA0C, (f32)o->iA10);
                o->iFE8 = (s32)func_00922CC0(o, (f32)o->iA14, (f32)o->iA18);
                o->iFE4 = 0;
                o->fD58 = func_00922CC0(o, o->fA04, o->fA08);
                func_009317F0(o, 1);
                o->fD54 = *(f32*)(func_002EF490() + 0x48);
                func_00932160(o, 9, 0, 0, 0, 0.2f);
                s->state = 2;
            } else {
                o->iFF8 = 2;
                func_008D0250(&o->vFD0, &t);
                s->f64 = 0.0f;
                s->state = 0x32;
            }
        }
    } else if (st == 0x32) {
        if (o->fFF4 >= 3.0f) s->state = 0;
    } else if (st == 2) {
        if (func_00922910(o)) {
            func_00932160(o, 0x1C, 1, 0, 0, 0.2f);
            s->f68 = o->fD54;
            s->f64 = 0.0f;
            s->state = 3;
        }
    } else if (st == 3) {
        s->f64 += D_0087006C * *func_00164090(s);
        if (s->f64 > s->f68 && func_00922910(o)) {
            func_00931600(o, D_00980658);
            return;
        }
    }
}
