#include "common.h"
extern "C" void func_0013EB70(void*, int);
class T { public: virtual void v0(int); virtual void v1(); char pad[0x1C-4]; int n; void (*fn)(void*, int); };
extern "C" void func_00144A40(T* t) {
    if (t->fn) t->fn((char*)t + 0x28, t->n);
    int k = t->n - 1;
    t->v0(-1);
    func_0013EB70(t, k + 0x2C);
}
