#include "common.h"
struct L { int a; int b; int c; };
extern "C" void func_00109CA0(L* l);
extern "C" s32 func_001F8160(int x);
extern "C" void* func_00109540(void* t, int a);
extern "C" void func_001FD0F0(void* p, L* l, int a);
extern "C" void func_00480650(void* t, int a);
extern "C" void func_00480550(void* t);
extern "C" void func_00109B10(int* o, L* l, int* v, int** q);
struct T { char pad[0x19C]; int x; char pad2[0x210 - 0x1A0]; u8 f; };
extern "C" void func_00480170(T* t) {
    L l;
    int out;
    int v;
    int* q;
    func_00109CA0(&l);
    if (func_001F8160(t->x)) {
        func_001FD0F0(func_00109540(t, 0), &l, 0);
        if (l.a) {
            func_00480650(t, 1);
            func_00480550(t);
            t->f = 1;
        }
    }
    q = &l.b;
    v = l.c;
    func_00109B10(&out, &l, &v, &q);
}
