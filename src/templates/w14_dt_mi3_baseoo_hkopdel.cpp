// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (at +0, destructor out of line,
// flags 0; destructor plus 2 virtuals; u16 size at +4; class operator delete frees through func_@A2@(D_@A3@, p,
// size, @N0@)), UnkI (interface at +8, 2 virtuals, no destructor), UnkJ (interface at +0xC, no destructor).
// Havok-style referenced object with interfaces; interpretation TENTATIVE. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern void* D_@A3@;
extern "C" void func_@A2@(void* mem, void* p, s32 size, s32 cls);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    virtual void unk_b1();
    virtual void unk_b2();
    u16 memSize;
    u16 unk6;
    static void operator delete(void* p) {
        func_@A2@(D_@A3@, p, ((CD_@A1@*)p)->memSize, @N0@);
    }
};
#endif
struct UnkI_@SELF@ {
    virtual void unk_i0();
    virtual void unk_i1();
};
struct UnkJ_@SELF@ {
    virtual void unk_j0();
};
struct C_@A0@ : CD_@A1@, UnkI_@SELF@, UnkJ_@SELF@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
