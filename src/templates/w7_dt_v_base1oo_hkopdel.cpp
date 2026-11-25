// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) : CD_@A1@ (destructor out of
// line, called with flags 0). The base has a u16 size at +4 and a class operator delete that frees through
// func_@A2@(D_@A3@, p, size, @N0@) (Havok-style referenced object). Interpretation TENTATIVE.
// Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern void* D_@A3@;
extern "C" void func_@A2@(void* mem, void* p, s32 size, s32 cls);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    u16 memSize;
    static void operator delete(void* p) {
        func_@A2@(D_@A3@, p, ((CD_@A1@*)p)->memSize, @N0@);
    }
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
