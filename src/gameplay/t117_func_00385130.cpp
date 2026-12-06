#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" f32 D_0087006C;
extern "C" char D_007EDAA8[];
extern "C" char D_007EDAC8[];
extern "C" char D_007EDAD0[];
struct O {
    char pad0[0x520];
    char m520[0xA0C - 0x520];
    s32 mA0C;
    s32 mA10;
    char padA14[0xA34 - 0xA14];
    s32 mA34;
    char padA38[0xA4C - 0xA38];
    s32 mA4C;
    char padA50[0xA60 - 0xA50];
    char mA60[0x10];
    char mA70[0x10];
    f32 mA80;
    f32 mA84;
    f32 mA88;
    char padA8C[0xAD0 - 0xA8C];
    char mAD0[0x10];
};
struct G { char pad0[0xC]; f32 mC; char pad10[4]; f32 m14; };
struct S { char pad0[0x5C]; f32 m5C; f32 m60; };
extern "C" O* func_00164070();
extern "C" s32 func_002F9570();
extern "C" s32 func_0037E370(O*, s32);
extern "C" void func_0037E400(O*, char*);
extern "C" C_0084A2C0 func_000ED2F0(const void*, const void*);
extern "C" s32 func_0037E5C0(O*, C_0084A2C0*);
extern "C" G* func_002EDED0();
extern "C" s32 func_0037F210(O*, s32, s32, s32);
extern "C" void func_0037F260(O*);
extern "C" f32 Vec3_Normalize(C_0084A2C0*);
extern "C" f32* func_00164090(S*);
extern "C" double func_00688688(f32);
extern "C" int func_00539600(double, double);
extern "C" C_0084A2C0 func_000DB420(const void*, const void*);
extern "C" void func_00385130(S* self) {
    O* o = func_00164070();
    if (func_002F9570() && func_0037E370(o, o->mA0C)) {
        if (o->mA34) func_0037E400(o, D_007EDAC8);
        else func_0037E400(o, D_007EDAD0);
        return;
    }
    C_0084A2C0 d = func_000ED2F0(o->mA60, o->m520);
    s32 r = func_0037E5C0(o, &d);
    o->mA4C += func_0037F210(o, o->mA4C, r, (s32)func_002EDED0()->m14);
    func_0037F260(o);
    f32 sp = func_002EDED0()->mC;
    C_0084A2C0 dir = func_000ED2F0(o->mA70, o->m520);
    if (Vec3_Normalize(&dir) > 1.0f) {
        self->m60 = self->m60 + D_0087006C * *func_00164090(self);
        if (func_00539600(func_00688688(self->m60), 1.5)) self->m60 = 1.5f;
        o->mA80 = dir.x * (sp * self->m60);
        o->mA88 = dir.z * (sp * self->m60);
    } else {
        o->mA80 = dir.x * sp;
        o->mA88 = dir.z * sp;
    }
    if (o->mA10 == 0) {
        self->m5C = self->m5C + *func_00164090(self) / 60.0f;
        if (self->m5C > 2.0f) {
            func_000DB420(o->mAD0, o->m520);
            func_0037E400(o, D_007EDAA8);
        }
        return;
    }
}
