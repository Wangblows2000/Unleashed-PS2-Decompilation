#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_001FA490(void* d, const void* s);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
    virtual ~C_008621F8() {}
};
struct M91E400 { f32 m[16]; M91E400() {} M91E400(const M91E400& o) { func_001FA490(this, &o); } };
struct Q91E400 { f32 x, y, z, w; };
class V91E400 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(f32 f); virtual void v12(); virtual void v13(f32 f);
    char pad[0x1C];
    u8 b20;
};
struct S_0091E400 {
    u8 pad0[0xCC];
    f32 fCC;
    u8 padD0[0x4D0 - 0xD0];
    M91E400 m4D0;
    u8 pad510[0x10];
    C_008621F8 v520;
    Q91E400 q530;
    u8 pad540[0x594 - 0x540];
    V91E400* p594;
    u8 pad598[0x994 - 0x598];
    s32 i994;
    u8 pad998[0xA88 - 0x998];
    u8 mA88[0x10];
    u8 mA98[0xC00 - 0xA98];
    u8 mC00[0x40];
    u8 mC40[0x54];
    s32 iC94;
    f32 fC98;
    u8 padC9C[0xCB0 - 0xC9C];
    C_008621F8 vCB0;
    C_008621F8 vCC0;
    u8 padCD0[0x10];
    C_008621F8 vCE0;
    u8 padCF0[0xD20 - 0xCF0];
    f32 fD20;
    u8 padD24[0xD2C - 0xD24];
    s32 iD2C;
    u8 padD30[0x1640 - 0xD30];
    void* p1640;
    s32 i1644;
};
extern "C" {
extern void* D_00872FAC;
C_008621F8 func_008CF260(C_008621F8* d, const C_008621F8& v);
C_008621F8 func_00923390(void* s, f32 a, f32 b, s32 c);
C_008621F8 func_0091FAB0(void* s, C_008621F8 a, C_008621F8 b);
C_008621F8 func_0091F990(void* s, C_008621F8 a, C_008621F8 b);
C_008621F8 func_001F9D00(const void* m);
C_008621F8 func_001F9CF0(const void* m);
C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
C_008621F8 func_008E4F30(const C_008621F8& a, f32 f);
C_008621F8 func_008CF250(const C_008621F8& v, f32 f);
C_008621F8 func_001F93C0(const C_008621F8& v);
M91E400 func_001F8A30(const Q91E400* q);
C_008621F8 func_001FA620(const M91E400& m, const C_008621F8& v);
s32 func_00201E90(void* p, C_008621F8* a, C_008621F8* b, C_008621F8* c, C_008621F8* d, void* e);
C_008621F8 func_0091EAD0(void* p);
void func_001F92E0(C_008621F8* v, const C_008621F8& w);
void func_001F92F0(C_008621F8* v, const C_008621F8& w);
void func_0091FBD0(void* s);
void func_00278B40(void* s, const C_008621F8& v);
void func_00279180(void* s);
void func_0091D820(void* s);
void func_0091EAF0(void* s);
void func_00388EA0(void* a, const C_008621F8* b);
void func_001F9D70(void* m, const C_008621F8& v);
void func_002F39E0(void* a, const M91E400* m);
}
extern "C" f32 fabsf(f32);
extern "C" void func_0091E400(S_0091E400* s) {
    {
        C_008621F8 p;
        C_008621F8 base(s->v520);
        func_008CF260(&p, func_00923390(s, 10.0f, 0.0f, 2));
        C_008621F8 tgt = func_0091FAB0(s, s->vCC0, s->vCB0);
        {
            C_008621F8 mid = func_008E4F30(func_008D0870(func_001F9D00(s->mC00), func_001F9D00(s->mC40)), 2.0f);
            C_008621F8 dir = func_001F93C0(func_001F9CF0(&func_001F8A30(&s->q530)));
            C_008621F8 a = func_008D0870(mid, func_008CF250(dir, 10.0f));
            C_008621F8 b = func_008D0AE0(a, func_008CF250(dir, 40.0f));
            C_008621F8 hit;
            C_008621F8 nrm;
            if (func_00201E90(s->p1640, &hit, &nrm, &a, &b, D_00872FAC)) {
                if (fabsf(dir.x) >= 1.0f && fabsf(hit.x - p.x) < 2.0f) p.x = hit.x;
                if (fabsf(dir.y) >= 1.0f && fabsf(hit.y - p.y) < 2.0f) p.y = hit.y;
                if (fabsf(dir.z) >= 1.0f && fabsf(hit.z - p.z) < 2.0f) p.z = hit.z;
                s->i1644 = 1;
            } else {
                s->i1644 = 0;
            }
        }
        func_008CF260(&s->vCE0, func_008D0AE0(func_008D0870(tgt, p), base));
        if (s->p594->b20) {
            s->p594->v13(s->fC98 / 2.0f * s->fCC);
            C_008621F8 d(func_0091EAD0((u8*)s->p594 + 0x20).x, func_0091EAD0((u8*)s->p594 + 0x20).y, func_0091EAD0((u8*)s->p594 + 0x20).z);
            func_008CF260(&d, func_001FA620(func_001F8A30(&s->q530), d));
            func_001F92E0(&s->vCE0, func_008CF250(d, s->fD20));
        } else {
            s->p594->v11(s->fC98 / 2.0f * s->fCC);
        }
        if (s->iC94 != 0) {
            func_0091FBD0(s);
            if (s->iD2C != 0 && s->i994 == 8) {
                C_008621F8 e = func_0091F990(s, func_008D0AE0(func_008D0870(s->vCE0, base), p), C_008621F8(0.0f, 1.0f, 0.0f));
                if (e.z > -0.5f) {
                    e.z = e.z - -0.5f;
                    e.y = 0.0f;
                    e.x = 0.0f;
                    func_001F92F0(&s->vCE0, func_0091FAB0(s, e, s->vCB0));
                }
            }
        }
        func_00278B40(s, func_008D0870(s->vCE0, base));
        func_008CF260(&s->vCC0, func_0091F990(s, func_008D0AE0(s->v520, p), s->vCB0));
    }
    func_00279180(s);
    func_0091D820(s);
    func_0091EAF0(s);
    func_00388EA0(s->mA88, &s->v520);
    M91E400 m(s->m4D0);
    func_001F9D70(&m, func_008D0AE0(func_001F9D00(&m), C_008621F8(0.0f, s->vCC0.y / 1.1f, 0.0f)));
    func_002F39E0(s->mA98, &m);
}
