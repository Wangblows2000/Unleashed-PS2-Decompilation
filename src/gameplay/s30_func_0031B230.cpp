#include "common.h"
extern "C" void func_003171F0(void*, int);
struct O { char p; };
struct R { char b[8]; ~R() { func_003171F0(this, -1); } };
typedef R (O::*PM)();
extern "C" void func_0031AE40(void* a, const R& r);
extern "C" int func_0031B230(O* o, PM* pm, void* c) {
    PM f = *pm;
    func_0031AE40(c, (o->*f)());
    return 1;
}
