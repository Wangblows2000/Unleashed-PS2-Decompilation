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
class UnkVirt_008F7240 {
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
struct P594 { char pad[0x110]; f32 f110; };
struct O : public UnkVirt_008F7240 {
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    P594* p594;
    char pad598[0x9F8 - 0x598];
    f32 f9F8;
    char pad9FC[0xA14 - 0x9FC];
    s32 iA14;
    char padA18[0xA40 - 0xA18];
    s32 iA40;
    char padA44[0xA50 - 0xA44];
    s32 iA50;
    char padA54[0xA5C - 0xA54];
    s32 iA5C;
    s32 iA60;
    char padA64[0xA70 - 0xA64];
    CVector_ENM_NIGH vA70;
    char padA80[0xA90 - 0xA80];
    CVector_ENM_NIGH vA90;
    char padAA0[0xB0C - 0xAA0];
    s32 iB0C;
};
struct T {
    char pad0[0x60];
    CVector_ENM_NIGH v60;
    f32 f70;
    f32 f74;
    char pad78[4];
    s32 i7C;
    s32 h80;
    s32 i84;
};
struct Prm { char pad[0xC]; f32 fC; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009835D0[];
extern u8 D_009764B0[];
extern u8 D_009764D8[];
O* func_00164070();
f32* func_00164090(T* s);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 id, Mtx* mtx, s32 a, s32 b);
s32 func_002AF860(void* m, s32 h);
void func_002AFA30(void* m, s32 h, Mtx* mtx);
void func_002AFBD0(void* m, s32 h);
void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
void func_001F9F00(Mtx* m, f32 k);
f32 Vec3_Normalize(CVector_ENM_NIGH& v);
f32 func_001F93A0(const CVector_ENM_NIGH& v);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
Prm* func_002EE230();
s32 func_00279020(O* o, const CVector_ENM_NIGH& v);
void func_008F1B80(O* o, s32 a);
s32 func_008F1A90(O* o);
void func_008F1960(O* o, s32 a, s32 b, s32 c, f32 f);
s32 func_008F1C20(O* o, s32 a, s32 b, s32 c);
void func_008F1C70(O* o);
s32 func_008F2460(O* o, f32 k);
s32 func_008F0470(O* o);
void func_008F0970(O* o, void* p);
}
extern "C" CVector_ENM_NIGH func_008F0CC0(O* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_001F9C80(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009835D0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmKillerBee_CStateAttack_vfunc05_ENM_NIGH(T* s) {
    s32 r0;
    s32 r1;
    s32 spd;
    O* o = func_00164070();
    s32 st = s->i7C;
    if (st == 0) {
        if (s->i84 == 0 && o->iB0C == 1 && o->p594->f110 >= 13.0f) {
            o->iA40 = 1;
            func_008F1B80(o, 0x435AE);
            s->i84 = 1;
        }
        if (func_008F1A90(o)) {
            o->vA90.x = 0.0f;
            o->vA90.z = 0.0f;
            CVector_ENM_NIGH d = func_008D2A00(o->v520, func_008F0CC0(o));
            f32 dot = func_001F96E0(d, o->vA70);
            func_008D0250(s->v60, o->vA70);
            o->iA40 = 0;
            if (dot > 0.0f) {
                CVector_ENM_NIGH e = func_008D2A00(func_008F0CC0(o), o->v520);
                if ((s->f70 = Vec3_Normalize(e)) < 1.5f) {
                    func_008F1960(o, 0xB, 1, 0, 0.2f);
                    s->i7C = 4;
                }
                r0 = func_00279020(o, e);
                Mtx m(o->v24());
                if (r0 > 0) {
                    func_008F1960(o, 0x14, 1, 0, 0.2f);
                } else {
                    func_008F1960(o, 0x15, 1, 0, 0.2f);
                }
                o->iA50 = 0;
                s->i7C = 1;
                return;
            }
            func_008F1960(o, 0xB, 1, 0, 0.2f);
            s->i7C = 4;
        }
    } else if (st == 1) {
        CVector_ENM_NIGH d = func_008D2A00(func_008F0CC0(o), o->v520);
        r1 = func_00279020(o, d);
        f32 len = func_001F93A0(d);
        if (1.5f > len) {
            o->iA40 = 0;
            func_008F1960(o, 0xB, 1, 0, 0.2f);
            s->i7C = 4;
            return;
        }
        if (2.0f < len < 4.0f) {
            spd = 0xAAA;
        } else if (4.0f < len) {
            spd = 0x71C;
        }
        o->iA60 += func_008F1C20(o, o->iA60, r1, spd);
        func_008F1C70(o);
        o->vA90.x = o->vA70.x * func_002EE230()->fC;
        o->vA90.z = o->vA70.z * func_002EE230()->fC;
        CVector_ENM_NIGH n = func_001F93C0(d);
        n.y = 0.0f;
        if (func_001F96E0(n, o->vA70) > 0.8f) {
            o->iA40 = 0;
            func_008F1960(o, 0xB, 1, 0, 0.2f);
            s->i7C = 4;
            return;
        }
        if (!func_008F2460(o, o->f9F8)) {
            o->iA40 = 0;
            func_008F1960(o, 0xB, 1, 0, 0.2f);
            s->i7C = 5;
            return;
        }
    } else if (st == 2) {
        s->f74 = s->f74 + 0.016666668f * *func_00164090(s);
        func_001F94D0(&o->vA90, 0.9f);
        if (s->f74 > 0.5f) {
            o->iA40 = 1;
            CVector_ENM_NIGH a;
            CVector_ENM_NIGH b = func_008F0CC0(o);
            b.y += 1.0f;
            func_008D0250(a, func_008D2A00(b, o->v520));
            func_001F93C0(a);
            func_001F94D0(&a, 5.0f);
            if (a.y > 1.0f) a.y = 1.0f;
            func_008D0250(o->vA90, a);
            o->iA14 = 1;
            s->f74 = 0.0f;
            Mtx m(o->v24());
            func_001F9D70(&m, func_008D1D10(func_008D1D10(o->v520, func_008D29B0(func_001F9C80(m), 1.5f)),
                                            func_008D29B0(func_001F9CF0(m), 0.5f)));
            s->h80 = func_002AF780(GetMgr(), 0x38, &m, 0, 0);
            func_008F1B80(o, 0x535AE);
            s->i7C = 3;
        }
    } else if (st == 3) {
        func_001F94D0(&o->vA90, 0.9f);
        if (func_008F1A90(o)) {
            func_002AFBD0(GetMgr(), s->h80);
            s->i7C = 0;
        }
        if (o->v520.y < func_008F0CC0(o).y) o->iA14 = 0;
    } else if (st == 4) {
        func_008F0970(o, D_009764D8);
        return;
    } else if (st == 5) {
        func_008F0970(o, D_009764B0);
        return;
    }
    if (o->iA5C != 0) {
        if (func_008F0470(o)) {
            o->iA40 = 0;
            o->iA5C = 0;
        }
    }
    if (o->iB0C == 2) {
        if (func_002AF860(GetMgr(), s->h80) && s->i7C == 3) {
            Mtx m(o->v24());
            func_001F9D70(&m, func_008D1D10(func_008D1D10(o->v520, func_008D29B0(func_001F9C80(m), 1.5f)),
                                            func_008D29B0(func_001F9CF0(m), 0.6f)));
            func_001F9F00(&m, 5.0f);
            func_002AFA30(GetMgr(), s->h80, &m);
        }
    }
}
