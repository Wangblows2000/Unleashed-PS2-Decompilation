#include "common.h"
struct E { char b[20]; };
struct V { E* begin; };
struct S { int a; int n; V v; };
extern "C" void func_0034C230(S* s) {
    V* v = &s->v;
    E* b = v->begin;
    E* e = b + s->n;
    while (e > b) {
        --e;
        E* q = e;
    }
    s->n = 0;
}
