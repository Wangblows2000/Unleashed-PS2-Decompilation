// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A1@ (inline empty destructor), where
// C_@A1@ has five polymorphic bases with out-of-line destructors (flags 0): CD_@A2@ at +0 (Havok-style referenced
// object: destructor plus 2 virtuals, u16 size at +4, class operator delete through func_@A7@(D_@A8@, p, size,
// @N0@)), CD_@A3@ (+8; destructor + 1 virtual), CD_@A4@ (+0xC; destructor + 3), CD_@A5@ (+0x10; destructor + 1),
// CD_@A6@ (+0x14). Interpretation TENTATIVE. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern void* D_@A8@;
extern "C" void func_@A7@(void* mem, void* p, s32 size, s32 cls);
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    virtual ~CD_@A2@();
    virtual void unk_b1();
    virtual void unk_b2();
    u16 memSize;
    u16 unk6;
    static void operator delete(void* p) {
        func_@A7@(D_@A8@, p, ((CD_@A2@*)p)->memSize, @N0@);
    }
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    virtual ~CD_@A3@();
    virtual void unk_c1();
};
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ {
    virtual ~CD_@A4@();
    virtual void unk_d1();
    virtual void unk_d2();
    virtual void unk_d3();
};
#endif
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ {
    virtual ~CD_@A5@();
    virtual void unk_e1();
};
#endif
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ {
    virtual ~CD_@A6@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@, CD_@A3@, CD_@A4@, CD_@A5@, CD_@A6@ {
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
