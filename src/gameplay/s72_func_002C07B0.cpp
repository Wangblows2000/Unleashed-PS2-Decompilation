#include "common.h"
extern "C" void func_002C1300(void*);
extern "C" void func_002C3570(void*);
extern "C" void func_002C6BC0(void*);
struct T { char p0[4]; int f4; char p1[0x18C - 8]; int f18C, f190, f194, f198, f19C; char p2[0x1AC - 0x1A0]; void* f1AC; void* a[2]; void* f1B8; };
extern "C" void func_002C07B0(T* t) {
    t->f4 = -1;
    func_002C1300(t);
    t->f18C = 1; t->f190 = 0; t->f194 = -1; t->f198 = -1; t->f19C = 0;
    for (int i = 0; i < 2; i++) { if (t->a[i]) func_002C3570(t->a[i]); }
    if (t->f1AC) func_002C3570(t->f1AC);
    if (t->f1B8) func_002C6BC0(t->f1B8);
}
