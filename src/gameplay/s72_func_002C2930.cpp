#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" int func_000D66E0(int, int, int, int);
struct E { int a, b, c, d, e; };
struct T { char p[0x1C]; E e[2]; };
extern "C" void ADXPlayer_vfunc01(T* t, int m) {
    HeapStack_Push(1);
    if (m == 1) {
        for (int i = 0; i < 2; i++) {
            int* p = &t->e[i].a;
            if (!*p) *p = func_000D66E0(0x581E4, 0, 0, 0);
        }
    } else if (m == 2) {
        int* p = &t->e[0].a;
        if (!*p) *p = func_000D66E0(0x18124, 0, 0, 0);
    }
    HeapStack_Pop();
}
/* ADXPlayer_vfunc01 was func_002C2930 (address 0x002C2930); evidence: analysis/naming/names.csv */
