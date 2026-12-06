#include "common.h"
class UnkVirt_004ABF10 {
public:
    char pad[0x10];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(f32);
    virtual void v7(f32*);
};
struct T { void func_004AC010(); };
typedef void (T::*PM)();
struct S4ABF10 {
    char pad[0x590];
    UnkVirt_004ABF10* m590;
    char pad594[4];
    PM m598;
};
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C1FC0(void*, s32, s32);
extern "C" char D_00874A00[];
extern "C" char D_008983D0[];
extern "C" char* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" f32 D_008726F8;
extern "C" void func_004ABF10(S4ABF10* s) {
    f32 t = D_008726F8;
    s->m590->v7(&t);
    s->m590->v6(0.5f);
    s->m590->v4();
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008983D0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    func_002C1FC0(*(void**)(D_00873264 + 8), 9, 0);
    s->m598 = &T::func_004AC010;
}
