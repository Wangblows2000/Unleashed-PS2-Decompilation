#include "common.h"
struct O { int a; int b; long* cnt; };
struct P { int a; long* cnt; };
extern "C" void func_00259B90(O* o, int a, P* s) {
    o->a = a;
    int x = *(volatile int*)&s->a;
    long* c = s->cnt;
    o->b = x;
    o->cnt = c;
    if (c) ++*c;
}
