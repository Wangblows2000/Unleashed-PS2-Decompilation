// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) : CD_@A1@ (destructor out of
// line, called with flags 0). The hierarchy has a class operator delete that frees through an allocator
// object returned by func_@A2@() (virtual call, slot 4, with the pointer).
// Class names are placeholders (C_<vtable address>, CD_<destructor address>).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_W7_ALLOC_VS4
#define DEF_W7_ALLOC_VS4
struct W7AllocVs4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p);
};
#endif
extern "C" W7AllocVs4* func_@A2@();
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    static void operator delete(void* p) { func_@A2@()->Free(p); }
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
