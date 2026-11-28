#include "common.h"
struct V16 { char b[16]; } __attribute__((aligned(16)));
struct Q { u64 a, b; };
struct P { V16 key; int val; };
struct Vec { int p0; int n; int data; };
extern "C" Vec* D_008731A0;
extern "C" int D_008731A4;
extern "C" void func_002A6AD0(int*, int, Q*);
extern "C" void func_002A6D20(Vec*, int, int, Q*);
extern "C" void func_002A73E0(void*, int, P*);
extern "C" int func_002A6230(Q* a0) {
    Q k = *a0;
    int it;
    char out[12];
    func_002A6AD0(&it, D_008731A4, &k);
    if (it != D_008731A4 + 4) return *(int*)(it + 0x20);
    Vec* v = D_008731A0;
    int s0 = *(volatile int*)&v->n;
    func_002A6D20(v, v->data + v->n * 16, 1, &k);
    P p;
    V16 t = *(V16*)&k;
    p.key = t;
    p.val = s0;
    func_002A73E0(out, D_008731A4, &p);
    return s0;
}
