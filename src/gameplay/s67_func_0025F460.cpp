#include "common.h"
struct A { char pad[0x34]; int f34; };
struct B { char pad[0x1C]; int n; };
extern "C" void func_000FD090(void*);
extern "C" int func_000FDA10(void*, int);
extern "C" void func_000FE160(void*, int);
extern "C" void func_0025F540(A*, int, void*, int, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_0025F460(A* a, B* b) {
    int s2 = a->f34;
    int n = b->n;
    int tmp[12];
    func_000FD090(tmp);
    for (int i = 0; i < n; i++, s2++) {
        func_000FE160(tmp, func_000FDA10(b, i));
        if (tmp[0x18/4] < 0x80) func_000FE160(tmp, func_000FDA10(b, 0));
        func_0025F540(a, s2, tmp, 0, 1);
    }
    a->f34 = s2;
    func_000FD0C0(tmp, -1);
}
