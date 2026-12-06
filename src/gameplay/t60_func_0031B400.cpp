#include "common.h"
extern "C" void CVectorSq_Destruct(void*, int);
struct O { char p; };
struct B { s8 c; };
struct R { char b[8]; ~R() { CVectorSq_Destruct(this, -1); } };
typedef R (O::*PM)(f32);
extern "C" f32 func_001F4520(B k, void* c, void* d);
extern "C" void func_0031AE40(void* c, const R& r);
extern "C" int func_0031B400(O* o, PM* pm, void* c, void* d) {
    PM f = *pm;
    B k = {0};
    func_0031AE40(c, (o->*f)(func_001F4520(k, c, d)));
    return 1;
}
