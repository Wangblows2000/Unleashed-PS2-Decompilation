#include "common.h"
struct P { char pad[0x18]; char* arr; s32 n; };
struct E { char pad[4]; P* p; };
struct T { char pad[0x34]; s32 i; };
extern char D_007AAFF0[];
extern "C" E* func_00157790(T* t, s32 i);
extern "C" void SQVM_Push(T* t, void* a);
extern "C" s32 sq_throwerror(T* t, void* s);
extern "C" s32 _array_top(T* t) {
    P* p = func_00157790(t, t->i)->p;
    if (p->n > 0) {
        SQVM_Push(t, p->arr + (p->n - 1) * 8);
        return 1;
    }
    return sq_throwerror(t, D_007AAFF0);
}
/* _array_top was func_0011DD00 (address 0x0011DD00); evidence: analysis/naming/names.csv */
