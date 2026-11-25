// Family template: MW constructor of C_@A0@ (vptr at 0): base CC_@A1@ built out of line with the integer @N0@,
// vtable stored, then func_@A2@(this, @N1@) in the body; returns this. Class names are placeholders.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
struct CC_@A1@ {
    CC_@A1@(s32 n);
    virtual ~CC_@A1@();
};
struct C_@A0@;
extern "C" void func_@A2@(C_@A0@* self, s32 n);
struct C_@A0@ : CC_@A1@ {
    C_@A0@();
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@() : CC_@A1@(@N0@) {
    func_@A2@(this, @N1@);
}
