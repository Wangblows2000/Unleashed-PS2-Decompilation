#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q8D8050 { f32 x, y, z, w; Q8D8050() {} Q8D8050(const Q8D8050& o) { x = o.x; y = o.y; z = o.z; w = o.w; } Q8D8050& operator=(const Q8D8050& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct M8D8050 { f32 m[16]; M8D8050(const M8D8050& o) { func_001FA490(this, &o); } };
struct S_008D8050 {
    u8 pad0[0x520];
    CVector_ENM_DAY v520;
    Q8D8050 q530;
    s32 i540;
    s32 i544;
    u8 pad548[0x994 - 0x548];
    f32 f994;
    s32 i998;
    u8 pad99C[0x9F0 - 0x99C];
    f32 f9F0;
    u8 pad9F4[0x9FC - 0x9F4];
    f32 f9FC;
    s32 iA00;
    u8 padA04[0xA14 - 0xA04];
    s32 iA14;
    u8 padA18[0xA28 - 0xA18];
    f32 fA28;
    u8 padA2C[0xA48 - 0xA2C];
    s32 iA48;
    u8 padA4C[0xA60 - 0xA4C];
    CVector_ENM_DAY vA60;
    CVector_ENM_DAY vA70;
    u8 padA80[0xAB0 - 0xA80];
    CVector_ENM_DAY vAB0;
    CVector_ENM_DAY vAC0;
    f32 fAD0;
    f32 fAD4;
    f32 fAD8;
    u8 padADC[0xAEC - 0xADC];
    s32 iAEC;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948450[];
extern CVector_ENM_DAY D_007C2DD0;
extern M8D8050 D_007C2DE0;
extern Q8D8050 D_007C2DC0;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_008D5970(void* s);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& v);
f32 func_001F94F0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
f32 func_0067B4B8(f32 y, f32 x);
f32 func_00278F40(void* s, f32 a);
f32 func_00278FB0(void* s, f32 a);
Q8D8050 func_001F8AC0(const CVector_ENM_DAY& v, s32 a);
Q8D8050 func_001F8840(const Q8D8050& a, const Q8D8050* b);
Q8D8050 func_001F8890(const Q8D8050* a);
void func_001FA090(void* m, f32 a, f32 b, f32 c);
void func_001F9E80(void* m, const Q8D8050* q);
void func_001F9D70(void* m, const CVector_ENM_DAY* v);
CVector_ENM_DAY func_001F9C80(const void* m);
s32 func_002AF780(void* e, s32 id, void* m, s32 b, s32 c);
}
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
extern "C" void func_008D8050(S_008D8050* s) {
    switch (s->iA00) {
    case 0: {
        if (func_008D5970(s)) {
            if (s->fA28 <= 0.0f) {
                s->i998 = 2;
                func_008CF260(&s->vA70, D_007C2DD0);
                return;
            }
        }
        CVector_ENM_DAY pos(s->fAD0, s->fAD4 + 2.25f, s->fAD8);
        f32 d = func_001F94F0(&pos, &s->v520);
        if (d < 0.5f * s->f9FC) {
            CVector_ENM_DAY a = func_008D0AE0(pos, s->v520);
            func_008CF260(&s->vA70, a);
            CVector_ENM_DAY b = func_008D0AE0(pos, s->v520);
            if (d < 0.3f) {
                func_008CF260(&s->v520, pos);
                func_008CF260(&s->vA70, D_007C2DD0);
                s->iA48 = 1;
            }
        }
        break;
    }
    case 1:
        s->f994 = s->f994 + 1.0f;
        if (s->f994 >= (f32)s->iA14 && s->iAEC == 0) {
            M8D8050 m(D_007C2DE0);
            CVector_ENM_DAY pos(s->fAD0, s->fAD4 + 2.25f, s->fAD8);
            func_008CF260(&s->v520, pos);
            CVector_ENM_DAY dir = func_008D0AE0(s->vAB0, s->v520);
            func_008CF260(&dir, func_001F93C0(dir));
            CVector_ENM_DAY dir2(s->vA60);
            func_008CF260(&dir2, func_001F93C0(dir2));
            f32 a1 = func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(dir.z, dir.x)));
            f32 a2 = func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(dir2.z, dir2.x)));
            f32 df = func_00278FB0(s, a1 - a2);
            Q8D8050 q = D_007C2DC0;
            q = func_001F8AC0(CVector_ENM_DAY(0.0f, -1.0f, 0.0f), (s32)(182.04443359375f * df));
            s->q530 = func_001F8840(q, &s->q530);
            s->q530 = func_001F8890(&s->q530);
            func_001FA090(&m, s->f9F0, s->f9F0, s->f9F0);
            func_001F9E80(&m, &s->q530);
            func_001F9D70(&m, &s->v520);
            M8D8050 m2(D_007C2DE0);
            func_001F9E80(&m2, &s->q530);
            func_008CF260(&s->vA60, func_001F9C80(&m2));
            s->i540 = 0;
            s->i544 = 0;
            func_002AF780(GetEff(), 0x63, &m, 0, 1);
            s->iAEC = 1;
            s->iA48 = 1;
        }
        if (func_008D5970(s) && s->fA28 <= 0.0f && s->iA48 != 0) s->i998 = 2;
        break;
    }
}
