// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0, no base) with a user body: if the
// global D_@A1@ is set, func_@A2@(D_@A1@, this + @N0@). Deleting path calls operator delete (__dl__FPv).
// Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern void* D_@A1@;
extern "C" void func_@A2@(void* mgr, void* sub);
struct C_@A0@ {
    virtual ~C_@A0@();
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    s32 sub;
};
C_@A0@::~C_@A0@() {
    if (D_@A1@) func_@A2@(D_@A1@, &sub);
}
