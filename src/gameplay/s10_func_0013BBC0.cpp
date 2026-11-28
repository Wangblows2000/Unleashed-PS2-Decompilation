#include "common.h"
extern char D_007AB9C0[];
struct T { char pad[0x24]; int (*f24)(int); int a28; char b2c; char pad2[0x40-0x2D]; void (*f40)(int, char*); int a44; };
extern "C" void func_0013BBC0(T* t) {
    int v = t->f24(t->a28);
    if (v > 0xFF) t->f40(t->a44, D_007AB9C0);
    if (v != 0) t->b2c = v; else t->b2c = 0;
}
