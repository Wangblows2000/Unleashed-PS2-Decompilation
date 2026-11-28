#include "common.h"
extern "C" void func_00200F70(void* p);
extern "C" void func_00201420(void* p, void* q);
extern "C" void func_000D6BF0(void* p);
struct O { int a; char m[4]; void* b; };
static inline void m1(O* t) { char* a = t->m; if (a) { if (a) { if (t->b) func_00201420(a, t->b); } } }
static inline void dd(O* t) { if (t) { m1(t); func_000D6BF0(t); } }
extern "C" void func_0023ACA0(char* self) {
    if (*(void**)(self + 0x4C)) {
        func_00200F70(*(void**)(self + 0x4C));
        O* t = *(O**)(self + 0x4C);
        dd(t);
        *(void**)(self + 0x4C) = 0;
    }
}
