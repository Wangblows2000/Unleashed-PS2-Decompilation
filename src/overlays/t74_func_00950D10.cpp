#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
};
class UnkVirt_00950D10 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual CC_001FA490* v24();
};
struct O : public UnkVirt_00950D10 {
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    void* p594;
    char pad598[0x998 - 0x598];
    char m998[0x9EC - 0x998];
    f32 f9EC;
    char pad9F0[0xCC0 - 0x9F0];
    char mCC0[0xD34 - 0xCC0];
    s32 iD34;
    char padD38[0xD5C - 0xD38];
    s32 iD5C;
    char padD60[4];
    s32 iD64;
    char padD68[0xD80 - 0xD68];
    s32 iD80;
    char padD84[0xD94 - 0xD84];
    s32 iD94;
    s32 iD98;
    char padD9C[0xFE4 - 0xD9C];
    s32 iFE4;
    char padFE8[0x1060 - 0xFE8];
    s32 i1060;
    char pad1064[0x1070 - 0x1064];
    CVector_ENM_NIGH v1070[3];
    char pad10A0[4];
    s32 i10A4;
    char pad10A8[0x10C0 - 0x10A8];
    s32 i10C0;
};
struct T {
    char pad0[0x60];
    CVector_ENM_NIGH v60;
    CVector_ENM_NIGH v70;
    f32 f80;
    f32 f84;
    s32 st;
    s32 n;
    s32 h90;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839A0[];
extern u8 D_007C2DE0[];
extern u8 D_0097FB78[];
extern u8 D_0097FB80[];
extern u8 D_0097FB88[];
s32 func_002AF860(void* m, s32 h);
void func_002AFCB0(void* m, s32 h, s32 a);
struct Prm { char pad[0x18]; f32 f18; f32 f1C; };
Prm* func_002EF2E0();
Prm* func_002EF640();
s32 func_00921960(O* o, void* p, f32 k);
s32 func_00922850(O* o, f32 k);
void func_0092AC70(O* o, void* p);
void func_0092C160(O* o, s32 a, s32 b, s32 c, s32 d, f32 f);
O* func_00164070();
f32* func_00164090(T* s);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, CC_001FA490* mtx, s32 a, s32 b);
void func_001F9D70(CC_001FA490* m, const CVector_ENM_NIGH& v);
s32 func_00680488();
double func_00688688(f32 f);
s32 func_005395E0(double a, double b);
s32 func_00279020(O* o, const CVector_ENM_NIGH& v);
s32 func_00921890(O* o, s32 a, s32 b, s32 c);
void func_009218E0(O* o);
void func_00278B40(O* o, CVector_ENM_NIGH* v);
void func_00932160(O* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_00922D30(O* o, s32 a, s32 b, s32 c);
f32 func_0039C0D0(void* p);
void func_0039C070(void* p, f32 f);
void func_00931600(O* o, void* p);
}
extern "C" CVector_ENM_NIGH func_001F9C90(const CC_001FA490& m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const CC_001FA490& m);
extern "C" CVector_ENM_NIGH func_001F9C80(const CC_001FA490& m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const CC_001FA490& m);
extern "C" CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008DEE50(const CVector_ENM_NIGH& a, const void* b);
extern "C" CVector_ENM_NIGH func_00922820(O* o);
extern "C" CC_001FA490 func_00922840(O* o);
extern "C" s32 func_00922520(O* o, CVector_ENM_NIGH v);
extern "C" void func_00920E10(O* o, CVector_ENM_NIGH v);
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
extern "C" void EnmFireMaster_CStateAvoid_vfunc05_ENM_NIGH(T* s) {
    O* o = func_00164070();
    s32 st = s->st;
    if (st == 0) {
        CC_001FA490 m(D_007C2DE0);
        CVector_ENM_NIGH v(o->v520);
        v.y += 1.0f;
        func_001F9D70(&m, v);
        s->h90 = func_002AF780(GetMgr(), 0x3E, &m, 0, 1);
        o->iD64 = 0;
        s->st = 1;
    } else if (st == 1) {
        CVector_ENM_NIGH p(o->v520);
        s32 n = s->n;
        if (n < 5) {
            f32 k = s->f84 + 1.5f * (4.656613e-10f * (f32)func_00680488());
            if (o->iD34 == 1) {
                if (4.656613e-10f * (f32)func_00680488() > 0.5f) {
                    CVector_ENM_NIGH a = func_001F9C90(*o->v24());
                    func_008D0250(a, func_001F93C0(a));
                    func_008D0250(s->v60, func_008D1D10(p, func_008D29B0(a, k)));
                } else {
                    CVector_ENM_NIGH a = func_001F9CA0(*o->v24());
                    func_008D0250(a, func_001F93C0(a));
                    func_008D0250(s->v60, func_008D1D10(p, func_008D29B0(a, k)));
                }
            } else if (o->iD34 == 2) {
                CC_001FA490 a = func_00922840(o);
                CVector_ENM_NIGH b;
                if (s->n == 0) {
                    func_008D0250(b, func_008D29C0(func_001F9C80(a)));
                } else if (s->n == 1) {
                    func_008D0250(b, func_001F9C80(a));
                } else if (s->n == 2) {
                    s->n = 4;
                    func_008D0250(b, func_001F9CF0(a));
                }
                func_008D0250(b, func_001F93C0(b));
                CVector_ENM_NIGH c = func_008D1D10(func_001F9D00(a), func_008D29B0(b, 1.5f));
                func_008D0250(s->v60, c);
            } else if (o->iD34 == 3) {
                func_008DEE50(s->v60, o->m998);
                s->v60.y += 1.0f;
            } else if (o->iD34 == 4) {
                s32 i = (s32)(3.0f * (4.656613e-10f * (f32)func_00680488()));
                if (i > 2) i = 2;
                func_008D0250(s->v60, o->v1070[i]);
            }
        } else if (n == 5) {
            func_008D0250(s->v60, s->v70);
        } else if (n > 5) {
            func_008DEE50(s->v60, o->m998);
            s->v60.y += 1.0f;
        }
        if (o->iD34 != 4) {
            if (func_00922820(o).y + 1.0f > s->v60.y && s->n < 5) {
                s->v60.y = func_00922820(o).y + 1.0f;
            }
        }
        if (func_00922520(o, s->v60) || o->iD34 == 4 || s->n > 5) {
            o->iD94 = 1;
            o->iD98 = 1;
            s->f80 = 0.0f;
            s->st = 100;
        } else {
            s->f84 -= 0.5f;
            if (s->f84 < -0.5f) s->f84 = -0.5f;
            s->n++;
        }
    } else if (st == 100) {
        if (o->iD34 != 4) {
            func_00920E10(o, s->v60);
        }
        if (o->iD98 == 0 && s->n < 5 && o->iD34 != 4) {
            s->n++;
            s->st = 1;
        } else {
            s->f80 = s->f80 + 0.016666668f * *func_00164090(s);
            if (func_005395E0(func_00688688(s->f80), 0.25)) {
                s->st = 2;
            }
        }
    } else if (st == 2) {
        s32 r = func_00279020(o, func_008D2A00(func_00922820(o), o->v520));
        o->iD5C += func_00921890(o, o->iD5C, r, 0x7FFF);
        func_009218E0(o);
        func_00278B40(o, &s->v60);
        if (o->iD34 == 4 || o->i1060 < 2) {
            o->i10C0 = 1;
        } else {
            o->iD80 = 1;
        }
        if (func_002AF860(GetMgr(), o->i10A4)) {
            func_002AFCB0(GetMgr(), o->i10A4, 0);
        }
        func_0092C160(o, 0x1C, 1, 0, 0, 0.2f);
        o->iD64 = 1;
        CC_001FA490 m(D_007C2DE0);
        CVector_ENM_NIGH v(o->v520);
        v.y += 1.0f;
        func_001F9D70(&m, v);
        s->h90 = func_002AF780(GetMgr(), 0x3F, &m, 0, 1);
        func_00922D30(o, 0xA33AE, 0, -1);
        s->st = 3;
    } else if (st == 3) {
        if (func_00921960(o, o->mCC0, func_002EF640()->f1C) == 1) {
            func_0092AC70(o, D_0097FB88);
        } else if (func_00922850(o, o->f9EC)) {
            func_0092AC70(o, D_0097FB80);
        } else {
            func_0092AC70(o, D_0097FB78);
        }
    }
}
