#include "common.h"
extern "C" void func_00139240(void*, int);
extern "C" void func_0013EB70(void*, int);
struct T { char pad[0xD4]; char* arr; int n; };
extern "C" void func_001391D0(T* t) {
    int j = (t->n - 1) << 2;
    void* p = *(void**)(t->arr + j);
    func_00139240(p, -1);
    func_0013EB70(p, 0xE8);
    t->n--;
}
