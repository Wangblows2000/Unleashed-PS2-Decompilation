#include "common.h"
extern "C" void* func_0013EAE0(void*, int, int);
struct T { char pad[0xA4]; void* p; int cap; };
extern "C" void* func_00149EE0(T* t, int n) {
    if (n > 0) {
        int cap = t->cap;
        if (cap < n) {
            int nc = n + (n >> 1);
            t->p = func_0013EAE0(t->p, cap, nc);
            t->cap = nc;
        } else if (!(cap < (n << 5))) {
            int nc = cap >> 1;
            t->p = func_0013EAE0(t->p, cap, nc);
            t->cap = nc;
        }
    }
    return t->p;
}
