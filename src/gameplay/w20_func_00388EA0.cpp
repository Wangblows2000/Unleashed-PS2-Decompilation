// Calls virtual slot 1 on the object pointed to by the word at +4 when it is set.
// Names unknown.
#include "common.h"
struct V { virtual void v0(); virtual void v1(); };
struct O { u8 p[4]; V* v; };
extern "C" void func_00388EA0(O* o) {
    if (o->v) o->v->v1();
}
