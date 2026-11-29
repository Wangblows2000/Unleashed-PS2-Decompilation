#include "common.h"
struct T { unsigned n; char* base; };
extern "C" void func_0025A7F0(void*);
extern "C" void func_0025A490(T* t, int key) {
    unsigned n = t->n;
    unsigned i = 0;
    goto test;
body:
    {
        int j = i << 3;
        int* e = (int*)(t->base + ((j + i) << 4));
        if (key == *e) { func_0025A7F0(e); return; }
        i++;
    }
test:
    if (i < n) goto body;
}
