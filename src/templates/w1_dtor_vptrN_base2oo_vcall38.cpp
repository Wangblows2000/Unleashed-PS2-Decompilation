// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A1@ (vtable @A1@, inline destructor
// whose body makes a virtual call to slot 12, vtable +0x38) : CD_@A2@ (destructor out of line, flags 0).
// @N0@ bytes of data precede the shared vptr at @N0@. Deleting path calls operator delete (__dl__FPv).
// Class names are placeholders; virtual function names are unknown (unk_vK).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    u8 unk0[@N0@];
    virtual ~CD_@A2@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
};
#endif
struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() { unk_v12(); }
};
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
