// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) deriving from C_@A1@ (vtable @A1@),
// vptr at offset 0 (the base has no data members before it); the base destructor is inline and empty.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders (C_<vtable address>).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
