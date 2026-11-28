// Family template (w14, from w7_dt_chain4_hkopdel): MW C++ virtual destructor of C_@A0@ : C_@A6@ : C_@A5@ : C_@A4@ :
// C_@A1@ (inline empty base destructors, vptr at +0). The
// base has a u16 size at +4 and a class operator delete that frees through func_@A2@(D_@A3@, p, size, @N0@)
// (Havok-style referenced object). Interpretation TENTATIVE. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern void* D_@A3@;
extern "C" void func_@A2@(void* mem, void* p, s32 size, s32 cls);
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    virtual ~C_@A1@() {}
    u16 memSize;
    static void operator delete(void* p) {
        func_@A2@(D_@A3@, p, ((C_@A1@*)p)->memSize, @N0@);
    }
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ : C_@A1@ {
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A5@
#define DEF_C_@A5@
struct C_@A5@ : C_@A4@ {
    virtual ~C_@A5@() {}
};
#endif
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ : C_@A5@ {
    virtual ~C_@A6@() {}
};
#endif
struct C_@A0@ : C_@A6@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
