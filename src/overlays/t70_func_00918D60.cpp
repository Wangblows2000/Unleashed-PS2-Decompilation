#include "common.h"
extern "C" void func_001F94C0(void* v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    virtual ~CVector_ENM_DAY() {}
};
struct M918D60 { f32 m[16]; M918D60() {} M918D60(const M918D60& o); };
struct S_00918D60 {
    u8 pad0[0x50];
    u8 m50[0x1A8 - 0x50];
    u8 m1A8[0x1F0 - 0x1A8];
    M918D60 m1F0;
    M918D60 m230;
    M918D60 m270;
    u8 pad2B0[0x2F0 - 0x2B0];
    s32 i2F0;
    s32 i2F4;
    s32 i2F8;
    s32 i2FC;
    f32 f300;
    u8 pad304[4];
    f32 f308;
    u8 pad30C[4];
    s32 i310;
    s32 i314;
    s16 h318;
    s16 h31A;
    f32 f31C;
    f32 f320;
    void* p324;
    u8 pad328[8];
    s32 i330;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948920[];
extern void* D_00872FAC;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_0023AD20(void* s);
void func_00918970(void* s, f32 f);
void func_0023AF90(void* s, s32 a, s32 b);
s32 func_002AF780(void* e, s32 id, s32 a, s32 b, s32 c);
void func_002AFB80(void* e, s32 h, s32 a, s32 b);
void func_002AFA30(void* e, s32 h, M918D60* m);
void func_002AFAE0(void* e, s32 h, s32 a);
void func_002AFBD0(void* e, s32 h);
CVector_ENM_DAY func_001F9D00(const void* p);
s32 func_002C5D30(s32 id, CVector_ENM_DAY* v, s32 a, s32 b, f32 f);
void func_001FA0A0(void* m);
void func_001F9EC0(void* m, s32 a);
f32 func_001EC4E0(f32 v);
M918D60 func_001FA500(const void* a, const void* b);
CVector_ENM_DAY func_001F9CF0(const void* m);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 f);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
s32 func_00201E90(void* p, CVector_ENM_DAY* a, CVector_ENM_DAY* b, CVector_ENM_DAY* c, CVector_ENM_DAY* d, void* e);
f32 func_001F94F0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
void func_001FA090(void* m, f32 a, f32 b, f32 c);
void func_001F9D70(void* m, const CVector_ENM_DAY& v);
void func_0020EF40(void* a, void* b, f32 f);
}
inline void* GetEff() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948920);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void func_00918D60(S_00918D60* s, f32 dt) {
    if (s->f300 < s->f308) {
        if (s->i2F4 != 0) {
            func_0023AD20(s);
            func_00918970(s, 60.0f);
            func_0023AF90(s, s->i2F0, 0);
            s->i310 = func_002AF780(GetEff(), 0x67, 0, 0, 0);
            func_002AFB80(GetEff(), s->i310, 0, 1);
            s->i314 = func_002AF780(GetEff(), 0x69, 0, 0, 0);
            s->i330 = func_002C5D30(0x41BAE, &func_001F9D00(&s->m1F0), 0, 0, 0.0f);
            s->i2F4 = 0;
        } else {
            func_0023AF90(s, s->i2F0, 1);
            s->i2F8 = 1;
        }
        if (s->f320 > s->f31C) {
            s32 ang = (s32)(182.044449f * ((f32)s->h318 + (f32)s->h31A * s->f31C / s->f320));
            func_001FA0A0(&s->m270);
            func_001F9EC0(&s->m270, ang);
            s->f31C = s->f31C + func_001EC4E0(dt);
        }
        M918D60 m1 = func_001FA500(&s->m1F0, &s->m230);
        M918D60 m2 = func_001FA500(&m1, &s->m270);
        CVector_ENM_DAY a;
        CVector_ENM_DAY b;
        CVector_ENM_DAY c = func_001F9D00(&m2);
        CVector_ENM_DAY d = func_008D0870(func_008CF250(func_001F93C0(func_001F9CF0(&m2)), 60.0f), c);
        if (func_00201E90(s->p324, &a, &b, &c, &d, D_00872FAC)) {
            func_00918970(s, func_001F94F0(&c, &a));
            M918D60 m3;
            func_001FA0A0(&m3);
            func_001FA090(&m3, 3.0f, 3.0f, 3.0f);
            func_001F9D70(&m3, a);
            func_002AFA30(GetEff(), s->i314, &m3);
            func_002AFAE0(GetEff(), s->i314, 0);
        } else {
            func_002AFAE0(GetEff(), s->i314, 1);
        }
        func_001F9EC0(&m1, -0x4000);
        func_001FA090(&m1, 3.0f, 3.0f, 3.0f);
        func_002AFA30(GetEff(), s->i310, &m1);
        func_0020EF40(s->m1A8, s->m50, 1.0f);
    } else {
        if (s->i310 >= 0) {
            func_002AFBD0(GetEff(), s->i310);
            s->i310 = -1;
        }
        if (s->i314 >= 0) {
            func_002AFBD0(GetEff(), s->i314);
            s->i314 = -1;
        }
        s->f300 = 0.0f;
        s->i2F4 = 1;
        s->i2FC = 2;
    }
}
