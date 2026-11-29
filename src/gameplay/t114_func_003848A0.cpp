#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct Q { f32 m[16]; };
struct O {
    char pad0[0xA4C];
    s32 wA4C;
    C_0084A2C0 vA50;
    char pada60[0xA80 - 0xA60];
    f32 fA80;
    char pada84[4];
    f32 fA88;
    char pada8c[0xAD0 - 0xA8C];
    char mAD0[4];
};
struct G { char pad[0xC]; f32 fC; char pad10[0xC]; f32 f1C; };
struct S {
    char pad0[0x5C];
    f32 f5C;
    f32 f60;
    char pad64[0xC];
    C_0084A2C0 v70;
    s32 w80;
};
extern "C" {
extern char D_007EDAB0[];
extern char D_007EDAC0[];
O* func_00164070(S*);
f32* func_00164090(S*);
f32 func_0067B4B8(f32, f32);
s32 func_0037F210(O*, s32, s32, s32);
void func_0037F260(O*);
G* func_002EDED0();
s32 func_00380120(O*);
void func_0037E400(O*, char*);
s32 func_0037E670(O*, void*, f32);
void func_0037E600(O*, s32);
s32 func_00680488();
Q func_001FA2C0(s32);
C_0084A2C0 func_001DA790(const Q&, const C_0084A2C0&);
C_0084A2C0 func_000DB420(C_0084A2C0&, const C_0084A2C0&);
}
extern "C" void func_003848A0(S* self) {
    O* o = func_00164070(self);
    switch (self->w80) {
    case 0: {
        self->f5C = self->f5C + 0.016666668f * *func_00164090(self);
        if (self->f5C > self->f60) {
            self->w80 = 1;
            break;
        }
        f32 ang = func_0067B4B8(-self->v70.z, self->v70.x);
        s32 d = func_0037F210(o, o->wA4C, (s32)(10430.378f * ang) + 0x4000, 0xB6);
        o->wA4C += d;
        func_0037F260(o);
        f32 sc = func_002EDED0()->fC;
        o->fA80 = o->vA50.x * sc;
        o->fA88 = o->vA50.z * sc;
        if (func_00380120(o)) {
            func_0037E400(o, D_007EDAB0);
            break;
        }
        if (func_0037E670(o, o->mAD0, func_002EDED0()->f1C)) {
            func_0037E600(o, 0);
            func_0037E400(o, D_007EDAC0);
        }
        break;
    }
    case 1: {
        f32 fr = func_00680488() % 90;
        func_000DB420(self->v70, func_001DA790(func_001FA2C0((s32)(182.04445f * (f32)(s32)(140.0f + fr))), o->vA50));
        self->f5C = 0.0f;
        self->f60 = 1.0f + 3.0f * (4.656613e-10f * (f32)func_00680488());
        self->w80 = 0;
        break;
    }
    }
}
