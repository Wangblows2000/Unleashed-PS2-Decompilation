#include "common.h"
struct C { long cnt; };
struct R { int a; C* c; };
struct Arr { char pad[0x14]; unsigned n; R* v; };
extern "C" void func_00235030(R* out, Arr* a, unsigned i) {
    if (i >= a->n) { out->a = 0; out->c = 0; return; }
    R* e = &a->v[i];
    out->a = e->a;
    out->c = e->c;
    if (out->c) out->c->cnt++;
}
