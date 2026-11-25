// Family template: MW constructor of C_@A0@ (vptr at 0) whose base CC_@A1@ has an out-of-line constructor taking
// the integer -1; stores its vtable and returns this. Class names are placeholders.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
struct CC_@A1@ {
    CC_@A1@(s32 n);
    virtual ~CC_@A1@();
};
struct C_@A0@ : CC_@A1@ {
    C_@A0@();
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@() : CC_@A1@(-1) {}
