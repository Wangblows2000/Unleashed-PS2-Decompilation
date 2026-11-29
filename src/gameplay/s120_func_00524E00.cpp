#include "common.h"
struct S { char pad0[0x30]; int f30; int f34; char pad38[0xC]; int f44; char pad48[4]; unsigned f4c; };
extern "C" int func_00535DC0(S*);
extern "C" void func_00535E10(int*, S*, int);
extern "C" void func_00535EA0(S*, int, int);
extern "C" void func_00535080(int, int*, S*, int, int);
extern "C" void func_00534AB0(int, int*, S*, int, int);
extern "C" void func_00524E00(S* s, int a, int b) {
    int v;
    int out[3];
    if (func_00535DC0(s)) {
        func_00535E10(out, s, s->f44);
        func_00535EA0(s, a, out[0]);
    } else {
        func_00535EA0(s, a, 0);
    }
    v = b;
    if (s->f4c & 0x4000) {
        func_00535080(0, &v, s, s->f30, a);
    } else {
        func_00534AB0(0, &v, s, s->f30, a);
    }
    s->f34 = a;
}
