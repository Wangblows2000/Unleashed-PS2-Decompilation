#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_DAY() {}
};
class O_009139F0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
    u8 pad20[0x4D0 - 0x20];
    u8 unk4D0[0x594 - 0x4D0];
    void* p594;
    u8 pad598[0x9A4 - 0x598];
    s16 h9A4;
    u8 pad9A6[0x9B0 - 0x9A6];
    CVector_ENM_DAY v9B0;
    CVector_ENM_DAY v9C0;
    u8 pad9D0[4];
    f32 f9D4;
    f32 f9D8;
    u8 pad9DC[0xA84 - 0x9DC];
    f32 fA84;
    f32 fA88;
    void* pA8C;
    u8 padA90[0xAA0 - 0xA90];
    s32 iAA0;
    u8 padAA4[4];
    f32 fAA8;
    f32 fAAC;
    u8 padAB0[0xAF0 - 0xAB0];
    CVector_ENM_DAY vAF0;
    CVector_ENM_DAY vB00;
    CVector_ENM_DAY vB10;
    u8 padB20[0xB80 - 0xB20];
    f32 fB80;
    f32 fB84;
    u8 padB88[0xB94 - 0xB88];
    s32 iB94;
    s32 iB98;
    u8 padB9C[0xBA4 - 0xB9C];
    s32 iBA4;
    f32 fBA8;
    u8 padBAC[0xBB8 - 0xBAC];
    f32 fBB8;
    u8 padBBC[0xBDC - 0xBBC];
    s32 iBDC[2];
    u8 padBE4[0xD00 - 0xBE4];
    CVector_ENM_DAY vD00;
    f32 fD10;
    u8 padD14[0xD20 - 0xD14];
    O_009139F0* pD20;
    s32 iD24;
    s32 iD28;
};
struct V3_9139F0 { f32 x, y, z; };
struct Mgr9139F0 { u8 b0; char pad[3]; void* w4; };
extern "C" {
extern O_009139F0* D_008740A0;
extern const f32 D_00943EA8[];
extern const f32 D_00943E74[];
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_009488D0[];
extern Mgr9139F0* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_009488C0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, void* m, s32 b, s32 c);
void func_002C5000(void* a, s32 b, s32 c, s32 d);
s32 func_002C5D30(s32 id, const CVector_ENM_DAY& v, f32 f, s32 a, s32 b);
CVector_ENM_DAY func_001F9D00(const void* m);
void func_0039C9E0(void* p, f32 f, s32 a, s32 b, s32 c);
f32 func_00238420(void* p);
void func_00238480(void* p, CVector_ENM_DAY* v);
void func_00238560(void* p, f32 t, CVector_ENM_DAY* v);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& a);
CVector_ENM_DAY func_00911040(O_009139F0* self, CVector_ENM_DAY v);
void func_00278B40(O_009139F0* o, const CVector_ENM_DAY& v);
f32 func_001EC4E0(f32 v);
}
extern "C" f32 fabsf(f32);
inline void* GetMgrA() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_009488D0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
inline Mgr9139F0* GetMgrB() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_009488C0);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr9139F0*)D_009481A0;
    }
    return D_00873264;
}
inline void PlaySe(O_009139F0* p, s32 se) {
    if (p->iD28 != se) {
        s32 id = p->iD24;
        if (id >= 0) {
            Mgr9139F0* m = GetMgrB();
            if (m && m->b0 && m->w4) func_002C5000(m->w4, id, -1, -1);
        }
        p->iD24 = func_002C5D30(se, func_001F9D00(p->unk4D0), 0.0f, 0, 0);
        p->iD28 = se;
    }
}
extern "C" {
s32 func_00912E70(O_009139F0* s);
f32 func_005189C0(s32 a);
f32 func_00518920(s32 a);
void func_00910400(O_009139F0* s);
void func_009166E0(O_009139F0* s, s32 a);
CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY* v);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_00910FA0(O_009139F0* self, CVector_ENM_DAY v);
}
inline s32 ToIdx(f32 d) { return (s32)(182.044449f * d); }
extern "C" void func_009139F0(O_009139F0* s) {
    f32 old = s->f9D4;
    s->f9D4 = s->f9D4 - func_001EC4E0(s->fAA8);
    func_008CF260(&s->vD00, s->vB00);
    s->fD10 = 8.0f;
    switch (s->h9A4) {
    case 0:
        if (s->f9D4 <= func_001EC4E0(80.0f)) {
            if (func_00912E70(s)) s->h9A4++;
        }
    case 1:
        s->vB10.x = s->v9C0.x + (s->v9B0.x - s->v9C0.x) * func_005189C0(ToIdx(90.0f * (s->f9D8 - old) / s->f9D8));
        s->vB10.z = s->v9B0.z + (s->v9C0.z - s->v9B0.z) * func_00518920(ToIdx(90.0f * (s->f9D8 - old) / s->f9D8));
        s->vB10.y = s->v9C0.y;
        if (s->f9D4 <= 0.0f) {
            if (s->p594) func_0039C9E0(s->p594, 0.2f, 0xE, 0, 0);
            s->iB94 = 0;
            s->fB84 = D_00943EA8[0];
            s->fBB8 = 15.0f;
            s->fBA8 = 0.02f;
            s->fAAC = 1.0f;
            s->iB98 = 1;
            s->h9A4++;
            func_00910400(s);
            func_002C5D30(0x22DAE, func_001F9D00(s->unk4D0), 500.0f, 0, 0);
            PlaySe(s, 0x32DAE);
        }
        break;
    default:
        func_008CF260(&s->vB10, s->v9C0);
        if (s->v28()) {
            if (s->vB10.x < 0.0f) s->iBA4 = 1;
            else s->iBA4 = 0;
            func_009166E0(s, 3);
            if (s->p594) func_0039C9E0(s->p594, 1.0f, 1, 1, 0);
            s->iB94 = 0;
            s->fB84 = D_00943E74[0];
            s->fBB8 = 15.0f;
            s->fBA8 = 0.02f;
            s->fAAC = 1.0f;
            func_008CF260(&s->vD00, func_008CF2B0(&s->vB00));
            s->fD10 = 180.0f;
        }
    }
    {
        CVector_ENM_DAY p;
        func_00238480(s->pA8C, &p);
        func_001F92E0(&s->vB10, func_00910FA0(s, func_008D0AE0(p, s->vAF0)));
    }
}
