// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) with two polymorphic bases whose destructors
// are inline and empty: C_@A1@ at +0 (vptr +0; destructor plus 4 more virtual functions, so the primary sub-table
// of C_@A0@ is 0x1C bytes) and C_@A2@ at +4 (vptr +4). No data members. Deleting path calls operator delete.
// Class names are placeholders (C_<vtable address>); virtual function names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    virtual ~C_@A1@() {}
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
    virtual ~C_@A2@() {}
};
#endif
struct C_@A0@ : C_@A1@, C_@A2@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
