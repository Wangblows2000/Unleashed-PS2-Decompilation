#include "common.h"
struct El { int f0; int f4; int pad[3]; };
struct Lst { u32 n; El* arr; };
struct Sub { int f0; char* f4; };
struct Obj { int pad[3]; Sub* fC; };
struct R { int pad[5]; int f14; };
extern "C" void func_000DA1A0(Obj*, u32);
extern "C" int func_000FE040(int, int);
extern "C" R* func_000FDA10(int, int);
extern "C" void func_00504520(int, void*, El*, int, int, int, int);
extern "C" void func_000DAC00(Obj*);
extern "C" int func_000DA450(Obj* t, int, Lst* l, int k) {
    u32 n = l->n;
    El* e = (El*)l;
    if (n) {
        func_000DA1A0(t, n);
        e = ((Lst*)e)->arr;
        u32 i = 0;
        goto test;
        body:
        {
            R* r = func_000FDA10(k, func_000FE040(k, e->f4));
            func_00504520(r->f14, t->fC->f4 + i * 0x50, e, 0, 1, 1, 0);
            i++;
            e++;
        }
        test:
        if (i < n) goto body;
        func_000DAC00(t);
    }
    return 1;
}
