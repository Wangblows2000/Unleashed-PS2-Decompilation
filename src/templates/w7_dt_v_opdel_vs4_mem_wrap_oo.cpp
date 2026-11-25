// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0, no base) with a member at +@N0@ of
// class C_@A1@ (vtable @A1@, inline destructor) whose base destructor CD_@A2@ is out of line (flags 0, after a null
// check). The class has an operator delete that frees through an allocator object returned by func_@A3@()
// (virtual call, slot 4, with the pointer). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct W7AllocVs4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p);
};
extern "C" W7AllocVs4* func_@A3@();
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    virtual ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ {
    virtual ~C_@A0@();
    static void operator delete(void* p) { func_@A3@()->Free(p); }
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    C_@A1@ m;
};
C_@A0@::~C_@A0@() {}
