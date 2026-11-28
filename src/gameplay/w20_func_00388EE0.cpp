// call virtual on member if set
// Names unknown.
#include "common.h"
struct P { virtual void v0(); virtual void v1(); virtual void v2(); };
struct O { u32 w0; P* p; };
extern "C" void func_00388EE0(O* o) {
    if (o->p) o->p->v2();
}
