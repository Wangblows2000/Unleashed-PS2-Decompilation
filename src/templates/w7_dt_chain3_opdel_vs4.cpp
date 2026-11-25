// Family template: MW C++ virtual destructor of C_@A0@ : C_@A3@ : C_@A1@ (inline, empty base destructors), vptr at +@N0@.
// The base has a class operator delete that frees through an allocator object returned by func_@A2@()
// (virtual call, slot 4, with the pointer). Class names are placeholders (C_<vtable address>).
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
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~C_@A1@() {}
    static void operator delete(void* p) { func_@A2@()->Free(p); }
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ : C_@A1@ {
    virtual ~C_@A3@() {}
};
#endif
struct C_@A0@ : C_@A3@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
