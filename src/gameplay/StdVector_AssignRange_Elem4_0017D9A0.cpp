#include "common.h"
extern "C" void func_0067D008(int, void*);
extern "C" void func_0067B560();
extern "C" void func_000D6BF0(void*);
extern "C" void* func_000D6BD0(unsigned n);
extern int* D_0077F760[];
extern "C" char D_007B0710[];
extern "C" char D_007A6890[];
struct Vec74 { unsigned cap; unsigned size; int* data; };
struct Z {};
static inline void al(int** pd, unsigned n, Z) {
    int* p = (int*)func_000D6BD0(n << 2);
    if (!p) {
        func_0067D008(D_0077F760[0][3], D_007A6890);
        func_0067B560();
    }
    *pd = p;
}
extern "C" void StdVector_AssignRange_Elem4(Vec74* self, int* b, int* e) {
    int n = ((int)e - (int)b) / 4;
    int* d;
    if (self->cap < (unsigned)n) {
        if (0x3FFFFFFFu < (unsigned)n) {
            func_0067D008(D_0077F760[0][3], D_007B0710);
            func_0067B560();
        }
        self->size = 0;
        if (self->data) {
            func_000D6BF0(self->data);
            self->data = 0;
            self->cap = 0;
        }
        int** pd = &self->data;
        al(pd, n, Z());
        self->cap = n;
    }
    d = self->data;
    goto test;
body:
    *d = *b;
    b++;
    d++;
test:
    if (b < e) goto body;
    self->size = n;
}
/* StdVector_AssignRange_Elem4 was func_0017D9A0 (address 0x0017D9A0); evidence: analysis/naming/names.csv */
