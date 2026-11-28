#include "common.h"
extern "C" void func_006AC710(int, int);
extern "C" void func_006AD750(int, int);
extern "C" void func_006AE8C8(int, int);
struct E { int a, b, c, h, d; };
struct S { int mode; int pad[2]; E e[2]; };
extern "C" void func_002C2F70(S* self, int i, int x) {
    int h = self->e[i].h;
    int* p = &self->e[i].a;
    func_006AC710(h, *p);
    func_006AD750(h, 1);
    func_006AE8C8(h, x);
    self->e[i].b = *p;
}
