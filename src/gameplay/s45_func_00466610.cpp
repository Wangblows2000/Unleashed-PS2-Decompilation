#include "common.h"
extern "C" void func_000DA190(void* p);
extern "C" void func_003D7B40(void* p);
extern "C" void func_00539630(void* p, void* a);
extern "C" void NNModel_Destruct();
struct T { char pad[0x1AC]; int a; char* arr; char pad2[0x18]; s16 n; };
extern "C" void func_00466610(T* t) {
    int i;
    t->a = 0;
    func_000DA190((char*)t + 0x1B4);
    for (i = 0; i < t->n; i++) {
        func_003D7B40(t->arr + (i << 5));
    }
    if (t->arr) {
        func_00539630(t->arr, (void*)NNModel_Destruct);
        t->arr = 0;
    }
    t->n = 0;
}
