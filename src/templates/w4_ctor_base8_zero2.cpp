// Family template: MW C++ default constructor of C_@A1@ (vtable @A1@, vptr at +8) deriving from CC_@A0@
// (out-of-line default constructor at @A0@, 8 bytes of data before its vptr); the derived constructor
// zeroes two words at +0xC and +0x10. Class names are placeholders.
// SYMBOL: __ct__10C_@A1@Fv
#include "common.h"
#ifndef DEF_CC_@A0@_B8
#define DEF_CC_@A0@_B8
struct CC_@A0@ {
    u8 unk0[8];
    CC_@A0@();
    virtual ~CC_@A0@();
};
#endif
struct C_@A1@ : CC_@A0@ {
    u32 unkC;
    u32 unk10;
    C_@A1@();
    virtual ~C_@A1@();
};
C_@A1@::C_@A1@() : unkC(0), unk10(0) {}
