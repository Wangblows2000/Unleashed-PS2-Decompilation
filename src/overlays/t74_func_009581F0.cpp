#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_001FA490(void* d, const void* s);
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548() { func_001F94C0(this); }
    C_00866548(const C_00866548& o) { func_001F9760(this, &o); }
    virtual ~C_00866548() {}
};
struct Mtx {
    char b[0x40];
    Mtx(const Mtx& o) { func_001FA490(this, &o); }
};
class UnkVirt_009581F0 {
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
struct O : public UnkVirt_009581F0 {
    char pad20[0x520 - 0x20];
    C_00866548 v520;
    char pad530[0xCB0 - 0x530];
    C_00866548 vCB0;
    char padCC0[0xCD0 - 0xCC0];
    C_00866548 vCD0;
    char padCE0[0xD34 - 0xCE0];
    s32 iD34;
    char padD38[0xD58 - 0xD38];
    f32 fD58;
    s32 iD5C;
    char padD60[0xD9C - 0xD60];
    s32 iD9C;
    s32 iDA0;
};
struct T {
    char pad0[0x5C];
    s32 st;
    char pad60[4];
    f32 f64;
    f32 f68;
    f32 f6C;
    char pad70[4];
    s32 i74;
};
struct Prm { char pad[0xC]; f32 fC; f32 f10; f32 f14; f32 f18; f32 f1C; f32 f20; };
extern "C" {
extern u8 D_00980660[];
extern u8 D_00980670[];
extern u8 D_00980678[];
O* func_00164070();
f32* func_00164090(T* s);
s32 func_002F9570();
Prm* func_002EF490();
s32 func_00680488();
double func_00688688(f32 f);
s32 func_00539590(double a, double b);
s32 func_005395E0(double a, double b);
s32 func_00279020(O* o, const C_00866548& v);
s32 func_00921890(O* o, s32 a, s32 b, s32 c);
void func_009218E0(O* o);
void func_00921750(O* o, C_00866548* v, s32 n, f32 k);
s32 func_00921960(O* o, C_00866548* v, f32 k);
s32 func_00922910(O* o);
s32 func_009222D0(O* o, Mtx m, s32 a, s32 b, f32 k);
void func_00932160(O* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_00931600(O* o, void* p);
f32 func_001F96E0(const C_00866548& a, const C_00866548& b);
f32 func_001F94F0(const C_00866548& a, const C_00866548& b);
}
extern "C" C_00866548 func_00922820(O* o);
extern "C" Mtx func_00922840(O* o);
extern "C" C_00866548 func_001F9C80(const Mtx& m);
extern "C" C_00866548 func_008D2A00(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_008DB220(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_008D29C0(const C_00866548& v);
extern "C" void func_009589E0(T* s, const C_00866548& v);
extern "C" void EnmThunderMaster_CStateKamae_vfunc05_ENM_NIGH(T* s) {
    O* o = func_00164070();
    if (func_002F9570()) {
        func_00931600(o, D_00980660);
        return;
    }
    f32 dt = 0.016666668f * *func_00164090(s);
    C_00866548 a;
    C_00866548 b = func_00922820(o);
    C_00866548 c(o->v520);
    s32 r = func_00279020(o, func_008D2A00(b, c));
    o->iD5C += func_00921890(o, o->iD5C, r, (s32)func_002EF490()->f14);
    func_009218E0(o);
    s->f68 += dt;
    if (s->f68 > o->fD58) {
        if (func_00921960(o, &b, func_002EF490()->f18) == 1) {
            s->st = 0;
        } else {
            func_00931600(o, D_00980670);
            return;
        }
    }
    switch (s->st) {
    case 0:
        func_00921750(o, &b, (s32)func_002EF490()->f14, func_002EF490()->fC);
        if (func_00921960(o, &b, func_002EF490()->f20) == 0) {
            func_00932160(o, 0x1C, 1, 0, 0, 0.2f);
            s->st = 1;
        }
        break;
    case 1:
        o->vCD0.x *= 0.92f;
        o->vCD0.z *= 0.92f;
        if (func_00922910(o)) {
            C_00866548 e = func_001F9C80(func_00922840(o));
            if (func_00539590(func_00688688(func_001F96E0(o->vCB0, e)), -0.3)) {
                C_00866548 g = func_008DB220(o->vCB0, e);
                if (g.y < 0.0f) {
                    s->i74 = 1;
                } else {
                    s->i74 = 0;
                }
                f32 len = func_001F94F0(b, c);
                if (func_009222D0(o, o->v24(), s->i74, 1, len) == 0) {
                    s->i74 = (u8)((s->i74 != 0) ^ 1);
                    if (func_009222D0(o, o->v24(), s->i74, 1, len) == 0 && o->iD9C != 0) {
                        o->iDA0 = 0;
                        o->iD34 = 2;
                        func_00931600(o, D_00980678);
                        return;
                    }
                }
                if (s->i74 != 0) {
                    func_00932160(o, 0x1F, 1, 0, 0, 0.2f);
                } else {
                    func_00932160(o, 0x20, 1, 0, 0, 0.2f);
                }
                s->st = 2;
                return;
            }
            s->f64 += dt;
            if (s->f64 > s->f6C) {
                s->f64 = 0.0f;
                s->f6C = 0.5f + 0.5f * (4.656613e-10f * (f32)func_00680488());
                if (4.656613e-10f * (f32)func_00680488() > 0.5f) {
                    s->i74 = 1;
                } else {
                    s->i74 = 0;
                }
                s->st = 3;
                return;
            }
        }
        if (func_00921960(o, &b, func_002EF490()->f20) == 1) {
            func_00932160(o, 0x1E, 1, 0, 0, 0.2f);
            s->st = 0;
            return;
        }
        if (func_00921960(o, &b, func_002EF490()->f1C) == 0) {
            func_00932160(o, 0x1D, 1, 0, 0, 0.2f);
            s->st = 0x14;
            return;
        }
        break;
    case 2:
        func_009589E0(s, func_008D2A00(b, c));
        if (func_00922910(o)) {
            C_00866548 e = func_001F9C80(func_00922840(o));
            if (func_005395E0(func_00688688(func_001F96E0(o->vCB0, e)), 0.2)) {
                func_00932160(o, 0x1C, 1, 0, 0, 0.2f);
                s->st = 1;
            }
        }
        break;
    case 3:
        func_009589E0(s, func_008D2A00(b, c));
        s->f64 += dt;
        if (s->f64 > s->f6C) {
            s->f64 = 0.0f;
            s->f6C = 0.5f * (4.656613e-10f * (f32)func_00680488());
            s->st = 1;
            return;
        }
        break;
    case 0x14: {
        if (func_00922910(o)) {
            C_00866548 e = func_001F9C80(func_00922840(o));
            if (func_00539590(func_00688688(func_001F96E0(o->vCB0, e)), -0.3)) {
                func_00932160(o, 0x1C, 1, 0, 0, 0.2f);
                s->st = 1;
            }
        }
        C_00866548 v = func_008D29C0(o->vCB0);
        o->vCD0.x = v.x * func_002EF490()->f10;
        o->vCD0.z = v.z * func_002EF490()->f10;
        if (func_00921960(o, &b, func_002EF490()->f20) == 1) {
            func_00932160(o, 0x1C, 1, 0, 0, 0.2f);
            s->st = 1;
        }
        break;
    }
    }
}
