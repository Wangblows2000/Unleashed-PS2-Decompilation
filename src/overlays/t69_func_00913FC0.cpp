#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct O_00913FC0 {
    u8 pad0[0x520];
    CVector_ENM_DAY v520;
    u8 pad530[0x994 - 0x530];
    s32 i994;
    u8 pad998[0x9D4 - 0x998];
    f32 f9D4;
    u8 pad9D8[8];
    CVector_ENM_DAY v9E0;
    CVector_ENM_DAY v9F0;
    u16 hA00;
    u8 padA02[6];
    f32 fA08;
    u8 padA0C[0xA74 - 0xA0C];
    f32 fA74;
    u8 padA78[0xA84 - 0xA78];
    f32 fA84;
    f32 fA88;
    void* pA8C;
    u8 padA90[0xAA0 - 0xA90];
    s32 iAA0;
    s32 iAA4;
    f32 fAA8;
    u8 padAAC[0xAF0 - 0xAAC];
    CVector_ENM_DAY vAF0;
    CVector_ENM_DAY vB00;
    CVector_ENM_DAY vB10;
    u8 padB20[0xB60 - 0xB20];
    CVector_ENM_DAY vB60;
    u8 padB70[0x10];
    f32 fB80;
    u8 padB84[0xBD8 - 0xB84];
    s32 iBD8;
    u8 padBDC[0xD00 - 0xBDC];
    CVector_ENM_DAY vD00;
    f32 fD10;
};
extern "C" {
f32 func_001EC4E0(f32 v);
s32 func_00680488();
f32 func_005189C0(s32 a);
f32 func_00518920(s32 a);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& a);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& a, f32 f);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& b);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
void func_00238480(void* p, CVector_ENM_DAY* v);
CVector_ENM_DAY func_00910FA0(O_00913FC0* self, CVector_ENM_DAY v);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
f32 func_001F93A0(const CVector_ENM_DAY* a);
f32 func_0067B4E8(f32 a, f32 b);
CVector_ENM_DAY func_00912E50(O_00913FC0* s);
void func_009166E0(O_00913FC0* s, s32 a);
CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY* v);
void func_00912B90(O_00913FC0* s);
void func_00912930(O_00913FC0* s);
f32 func_00238390(void* p);
f32 func_00238420(void* p);
void func_009102E0(O_00913FC0* s);
}
extern "C" f32 fabsf(f32);
inline s32 ToIdx(f32 d) { return (s32)(182.044449f * d); }
inline void Follow(O_00913FC0* s) {
    CVector_ENM_DAY p;
    func_00238480(s->pA8C, &p);
    func_008CF260(&s->vB10, func_00910FA0(s, func_008D0AE0(p, s->vAF0)));
}
extern "C" void func_00913FC0(O_00913FC0* s) {
    s->f9D4 = s->f9D4 + func_001EC4E0(s->fAA8);
    {
        CVector_ENM_DAY t(s->vB10.x, s->vB10.y, 0.0f);
        if (s->hA00 % 30 == 0) {
            s32 ang = ToIdx((f32)(func_00680488() % 360));
            s->v9E0.x = s->fB80 + 1.2f * func_005189C0(ang);
            s->v9E0.y = s->fA84 + 1.2f * func_00518920(ang);
            s->v9E0.z = 0.0f;
        }
        func_001F92E0(&s->vB60, func_008CF250(func_001F93C0(func_008D0AE0(s->v9E0, t)), 0.002f));
        func_001F94D0(&s->vB60, 0.9f);
        Follow(s);
        s->vB10.y = s->fA84;
        s->vB10.z = s->fA88;
        func_001F92E0(&s->v9F0, s->vB60);
        if (func_001F93A0(&s->v9F0) >= 1.2f) {
            func_008CF260(&s->v9F0, func_008CF250(func_001F93C0(s->v9F0), 1.2f));
        }
        func_001F92E0(&s->vB10, s->v9F0);
        s->hA00++;
    }
    f32 a = func_0067B4E8(s->fA84, s->fA88);
    bool near = func_001F93A0(&func_008D0AE0(s->v520, func_00912E50(s))) < 5.0f + a;
    if (near) {
        s->fA08 = s->fA08 + func_001EC4E0(s->fAA8);
        if (s->vB10.z < 0.0f && s->fA74 > 0.0f) {
            if (s->fA08 >= s->fA74) func_009166E0(s, 5);
        } else {
            s->fA08 = 0.0f;
        }
    } else {
        s->fA08 = 0.0f;
    }
    func_008CF260(&s->vD00, func_008CF2B0(&s->vB00));
    s->fD10 = 1.5f;
    func_00912B90(s);
    func_00912930(s);
    if (s->i994 != 8) {
        f32 r = func_00238390(s->pA8C);
        f32 q = fabsf(s->vB10.z);
        f32 h = func_00238420(s->pA8C);
        if (r < h + q || s->iBD8 != 0) {
            if (s->iAA4 == 0) {
                func_009166E0(s, 8);
            } else {
                s->iAA4 = 1;
                s->iAA0 = 0;
                func_009102E0(s);
            }
        }
    }
}
