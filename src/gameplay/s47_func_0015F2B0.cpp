#include "common.h"
struct S { char pad[0x34]; int f34; int f38; int f3C; };
extern "C" {
int func_0015F420(void* a);
void func_0015F2B0(void* t, S* s, int* o1, int* o2) {
    if (s) {
        int k = func_0015F420(t);
        if (k == 0) {
            *o1 = s->f34;
            *o2 = 0;
            return;
        }
        if (k == 1) {
            int a = s->f38;
            if (a != -1) { *o1 = a; *o2 = 1; return; }
        }
        if (k == 2) {
            int a = s->f3C;
            if (a != -1) { *o1 = a; *o2 = 2; return; }
        }
        *o1 = s->f34;
        *o2 = 0;
    }
}
}
