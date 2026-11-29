#include "common.h"
struct S { int a; int b; s8 c[7]; s8 f; int x10; };
extern "C" void func_002F6BC0(S* p) {
    p->a = 0;
    p->b = 0;
    p->x10 = 0;
    p->f = -1;
    for (int i = 0; i < 7; i++) p->c[i] = -1;
}
