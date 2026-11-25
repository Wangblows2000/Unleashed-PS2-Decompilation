// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0, no base) with a user body that
// destroys (explicit inline destructor after a null check: vptr store of C_@A1@ at +@N1@) and frees with operator
// delete the object at +@N0@. Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void __dl__FPv(void* p);
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if @N1@ > 0
    u8 unk0[@N1@];
#endif
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ {
    virtual ~C_@A0@();
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    C_@A1@* p;
};
C_@A0@::~C_@A0@() {
    C_@A1@* q = p;
    if (q) {
        q->C_@A1@::~C_@A1@();
        __dl__FPv(q);
    }
}
