/* t73: ENM_NIGH 0x0092A3A0, 1576 bytes. Per-frame update of a night enemy; field roles UNKNOWN. */
#include "common.h"
struct CC_001FA490 { u32 m[16]; CC_001FA490(const void* src); };
struct CVector_ENM_NIGH { f32 x, y, z; virtual ~CVector_ENM_NIGH() {} };
struct T16_0092A3A0 { u32 a, b, c, d; };
struct P_0092A3A0 { f32 a; s32 b; P_0092A3A0() : a(0), b(0) {} };
class UnkVirt_0092A3A0 {
public:
    char p[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0xB8];
    void* pD8;
    char padDC[0x444];
    char a520[0x4];
    f32 f524;
    char pad528[0x8];
    char a530[0x4];
    char pad534[0x1C];
    char a550[0x4];
    char pad554[0x40];
    char* p594;
    char pad598[0x498];
    char aA30[0x4];
    char padA34[0x10];
    void* pA44;
    char padA48[0xB8];
    char aB00[0x4];
    char padB04[0x1D0];
    f32 fCD4;
    char padCD8[0xC];
    f32 fCE4;
    char padCE8[0xC];
    f32 fCF4;
    char padCF8[0x34];
    s32 iD2C;
    char padD30[0x4];
    s32 iD34;
    char padD38[0x4];
    f32 fD3C;
    f32 fD40;
    char padD44[0xC];
    f32 fD50;
    f32 fD54;
    char padD58[0xC];
    s32 iD64;
    char padD68[0x8];
    s32 iD70;
    s32 iD74;
    s32 iD78;
    char padD7C[0x4];
    s32 iD80;
    s32 iD84;
    char padD88[0x8];
    s32 iD90;
    char padD94[0x8];
    s32 iD9C;
    s32 iDA0;
    s32 iDA4;
    s32 iDA8;
    char padDAC[0x184];
    char aF30[0x4];
    char padF34[0x40];
    char aF74[0x4];
    char padF78[0x58];
    char aFD0[0x4];
    char padFD4[0x8C];
    s32 i1060;
    char pad1064[0x3C];
    s32 i10A0;
    s32 i10A4;
    char pad10A8[0x8];
    f32 f10B0;
};
class UnkVirtA_0092A3A0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(f32 f);
};
class UnkVirtB_0092A3A0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual s32 v7();
};
struct Mgr_0092A3A0 { u8 b[0x4C0]; };
extern "C" {
extern char* D_00872F48;
extern char* D_00872D94;
extern UnkVirtB_0092A3A0* D_00872CAC;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009837C0[];
extern f32 D_007A7094[];
extern f32 D_008709B4;
extern f32 D_0087006C;
s32 func_00278A50(UnkVirt_0092A3A0* s);
s32 func_00681890(void* a, const char* n);
extern char D_0097BB90[];
extern char D_0097BBD8[];
void func_0092AC70(UnkVirt_0092A3A0* s, const char* n);
void func_00921EF0(UnkVirt_0092A3A0* s, f32 dt);
void func_00161D50(void* a, P_0092A3A0* p);
void func_00921490(UnkVirt_0092A3A0* s, f32 dt);
void func_0023B0D0(UnkVirt_0092A3A0* s, s32 f);
CC_001FA490 func_00922DC0(UnkVirt_0092A3A0* s);
CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
void func_00278B40(UnkVirt_0092A3A0* s, const CVector_ENM_NIGH& v);
T16_0092A3A0 func_001F8B90(const CC_001FA490& m);
void func_00278BB0(UnkVirt_0092A3A0* s, const T16_0092A3A0& v);
void func_00279180(UnkVirt_0092A3A0* s);
void func_002AEAF0(void* a, void* b);
void func_002AEB30(void* a, void* b);
void func_002AEB60(void* a);
void func_00921440(UnkVirt_0092A3A0* s);
void Matrix4_Multiply(void* a, s32 b, void* c);
void func_00508CC0(void* a, s32 b, void* c, s32 d, f32* e, s32 f);
void func_00922920(UnkVirt_0092A3A0* s);
void func_00922870(UnkVirt_0092A3A0* s, s32 a, f32 f);
void* func_0039CC40(void* o);
void func_0029BE40(void* a, void* b, f32 f);
void func_0091D960(UnkVirt_0092A3A0* s, s32 a);
void func_0039CCF0(void* o, const char* n, void* b, CC_001FA490* m);
void func_002F72F0(void* a, s32 f, UnkVirt_0092A3A0* s);
void func_001FA0D0(CC_001FA490* m, f32 x, f32 y, f32 z);
void func_002F74B0(void* a, s32 f, CC_001FA490* m, UnkVirt_0092A3A0* s);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFA30(void* m, s32 id, CC_001FA490* mtx);
void func_00388EA0(void* a, void* b);
CVector_ENM_NIGH func_001F9CF0(const CC_001FA490& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(CC_001FA490* m, const CVector_ENM_NIGH& v);
void func_002F7670(void* a, void* b, CC_001FA490* m, UnkVirt_0092A3A0* s);
char* func_002EF640();
s32 func_00922D30(UnkVirt_0092A3A0* s, s32 id, s32 f, s32 h);
}
inline void* GetMgr_0092A3A0() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009837C0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_0092A3A0(UnkVirt_0092A3A0* s, f32 dt) {
    if (s->f524 < *(f32*)(D_00872F48 + 0x168)) {
        if (!func_00278A50(s)) {
            s->iDA8 = 1;
        } else if (func_00681890(s->pA44, D_0097BB90)) {
            if (s->iD9C) {
                s->iDA0 = 0;
                s->iD34 = 2;
                func_0092AC70(s, D_0097BB90);
            }
        }
    }
    s->iD2C = (s32)((f32)s->iD2C + dt);
    func_00921EF0(s, dt);
    P_0092A3A0 p;
    p.a = dt;
    p.b = s->iD2C;
    func_00161D50(s->aF74, &p);
    if (s->iD74) {
        if (s->iD78) {
            s->fCD4 = s->fCE4 * D_008709B4;
        } else {
            s->fCD4 = s->fCD4 + 2.0f * s->fCE4 * D_008709B4;
        }
    } else if (!s->iDA4) {
        f32 v = s->fD3C - (s->f524 - s->fCF4);
        s->fCD4 = v;
        if (v > 3.0f) {
            s->fCD4 = 3.0f;
        } else if (v < -3.0f) {
            s->fCD4 = -3.0f;
        }
    } else {
        s->fCD4 = 0.0f;
    }
    if (s->iD70) func_00921490(s, dt);
    if (s->iD84) {
        func_0023B0D0(s, 0);
    } else {
        func_0023B0D0(s, 1);
    }
    if (s->iD84) {
        CC_001FA490 m = func_00922DC0(s);
        func_00278B40(s, func_001F9D00(m));
        func_00278BB0(s, func_001F8B90(m));
    }
    if (s->iD64) {
        func_00279180(s);
        if (s->pD8) {
            func_002AEAF0(s->pD8, s->a520);
            func_002AEB30(s->pD8, s->a530);
            func_002AEB60(s->pD8);
        }
        ((UnkVirtA_0092A3A0*)s->p594)->v13(dt * s->fD40);
        func_00921440(s);
        void* o = *(void**)(D_00872D94 + 0x60);
        if (o) {
            f32 sc[3] = {0.8f, 1.2f, 0.8f};
            s32 a = D_00872CAC->v7();
            Matrix4_Multiply(s->a550, a, s->v24());
            func_00508CC0(o, 0, s->a550, 0, sc, 0);
        }
    }
    func_00922920(s);
    if (s->iD80) {
        func_002F72F0(s->aFD0, 1, s);
        CC_001FA490 m(s->v24());
        func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 1.0f)));
        func_002F7670(s->aFD0, s->p594, &m, s);
    } else {
        func_002F72F0(s->aFD0, 0, s);
    }
    if (s->fD50 > 0.0f) {
        s->fD50 -= dt;
        if (s->fD50 <= 0.0f) {
            s->fD50 = 0.0f;
            func_00922870(s, 0, D_007A7094[0]);
        }
    }
    if (s->p594) {
        CC_001FA490 m(s->v24());
        func_0039CCF0(s->p594, D_0097BBD8, s->aF30, &m);
    }
    if (s->i10A4 != -1) {
        if (func_002AF860(GetMgr_0092A3A0(), s->i10A4)) {
            CC_001FA490 m(s->v24());
            func_002AFA30(GetMgr_0092A3A0(), s->i10A4, &m);
        }
    }
    if (s->iD90) {
        s->f10B0 = s->f10B0 + D_0087006C * dt;
        if (s->f10B0 > *(f32*)(func_002EF640() + 0x40)) {
            s->iD90 = 0;
            s->f10B0 = 0.0f;
        }
    }
    char* o5 = s->p594;
    if (o5) {
        func_0029BE40(s->aB00, func_0039CC40(o5), *(f32*)(o5 + 0x110));
    }
    if (s->i1060 >= 2) {
        s32 h = s->i10A0;
        if (h == -1) s->i10A0 = func_00922D30(s, 0x733AE, 0, -1);
    } else {
        s32 h = s->i10A0;
        if (h != -1) s->i10A0 = func_00922D30(s, 0x733AE, 1, h);
    }
    func_00388EA0(s->aA30, s->a520);
}
