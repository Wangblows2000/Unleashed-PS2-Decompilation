#include "common.h"
extern "C" void func_00504790(void*);
extern "C" void func_000D6700(void*);
struct A { int n; char* data; };
struct S { char pad[0x20]; int f20; void* f24; A* arr; };
extern "C" void func_002FC910(S* s) {
    if (s->arr) {
        int i = 0;
        goto test;
    body:
        func_00504790(s->arr->data + i * 0x50);
        i++;
    test:
        if (i < s->arr->n) goto body;
        s->arr = 0;
    }
    if (s->f24) {
        func_000D6700(s->f24);
        s->f24 = 0;
    }
    s->f20 = 0;
}
