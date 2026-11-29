#include "common.h"
struct Mgr { char pad[8]; void* f8; char pad2[8]; };
extern "C" Mgr D_00874A00;
extern "C" Mgr* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_007FC320[];
extern "C" char D_00897DB0[];
extern "C" void func_002C2570();
extern "C" void func_002C2510(void* a);
extern "C" void func_00539F80(void* a, void (*b)(), void* c);
extern "C" void func_002C1300(void* a);
extern "C" void func_002C1FC0(void* a, int b, int c);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_002178B0(void* a, char* s);
static inline Mgr* get() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, D_00897DB0);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
struct Obj { char pad0[4]; unsigned f0:3; unsigned f:1; char pad1[0x38 - 5]; char s38[0x28]; char f60; };
extern "C" void func_00463020(Obj* self, int a) {
    self->f = a;
    if (a) {
        func_00217920(self->s38, D_007FC320);
        if (get()->f8) {
            func_002C1300(get()->f8);
            func_002C1FC0(get()->f8, 9, 0);
        }
        self->f60 = 1;
    } else {
        func_002178B0(self->s38, D_007FC320);
    }
}
