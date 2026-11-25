// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) : CD_@A1@ (destructor out of
// line, called with flags 0) with a user body that calls func_@A3@(word at +@N0@). The base has a class operator
// delete that frees through an allocator object returned by func_@A2@() (virtual call, slot 4, with the pointer).
// Class names are placeholders (C_<vtable address>, CD_<destructor address>).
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
extern "C" void func_@A3@(void* p);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    static void operator delete(void* p) { func_@A2@()->Free(p); }
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    void* p;
};
C_@A0@::~C_@A0@() {
    func_@A3@(p);
}
