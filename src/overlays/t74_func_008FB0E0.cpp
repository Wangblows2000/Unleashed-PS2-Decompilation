#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Mtx {
    char b[0x40];
    Mtx() {}
    Mtx(const void* s) { func_001FA490(this, s); }
    Mtx(const Mtx& o) { func_001FA490(this, &o); }
    Mtx& operator=(Mtx o) { func_001FA490(this, &o); return *this; }
};
struct Q { f32 v[4]; Q(const void* axis, s32 ang); };
extern "C" void func_001F8AC0(void* q, const void* axis, s32 ang);
inline Q::Q(const void* axis, s32 ang) { func_001F8AC0(this, axis, ang); }
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; } };
struct TP { f32 t; s32 n; TP() : t(0), n(0) {} };
class UnkVirt_008FB0E0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual Mtx& v24();
};
class UnkVirt_P594 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(f32 f);
};
class UnkVirt_872CAC {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7();
};
struct O : public UnkVirt_008FB0E0 {
    char pad20[0xD8 - 0x20];
    void* pD8;
    char padDC[0x520 - 0xDC];
    CVector_ENM_NIGH v520;
    char v530[0x550 - 0x530];
    char m550[0x594 - 0x550];
    UnkVirt_P594* p594;
    char pad598[0x990 - 0x598];
    void* p990;
    char pad994[0xA18 - 0x994];
    s32 iA18;
    char padA1C[0xA48 - 0xA1C];
    char* pA48;
    char padA4C[0xAB0 - 0xA4C];
    char mAB0[0xAF0 - 0xAB0];
    CVector_ENM_NIGH vAF0;
    char padB00[0xB10 - 0xB00];
    f32 fB10;
    f32 fB14;
    f32 fB18;
    char padB1C[0xB24 - 0xB1C];
    f32 fB24;
    char padB28[0xB94 - 0xB28];
    s32 iB94;
    s32 iB98;
    char padB9C[0xBA8 - 0xB9C];
    f32 fBA8;
    f32 fBAC;
    f32 fBB0;
    char padBB4[0xBBC - 0xBB4];
    s32 iBBC;
    char padBC0[4];
    s32 iBC4;
    char padBC8[0xBD0 - 0xBC8];
    s32 iBD0;
    s32 iBD4;
    s32 iBD8;
    char padBDC[0xBE8 - 0xBDC];
    s32 iBE8;
    s32 iBEC;
    s32 iBF0;
    char padBF4[0xC14 - 0xBF4];
    char mC14[0xC6C - 0xC14];
    char mC6C[0xC80 - 0xC6C];
    s32 iC80;
    char padC84[0xC8C - 0xC84];
    s32 iC8C;
    char padC90[0xCA0 - 0xC90];
    Mtx mCA0;
    s32 iCE0;
    char padCE4[0xCF0 - 0xCE4];
    char mCF0[0xD80 - 0xCF0];
    CVector_ENM_NIGH vD80;
    s32 iD90;
};
struct G168 { char pad[0x168]; f32 f168; };
struct G60 { char pad[0x60]; void* p60; };
struct Prm { char pad[0x14]; f32 f14; char pad18[0x24 - 0x18]; f32 f24; };
extern "C" {
extern G168* D_00872F48;
extern G60* D_00872D94;
extern UnkVirt_872CAC* D_00872CAC;
extern char* D_00976AC8[];
extern char* D_00976AA8[];
extern f32 D_008709B4;
extern f32 D_007A7094[];
extern u8 D_007C2DE0[];
extern u8 D_00976B00[];
extern u8 D_00976B28[];
extern u8 D_00880F30[];
extern u8 D_00880F90[];
s32 func_00681890(char* a, char* b);
void func_008FBD00(O* o, char* n);
void func_008DFD20(O* o, f32 dt);
void func_00161D50(void* p, TP* t);
void func_008DF620(O* o, f32 dt);
void func_008FC050(O* o, Mtx* m);
void func_0039CCF0(void* p, void* name, Mtx* out, Mtx* in);
void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
void func_001F9E80(Mtx* m, const void* v);
void func_001FA0B0(Mtx* m, const CVector_ENM_NIGH& v);
Prm* func_002EEE00();
void func_00278C80(O* o, const CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b, f32 f, f32 g, f32 h);
s32 func_008DF940(O* o, const CVector_ENM_NIGH& v);
s32 func_008DF980(O* o, s32 a, s32 b, s32 c);
void func_008F9EE0(void* p, f32 dt);
void func_00279180(O* o);
void func_002AEAF0(void* p, const CVector_ENM_NIGH& v);
void func_002AEB30(void* p, void* q);
void func_002AEB60(void* p);
void func_008DF5D0(O* o);
void Matrix4_Multiply(void* d, void* a, Mtx& m);
void func_00508CC0(void* g, s32 a, void* b, s32 c, f32* d, s32 e);
void func_008DFF40(O* o);
void func_002F72F0(void* p, s32 a, O* o);
void func_002F7670(void* p, void* q, Mtx* m, O* o);
void func_002152F0(void* p, Mtx& m);
void func_00388EA0(void* p, const CVector_ENM_NIGH& v);
void func_008FBF00(O* o, s32 a, s32 b, s32 c, f32 f);
s32 func_0039CC40(void* p);
f32 func_008E0000(O* o, const CVector_ENM_NIGH& v);
}
extern "C" s32 func_008DFDF0(O* o, CVector_ENM_NIGH v);
extern "C" CVector_ENM_NIGH func_008E5780(void* p);
extern "C" CVector_ENM_NIGH func_001FA620(const void* m, const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9C80(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008DFEF0(O* o);
extern "C" CVector_ENM_NIGH func_008D0240(const Mtx& m, const void* v);
extern "C" Mtx func_001F8A30(const Q& q);
extern "C" void func_008FB0E0(O* o, f32 dt) {
    if (o->v520.y < D_00872F48->f168) {
        char* n = D_00976AC8[0];
        if (func_00681890(o->pA48, n)) func_008FBD00(o, n);
    }
    o->iB98 = (s32)((f32)o->iB98 + dt);
    func_008DFD20(o, dt);
    TP tp;
    tp.t = dt;
    tp.n = o->iB98;
    func_00161D50(o->mC14, &tp);
    if (o->iBD4 != 0) {
        if (o->iBD8 != 0) {
            o->fB14 = o->fB24 * D_008709B4;
        } else {
            o->fB14 = o->fB14 + o->fB24 * D_008709B4;
        }
    } else if (o->iA18 != 0) {
        if (o->iBE8 != 0) {
            o->fBB0 = 0.0f;
            if (!func_008DFDF0(o, o->v520)) {
                if (o->fB14 > 0.0f) o->fB14 = 0.0f;
                o->fB14 = o->fB14 + o->fB24 * D_008709B4;
            } else {
                o->fB14 = 0.0f;
            }
        } else if (o->fBB0 > 1.0f) {
            f32 d = o->fBA8 - o->v520.y;
            o->fB14 = d;
            if (d > 3.0f) o->fB14 = 3.0f;
            else if (d < -3.0f) o->fB14 = -3.0f;
        } else {
            o->fBB0 = o->fBB0 + 0.016666668f * dt;
            o->fB14 = 0.0f;
        }
    } else if (o->fBB0 > 1.0f) {
        f32 d = o->fBA8 - o->v520.y;
        o->fB14 = d;
        if (d > 3.0f) o->fB14 = 3.0f;
        else if (d < -3.0f) o->fB14 = -3.0f;
    } else {
        o->fBB0 = o->fBB0 + 0.016666668f * dt;
        o->fB14 = 0.0f;
    }
    if (o->iBF0 == 0) {
        CVector_ENM_NIGH r(func_008E5780((char*)o->p594 + 0x20).x, func_008E5780((char*)o->p594 + 0x20).y,
                     func_008E5780((char*)o->p594 + 0x20).z);
        CVector_ENM_NIGH w;
        func_008D0250(w, func_001FA620(o->mAB0, r));
        if (func_0039CC40(o->p594) == 3) {
            o->fB10 = 0.0f;
            o->fB18 = 0.0f;
            f32 t = 0.5f * w.y;
            o->fB14 = t;
            if (t > 20.0f || t < -20.0f) o->fB14 = 0.0f;
        }
    }
    if (o->iBD0 != 0) func_008DF620(o, dt);
    if (o->iBC4 != 0) {
        if (o->iC8C != 0) {
            Mtx n;
            Mtx m(o->v24());
            if (o->iCE0 == 0) {
                func_008FC050(o, &n);
                o->mCA0 = n;
            } else {
                func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 0.5f)));
                func_0039CCF0(o->p594, D_00976B28, &n, &m);
                o->mCA0 = n;
            }
            if (o->iC80 >= 3) {
                char* atk = D_00976AA8[0];
                if (o->pA48 != atk && o->iC80 == 4) {
                    if (o->iCE0 == 0) {
                        func_008D0250(o->vD80, func_008DFEF0(o));
                        func_008FBD00(o, atk);
                    } else if (func_008E0000(o, func_008DFEF0(o)) >= 0.8f) {
                        func_008D0250(o->vD80, func_008DFEF0(o));
                        func_008FBD00(o, atk);
                    }
                }
                CVector_ENM_NIGH dv = func_008D2A00(func_008DFEF0(o), o->v520);
                Mtx mm(D_007C2DE0);
                func_001F9E80(&mm, o->v530);
                f32 ang = 0.005493164f * func_002EEE00()->f14;
                func_00278C80(o, &dv, func_001F9C80(mm), 0.1f, ang, 10.0f);
                s32 h = func_008DF940(o, dv);
                o->iBBC += func_008DF980(o, o->iBBC, h, (s32)func_002EEE00()->f14);
                Q q(D_00880F90, o->iBBC);
                func_008D0250(o->vAF0, func_008D0240(func_001F8A30(q), D_00880F30));
            }
        } else {
            o->iC80 = 0;
        }
        func_008F9EE0(&o->iC80, dt);
        func_00279180(o);
        if (o->pD8 != 0) {
            func_002AEAF0(o->pD8, o->v520);
            func_002AEB30(o->pD8, o->v530);
            func_002AEB60(o->pD8);
        }
        o->p594->v13(dt * o->fBAC);
        func_008DF5D0(o);
        void* g = D_00872D94->p60;
        if (g) {
            f32 col[3] = {0.8f, 1.2f, 0.8f};
            void* x = D_00872CAC->v7();
            Matrix4_Multiply(o->m550, x, o->v24());
            func_00508CC0(g, 0, o->m550, 0, col, 0);
        }
    }
    func_008DFF40(o);
    if (o->iD90 != 0) {
        func_002F72F0(o->mCF0, 1, o);
        Mtx b;
        Mtx a(o->v24());
        func_0039CCF0(o->p594, D_00976B00, &b, &a);
        func_001FA0B0(&b, CVector_ENM_NIGH(-0.10414f, 0.03813f, 0.00197f));
        func_001F9E80(&b, &V4(-45.0f, 90.0f, -45.0f, 0.0f));
        func_002F7670(o->mCF0, o->p594, &b, o);
    } else {
        func_002F72F0(o->mCF0, 0, o);
    }
    if (o->p990 != 0) func_002152F0(o->p990, o->v24());
    func_00388EA0(o->mC6C, o->v520);
    if (o->iBEC != o->iBE8) {
        if (o->iBE8 == 0) {
            func_008FBF00(o, o->iB94, 1, 0, 0.2f);
            o->iC8C = 1;
            o->fB24 = D_007A7094[0];
        } else if (o->iA18 != 0) {
            o->fB24 = func_002EEE00()->f24;
            o->iC80 = 0;
        } else {
            o->iC80 = 0;
        }
        o->iBEC = o->iBE8;
        o->iBE8 = 0;
    } else {
        o->iBE8 = 0;
    }
}
