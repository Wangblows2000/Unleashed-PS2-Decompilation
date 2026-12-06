#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Mtx {
    char b[0x40];
    Mtx(const void* s) { func_001FA490(this, s); }
};
struct Prm { char pad[0x10]; f32 f10; f32 f14; char pad18[0x28 - 0x18]; f32 f28; };
struct P594 { char pad[0x110]; f32 f110; char pad114[0x128 - 0x114]; s32 f128; };
class UnkVirt_009641E0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct O : public UnkVirt_009641E0 {
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    P594* p594;
    char pad598[0x9EC - 0x598];
    s32 f9EC;
    f32 f9F0;
    f32 f9F4;
    f32 f9F8;
    char pad9FC[0xA6C - 0x9FC];
    s32 fA6C;
    CVector_ENM_NIGH vA70;
    char padA80[0xA90 - 0xA80];
    CVector_ENM_NIGH vA90;
    char padAA0[0xDB4 - 0xAA0];
    s32 fDB4;
};
struct Self {
    char pad[0x5C];
    s32 st;
    s32 f60;
    s32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    char pad74[0x80 - 0x74];
    CVector_ENM_NIGH v80;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983A40[];
extern u8 D_009816A8[];
O* func_00164070(Self* s);
f32* func_00164090(Self* s);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, void* m, s32 b, s32 c);
s32 func_00405D70(s32 a);
s32 func_00405DC0(s32 a);
f32 func_0039C0D0(P594* p);
Prm* func_002EE3E0();
Prm* func_002EE590();
s32 func_00680488();
double func_00689008(s32);
s32 func_005395E0(double a, double b);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
void func_0095F4D0(O* o, CVector_ENM_NIGH* v, s32 a);
s32 func_0095F380(O* o);
void func_0095F6F0(O* o, s32 a, s32 b, s32 c, f32 k);
void func_0095F8D0(O* o, s32 a, s32 b);
f32 func_0095F940(O* o);
void func_0095E930(O* o, void* p);
s32 func_0095EC00(O* o, CVector_ENM_NIGH* v);
s32 func_0095EC40(O* o, s32 a, s32 b, s32 c);
void func_0095EC90(O* o);
f32 func_0095FAF0(O* o, f32 a, f32 b);
}
extern "C" CVector_ENM_NIGH func_0095ED10(O* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* d, const CVector_ENM_NIGH& s);
extern "C" CVector_ENM_NIGH D_007C2DD0;
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& a);
extern "C" CVector_ENM_NIGH func_008DB220(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F9C80(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9C90(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const Mtx& m);
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983A40);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
inline Prm* GetPrm(O* o) { return o->f9EC ? func_002EE590() : func_002EE3E0(); }
extern "C" void EnmReckLess_CStateEscape_vfunc05_ENM_NIGH(Self* self) {
    s32 id;
    s32 id2;
    s32 r3;
    s32 r4;
    O* o = func_00164070(self);
    f32 dt = 0.016666668f * *func_00164090(self);
    s32 st = self->st;
    if (st == 100) {
        CVector_ENM_NIGH d = func_008D2A00(o->v520, func_0095ED10(o));
        func_0095F4D0(o, &d, 0x1555);
        f32 x = func_0039C0D0(o->p594);
        if (o->p594->f110 > x - 8.0f) {
            id = o->fDB4;
            func_002AF780(GetMgr(), func_00405D70(id), o->v24(), 0, 1);
            self->st = 0;
        }
    } else if (st == 0) {
        CVector_ENM_NIGH d = func_008D2A00(o->v520, func_0095ED10(o));
        func_0095F4D0(o, &d, 0x1555);
        if (func_0095F380(o)) {
            func_0095F6F0(o, 0x1B, 1, 0, 0.2f);
            self->st = 1;
        }
    } else if (st == 1) {
        P594* p = o->p594;
        f32 t = p->f110;
        t = t / 30.0f;
        if (self->f64 != p->f128) {
            self->f64 = p->f128;
            self->f60 = 0;
        }
        f32 lim[2] = {0.25f, 0.5f};
        if (self->f60 != 2 && !(t < lim[self->f60])) {
            {
                Mtx m(o->v24());
                id2 = o->fDB4;
                func_002AF780(GetMgr(), func_00405DC0(id2), &m, 0, 1);
                func_0095F8D0(o, 0x36AE, 0);
                self->f60++;
            }
        }
        self->f6C += dt;
        if (self->f6C > self->f68) {
            func_0095F6F0(o, 0x1A, 1, 0, 0.2f);
            self->f6C = 0.0f;
            self->f60 = 0;
            self->f64 = 0;
            self->st = 2;
            return;
        }
        f32 k = GetPrm(o)->f10;
        o->vA90.x = o->vA70.x * k;
        o->vA90.z = o->vA70.z * k;
    } else if (st == 2) {
        func_001F94D0(&o->vA90, 0.92f);
        if (o->vA90.x < 0.1f && o->vA90.z < 0.1f) {
            func_008D0250(&o->vA90, D_007C2DD0);
            func_0095F6F0(o, 0x18, 0, 0, 0.2f);
            self->f6C = 0.0f;
            self->st = 3;
        }
    } else if (st == 3) {
        if (func_0095F380(o)) {
            if (func_0095F940(o) > o->f9F8) {
                func_0095E930(o, D_009816A8);
                return;
            }
            CVector_ENM_NIGH a(o->vA70);
            CVector_ENM_NIGH b = func_0095ED10(o);
            CVector_ENM_NIGH c(o->v520);
            c.y = 0.0f;
            b.y = 0.0f;
            CVector_ENM_NIGH d = func_008D2A00(b, c);
            func_001F93C0(d);
            d.y = 0.0f;
            a.y = 0.0f;
            CVector_ENM_NIGH e = func_008DB220(a, d);
            r3 = (s32)(4.656613e-10f * (f32)func_00680488());
            Mtx m(o->v24());
            if (e.y < 0.0f) {
                if (func_005395E0(func_00689008(r3), 0.5)) {
                    func_008D0250(&self->v80, func_001F9C80(m));
                } else {
                    func_008D0250(&self->v80, func_001F9C90(m));
                }
            } else {
                if (func_005395E0(func_00689008(r3), 0.5)) {
                    func_008D0250(&self->v80, func_001F9C80(m));
                } else {
                    func_008D0250(&self->v80, func_001F9CA0(m));
                }
            }
            func_0095F6F0(o, 0x1A, 1, 0, 0.2f);
            self->st = 4;
        }
    } else if (st == 4) {
        r4 = func_0095EC00(o, &self->v80);
        if (o->f9EC == 0) {
            o->fA6C += func_0095EC40(o, o->fA6C, r4, (s32)func_002EE3E0()->f14);
        } else {
            o->fA6C += func_0095EC40(o, o->fA6C, r4, (s32)func_002EE590()->f14);
        }
        func_0095EC90(o);
        if (func_0095F380(o)) {
            func_0095F6F0(o, 0x1B, 1, 0, 0.2f);
            self->f68 = func_0095FAF0(o, o->f9F0, o->f9F4);
            self->st = 1;
        }
    }
    f32 lim2;
    if (o->f9EC) lim2 = func_002EE590()->f28;
    else lim2 = func_002EE3E0()->f28;
    self->f70 += dt;
    if (self->f70 >= lim2) {
        func_0095E930(o, D_009816A8);
    }
}
