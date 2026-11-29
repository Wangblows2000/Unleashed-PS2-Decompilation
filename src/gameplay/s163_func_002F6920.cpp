#include "common.h"
extern "C" void func_000D6C10(void*);
inline void freeArr(void* p) { if (p) func_000D6C10((char*)p - 0x10); }
struct S { char pad[0xC]; int n; void* arr; };
extern "C" void func_002F6920(S* p) {
    if (p->arr) { freeArr(p->arr); p->arr = 0; }
    p->n = 0;
}
