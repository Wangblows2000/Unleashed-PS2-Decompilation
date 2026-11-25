// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A1@ (vtable @A1@, inline empty
// destructor) : CD_@A2@ (destructor out of line at @A2@, called non-deleting). vptr at offset 0.
// Class names are placeholders (C_<vtable address>, CD_<destructor address>).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"


struct CD_@A2@ {
    virtual ~CD_@A2@();
};



struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() {}
};

struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
