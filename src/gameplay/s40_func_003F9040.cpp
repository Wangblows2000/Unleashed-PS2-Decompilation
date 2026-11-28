#include "common.h"
struct S { int a; int b; int c; int d; int e; int f; int g; };
extern "C" void func_003F90D0(S*, int, int, int);
extern "C" void func_003F94D0(S*, int);
extern "C" void func_003F9040(S* s, int a1, int a2, int a3, int t0) {
    if (*(int*)((char*)s + 0x18) != 0) {
        if (*(int*)((char*)s + 0x1C) == 0) {
            s->a += 8;
            func_003F90D0(s, a1, a2, t0);
            func_003F94D0(s, a3);
            int a = s->b;
            if (a < s->c) {
                a += 8; s->b = a;
                int c = s->c;
                if (c < a) s->b = c;
            }
        }
    }
}
