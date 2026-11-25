// Family template: MW C++ virtual destructor of a class C_@A0@ (vtable @A0@) deriving from C_@A1@
// (vtable @A1@), whose members occupy 0x10 bytes before the shared vptr at +0x10, and whose own
// destructor is inline and empty. The deleting path calls operator delete (__dl__FPv).
// Class names are placeholders (C_<vtable address>); original names are unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    u8 unk0[0x10];
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
