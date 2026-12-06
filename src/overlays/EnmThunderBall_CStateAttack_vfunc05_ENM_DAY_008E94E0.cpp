#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct M8E94E0 {
    f32 m[16];
    M8E94E0() {}
    M8E94E0(const M8E94E0& o) { func_001FA490(this, &o); }
};
struct Q8E94E0 { f32 x, y, z, w; Q8E94E0(const Q8E94E0& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" M8E94E0 func_001FA1B0(const Q8E94E0& q);
extern "C" M8E94E0 func_001FA410(const CVector_ENM_DAY& v);
extern "C" M8E94E0 func_001FA500(const M8E94E0& a, const M8E94E0& b);
inline M8E94E0 operator*(const M8E94E0& a, const M8E94E0& b) { return func_001FA500(a, b); }
struct X8E94E0 {
    Q8E94E0 q;
    CVector_ENM_DAY v;
    M8E94E0 m;
    X8E94E0(const Q8E94E0& a, const CVector_ENM_DAY& b) : q(a), v(b) {
        Update();
    }
    void Update() {
        func_001FA490(&m, &(func_001FA410(v) * func_001FA1B0(q)));
    }
    X8E94E0& operator=(const X8E94E0& o) {
        q = o.q;
        func_008CF260(&v, o.v);
        func_001FA490(&m, &o.m);
        return *this;
    }
};
struct CC_002DAA20 {
    X8E94E0 xf;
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
class UnkVirt_008E94E0 {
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
    virtual s32 v29();
    u8 pad20[0x4D0 - 0x20];
    u8 unk4D0[0x50];
    CVector_ENM_DAY unk520;
    Q8E94E0 unk530;
    u8 pad540[0x9DC - 0x540];
    f32 unk9DC;
    u8 pad9E0[8];
    f32 unk9E8;
    u8 pad9EC[0x9F8 - 0x9EC];
    u8 unk9F8[0xA70 - 0x9F8];
    s32 unkA70;
    s32 unkA74;
    s32 unkA78;
    s32 unkA7C;
};
class UnkVirt_008E94E0_G {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6();
    virtual void* v7();
};
struct S8E94E0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    u8 pad4[0x5C - 4];
    f32 unk5C;
    f32 unk60;
    s32 unk64;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_009486A0[];
extern UnkVirt_008E94E0_G* D_00872CAC;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M8E94E0* m, UnkVirt_008E94E0* b, s32 c);
void func_002AFA30(void* mgr, s32 a, M8E94E0* m);
void func_002AFBD0(void* mgr, s32 a);
UnkVirt_008E94E0* func_00164070(S8E94E0* s);
f32 func_001640A0(S8E94E0* s);
f32 func_001EC4E0(f32 v);
void func_00164040(S8E94E0* s, f32 f);
CVector_ENM_DAY func_001F9D00(const M8E94E0* m);
M8E94E0 func_005182E0(void* p);
void func_001F9E60(M8E94E0* m);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
void Vec3_Normalize(CVector_ENM_DAY* v);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
void func_001F9D70(M8E94E0* m, const CVector_ENM_DAY& v);
void func_001FA090(M8E94E0* m, f32 x, f32 y, f32 z);
void func_008E2E80(UnkVirt_008E94E0* o, s32 a);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_009486A0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct V3_8E94E0 { f32 v[3]; };
extern "C" void func_008D2510(void* t, void* s);
extern "C" void func_008D3660(void* t, s32 f);
struct Name8E94E0 {
    u32 unk0, unk4, unk8;
    Name8E94E0(void* s) { func_008D2510(this, s); }
    ~Name8E94E0() { func_008D3660(this, -1); }
};
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
extern "C" UnkSharedPtr func_001620C0(void* p, const Name8E94E0& n, f32 f);
extern "C" V3_8E94E0 func_001F97A0(const void* p);
extern "C" s32 func_002C5D30(s32 id, const V3_8E94E0& v, f32 f, s32 a, s32 b);
extern "C" s32 func_00278880(UnkVirt_008E94E0* o, f32 f);
extern "C" void* const D_0093E7A8[];
extern "C" void* const D_0093E798[];
extern "C" void EnmThunderBall_CStateAttack_vfunc05_ENM_DAY(S8E94E0* self) {
    UnkVirt_008E94E0* o = func_00164070(self);
    self->unk5C += func_001EC4E0(func_001640A0(self));
    M8E94E0 m;
    func_001FA490(&m, o->unk4D0);
    CVector_ENM_DAY pos = func_001F9D00(&m);
    M8E94E0 r = func_005182E0(D_00872CAC->v7());
    func_001F9E60(&r);
    CVector_ENM_DAY d = func_008D0AE0(func_001F9D00(&r), pos);
    Vec3_Normalize(&d);
    func_001F94D0(&d, 1.0f);
    func_001F9D70(&m, func_008D0870(pos, d));
    func_001FA090(&m, 1.0f, 1.0f, 1.0f);
    if (self->unk64 == 0) {
        if (o->v29()) {
            if ((self->unk60 = self->unk60 - 1.0f) <= 0.0f) {
                o->unkA74 = 1;
                o->v26(0.2f, 0, 1, 0);
                if (o->unkA78 == -1) {
                    o->unkA78 = func_002AF780(GetMgr(), 0x62, &m, o, 1);
                }
                V3_8E94E0 c;
                c = func_001F97A0(&o->unk520);
                o->unkA7C = func_002C5D30(0x31BAE, c, 0.0f, 0, 0);
                o->unkA70 = 0;
                self->unk64 = 1;
                self->unk5C = 0.0f;
            } else {
                o->v26(0.2f, 3, 0, 0);
            }
        }
    }
    if (o->unkA74) self->v10();
    if (self->unk64 == 1) {
        func_002AFA30(GetMgr(), o->unkA78, &m);
        if (self->unk5C >= o->unk9E8) {
            func_002AFBD0(GetMgr(), o->unkA78);
            o->unkA78 = -1;
            if (func_00278880(o, o->unk9DC)) {
                func_001620C0(o->unk9F8, Name8E94E0(D_0093E7A8[0]), 0.0f);
            } else {
                func_001620C0(o->unk9F8, Name8E94E0(D_0093E798[0]), 0.0f);
            }
        }
    }
}
