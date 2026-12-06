#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct M8E5360 {
    f32 m[16];
    M8E5360() {}
    M8E5360(const M8E5360& o) { func_001FA490(this, &o); }
};
struct Q8E5360 { f32 x, y, z, w; Q8E5360(const Q8E5360& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" M8E5360 func_001FA1B0(const Q8E5360& q);
extern "C" M8E5360 func_001FA410(const CVector_ENM_DAY& v);
extern "C" M8E5360 func_001FA500(const M8E5360& a, const M8E5360& b);
inline M8E5360 operator*(const M8E5360& a, const M8E5360& b) { return func_001FA500(a, b); }
struct X8E5360 {
    Q8E5360 q;
    CVector_ENM_DAY v;
    M8E5360 m;
    X8E5360(const Q8E5360& a, const CVector_ENM_DAY& b) : q(a), v(b) {
        Update();
    }
    void Update() {
        func_001FA490(&m, &(func_001FA410(v) * func_001FA1B0(q)));
    }
    X8E5360& operator=(const X8E5360& o) {
        q = o.q;
        func_008CF260(&v, o.v);
        func_001FA490(&m, &o.m);
        return *this;
    }
};
struct CC_002DAA20 {
    X8E5360 xf;
    CVector_ENM_DAY a;
    CVector_ENM_DAY b;
    u8 pad80[4];
    f32 u84;
    f32 u88;
    u8 pad8C[4];
    s32 u90;
    s32 u94;
    u8 pad98[8];
    CC_002DAA20();
};
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_EnemyShot {
    u8 raw[0x140];
    CC_EnemyShot(const CC_002DAA20& p);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class UnkVirt_008E5360 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
    virtual void v27();
    virtual s32 v28();
    u8 pad20[0x4D0 - 0x20];
    u8 unk4D0[0x50];
    CVector_ENM_DAY unk520;
    Q8E5360 unk530;
    u8 pad540[0xA1C - 0x540];
    f32 unkA1C;
};
class UnkVirt_008E5360_G {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6();
    virtual void* v7();
};
struct S8E5360 {
    u8 pad0[0x5C];
    f32 unk5C;
    s32 unk60;
    s32 unk64;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948640[];
extern UnkVirt_008E5360_G* D_00872CAC;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M8E5360* m, UnkVirt_008E5360* b, s32 c);
void func_002AFA30(void* mgr, s32 a, M8E5360* m);
void func_002AFBD0(void* mgr, s32 a);
UnkVirt_008E5360* func_00164070(S8E5360* s);
f32 func_001640A0(S8E5360* s);
f32 func_001EC4E0(f32 v);
void func_00164040(S8E5360* s, f32 f);
CVector_ENM_DAY func_001F9D00(const M8E5360* m);
M8E5360 func_005182E0(void* p);
void func_001F9E60(M8E5360* m);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
void Vec3_Normalize(CVector_ENM_DAY* v);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
void func_001F9D70(M8E5360* m, const CVector_ENM_DAY& v);
void func_001FA090(M8E5360* m, f32 x, f32 y, f32 z);
void func_008E2E80(UnkVirt_008E5360* o, s32 a);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948640);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void EnmSpinnerBase_CStateAttack_vfunc05_ENM_DAY(S8E5360* self) {
    UnkVirt_008E5360* o = func_00164070(self);
    self->unk5C += func_001EC4E0(func_001640A0(self));
    M8E5360 m;
    func_001FA490(&m, o->unk4D0);
    CVector_ENM_DAY pos = func_001F9D00(&m);
    M8E5360 r = func_005182E0(D_00872CAC->v7());
    func_001F9E60(&r);
    CVector_ENM_DAY d = func_008D0AE0(func_001F9D00(&r), pos);
    Vec3_Normalize(&d);
    func_001F94D0(&d, 1.0f);
    func_001F9D70(&m, func_008D0870(pos, d));
    func_001FA090(&m, 0.85f, 0.85f, 0.85f);
    if (self->unk60 == 0) {
        if (o->v28()) {
            o->v26(0.2f, 0, 1, 0);
            CC_002DAA20 p;
            p.xf = X8E5360(o->unk530, o->unk520);
            p.u88 = 1.5f;
            p.u84 = o->unkA1C;
            p.u90 = 0;
            p.u94 = 0;
            new CC_EnemyShot(p);
            self->unk64 = func_002AF780(GetMgr(), 0x62, &m, o, 1);
            func_008E2E80(o, 3);
            self->unk60 = 1;
            self->unk5C = 0.0f;
        }
    }
    if (self->unk60 == 1) {
        func_002AFA30(GetMgr(), self->unk64, &m);
        if (self->unk5C >= o->unkA1C) {
            func_002AFBD0(GetMgr(), self->unk64);
            func_00164040(self, 0.0f);
        }
    }
}
