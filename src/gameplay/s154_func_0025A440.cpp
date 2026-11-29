#include "common.h"
struct T { unsigned n; char* base; };
extern "C" char* func_0025A440(T* t, int key) {
    unsigned n = t->n;
    unsigned i = 0;
    goto test;
body:
    {
        int j = i << 3;
        int* e = (int*)(t->base + ((j + i) << 4));
        if (*e == -1) return (char*)e;
        i++;
    }
test:
    if (i < n) goto body;
    return 0;
}
