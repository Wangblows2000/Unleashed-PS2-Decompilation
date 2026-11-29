#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Obj_00386940 { char pad[0x520]; C_0084A2C0 v520; char pad530[0xA14 - 0x530]; s32 fA14; char padA18[0xA40 - 0xA18]; s32 fA40; char padA44[8]; s32 fA4C; char padA50[0x30]; char mA80[0x10]; };
extern "C" C_0084A2C0 D_007C2DD0;
extern "C" char D_007EDAA8[];
extern "C" Obj_00386940* func_00164070(void* self);
extern "C" double func_00688688(f32 x);
extern "C" double func_00688D68(double a, double b);
extern "C" f32 func_00689188(double x);
extern "C" C_0084A2C0 func_002790B0(void* obj, void* a, void* b, void* c, f32 t);
extern "C" C_0084A2C0 func_000DB420(const void* a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000ED2F0(const void* a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0& v, f32 k);
extern "C" s32 func_00279020(void* obj, const C_0084A2C0& v);
extern "C" s32 func_0037F210(void* obj, s32 a, s32 b, s32 c);
extern "C" void func_0037F260(void* obj);
extern "C" void func_0037E400(void* obj, void* p);
struct Self_00386940 { char pad[0x5C]; s32 f5C; char pad60[0x10]; char m70[0x10]; char m80[0x10]; char m90[0x10]; char mA0[0x10]; f32 fB0; f32 fB4; };
extern "C" void func_00386940(Self_00386940* self) {
    Obj_00386940* obj = func_00164070(self);
    self->fB4 += func_00689188(func_00688D68(1.0, func_00688688(self->fB0)));
    if (self->fB4 > 1.0f) {
        self->fB4 = 1.0f;
        self->f5C = 1;
    }
    func_000DB420(self->m80, func_002790B0(obj, self->m90, self->m70, self->mA0, self->fB4));
    C_0084A2C0 a = obj->v520;
    C_0084A2C0 b = func_000ED2F0(self->m80, a);
    C_0084A2C0 c = func_0016F6F0(b, 0.016666668f);
    func_000DB420(obj->mA80, self->f5C ? D_007C2DD0 : c);
    obj->fA4C += func_0037F210(obj, obj->fA4C, func_00279020(obj, b), 0x8000);
    func_0037F260(obj);
    if (self->f5C) {
        obj->fA14 = 0;
        obj->fA40 = 1;
        func_0037E400(obj, D_007EDAA8);
        return;
    }
}
