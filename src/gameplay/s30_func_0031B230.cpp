#include "common.h"
extern "C" void CVectorSq_Destruct(void*, int);
struct O { char p; };
struct R { char b[8]; ~R() { CVectorSq_Destruct(this, -1); } };
typedef R (O::*PM)();
extern "C" void func_0031AE40(void* a, const R& r);
extern "C" int func_0031B230(O* o, PM* pm, void* c) {
    PM f = *pm;
    func_0031AE40(c, (o->*f)());
    return 1;
}
