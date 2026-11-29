#include "common.h"
struct R { int a; int b; int c; };
struct Ret { int v; Ret() {} };
extern "C" void func_00109CA0(R*);
extern "C" void* func_00109540(void*, int);
extern "C" void func_001FD0F0(void*, R*, int);
extern "C" void func_001F8130(int, int);
extern "C" void func_00488820(void*, int);
extern "C" void func_00109B10(Ret*, R*, int*, int**);
struct O { char pad[0x1A8]; int f1a8; char pad2[0x28C - 0x1AC]; int f28c; f32 f290; };
extern "C" void func_004882A0(O* self, f32 f12) {
    R r;
    func_00109CA0(&r);
    func_001FD0F0(func_00109540(self, 0), &r, 0);
    if (r.a) {
        self->f290 += f12;
        if (!(self->f290 < 1.0f)) {
            func_001F8130(self->f1a8, 1);
            func_00488820(self, 1);
            self->f290 = 0;
            self->f28c = 1;
        }
    }
    Ret ret;
    int v;
    int* p;
    p = &r.b;
    v = r.c;
    func_00109B10(&ret, &r, &v, &p);
}
