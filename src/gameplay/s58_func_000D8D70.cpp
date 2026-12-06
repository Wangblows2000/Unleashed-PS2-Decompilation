#include "common.h"
struct B1 { u32 d[4]; };
struct S1 { u32 d[8]; };
struct S2 { u32 d[4]; };
class UnkVirt_000D8D70 { public: virtual void v0(); virtual void v1(); };
extern S1 D_00877120;
extern B1 D_008780C8;
extern S1* D_00872CD8;
extern s8 D_00872C48;
extern S2 D_00874A00;
extern B1 D_008780D8;
extern S2* D_00873264;
extern s8 D_00872C2C;
extern f32 D_008709A8;
extern "C" void TMainTask_Construct(S1*);
extern "C" void TMainTask_Destruct();
extern "C" void func_002C2510(S2*);
extern "C" void func_002C2570();
extern "C" void func_002C2720(S2*);
extern "C" void func_00539F80(void* m, void (*d)(), B1* b);
extern "C" void* func_000E5540(S1*, int);
extern "C" void func_000E48A0(void*, f32);
inline S1* getA() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008780C8);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
inline S2* getB() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_008780D8);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_000D8D70(UnkVirt_000D8D70* t) {
    func_000E48A0(func_000E5540(getA(), 0), D_008709A8);
    func_002C2720(getB());
    func_000E48A0(func_000E5540(getA(), 1), D_008709A8);
    t->v1();
}
