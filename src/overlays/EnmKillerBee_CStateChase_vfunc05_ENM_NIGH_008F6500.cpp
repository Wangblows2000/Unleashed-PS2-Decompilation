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
class UnkVirt_008F6500 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual Mtx& v24();
    virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 f);
};
struct P594 { char pad[0x110]; f32 f110; char pad114[0x128 - 0x114]; s32 f128; };
struct O : public UnkVirt_008F6500 {
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    P594* p594;
    char pad598[0x9EC - 0x598];
    f32 f9EC;
    f32 f9F0;
    char pad9F4[0x9F8 - 0x9F4];
    f32 f9F8;
    char pad9FC[0xA60 - 0x9FC];
    s32 iA60;
    char padA64[0xA90 - 0xA64];
    CVector_ENM_NIGH vA90;
    char padAA0[0xB0C - 0xAA0];
    s32 iB0C;
};
struct T {
    char pad0[0x5C];
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    s32 i6C;
    s32 i70;
    s32 i74;
    char pad78[0x90 - 0x78];
    s32 i90;
    s32 i94;
};
struct Prm { char pad[0xC]; f32 fC; };
extern "C" {
extern u8 D_009764B0[];
extern u8 D_009764E0[];
O* func_00164070();
f32* func_00164090(T* s);
s32 func_00680488();
s32 func_00279020(O* o, const CVector_ENM_NIGH& v);
s32 func_008F1C20(O* o, s32 a, s32 b, s32 c);
void func_008F1C70(O* o);
Prm* func_002EE230();
f32 Vec3_Normalize(CVector_ENM_NIGH& v);
void func_008F0970(O* o, void* p);
s32 func_008F2460(O* o, f32 k);
void func_008F1B80(O* o, s32 a);
s32 func_008F1A90(O* o);
f32 func_008F2990(O* o, f32 a, f32 b);
void func_008F1B30(O* o);
}
extern "C" CVector_ENM_NIGH D_007C2DD0;
extern "C" CVector_ENM_NIGH func_008F0CC0(O* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
extern "C" CVector_ENM_NIGH func_001F9C90(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void EnmKillerBee_CStateChase_vfunc05_ENM_NIGH(T* s) {
    O* o = func_00164070();
    f32 dt = 0.016666668f * *func_00164090(s);
    s->f64 += dt;
    CVector_ENM_NIGH a = func_008F0CC0(o);
    CVector_ENM_NIGH b(o->v520);
    a.y = 0.0f;
    b.y = 0.0f;
    CVector_ENM_NIGH d = func_008D2A00(a, b);
    o->iA60 += func_008F1C20(o, o->iA60, func_00279020(o, d), 0x71C);
    func_008F1C70(o);
    f32 k = func_002EE230()->fC;
    f32 len = Vec3_Normalize(d);
    if (o->iB0C == 2) {
        func_008F0970(o, D_009764E0);
        return;
    }
    if (!func_008F2460(o, o->f9F8)) {
        func_008F0970(o, D_009764B0);
        return;
    }
    Mtx m(o->v24());
    CVector_ENM_NIGH v;
    s32 st = s->i6C;
    if (st == 0) {
        P594* p = o->p594;
        f32 t = p->f110;
        t = t / 30.0f;
        if (s->i74 != p->f128) {
            s->i74 = p->f128;
            s->i70 = 0;
        }
        f32 lim[1] = {0.0f};
        if (s->i70 != 1 && !(t < lim[s->i70])) {
            func_008F1B80(o, 0x35AE);
            s->i70++;
        }
        s->f68 += dt;
        if (len < 2.5f) {
            o->v26(0xC, 1, 0, 0.2f);
            s->i6C = 5;
        } else if (len > 6.0f) {
            if (s->i94 == 0) {
                func_008D0250(v, func_001F9C90(m));
            } else {
                func_008D0250(v, func_001F9CA0(m));
            }
            func_008D0250(v, func_008D1D10(v, d));
            o->vA90.x = v.x * k;
            o->vA90.z = v.z * k;
        } else {
            o->vA90.x *= 0.9f;
            o->vA90.z *= 0.9f;
            if (s->i90 != 0) {
                s->f60 = (f32)(func_00680488() % 5 + 1);
                s->f68 = 0.0f;
                s->i6C = 1;
                return;
            }
            if (s->f60 < s->f68) {
                if (s->i94 == 0) {
                    func_008D0250(v, func_001F9C90(m));
                } else {
                    func_008D0250(v, func_001F9CA0(m));
                }
                o->vA90.x = v.x * k;
                o->vA90.z = v.z * k;
                s->f60 = (f32)(func_00680488() % 2 + 1);
                s->f68 = 0.0f;
                s->i94 = (u8)((s->i94 != 0) ^ 1);
            }
        }
    } else if (st == 1) {
        if (len > 6.0f) {
            s->f60 = (f32)(func_00680488() % 5 + 1);
            s->f68 = 0.0f;
            s->i6C = 0;
            return;
        }
        if (len > 3.0f) {
            f32 sc = 2.0f;
            f32 sc2 = 1.5f;
            if (len > 3.5f) {
                sc2 = 1.3f;
            } else if (len < 3.5f) {
                sc = 0.9f;
                sc2 = 1.1f;
            }
            if (s->i94 == 0) {
                func_008D0250(v, func_008D29B0(func_001F9C90(m), sc));
            } else {
                func_008D0250(v, func_008D29B0(func_001F9CA0(m), sc));
            }
            func_008D0250(d, func_008D29B0(d, sc2));
            func_008D0250(v, func_008D1D10(v, d));
            o->vA90.x = 0.8f * (v.x * k);
            o->vA90.z = 0.8f * (v.z * k);
            s->f68 = 0.0f;
            s->i94 = (u8)((s->i94 != 0) ^ 1);
            s->i6C = 2;
            func_008F1B80(o, 0x235AE);
        } else {
            o->iB0C = 1;
            func_008F0970(o, D_009764E0);
            return;
        }
    } else if (st == 2) {
        s->f68 += dt;
        o->vA90.x *= 0.99f;
        o->vA90.z *= 0.99f;
        if (0.2f > s->f68) {
            o->vA90.x *= 0.99f;
            o->vA90.z *= 0.99f;
        } else if (0.2f <= s->f68) {
            o->vA90.x = 0.0f;
            o->vA90.z = 0.0f;
        }
        if (1.0f <= s->f68) {
            if (len < 3.0f) {
                o->iB0C = 1;
                func_008F0970(o, D_009764E0);
                return;
            }
            s->f68 = 0.0f;
            s->i6C = 1;
        }
    } else if (st == 5) {
        P594* p = o->p594;
        f32 t = p->f110;
        t = t / 30.0f;
        if (s->i74 != p->f128) {
            s->i74 = p->f128;
            s->i70 = 0;
        }
        f32 lim[1] = {0.0f};
        if (s->i70 != 1 && !(t < lim[s->i70])) {
            func_008F1B80(o, 0x35AE);
            s->i70++;
        }
        s->f68 += dt;
        if (3.0f < s->f68 && s->i90 != 0) {
            o->iB0C = 1;
            func_008F0970(o, D_009764E0);
            return;
        }
        if (len < 6.0f) {
            if (s->i94 == 0) {
                func_008D0250(v, func_008D29B0(func_001F9C90(m), 0.4f));
            } else {
                func_008D0250(v, func_008D29B0(func_001F9CA0(m), 0.4f));
            }
            func_008D0250(v, func_008D1D10(v, d));
            f32 kk = 0.7f * k;
            o->vA90.x = -v.x * kk;
            o->vA90.z = -v.z * kk;
        } else {
            o->vA90.x *= 0.9f;
            o->vA90.z *= 0.9f;
        }
        if (func_008F1A90(o) && len > 6.1f) {
            o->v26(0xB, 1, 0, 0.2f);
            func_008D0250(o->vA90, D_007C2DD0);
            s->f60 = (f32)(func_00680488() % 5 + 1);
            s->f68 = 0.0f;
            s->i6C = 0;
        }
    }
    if (s->f5C < s->f64) {
        s->i90 = (u8)((s->i90 != 0) ^ 1);
        s->f5C = func_008F2990(o, o->f9EC, o->f9F0);
        s->f64 = 0.0f;
        if (func_00680488() % 5 == 0) func_008F1B30(o);
    }
}
