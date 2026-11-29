#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct O {
    char pad0[0x520]; C_0084A2C0 pos; char pad530[0xA34 - 0x530]; int iA34; char padA38[0xA4C - 0xA38]; int iA4C;
    char padA50[0xA60 - 0xA50]; C_0084A2C0 vA60; char padA70[0xA80 - 0xA70]; f32 fA80; f32 fA84; f32 fA88;
};
struct S { char pad0[0x5C]; f32 f5C; f32 f60; };
struct P { char pad0[0xC]; f32 fC; f32 f10; f32 f14; };
extern "C" char D_007EDAC8[], D_007EDAD0[], D_007EDAA8[], D_007EDAE0[];
extern "C" O* func_00164070(S* s);
extern "C" f32* func_00164090(S* s);
extern "C" int func_002F9570();
extern "C" void func_0037E400(O* o, char* s);
extern "C" int func_00380120(O* o);
extern "C" P* func_002EDED0();
extern "C" void func_00380150(O* o, C_0084A2C0* v, int n, f32 f);
extern "C" int func_002F8B40(O* o, C_0084A2C0* v);
extern "C" C_0084A2C0 func_0037E6F0(O* o);
extern "C" int func_0037E670(O* o, C_0084A2C0* v, f32 f);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" int func_0037E5C0(O* o, C_0084A2C0* v);
extern "C" int func_0037F210(O* o, int a, int b, int c);
extern "C" void func_0037F260(O* o);
extern "C" void func_00384E30(S* self) {
    O* o = func_00164070(self);
    if (func_002F9570()) {
        if (o->iA34) func_0037E400(o, D_007EDAC8);
        else func_0037E400(o, D_007EDAD0);
        return;
    }
    self->f5C = self->f5C + 0.01666666753590107f * *func_00164090(self);
    C_0084A2C0 v;
    if (o->iA34 == 0) {
        if (self->f5C > self->f60) { func_0037E400(o, D_007EDAA8); return; }
        if (!func_00380120(o)) { func_0037E400(o, D_007EDAA8); return; }
        int n = (int)func_002EDED0()->f14;
        func_00380150(o, &o->vA60, n, func_002EDED0()->fC);
        if (func_002F8B40(o, &v) < 4) { func_0037E400(o, D_007EDAE0); return; }
    } else {
    C_0084A2C0 w = func_0037E6F0(o);
    if (func_0037E670(o, &w, 4.0f) == 1) {
        func_00380150(o, &w, 0x3FFF, func_002EDED0()->f10);
    } else if (func_0037E670(o, &w, 2.0f) == 1) {
        func_00380150(o, &w, 0x3FFF, 0.8f * func_002EDED0()->f10);
    } else {
        C_0084A2C0 t = func_000ED2F0(w, o->pos);
        o->iA4C += func_0037F210(o, o->iA4C, func_0037E5C0(o, &t), 0x4000);
        func_0037F260(o);
        o->fA80 *= 0.9f;
        o->fA88 *= 0.9f;
    }
    }
}
