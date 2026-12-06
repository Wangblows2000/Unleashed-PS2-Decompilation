#include "common.h"
extern "C" void SquirrelObject_Destruct(void*, int);
struct O { char p; };
struct B { s8 c; };
struct R { char b[0x10]; ~R() { SquirrelObject_Destruct(this, -1); } };
typedef R (O::*PM)(int);
extern "C" int func_001F45B0(B k, void* c, void* d);
extern "C" void func_001F42E0(void* c, const R& r);
extern "C" int func_002E6BC0(O* o, PM* pm, void* c, void* d) {
    PM f = *pm;
    B k = {0};
    func_001F42E0(c, (o->*f)(func_001F45B0(k, c, d)));
    return 1;
}
