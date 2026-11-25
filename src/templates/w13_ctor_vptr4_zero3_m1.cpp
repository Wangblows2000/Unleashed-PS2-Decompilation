// Family template: MW constructor of C_@A0@ (one word before the vptr at +4): clears the words at 0, 8, 0xC and
// stores -1 at +0x10; returns this. Class name is a placeholder.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
struct C_@A0@ {
    u32 unk0;
    C_@A0@();
    virtual void unk_v0();
    u32 unk8;
    u32 unkC;
    s32 unk10;
};
C_@A0@::C_@A0@() : unk0(0), unk8(0), unkC(0), unk10(-1) {}
