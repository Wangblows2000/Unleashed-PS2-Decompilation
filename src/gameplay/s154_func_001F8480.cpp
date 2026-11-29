#include "common.h"
struct S { char pad[0x4C]; int (*f)(void*); };
extern "C" S* func_001F84C0(void*);
extern "C" int func_001F8480(void* a0) {
    S* o = func_001F84C0(a0);
    int r = 0;
    if (o) r = o->f(a0);
    return r;
}
