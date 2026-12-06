#include "common.h"
extern "C" void func_0067D008(int, void*);
extern "C" void func_0067B560();
extern "C" void func_000D6BF0(void*);
extern "C" void* func_000D6BD0(unsigned n);
extern int* D_0077F760[];
extern "C" char D_007AD5F0[];
extern "C" char D_007A6890[];
struct Vec166DC0 { unsigned cap; unsigned size; int* data; };
struct Z {};
static inline void al(int** pd, unsigned n) {
    int* p = (int*)func_000D6BD0(n << 2);
    if (!p) {
        func_0067D008(D_0077F760[0][3], D_007A6890);
        func_0067B560();
    }
    *pd = p;
}
extern "C" void Vector_Reserve(Vec166DC0* self, unsigned n) {
    if (self->cap < n) {
        if (0x3FFFFFFFu < n) {
            func_0067D008(D_0077F760[0][3], D_007AD5F0);
            func_0067B560();
        }
        int* old = self->data;
        int** pd = &self->data;
        al(pd, n);
        if (old) {
            int* b = old;
            int* e = old + self->size;
            int* d = self->data;
            goto test;
        body:
            *d = *b;
            b++;
            d++;
        test:
            if (b < e) goto body;
            func_000D6BF0(old);
        }
        self->cap = n;
    }
}
/* Vector_Reserve was func_00166DC0 (address 0x00166DC0); evidence: analysis/naming/names.csv */
