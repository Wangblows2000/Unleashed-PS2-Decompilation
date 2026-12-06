#include "common.h"
extern "C" void __dla__FPv_thunk(void*, int);
class T { public: virtual void v0(int); virtual void v1(); char pad[0x1C-4]; int n; void (*fn)(void*, int); };
extern "C" void SQUserData_vfunc01(T* t) {
    if (t->fn) t->fn((char*)t + 0x28, t->n);
    int k = t->n - 1;
    t->v0(-1);
    __dla__FPv_thunk(t, k + 0x2C);
}
/* SQUserData_vfunc01 was func_00144A40 (address 0x00144A40); evidence: analysis/naming/names.csv */
