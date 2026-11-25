// Family template: MW C++ default constructor of C_@A0@ (vtable @A0@, vptr at offset 0) whose base class
// CC_@A1@ has an out-of-line default constructor at @A1@; the derived constructor only calls it and stores its
// own vtable, returning this. Class names are placeholders (C_<vtable>, CC_<constructor address>).
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CC_@A1@
#define DEF_CC_@A1@
struct CC_@A1@ {
    CC_@A1@();
    virtual ~CC_@A1@();
};
#endif
struct C_@A0@ : CC_@A1@ {
    C_@A0@();
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@() {}
