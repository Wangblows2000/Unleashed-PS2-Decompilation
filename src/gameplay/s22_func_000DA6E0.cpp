#include "common.h"
struct El { int f0; int f4; int pad[3]; };
struct Lst { u32 n; El* arr; };
struct Q { int pad[2]; Lst* f8; };
struct Obj { int pad[3]; void* fC; };
extern "C" void func_000DA1A0(Obj*, u32);
extern "C" int func_000DA7C0(Obj*, int, El*, int, int, u32);
extern "C" void func_000DAC00(Obj*);
extern "C" int func_000DA6E0(Obj* t, Q* q, int a2, int a3, int a4) {
    u32 n;
    if (q->f8) n = q->f8->n; else return 0;
    int ok;
    El* e;
    u32 i;
    ok = 1;
    func_000DA1A0(t, n);
    e = q->f8->arr;
    i = 0;
    goto test;
    body:
    if (!func_000DA7C0(t, a2, e, a3, a4, i)) ok = 0;
    i++;
    e++;
    test:
    if (i < n) goto body;
    func_000DAC00(t);
    return ok;
}
