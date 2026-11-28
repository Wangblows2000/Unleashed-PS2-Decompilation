// Family template: MW C++ virtual destructor of C_@A0@ : C_@A1@ (inline destructor, body clears the word at +0xC).
// C_@A1@ has a member at +4 of class C_@A2@ (vptr +4, inline empty destructor) deriving from CD_@A3@ (destructor
// out of line, flags 0). Class operator delete frees through an
// allocator object returned by func_@A4@() (virtual call, slot 4, with the pointer). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_W14_ALLOC_VS4
#define DEF_W14_ALLOC_VS4
struct W14AllocVs4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p);
};
#endif
extern "C" W14AllocVs4* func_@A4@();
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    virtual ~CD_@A3@();
    u32 unk4;
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ : CD_@A3@ {
    virtual ~C_@A2@() {}
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    virtual ~C_@A1@() { unkC = 0; }
    C_@A2@ m;
    u32 unkC;
    static void operator delete(void* p) { func_@A4@()->Free(p); }
};
#endif
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
