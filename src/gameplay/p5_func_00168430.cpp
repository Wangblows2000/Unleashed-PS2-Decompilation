#include "common.h"
extern "C" void func_000F98C0(void* t, void* b);
struct Cnt { long n; };
struct SP { void* p; Cnt* c; SP(const SP& o) : p(o.p), c(o.c) { if (c) c->n++; } };
struct T { char pad[0xC]; SP h; };
extern "C" void func_00168430(T* t, void* b, SP h) {
    func_000F98C0(t, b);
    t->h.p = h.p;
    t->h.c = h.c;
    if (t->h.c) t->h.c->n++;
}
