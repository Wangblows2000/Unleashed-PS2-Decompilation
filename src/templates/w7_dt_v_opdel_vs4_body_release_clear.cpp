// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0, no base) with a user body: if the
// pointer at +@N0@ is set, func_@A1@(p) and clear it. The class has an operator delete that frees through an
// allocator object returned by func_@A2@() (virtual call, slot 4, with the pointer). Placeholder class names.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct W7AllocVs4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p);
};
extern "C" W7AllocVs4* func_@A2@();
extern "C" void func_@A1@(void* p);
struct C_@A0@ {
    virtual ~C_@A0@();
    static void operator delete(void* p) { func_@A2@()->Free(p); }
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    void* p;
};
C_@A0@::~C_@A0@() {
    if (p) {
        func_@A1@(p);
        p = 0;
    }
}
