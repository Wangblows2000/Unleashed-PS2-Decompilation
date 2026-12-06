#include "common.h"
extern "C" void func_000D6BF0(void*);
struct O { char p; };
struct R { u32 flags; int pad; void* p; ~R() { if (flags & 1) func_000D6BF0(p); } };
typedef R (O::*PM)(int);
extern "C" void func_001F4620(void* a, const R& r);
struct Z { s8 v; };
extern "C" int sq_getstring_Wrapper(Z k, void* c, int d);
extern "C" int func_00220E30(O* o, PM* pm, void* c, int d) {
    Z z = { 0 };
    PM f = *pm;
    func_001F4620(c, (o->*f)(sq_getstring_Wrapper(z, c, d)));
    return 1;
}
