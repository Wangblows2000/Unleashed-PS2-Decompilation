// Family template: MW C++ default constructor of C_@A3@ (vptr at 0) in a chain CC_@A0@ (out-of-line default
// constructor) <- C_@A1@ <- C_@A2@ <- C_@A3@; the two middle constructors are inline and C_@A2@ zeroes a 64-bit
// member at +@N0@. Class names are placeholders (C_<vtable>, CC_<constructor address>).
// SYMBOL: __ct__10C_@A3@Fv
#include "common.h"
#ifndef DEF_CC_@A0@
#define DEF_CC_@A0@
struct CC_@A0@ {
    CC_@A0@();
    virtual ~CC_@A0@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CC_@A0@ {
    C_@A1@() {}
    virtual ~C_@A1@();
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ : C_@A1@ {
    u8 pad[@N0@ - 4];
    s64 unk;
    C_@A2@() : unk(0) {}
    virtual ~C_@A2@();
};
#endif
struct C_@A3@ : C_@A2@ {
    C_@A3@();
    virtual ~C_@A3@();
};
C_@A3@::C_@A3@() {}
