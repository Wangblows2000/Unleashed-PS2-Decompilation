#include "common.h"
struct V { int f0; int f4; };
struct X { char pad[8]; V* f8; };
struct Nd { int f0; int f4; char pad[0x2C]; int f34; int f38; int f3C; };
struct T { char pad[0x14]; Nd* f14; };
extern "C" void func_000DA1A0(T*, int);
extern "C" void func_000D6700(void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000FD090(void*);
extern "C" void func_000FE160(void*, int);
extern "C" int func_000DA920(T* t, X* x, int c, int d, int e, int f) {
    V* v = x->f8;
    int a1;
    if (v) a1 = v->f0; else return 0;
    func_000DA1A0(t, a1);
    Nd* p = t->f14;
    if (p) {
        if (p) {
            if (p) {
                func_000D6700(p);
                t->f14 = 0;
            }
        }
    }
    Nd* n = (Nd*)func_000D6BD0(0x40);
    if (n) func_000FD090((char*)n + 8);
    t->f14 = n;
    n->f0 = 0;
    t->f14->f4 = f;
    func_000FE160((char*)t->f14 + 8, c);
    t->f14->f34 = x->f8->f4;
    t->f14->f38 = d;
    t->f14->f3C = e;
    return 1;
}
