// Family template: MW constructor of C_@A1@(b) : C_@A0@ (vptr at 0, both constructors inline): clears the 64-bit
// field at +8 and stores b at +0x10; returns this. Class names are placeholders.
// SYMBOL: __ct__10C_@A1@FUi
#include "common.h"
struct C_@A0@ {
    C_@A0@() {}
    virtual void unk_v0();
};
struct C_@A1@ : C_@A0@ {
    u32 unk4;
    long unk8;
    u32 unk10;
    C_@A1@(u32 b);
    virtual void unk_v0();
};
C_@A1@::C_@A1@(u32 b) : unk8(0), unk10(b) {}
