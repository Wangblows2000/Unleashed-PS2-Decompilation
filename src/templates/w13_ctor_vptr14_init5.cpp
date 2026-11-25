// Family template: MW constructor of C_@A0@(b, c) (five words before the vptr at +0x14): stores 0, 1, 0, b, c;
// returns this. Class name is a placeholder.
// SYMBOL: __ct__10C_@A0@FUiUi
#include "common.h"
struct C_@A0@ {
    u32 unk0;
    s32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    C_@A0@(u32 b, u32 c);
    virtual void unk_v0();
};
C_@A0@::C_@A0@(u32 b, u32 c) : unk0(0), unk4(1), unk8(0), unkC(b), unk10(c) {}
