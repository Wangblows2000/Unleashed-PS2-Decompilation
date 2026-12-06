#include "common.h"
struct CC_001FA490 { u32 m[16]; CC_001FA490(const void* src); };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F94C0(CVector_ENM_NIGH* p);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
struct M40 { u32 m[16]; };
struct P_009687D0 { f32 a; s32 b; P_009687D0() : a(0), b(0) {} };
class UnkVirt_009687D0 {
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
    char pad598[0x470];
    void* pA08;
    s32 iA0C;
    s32 iA10;
    s32 iA14;
    char padA18[0x4];
    s32 iA1C;
    s32 iA20;
    char padA24[0x18];
    s32 iA3C;
    s32 iA40;
    char padA44[0x20];
    f32 fA64;
    char padA68[0x8];
    f32 fA70;
    f32 fA74;
    f32 fA78;
    char padA7C[0x8];
    f32 fA84;
    char padA88[0x3C];
    f32 fAC4;
    char padAC8[0x4];
    f32 fACC;
    f32 fAD0;
    char padAD4[0x8];
    s32 iADC;
    char padAE0[0x10];
    char aAF0[0xFC];
    char aBEC[0xA4];
    char aC90[0x4];
};
class UnkVirtA_009687D0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(f32 f);
};
class UnkVirtB_009687D0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual s32 v7();
};
extern "C" {
extern char* D_00872F48;
extern char* D_00872D94;
extern UnkVirtB_009687D0* D_00872CAC;
extern f32 D_008709B4;
extern char D_00981C98[];
s32 func_00681890(void* a, const char* n);
void func_00968ED0(UnkVirt_009687D0* s, const char* n);
void func_00969220(UnkVirt_009687D0* s, f32 dt);
void func_00161D50(void* a, P_009687D0* p);
CVector_ENM_NIGH func_008E5780(void* p);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
CVector_ENM_NIGH func_001FA620(const void* m, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
void func_009692E0(UnkVirt_009687D0* s, f32 dt);
void func_0023B0D0(UnkVirt_009687D0* s, s32 f);
M40 func_0096A090(UnkVirt_009687D0* s);
void func_00279180(UnkVirt_009687D0* s);
void func_002AEAF0(void* a, void* b);
void func_002AEB30(void* a, void* b);
void func_002AEB60(void* a);
void func_00969BA0(UnkVirt_009687D0* s);
void Matrix4_Multiply(void* a, s32 b, void* c);
void func_00508CC0(void* a, s32 b, void* c, s32 d, f32* e, s32 f);
void func_00969A90(UnkVirt_009687D0* s, s32 a);
void func_0023B010(UnkVirt_009687D0* s, void* m);
void func_00388EA0(void* a, void* b);
}
extern "C" void func_009687D0(UnkVirt_009687D0* s, f32 dt) {
    if (s->f524 < *(f32*)(D_00872F48 + 0x168)) {
        if (func_00681890(s->pA08, D_00981C98)) {
            func_00968ED0(s, D_00981C98);
        }
    }
    s->iADC = (s32)((f32)s->iADC + dt);
    func_00969220(s, dt);
    P_009687D0 p;
    p.a = dt;
    p.b = s->iADC;
    func_00161D50(s->aBEC, &p);
    if (s->iA0C) {
        if (s->iA10) {
            s->fA74 = s->fA84 * D_008709B4;
        } else {
            s->fA74 = s->fA74 + 2.0f * s->fA84 * D_008709B4;
        }
    } else if (!s->iA40) {
        f32 v = s->fAD0 - (s->f524 - s->fA64);
        s->fA74 = v;
        if (v > 3.0f) {
            s->fA74 = 3.0f;
        } else if (v < -3.0f) {
            s->fA74 = -3.0f;
        }
    } else {
        s->fA74 = 0.0f;
    }
    if (!s->iA3C) {
        CVector_ENM_NIGH w(func_008E5780(s->p594 + 0x20).x, func_008E5780(s->p594 + 0x20).y, func_008E5780(s->p594 + 0x20).z);
        CVector_ENM_NIGH u;
        func_001F94D0(&w, -0.5f);
        f32 t = w.z;
        w.z = w.y;
        w.y = t;
        w.y = w.y * -1.0f;
        func_008D0250(&u, func_001FA620(s->aAF0, w));
        s->fA70 = 0.0f;
        s->fA78 = 0.0f;
        f32 v = u.y;
        s->fA74 = v;
        if (v > 10.0f || v < -10.0f) s->fA74 = 0.0f;
    }
    if (s->iA14) func_009692E0(s, dt);
    if (s->iA1C) {
        func_0023B0D0(s, 0);
    } else {
        func_0023B0D0(s, 1);
    }
    if (s->iA1C) func_0096A090(s);
    if (s->iA20) {
        func_00279180(s);
        ((UnkVirtA_009687D0*)s->p594)->v13(dt * s->fACC);
        if (s->pD8) {
            func_002AEAF0(s->pD8, s->a520);
            func_002AEB30(s->pD8, s->a530);
            func_002AEB60(s->pD8);
        }
        func_00969BA0(s);
        void* o = *(void**)(D_00872D94 + 0x60);
        if (o) {
            f32 sc[3] = {0.8f, 1.2f, 0.8f};
            s32 a = D_00872CAC->v7();
            Matrix4_Multiply(s->a550, a, s->v24());
            func_00508CC0(o, 0, s->a550, 0, sc, 0);
        }
    }
    if (s->fAC4 > 0.0f) {
        s->fAC4 -= dt;
        if (s->fAC4 <= 0.0f) {
            s->fAC4 = 0.0f;
            func_00969A90(s, 0);
        }
    }
    func_0023B010(s, s->v24());
    func_00388EA0(s->aC90, s->a520);
}
