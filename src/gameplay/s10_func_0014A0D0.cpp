#include "common.h"
extern "C" void func_00149B80(void*, void*);
struct E { int w; int a, b, c; };
struct T { unsigned n; int pad; E* e; };
extern "C" void func_0014A0D0(T* t, void* x) {
    E* p = t->e;
    for (unsigned i = 0; i < t->n; p++, i++) {
        if (p->w != 0x01000001) func_00149B80(p, x);
    }
}
