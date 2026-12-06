#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Mtx {
    char b[0x40];
    Mtx(const Mtx& o) { func_001FA490(this, &o); }
};
class UnkVirt_0094DAC0 {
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
struct O : public UnkVirt_0094DAC0 {
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0xCB0 - 0x530];
    CVector_ENM_NIGH vCB0;
    char padCC0[0xCD0 - 0xCC0];
    CVector_ENM_NIGH vCD0;
    char padCE0[0xD34 - 0xCE0];
    s32 iD34;
    char padD38[0xD58 - 0xD38];
    f32 fD58;
    s32 iD5C;
    char padD60[0xD80 - 0xD60];
    s32 iD80;
    char padD84[0xD90 - 0xD84];
    s32 iD90;
    char padD94[0xD9C - 0xD94];
    s32 iD9C;
    s32 iDA0;
    char padDA4[0x1060 - 0xDA4];
    s32 i1060;
    char pad1064[0x10A4 - 0x1064];
    s32 i10A4;
    char pad10A8[0x10B8 - 0x10A8];
    f32 f10B8;
    char pad10BC[4];
    s32 i10C0;
};
struct T {
    char pad0[0x5C];
    s32 st;
    char pad60[4];
    f32 f64;
    f32 f68;
    s32 i6C;
};
struct Prm { char pad[0xC]; f32 fC; f32 f10; f32 f14; f32 f18; f32 f1C; f32 f20; };
extern "C" {
extern u8 D_0097FB90[];
extern u8 D_0097FBA0[];
extern u8 D_0097FBA8[];
extern u8 D_0097FBB0[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839A0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 h);
void func_002AFC50(void* m, s32 h);
void func_0092AE20(void* o, s32 a);
void Vec3_Normalize(CVector_ENM_NIGH& v);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
O* func_00164070();
f32* func_00164090(T* s);
s32 func_002F9570();
Prm* func_002EF640();
s32 func_00680488();
double func_00688688(f32 f);
s32 func_00539590(double a, double b);
s32 func_005395E0(double a, double b);
s32 func_00279020(O* o, const CVector_ENM_NIGH& v);
s32 func_00921890(O* o, s32 a, s32 b, s32 c);
void func_009218E0(O* o);
void func_00921750(O* o, CVector_ENM_NIGH* v, s32 n, f32 k);
s32 func_00921960(O* o, CVector_ENM_NIGH* v, f32 k);
s32 func_00922910(O* o);
s32 func_009222D0(O* o, Mtx m, s32 a, s32 b, f32 k);
void func_0092C160(O* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_0092AC70(O* o, void* p);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_001F94F0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
}
extern "C" CVector_ENM_NIGH func_00922820(O* o);
extern "C" Mtx func_00922840(O* o);
extern "C" CVector_ENM_NIGH func_001F9C80(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008DB220(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
extern "C" CVector_ENM_NIGH func_001F9C90(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839A0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmFireMaster_CStateKamae_vfunc05_ENM_NIGH(T* s) {
    O* o = func_00164070();
    if (func_002F9570()) {
        func_0092AC70(o, D_0097FB90);
        return;
    }
    if (o->i1060 < 2) {
        o->i1060 = 1;
        func_0092AC70(o, D_0097FBA0);
        return;
    }
    f32 dt = 0.016666668f * *func_00164090(s);
    if (o->f10B8 > 0.0f) {
        if ((o->f10B8 -= dt) < 0.0f) {
            if (func_002AF860(GetMgr(), o->i10A4)) {
                o->f10B8 = 0.0f;
                func_002AFC50(GetMgr(), o->i10A4);
            }
        }
    }
    if (o->f10B8 <= 0.0f) {
        if (!func_002AF860(GetMgr(), o->i10A4) && o->iD9C != 0) {
            func_0092AE20(o, 1);
            o->iD80 = 0;
            o->i10C0 = 0;
            o->i1060 = 1;
            o->iD34 = 4;
            o->iDA0 = 0;
            func_0092AC70(o, D_0097FBA8);
            return;
        }
    }
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b = func_00922820(o);
    CVector_ENM_NIGH c(o->v520);
    if (o->f10B8 != 0.0f) {
        s->f64 += dt;
        if (s->f64 > o->fD58) {
            if (func_00921960(o, &b, func_002EF640()->f18) == 1) {
                s->st = 0;
            } else {
                func_0092AC70(o, D_0097FBB0);
                return;
            }
        }
    }
    s32 r = func_00279020(o, func_008D2A00(b, c));
    o->iD5C += func_00921890(o, o->iD5C, r, (s32)func_002EF640()->f14);
    func_009218E0(o);
    switch (s->st) {
    case 0:
        if (o->iD90 == 0) {
            func_00921750(o, &b, (s32)func_002EF640()->f14, func_002EF640()->fC);
        } else {
            func_0092C160(o, 0x1C, 1, 0, 0, 0.2f);
            s->st = 0x14;
        }
        if (func_00921960(o, &b, func_002EF640()->f18) == 0) {
            func_0092C160(o, 0x1C, 1, 0, 0, 0.2f);
            s->st = 1;
        }
        break;
    case 1:
        o->vCD0.x *= 0.92f;
        o->vCD0.z *= 0.92f;
        if (func_00921960(o, &b, func_002EF640()->f1C) == 1) {
            func_0092C160(o, 0x1E, 1, 0, 0, 0.2f);
            s->st = 0;
            return;
        }
        if (func_00922910(o)) {
            CVector_ENM_NIGH e = func_001F9C80(func_00922840(o));
            if (func_00539590(func_00688688(func_001F96E0(o->vCB0, e)), -0.3)) {
                CVector_ENM_NIGH g = func_008DB220(o->vCB0, e);
                if (g.y < 0.0f) {
                    s->i6C = 1;
                } else {
                    s->i6C = 0;
                }
                f32 len = func_001F94F0(b, c);
                if (func_009222D0(o, o->v24(), s->i6C, 1, len) == 0) {
                    s->i6C = (u8)((s->i6C != 0) ^ 1);
                    if (func_009222D0(o, o->v24(), s->i6C, 1, len) == 0 && o->iD9C != 0) {
                        o->iDA0 = 0;
                        o->iD34 = 2;
                        func_0092AC70(o, D_0097FBA8);
                        return;
                    }
                }
                if (s->i6C != 0) {
                    func_0092C160(o, 0x1F, 1, 0, 0, 0.2f);
                } else {
                    func_0092C160(o, 0x20, 1, 0, 0, 0.2f);
                }
                s->st = 2;
                return;
            }
        }
        break;
    case 2: {
        CVector_ENM_NIGH d = func_008D2A00(b, c);
        CVector_ENM_NIGH f;
        if (s->i6C != 0) {
            func_008D0250(f, func_001F9C90(o->v24()));
        } else {
            func_008D0250(f, func_001F9CA0(o->v24()));
        }
        Vec3_Normalize(f);
        func_001F94D0(&f, 3.0f);
        func_008D0250(d, func_008D1D10(d, f));
        Vec3_Normalize(d);
        f32 k = func_002EF640()->fC;
        o->vCD0.x = d.x * k;
        o->vCD0.z = d.z * k;
        if (func_00922910(o)) {
            CVector_ENM_NIGH e = func_001F9C80(func_00922840(o));
            if (func_005395E0(func_00688688(func_001F96E0(o->vCB0, e)), 0.2)) {
                func_0092C160(o, 0x1C, 1, 0, 0, 0.2f);
                s->st = 1;
            }
        }
        break;
    }
    case 0x14:
        o->vCD0.x *= 0.92f;
        o->vCD0.z *= 0.92f;
        if (o->iD90 == 0) {
            func_0092C160(o, 0x1E, 1, 0, 0, 0.2f);
            s->st = 0;
        }
        break;
    }
}
