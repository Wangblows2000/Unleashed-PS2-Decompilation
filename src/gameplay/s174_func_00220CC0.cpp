#include "common.h"
extern "C" void func_000D6BF0(void*);
struct O { char p; };
struct R { u32 flags; int pad; void* p; ~R() { if (flags & 1) func_000D6BF0(p); } };
typedef R (O::*PM)();
extern "C" void func_001F4620(void* a, const R& r);
extern "C" int func_00220CC0(O* o, PM* pm, void* c) {
    PM f = *pm;
    func_001F4620(c, (o->*f)());
    return 1;
}
