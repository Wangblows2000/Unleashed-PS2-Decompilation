// Calls virtual slot 1 of the sub-object at +0x380, then func_000DA190 on the member at +0x2C0.
// Names unknown.
#include "common.h"
extern "C" void func_000DA190(void* p);
struct V { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct O { u8 p[0x2C0]; u8 x2C0[0xC0]; V x380; };
extern "C" void func_00473FF0(O* o) {
    o->x380.v1();
    func_000DA190(o->x2C0);
}
