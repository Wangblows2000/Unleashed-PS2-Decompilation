#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct P914590;
class O_00914590 {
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
    P914590* p594;
    u8 pad598[0x9A4 - 0x598];
    s16 h9A4;
    u8 pad9A6[0x9B0 - 0x9A6];
    CVector_ENM_DAY v9B0;
    CVector_ENM_DAY v9C0;
    u8 pad9D0[4];
    f32 f9D4;
    f32 f9D8;
    u8 pad9DC[0xA00 - 0x9DC];
    u16 hA00;
    u16 hA02;
    u8 padA04[8];
    s8 bA0C;
    u8 padA0D[0xA84 - 0xA0D];
    f32 fA84;
    f32 fA88;
    void* pA8C;
    u8 padA90[0xAA0 - 0xA90];
    s32 iAA0;
    s32 iAA4;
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
    O_00914590* pD20;
    s32 iD24;
    s32 iD28;
};
struct P914590 { u8 pad0[0x128]; s32 w128; };
struct V3_914590 { f32 x, y, z; };
struct Mgr914590 { u8 b0; char pad[3]; void* w4; };
extern "C" {
extern O_00914590* D_008740A0;
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_009488D0[];
extern Mgr914590* D_00873264;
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
CVector_ENM_DAY func_00911040(O_00914590* self, CVector_ENM_DAY v);
void func_00278B40(O_00914590* o, const CVector_ENM_DAY& v);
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
inline Mgr914590* GetMgrB() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_009488C0);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr914590*)D_009481A0;
    }
    return D_00873264;
}
inline void PlaySe(O_00914590* p, s32 se) {
    if (p->iD28 != se) {
        s32 id = p->iD24;
        if (id >= 0) {
            Mgr914590* m = GetMgrB();
            if (m && m->b0 && m->w4) func_002C5000(m->w4, id, -1, -1);
        }
        p->iD24 = func_002C5D30(se, func_001F9D00(p->unk4D0), 0.0f, 0, 0);
        p->iD28 = se;
    }
}
extern "C" void func_001FA490(void* d, const void* s);
struct M914590 {
    f32 m[16];
    M914590() {}
    M914590(const void* o) { func_001FA490(this, o); }
};
extern "C" {
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& a, f32 f);
CVector_ENM_DAY func_008E4F30(const CVector_ENM_DAY& a, f32 f);
CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY* v);
void func_001F9D70(M914590* m, const CVector_ENM_DAY& v);
void func_001FA090(M914590* m, f32 x, f32 y, f32 z);
void func_002AFB80(void* mgr, s32 a, s32 b, s32 c);
s32 func_00278A50(O_00914590* s);
void func_009166E0(O_00914590* s, s32 a);
void func_009102E0(O_00914590* s);
}
extern "C" void func_00914590(O_00914590* s) {
    switch (s->bA0C) {
    case 0: {
        CVector_ENM_DAY a(s->vB10);
        CVector_ENM_DAY b(s->fB80, s->fA84, s->fA88);
        s32 n = s->hA00;
        u32 k = (u16)(((n + 1) * n) / 2);
        CVector_ENM_DAY r = func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(b, a), (f32)(u32)(u16)((u16)k - (n * (n - 1)) / 2)), (f32)(u32)k), a);
        s->vB10.x = r.x;
        s->vB10.z = r.z;
        if (s->hA00 == s->hA02 - 1) {
            M914590 m(s->unk4D0);
            CVector_ENM_DAY c = func_001F9D00(s->unk4D0);
            c.y = c.y + 1.0f;
            func_001F9D70(&m, c);
            func_001FA090(&m, 4.0f, 4.0f, 4.0f);
            s32 h = func_002AF780(GetMgrA(), 3, &m, 0, 1);
            func_002AFB80(GetMgrA(), h, 0, 1);
        }
        s->fAAC = s->fAAC - 5.0f / (f32)(u32)s->hA02;
        if (--s->hA00 <= 0) {
            s->fAAC = s->fAAC / 2.0f;
            s->iB98 = 1;
            s->bA0C++;
        }
        break;
    }
    default:
        if ((u32)s->p594->w128 >= 2) {
            if (func_00278A50(s)) {
                func_009166E0(s, 3);
            } else {
                M914590 m(s->unk4D0);
                func_001FA090(&m, 3.0f, 3.0f, 3.0f);
                func_002AF780(GetMgrA(), 0, &m, 0, 1);
                func_002C5D30(0xA2DAE, func_001F9D00(s->unk4D0), 500.0f, 0, 0);
                s->iAA4 = 1;
                s->iAA0 = 0;
                func_009102E0(s);
                return;
            }
        }
    }
    func_008CF260(&s->vD00, func_008CF2B0(&s->vB00));
    s->fD10 = 1.5f;
}
