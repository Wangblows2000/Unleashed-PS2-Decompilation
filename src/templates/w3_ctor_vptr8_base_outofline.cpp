// Family template: MW C++ default constructor of C_@A0@ (vtable @A0@, vptr at +8) whose base CC_@A1@ (8 bytes of
// data before its vptr) has an out-of-line default constructor at @A1@; stores its vtable and returns this.
// Class names are placeholders (C_<vtable>, CC_<constructor address>).
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CC_@A1@
#define DEF_CC_@A1@
struct CC_@A1@ {
    u8 unk0[8];
    CC_@A1@();
    virtual ~CC_@A1@();
};
#endif
struct C_@A0@ : CC_@A1@ {
    C_@A0@();
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@() {}
