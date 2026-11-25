// Family template: MW constructor of C_@A1@ : CC_@A0@ (base built out of line, vptr at +@N0@, base size @N1@);
// stores its vtable at +@N0@, then constructs a member at +@N1@ whose class C_@A2@ has only an inline constructor
// storing its vtable; returns this. Class names are placeholders.
// SYMBOL: __ct__10C_@A1@Fv
#include "common.h"
struct CC_@A0@ {
    u8 unk0[@N0@];
    CC_@A0@();
    virtual void unk_v0();
    u8 unk1[@N1@ - @N0@ - 4];
};
struct C_@A2@ {
    C_@A2@() {}
    virtual void unk_v0();
};
struct C_@A1@ : CC_@A0@ {
    C_@A2@ member;
    C_@A1@();
    virtual void unk_v0();
};
C_@A1@::C_@A1@() {}
